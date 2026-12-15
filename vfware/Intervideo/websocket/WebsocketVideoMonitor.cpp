#include "WebsocketVideoMonitor.h"
#include "Functions/Alarm.h"
#include <cstdlib>
#include <cstring>
#include <unistd.h>
#include "Functions/Record.h"
#include "Functions/Encode.h"
#include "Devices/DevAlarm.h"
#include "Devices/DevDetect.h"
#include "APIs/Split.h"
#include "APIs/Net.h"
#include "APIs/Alarm.h"
#include "System/Log.h"
#include "System/UserManager.h"
#include "Configs/ConfigManager.h"
#include "APIs/Ptz.h"
#include "Functions/Upgrader.h"
#include <signal.h>
#include <sys/stat.h>
#include <fcntl.h>
#include "Functions/InExport.h"
#include "APIs/sysConfig.h"
#include "Functions/RtsOpensslTool.h"
#include "Functions/AudioManager.h"
#include "Devices/DeviceManager.h"
#include "APIs/Audio.h"
#include "HsdkPriProto.h"
#include "Intervideo/webserver/CGIHandler.h"
#include "ez_libs/ezutil/base64.h"
#include "System/Support.h"
#ifdef FACE_CAPTURE
#include "Functions/FaceMetaData.h"
#endif

#include <vector>
#include <list>

//#include "media_source/media_source_interface.h"

#define RING_DEPTH 256
/* B210: 512KB. B209's 384KB was too close to one 3200x1800 I frame (up to 320KB); a P frame refused right after an I frame corrupts the picture. */
#define MAX_CLIENT_QUEUE_BYTES (512 * 1024)
#define MAX_CLIENT_QUEUE_MSGS 150
/* B209: face meta push is limited to 1/s and skipped when the client queue is half full */
#define MAX_FACE_META_PUSH_INTERVAL_MS 1000
#define FACE_META_SKIP_QUEUE_BYTES (MAX_CLIENT_QUEUE_BYTES / 2)

#define DOWNLOAD_QUEUE_HIGH_BYTES (256 * 1024)
#define DOWNLOAD_QUEUE_HIGH_MSGS  24
#define DOWNLOAD_QUEUE_LOW_BYTES  (64 * 1024)
#define DOWNLOAD_QUEUE_LOW_MSGS   6
#define DOWNLOAD_QUEUE_DRAIN_TIMEOUT_MS 60000

#define BitSet(Bit,Register)  ((Register) |= (1 << (Bit)))	// set register
#define BitClr(Bit,Register)	 ((Register) &= ~(1 << (Bit))) //clear
#define BitGet(Bit,Register)	(((Register) >>(Bit)) & 1)		// get the bit of register

//
#define LWS_PLUGIN_PROTOCOL_MINIMAL_SERVER_ECHO \
{ \
	"lws-minimal-server-echo", \ 
	CWebSocketServerManage::callback_minimal_server_echo, \
	sizeof(struct per_session_data__minimal_server_echo), \
	1024, \
	0, NULL, 0 \
}

#define LWS_PLUGIN_PROTOCOL_MINIMAL_SERVER_WEB \
{ \
	"lws-minimal", \  
	CWebSocketServerManage::callback_minimal_server_echo, \
	sizeof(struct per_session_data__minimal_server_echo), \
	512*1024, \
	0, NULL, 512*1024 \
}

//,
#define LWS_PLUGIN_PROTOCOL_MINIMAL_SERVER_HTTP \
{ \
	"http", \  
	lws_callback_http_dummy, \
	0, \
	0, \
	0, NULL, 0 \
}

static int interrupted, options;
static int interrupted_wss, options_wss;

/* one of these created for each message */
struct msg {
	void *payload; /* is malloc'd */
	size_t len;
	size_t sent;   /* bytes already accepted by lws_write (partial send) */
	char binary;
	char first;
	char final;
};

struct per_session_data__minimal_server_echo {
	struct lws_ring *ring;
	uint32_t msglen;
	uint32_t tail;
	uint8_t completed:1;
	uint8_t flow_controlled:1;
	uint8_t write_consume_pending:1;
	char webSessionID[32];
};

static void GetWebSessionID(struct lws *wsi, char *sessionId, size_t sessionIdSize)
{
	if (!sessionId || sessionIdSize == 0)
	{
		return;
	}

	sessionId[0] = '\0';
	char cookie[256] = {0};
	if (lws_hdr_copy(wsi, cookie, sizeof(cookie), WSI_TOKEN_HTTP_COOKIE) <= 0)
	{
		return;
	}

	const char key[] = "webSessionID=";
	const char *begin = strstr(cookie, key);
	if (!begin)
	{
		return;
	}
	begin += sizeof(key) - 1;

	size_t length = 0;
	while (begin[length] && begin[length] != ';' && length + 1 < sessionIdSize)
	{
		length++;
	}
	memcpy(sessionId, begin, length);
	sessionId[length] = '\0';
}

struct vhd_minimal_server_echo {
	struct lws_context *context;
	struct lws_vhost *vhost;

	int *interrupted;
	int *options;
};

//protocols httpwsprotocols httpprotocols[0]
static struct lws_protocols protocols[] = {
	LWS_PLUGIN_PROTOCOL_MINIMAL_SERVER_HTTP,   // LWS_PLUGIN_PROTOCOL_MINIMAL_SERVER_HTTP1
	LWS_PLUGIN_PROTOCOL_MINIMAL_SERVER_WEB,
	LWS_PROTOCOL_LIST_TERM
};

static struct lws_protocols protocols_wss[] = {
	LWS_PLUGIN_PROTOCOL_MINIMAL_SERVER_HTTP,   // LWS_PLUGIN_PROTOCOL_MINIMAL_SERVER_HTTP1
	LWS_PLUGIN_PROTOCOL_MINIMAL_SERVER_WEB,
	LWS_PROTOCOL_LIST_TERM
};

static struct lws_protocol_vhost_options g_extra_mimetypes = {
	NULL, NULL, ".wasm", "application/wasm"
};

static void ParseIpcVideoFrameMeta(const unsigned char *hdr, int headLen, unsigned int &fps, unsigned int &width, unsigned int &height)
{
	if(!hdr || headLen < 8)
	{
		fps = 25;
		width = 0;
		height = 0;
		return;
	}
	fps = hdr[5];
	if(fps == 0 || fps > 60)
	{
		fps = 25;
	}
	/* H265  20 00 00 01 AD 810 8 
	 *  6  H265  16  8x0 */
	if(headLen >= 20 && hdr[3] == 0xAD)
	{
		unsigned int wBlocks = (unsigned int)hdr[8] | ((unsigned int)hdr[9] << 8);
		unsigned int hBlocks = (unsigned int)hdr[10] | ((unsigned int)hdr[11] << 8);
		width = wBlocks * 8;
		height = hBlocks * 8;
		return;
	}
	unsigned int wBits = (hdr[4] & 0x30) >> 4;
	unsigned int hBits = (hdr[4] & 0xc0) >> 6;
	width = (wBits << 8 | hdr[6]) * 8;
	height = (hBits << 8 | hdr[7]) * 8;
}

static const struct lws_http_mount mount = {
	/* .mount_next */		NULL,		/* linked-list "next" */
	/* .mountpoint */		"/",		/* mountpoint URL */
	/* .origin */			"/mnt/mtd/Log/mount-origin", //g_web_dir.c_str(),  /* serve from dir */   //"/mnt/mtd/Log/mount-origin",
	/* .def */			"index.html",	/* default filename */
	/* .protocol */			NULL,
	/* .cgienv */			NULL,
	/* .extra_mimetypes */		&g_extra_mimetypes,
	/* .interpret */		NULL,
	/* .cgi_timeout */		0,
	/* .cache_max_age */		0,
	/* .auth_mask */		0,
	/* .cache_reusable */		0,
	/* .cache_revalidate */		0,
	/* .cache_intermediaries */	0,
//	/* .cache_no */			0,
	/* .origin_protocol */		LWSMPRO_FILE,	/* files in a dir */
	/* .mountpoint_len */		1,		/* char count */
	/* .basic_auth_login_file */	NULL,
};

static const struct lws_http_mount mount_wss = {
	/* .mount_next */		NULL,		/* linked-list "next" */
	/* .mountpoint */		"/",		/* mountpoint URL */
	/* .origin */			"/mnt/mtd/Log/mount-origin", //g_web_dir.c_str(),  /* serve from dir */   //"/mnt/mtd/Log/mount-origin",
	/* .def */			"index.html",	/* default filename */
	/* .protocol */			NULL,
	/* .cgienv */			NULL,
	/* .extra_mimetypes */		&g_extra_mimetypes,
	/* .interpret */		NULL,
	/* .cgi_timeout */		0,
	/* .cache_max_age */		0,
	/* .auth_mask */		0,
	/* .cache_reusable */		0,
	/* .cache_revalidate */		0,
	/* .cache_intermediaries */	0,
	/* .origin_protocol */		LWSMPRO_FILE,	/* files in a dir */
	/* .mountpoint_len */		1,		/* char count */
	/* .basic_auth_login_file */	NULL,
};
static const struct lws_protocol_vhost_options pvo_options = {
	NULL,
	NULL,
	"options",		/* pvo name */
	(char *)&options	/* pvo value */
};
static const struct lws_protocol_vhost_options pvo_options_wss = {
	NULL,
	NULL,
	"options",		/* pvo name */
	(char *)&options_wss	/* pvo value */
};
	
static const struct lws_protocol_vhost_options pvo_interrupted = {
	&pvo_options,
	NULL,
	"interrupted",		/* pvo name */
	(char *)&interrupted	/* pvo value */
};

static const struct lws_protocol_vhost_options pvo_interrupted_wss = {
	&pvo_options_wss,
	NULL,
	"interrupted",		/* pvo name */
	(char *)&interrupted_wss	/* pvo value */
};

static const struct lws_protocol_vhost_options pvo = {
	NULL,				/* "next" pvo linked-list */
	&pvo_interrupted,		/* "child" pvo linked-list */
	"lws-minimal",//"lws-minimal-server-echo",	/* protocol name we belong to on this vhost */
	""				/* ignored */
};
static const struct lws_protocol_vhost_options pvo_wss = {
	NULL,				/* "next" pvo linked-list */
	&pvo_interrupted_wss,		/* "child" pvo linked-list */
	"lws-minimal",//"lws-minimal-server-echo",	/* protocol name we belong to on this vhost */
	""				/* ignored */
};


std::map<int, StWebClientInfo> CWebSocketServerManage::m_webclientMap; //
CMutex CWebSocketServerManage::m_mutex;

PATTERN_SINGLETON_IMPLEMENT(CWebSocketServerManage);

PATTERN_SINGLETON_IMPLEMENT(CWebSocketServerManageWSS);

/* The lws service thread only flags playback/download clients to exit; they are deleted here once their
 * DevHDiskReader thread is gone, so no reader callback can still run on the freed object. */
class CWebSocketRecordReaper : public CThread
{
public:
	CWebSocketRecordReaper() : CThread("WsRecordReaper", 20, g_nLogicNum) {}

	void Add(WebSocketRecordPlaybackCli *pPlayer, WebSocketRecordDownloadCli *pDownload)
	{
		m_listMutex.Enter();
		if (pPlayer)
			m_players.push_back(pPlayer);
		if (pDownload)
			m_downloads.push_back(pDownload);
		m_listMutex.Leave();
	}

	virtual void ThreadProc()
	{
		unsigned int ticks = 0;
		while (m_bLoop)
		{
			SystemMsSleep(100);
			std::vector<WebSocketRecordPlaybackCli *> players;
			std::vector<WebSocketRecordDownloadCli *> downloads;
			m_listMutex.Enter();
			for (std::list<WebSocketRecordPlaybackCli *>::iterator it = m_players.begin(); it != m_players.end();)
			{
				if ((*it)->CanReclaim())
				{
					players.push_back(*it);
					it = m_players.erase(it);
				}
				else
				{
					++it;
				}
			}
			for (std::list<WebSocketRecordDownloadCli *>::iterator it = m_downloads.begin(); it != m_downloads.end();)
			{
				if ((*it)->CanReclaim())
				{
					downloads.push_back(*it);
					it = m_downloads.erase(it);
				}
				else
				{
					++it;
				}
			}
			unsigned int pending = (unsigned int)(m_players.size() + m_downloads.size());
			m_listMutex.Leave();

			for (size_t i = 0; i < players.size(); i++)
			{
				delete players[i];
			}
			for (size_t i = 0; i < downloads.size(); i++)
			{
				downloads[i]->Stop();
				delete downloads[i];
			}
			if (pending > 0 && (++ticks % 100) == 0)
			{
				printf("[WS] reaper still waiting for %u record client(s)\n", pending);
			}
		}
	}

private:
	CMutex m_listMutex;
	std::list<WebSocketRecordPlaybackCli *> m_players;
	std::list<WebSocketRecordDownloadCli *> m_downloads;
};

static CMutex s_recordReaperMutex;
static CWebSocketRecordReaper *s_pRecordReaper = NULL;

void CWebSocketServerManage::RetireRecordClient(WebSocketRecordPlaybackCli *pPlayer, WebSocketRecordDownloadCli *pDownload)
{
	if (!pPlayer && !pDownload)
	{
		return;
	}
	if (pPlayer)
	{
		pPlayer->RequestExit();
	}
	if (pDownload)
	{
		pDownload->RequestExit();
	}
	s_recordReaperMutex.Enter();
	if (!s_pRecordReaper)
	{
		s_pRecordReaper = new CWebSocketRecordReaper();
		if (!s_pRecordReaper->CreateThread())
		{
			printf("[WS] create record reaper thread failed\n");
		}
	}
	s_pRecordReaper->Add(pPlayer, pDownload);
	s_recordReaperMutex.Leave();
}

CWebSocketServerManage::CWebSocketServerManage():CThread("CWebSocketServerManage", 20, g_nLogicNum)
{
	m_webclientMap.clear();
	m_ws_context = NULL;
	m_wsPumpPending = false;
	m_wssPumpPending = false;
}

CWebSocketServerManage::~CWebSocketServerManage()
{

}

#ifdef FACE_CAPTURE
static void FaceMetaWsNotifyThunk(CPacket *pPacket, const sFaceMetaData *pData)
{
	g_CWebSocketServerManage.NotifyFaceMetaPush(pPacket, pData);
}
#endif

bool CWebSocketServerManage::Start()
{
	if(!CreateThread())
	{
		printf("CreateThread failed\n");
		return false;
	}

#ifdef FACE_CAPTURE
	CFaceBufManager::RegisterWsNotify(FaceMetaWsNotifyThunk);
	printf("[FaceMeta] WS notify registered (WS Start)\n");
#endif
	trace("######Start WebSocket Server Manage Thread######\n");
	return true;
}

bool CWebSocketServerManage::Stop(bool bWaited)
{
	m_bLoop = false;
#ifdef FACE_CAPTURE
	CFaceBufManager::RegisterWsNotify(NULL);
#endif
	m_faceSubMutex.Enter();
	m_faceSubMap.clear();
	m_faceSubMutex.Leave();
	trace("######StopWebSocket Server Manage Thread######\n");

	return DestroyThread(bWaited);
}

int CWebSocketServerManage::callback_minimal_server_echo(struct lws *wsi, enum lws_callback_reasons reason, void *user, void *in, size_t len)
{	
	struct per_session_data__minimal_server_echo *pss = (struct per_session_data__minimal_server_echo *)user;
	struct vhd_minimal_server_echo *vhd = (struct vhd_minimal_server_echo *)lws_protocol_vh_priv_get(lws_get_vhost(wsi), lws_get_protocol(wsi));

	struct msg amsg;
	int  n;	
	char content_length_str[200] = {0};

	static std::map<int, string> dataMap;
	StWebClientInfo stWebClientInfo;
	std::map<int, StWebClientInfo>::iterator it;
	bool is_wss;
		
	switch(reason)
	{
		case LWS_CALLBACK_FILTER_PROTOCOL_CONNECTION: //websocketurl
			if (pss)
			{
				GetWebSessionID(wsi, pss->webSessionID, sizeof(pss->webSessionID));
			}
			memset(content_length_str, 0x0, sizeof(content_length_str));
	        lws_hdr_copy(wsi, content_length_str, sizeof(content_length_str), WSI_TOKEN_GET_URI);
			lwsl_notice("LWS_CALLBACK_FILTER_PROTOCOL_CONNECTION WSI_TOKEN_GET_URI = %s\n", content_length_str);

			memset(content_length_str, 0x0, sizeof(content_length_str));
			lws_hdr_copy(wsi, content_length_str, sizeof(content_length_str), WSI_TOKEN_PROTOCOL);
			lwsl_notice("LWS_CALLBACK_FILTER_PROTOCOL_CONNECTION WSI_TOKEN_PROTOCOL = %s\n", content_length_str);
		break;
	
		case LWS_CALLBACK_PROTOCOL_INIT:
			vhd = (struct vhd_minimal_server_echo*)lws_protocol_vh_priv_zalloc(lws_get_vhost(wsi),
					lws_get_protocol(wsi),
					sizeof(struct vhd_minimal_server_echo));
			if (!vhd) {
				return -1;
			}

			vhd->context = lws_get_context(wsi);
			vhd->vhost = lws_get_vhost(wsi);

			vhd->interrupted = (int *)lws_pvo_search(
				(const struct lws_protocol_vhost_options *)in,
				"interrupted")->value;
			vhd->options = (int *)lws_pvo_search(
				(const struct lws_protocol_vhost_options *)in,
				"options")->value;
		break;

		case LWS_CALLBACK_ESTABLISHED:
			/* generate a block of output before travis times us out */
			m_mutex.Enter();
			//webmap
			memset(&stWebClientInfo, 0x0, sizeof(stWebClientInfo));
			stWebClientInfo.context = lws_get_context(wsi);
			stWebClientInfo.socket_fd = lws_get_socket_fd(wsi);
			stWebClientInfo.stFileTransmitInfo.bTransmitBinary = false;
			stWebClientInfo.stFileTransmitInfo.pContext = NULL;
			stWebClientInfo.wsi = wsi;
			stWebClientInfo.isPreview = 0;
			if (pss)
			{
				strlcpy(stWebClientInfo.webSessionID, pss->webSessionID,
					sizeof(stWebClientInfo.webSessionID));
			}
			stWebClientInfo.pVideoRecordPlayer = NULL;
			stWebClientInfo.pVideoRecordDownload = NULL;
			stWebClientInfo.ring = NULL;
			stWebClientInfo.write_pending = false;
			stWebClientInfo.drop_pending = false;
			stWebClientInfo.queued_bytes = 0;
			
			lws_get_peer_simple(wsi, stWebClientInfo.clientIP, sizeof(stWebClientInfo.clientIP));
			m_webclientMap.insert(std::pair<int, StWebClientInfo>(stWebClientInfo.socket_fd, stWebClientInfo));
			m_mutex.Leave();
			lwsl_notice("LWS_CALLBACK_ESTABLISHED wsi = %x, fd = %d, client ip = %s\n", long(wsi), lws_get_socket_fd(wsi), stWebClientInfo.clientIP);

			pss->ring = lws_ring_create(sizeof(struct msg), RING_DEPTH,  __minimal_destroy_message);
			if (!pss->ring)
				return 1;
			pss->tail = 0;
			// 
			m_mutex.Enter();
			it = m_webclientMap.find(lws_get_socket_fd(wsi));
			if(it != m_webclientMap.end()) {
				it->second.ring = pss->ring;
				it->second.write_pending = false;
				it->second.drop_pending = false;
				it->second.queued_bytes = 0;
				it->second.context = lws_get_context(wsi);
			}
			m_mutex.Leave();
			break;

		case LWS_CALLBACK_SERVER_WRITEABLE:
		{
			if (!pss || !pss->ring)
			break;
			bool drop_pending = false;
			m_mutex.Enter();
			std::map<int, StWebClientInfo>::iterator itDrop = m_webclientMap.find(lws_get_socket_fd(wsi));
			if(itDrop != m_webclientMap.end()) {
				drop_pending = itDrop->second.drop_pending;
				if(drop_pending)
					itDrop->second.drop_pending = false;
			}
			m_mutex.Leave();
			bool ring_empty = false;
			bool did_drop = false;
			unsigned int sent_bytes = 0;
			g_CWebSocketServerManage.m_ringMutex.Enter();
			if(drop_pending)
			{
				while (lws_ring_get_count_waiting_elements(pss->ring, &pss->tail)) {
					lws_ring_consume_single_tail(pss->ring, &pss->tail, 1);
				}
				did_drop = true;
			}
			while (lws_ring_get_count_waiting_elements(pss->ring, &pss->tail)) {
				struct msg *pmsg = (struct msg *)lws_ring_get_element(pss->ring, &pss->tail);
				if (!pmsg)
					break;
				if (pmsg->sent > pmsg->len)
					pmsg->sent = pmsg->len;
				size_t remaining = pmsg->len - pmsg->sent;
				if (remaining == 0) {
					sent_bytes += (unsigned int)pmsg->len;
					lws_ring_consume_single_tail(pss->ring, &pss->tail, 1);
					continue;
				}
				/* Large FaceMeta binary/JSON may exceed one lws_write; continue from offset. */
				int flags = (pmsg->sent == 0)
					? (pmsg->binary ? LWS_WRITE_BINARY : LWS_WRITE_TEXT)
					: LWS_WRITE_CONTINUATION;
				int m = lws_write(wsi,
					((unsigned char *)pmsg->payload) + LWS_PRE + pmsg->sent,
					remaining, (enum lws_write_protocol)flags);
				if (m < 0) {
					break;
				}
				if (m == 0) {
					lws_callback_on_writable(wsi);
					break;
				}
				pmsg->sent += (size_t)m;
				if (pmsg->sent < pmsg->len) {
					lws_callback_on_writable(wsi);
					break;
				}
				sent_bytes += (unsigned int)pmsg->len;
				lws_ring_consume_single_tail(pss->ring, &pss->tail, 1);
			}
			ring_empty = !lws_ring_get_count_waiting_elements(pss->ring, &pss->tail);
			g_CWebSocketServerManage.m_ringMutex.Leave();
			m_mutex.Enter();
			std::map<int, StWebClientInfo>::iterator it2 = m_webclientMap.find(lws_get_socket_fd(wsi));
			if(it2 != m_webclientMap.end()) {
				if(did_drop) {
					it2->second.queued_bytes = 0;
				} else if(sent_bytes > 0) {
					if(it2->second.queued_bytes >= sent_bytes)
						it2->second.queued_bytes -= sent_bytes;
					else
						it2->second.queued_bytes = 0;
				}
				if (ring_empty) {
					it2->second.write_pending = false;
				}
			}
			m_mutex.Leave();
			break;
		}		
		case LWS_CALLBACK_RECEIVE:
			amsg.first = (char)lws_is_first_fragment(wsi);
			amsg.final = (char)lws_is_final_fragment(wsi);
			amsg.binary = (char)lws_frame_is_binary(wsi);
			/* (820/800) */
			if (amsg.binary == 1) {
				n = (int)lws_ring_get_count_free_elements(pss->ring);
				if (!n) {
					lwsl_user("dropping binary rx, send ring full!\n");
					break;
				}
			}

			if (amsg.final)
				pss->msglen = 0;
			else
				pss->msglen += (uint32_t)len;

			amsg.len = len;
			if(amsg.binary != 1) //
			{
				char buffTmp[len+1] = {0};
				memcpy_s(buffTmp,sizeof(buffTmp), in,len);
				int fd = lws_get_socket_fd(wsi);
				/*
				if (amsg.final == 1) {
					printf("[FaceMeta] TEXT RX fd=%d len=%d first=%d final=1 preview=%s\n",
						fd, (int)len, (int)amsg.first,
						(len > 0 && len < 512) ? buffTmp : "(long)");
				}
				*/
				if(amsg.final == 1) //
				{
					if(amsg.first == 1) //,data
					{
						dataMap[fd] = "";
					}
					dataMap[fd] += buffTmp;
#if 0					
#ifndef USE_TASK_QUEUE	
					CWebSocketServerManage::getInstance()->OnMessageProcess(wsi, dataMap[fd]);  //
#else
					string sJson = dataMap[fd];
			
					Json::Reader reader;
				    Json::Value root;
					Json::Value objData;
					
					 if(reader.parse(sJson, root) == false)
				    {
						CWebSocketServerManage::getInstance()->WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_NONE, WEB_RET_CMD_JSON_ERROR, "Json Error", objData);
				      	break;
				    }
					 
					int cmd = WEBSOCKET_CMD_NONE;

					if(root["cmd"].isInt())
					{
						cmd = root["cmd"].asInt();
					}else{
						CWebSocketServerManage::getInstance()->WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_NONE, WEB_RET_CMD_JSON_ERROR, "Json Cmd Error", objData);
						break;
					}

					//
					if(cmd == WEBSOCKET_CMD_REQ_CLOSE_SOCKET || cmd == WEBSOCKET_CMD_REQUEST_VIDEO_PLAY)
					{
						CWebSocketServerManage::getInstance()->OnMessageProcess(wsi, dataMap[fd]);
					}else{
						StTaskData stTaskData;
						stTaskData.wsi = wsi;
						stTaskData.data = dataMap[fd];
						m_taskMutex.Enter();
						m_requestTaskQueue.push_back(stTaskData);
						m_taskMutex.Leave();
					}
#endif
#else
				g_CWebSocketServerManage.OnMessageProcess(wsi, dataMap[fd]);  //
#endif
				}if(amsg.first == 1 && amsg.final != 1) //
				{
					dataMap[fd] = "";
					dataMap[fd] += (char *)buffTmp;
				}else if(amsg.first == 0 && amsg.final ==0) //
				{
					dataMap[fd] += (char *)buffTmp;
				}
			}
			else
			{
				int flag = 0;
				// lwsl_user("Receive Binary Data amsg.first = %d, amsg.final = %d!!!!\n", amsg.first, amsg.final);

				if(amsg.final == 1) //
				{	
					flag = 2;
					if(amsg.first == 1) //
					{
						flag = 3;
					}else{
						flag = 2;
					}
					
					g_CWebSocketServerManage.OnBinaryProcess(wsi, (char *)in, (int)len, flag);
				}
				else if(amsg.first == 1 && amsg.final != 1) //
				{
					flag = 0;
					g_CWebSocketServerManage.OnBinaryProcess(wsi, (char *)in, (int)len, flag);
				}
				else if(amsg.first == 0 && amsg.final ==0) //
				{
					flag = 1;
					g_CWebSocketServerManage.OnBinaryProcess(wsi, (char *)in, (int)len, flag);
				}
				
			}
			
			break;

		case LWS_CALLBACK_CLOSED:		
		{
			lwsl_user("LWS_CALLBACK_CLOSED wsi = 0x%x, socket = %d!!!!\n", wsi, lws_get_socket_fd(wsi));
			lwsl_user("CLOSED fd=%d socketList=%d\n", lws_get_socket_fd(wsi), g_WebSocketVideoMonitor.GetSocketListSize());
			WebSocketRecordPlaybackCli *pVideoRecordPlayer = NULL;
			WebSocketRecordDownloadCli *pVideoRecordDownload = NULL;
			CPacket *pPacket = NULL;
			bool wasAudioTalk = false;
			int closed_fd = lws_get_socket_fd(wsi);
			m_mutex.Enter();
			//web, map fd  wsi 
			it = m_webclientMap.end();
			if(closed_fd > 0 && closed_fd != (int)0xffffffff)
			{
				std::map<int, StWebClientInfo>::iterator cand = m_webclientMap.find(closed_fd);
				if(cand != m_webclientMap.end() && cand->second.wsi == wsi)
					it = cand;
			}
			if(it == m_webclientMap.end())
			{
				for(std::map<int, StWebClientInfo>::iterator scan = m_webclientMap.begin(); scan != m_webclientMap.end(); ++scan)
				{
					if(scan->second.wsi == wsi)
					{
						it = scan;
						closed_fd = scan->first;
						break;
					}
				}
			}
			if(it != m_webclientMap.end())//
			{				
				StWebClientInfo *pStWebClientInfo = &(it->second);
				
				lwsl_user("LWS_CALLBACK_CLOSED wsi = 0x%x, socket = %d, pStWebClientInfo->isPreview = %d!!!!\n", wsi, closed_fd, pStWebClientInfo->isPreview);
				pVideoRecordPlayer = pStWebClientInfo->pVideoRecordPlayer;
				pVideoRecordDownload = pStWebClientInfo->pVideoRecordDownload;
				pPacket = (CPacket *)pStWebClientInfo->stFileTransmitInfo.pContext;
				wasAudioTalk = (pStWebClientInfo->isPreview == 4 || pStWebClientInfo->stFileTransmitInfo.iFileType == 3);
				pStWebClientInfo->pVideoRecordPlayer = NULL;
				pStWebClientInfo->pVideoRecordDownload = NULL;
				pStWebClientInfo->stFileTransmitInfo.pContext = NULL;
				m_webclientMap.erase(it);
				dataMap.erase(closed_fd);
				
			}
			if(pss && pss->ring)
			{
				g_CWebSocketServerManage.m_ringMutex.Enter();
				lws_ring_destroy(pss->ring);
				pss->ring = NULL;
				g_CWebSocketServerManage.m_ringMutex.Leave();
			}
			m_mutex.Leave();
			g_CWebSocketServerManage.UnsubscribeFaceMetaByFd(closed_fd);
			g_WebSocketVideoMonitor.PopSocketFromList(closed_fd, wsi);
			g_CWebSocketServerManage.RetireRecordClient(pVideoRecordPlayer, pVideoRecordDownload);
			if(pPacket)
			{
				pPacket->Release();
			}
			
			
			if(wasAudioTalk)
			{
				g_AudioManager.StopAudio(AUDIO_TALK_TYPE);
			}
			
			if (*vhd->options & 1) {
				if (!*vhd->interrupted)
					*vhd->interrupted = 1 + pss->completed;
				lws_cancel_service(lws_get_context(wsi));
			}
			break;
		}
		//LWS_CALLBACK_WSI_DESTROY protocols[0]
		case LWS_CALLBACK_WSI_DESTROY:

		break;

		default:
			break;
	}

	
	return 0;
}

void CWebSocketServerManage::__minimal_destroy_message(void *_msg)
{
	struct msg *msg = (struct msg *)_msg;

	if(msg->payload)
	{
		free(msg->payload);
		msg->payload = NULL;
	}
	msg->len = 0;
}

// WSS
bool CWebSocketServerManage::isWSSConnection(struct lws *wsi)
{
	return lws_is_ssl(wsi) ? true : false;
}

CWebSocketServerManageWSS::CWebSocketServerManageWSS() : CThread("CWebSocketServerManageWSS", 20, g_nLogicNum)
{
	m_wss_context = NULL;
}

CWebSocketServerManageWSS::~CWebSocketServerManageWSS()
{
	if (m_wss_context) {
		lws_context_destroy(m_wss_context);
		m_wss_context = NULL;
	}
}

bool CWebSocketServerManageWSS::Start()
{
	if (!CreateThread()) {
		return false;
	}
#ifdef FACE_CAPTURE
	/*  WSS(8900) WS::Start  wsNotify=0 */
	CFaceBufManager::RegisterWsNotify(FaceMetaWsNotifyThunk);
	printf("[FaceMeta] WS notify registered (WSS Start) build=20260907-rxfix\n");
#endif
	return true;
}

bool CWebSocketServerManageWSS::Stop(bool bWaited)
{
	m_bLoop = false;
#ifdef FACE_CAPTURE
	CFaceBufManager::RegisterWsNotify(NULL);
	printf("[FaceMeta] WS notify cleared (WSS Stop)\n");
#endif
	return DestroyThread(bWaited);
}

void CWebSocketServerManageWSS::ThreadProc()
{
	struct lws_context_creation_info wss_info;
	int n = 0;
	
	int logs = LLL_USER | LLL_ERR | LLL_WARN;// | LLL_NOTICE | LLL_INFO | LLL_EXT | LLL_DEBUG;
			/* for LLL_ verbosity above NOTICE to be built into lws,
			 * lws must have been configured and built with
			 * -DCMAKE_BUILD_TYPE=DEBUG instead of =RELEASE */
			/* | LLL_INFO */ /* | LLL_PARSER */ /* | LLL_HEADER */
			/* | LLL_EXT */ /* | LLL_CLIENT */ /* | LLL_LATENCY */
			/* | LLL_DEBUG */;

	signal(SIGPIPE, SIG_IGN);
	usleep(500000); //WS

	lws_set_log_level(logs, NULL);
	
	// WSS context (8900)
	memset(&wss_info, 0, sizeof wss_info);
	wss_info.port = 8900;
	wss_info.protocols = protocols_wss;
	wss_info.pvo = &pvo_wss;
	wss_info.mounts = &mount_wss;
	wss_info.vhost_name = "0.0.0.0";
	wss_info.pt_serv_buf_size = 32 * 1024; 
	wss_info.ka_time = 30;               // Keep-alive
	wss_info.ka_probes = 6;              // Keep-alive
	wss_info.ka_interval = 5;            // Keep-alive
	wss_info.timeout_secs = 120;         // SSL
	wss_info.timeout_secs_ah_idle = 60;  // ah idle
	wss_info.fd_limit_per_thread = 128;
	
	wss_info.options = LWS_SERVER_OPTION_VALIDATE_UTF8 
	                   | LWS_SERVER_OPTION_ALLOW_NON_SSL_ON_SSL_PORT;
	
	wss_info.ssl_cert_filepath = "/var/web.crt";
	wss_info.ssl_private_key_filepath = "/var/web.key";
	wss_info.ssl_ca_filepath = NULL;
	
	wss_info.ssl_options_set = 0;
	wss_info.ssl_options_clear = 0;
	
	bool cert_exists = (access(wss_info.ssl_cert_filepath, F_OK) == 0);
	bool key_exists = (access(wss_info.ssl_private_key_filepath, F_OK) == 0);
	
	if (cert_exists && key_exists) {
		m_wss_context = lws_create_context(&wss_info);
		if (m_wss_context) {
			lwsl_user("WSS Server started \n");
			usleep(100000); // context
		} else {
			lwsl_err("WSS context creation failed\n");
			return;
		}
	} else {
		lwsl_warn("SSL certificates not found! WSS disabled.\n");
		return;
	}
	
	while (n >= 0 && m_bLoop) {
		if (m_wss_context) {
			if(g_CWebSocketServerManage.ReadWritablePumpPending(m_wss_context)) {
				g_CWebSocketServerManage.PumpWritable(m_wss_context);
			}
			n = lws_service(m_wss_context, 10);
		}
		
	}
	
	lwsl_notice("WSS thread exiting\n");
	lwsl_user("######WSS Websocket Exit!!!!\n");
}

void CWebSocketServerManage::ThreadProc()
{
	struct lws_context_creation_info ws_info;
	struct lws_context *ws_context = NULL;
	
	int logs = LLL_USER | LLL_ERR | LLL_WARN; // | LLL_NOTICE;
			/* for LLL_ verbosity above NOTICE to be built into lws,
			 * lws must have been configured and built with
			 * -DCMAKE_BUILD_TYPE=DEBUG instead of =RELEASE */
			/* | LLL_INFO */ /* | LLL_PARSER */ /* | LLL_HEADER */
			/* | LLL_EXT */ /* | LLL_CLIENT */ /* | LLL_LATENCY */
			/* | LLL_DEBUG */;
	int n = 0;

	signal(SIGPIPE, SIG_IGN);

	lws_set_log_level(logs, NULL);

	// WS context (8899)
	memset(&ws_info, 0, sizeof ws_info);
	ws_info.port = 8899;
	ws_info.protocols = protocols;
	ws_info.pvo = &pvo;
	ws_info.mounts = &mount;
	ws_info.vhost_name = "0.0.0.0";
	ws_info.pt_serv_buf_size = 32 * 1024;  //32k
	ws_info.ka_time = 30;
	ws_info.ka_probes = 6;
	ws_info.ka_interval = 5;
	ws_info.timeout_secs = 120;
	ws_info.fd_limit_per_thread = 128;
	ws_info.timeout_secs_ah_idle = 60;
	ws_info.options = LWS_SERVER_OPTION_VALIDATE_UTF8 |
	                  LWS_SERVER_OPTION_ALLOW_NON_SSL_ON_SSL_PORT;
	
	ws_context = lws_create_context(&ws_info);
	if (!ws_context) {
		lwsl_err("WS context creation failed\n");
		return;
	}
	m_ws_context = ws_context;
	lwsl_user("WS Video Server started\n");
	
	// if(strcmp(get_support_product_module(),"HIPC-T4114-DLSG-R1")!=0)
	#if 0
	{
		// WSS
		if (g_CWebSocketServerManageWSS.Start()) {
			lwsl_notice("WSS server started in parallel thread\n");
		} else {
			lwsl_warn("WSS server failed to start\n");
		}	
	}
	#endif

	lwsl_notice("WebSocket servers started\n");

	while(n >= 0 && m_bLoop)
	{
		if (ws_context) {
			if (ReadWritablePumpPending(ws_context)) {
			PumpWritable(ws_context);
			}
			n = lws_service(ws_context, 0);
		}
		
		//usleep(1000);
	}

	// lwsl_notice("Stopping WSS server...\n");
	// g_CWebSocketServerManageWSS.Stop(true);
	// lwsl_notice("WSS server stopped\n");


	if (ws_context) {
		lws_context_destroy(ws_context);
	}
	m_ws_context = NULL;
	
	lwsl_notice("WebSocket servers terminated\n");
	lwsl_user("######Websocket Exit!!!!\n");
	return;
}

bool CWebSocketServerManage::OnMessageProcess(struct lws *wsi, string &reqData)
{
	string sJson = reqData;
		
		
	bool rlt = false;
	string rspData = "";


	//printf("reqData = %s\n", reqData.c_str());
	
	Json::Reader reader;
    Json::Value root;
	Json::Value objData;
	
	if(!_isJsonData(sJson))
	{
		lwsl_err("data not json format!!! data = %s\n", sJson.c_str());
		WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_NONE, WEB_RET_CMD_JSON_ERROR, "Json Error", objData);
		return false;
	}
	
	 if(reader.parse(sJson, root) == false)
    {
		lwsl_err("json parse error!!! data = %s\n", sJson.c_str());
		WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_NONE, WEB_RET_CMD_JSON_ERROR, "Json Error", objData);
        return false;
    }

	int cmd = WEBSOCKET_CMD_NONE;

	if(root["cmd"].isInt())
	{
		cmd = root["cmd"].asInt();
	}
	else if (root["cmd"].isUInt())
	{
		cmd = (int)root["cmd"].asUInt();
	}
	else if (root["cmd"].isDouble() || root["cmd"].isNumeric())
	{
		/* / double */
		cmd = (int)root["cmd"].asDouble();
	}
	else{
		printf("[FaceMeta] OnMessage cmd type invalid json=%s\n", sJson.c_str());
		WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_NONE, WEB_RET_CMD_JSON_ERROR, "Json Cmd Error", objData);
		return false;
	}

	/*
	if (cmd == WEBSOCKET_CMD_FACE_META_SUBSCRIBE
		|| cmd == WEBSOCKET_CMD_FACE_META_UNSUBSCRIBE) {
		printf("[FaceMeta] OnMessage cmd=%d len=%u\n", cmd, (unsigned)sJson.size());
	}
	*/

	const char *requiredAuthority = NULL;
	if (cmd == WEBSOCKET_CMD_REQUEST_VIDEO_PLAY)
	{
		requiredAuthority = "NetPreview_01";
	}
	else if (cmd == WEBSOCKET_CMD_REQUEST_RECORD_PLAY ||
			 cmd == WEBSOCKET_CMD_RECORD_PLAY_CONTROL ||
			 cmd == WEBSOCKET_CMD_RECORD_DOWLOAD)
	{
		requiredAuthority = "Replay_01";
	}
	else if (cmd == WEBSOCKET_CMD_REQUEST_AUDIO_TALK)
	{
		requiredAuthority = "Talk_01";
	}

	if (requiredAuthority)
	{
		char sessionId[32] = {0};
		char userName[64] = {0};
		m_mutex.Enter();
		std::map<int, StWebClientInfo>::iterator client =
			m_webclientMap.find(lws_get_socket_fd(wsi));
		if (client != m_webclientMap.end())
		{
			strlcpy(sessionId, client->second.webSessionID, sizeof(sessionId));
		}
		m_mutex.Leave();

		bool hasAuthority = false;
		if (getWebSessionUserInfo(sessionId, userName, sizeof(userName)))
		{
			const char *p = requiredAuthority;
			while (*p && !hasAuthority)
			{
				const char *sep = strchr(p, '|');
				char auth[32] = {0};
				size_t len = sep ? (size_t)(sep - p) : strnlen(p, sizeof(auth));
				if (len > 0 && len < sizeof(auth))
				{
					memcpy(auth, p, len);
					hasAuthority = g_userManager.hasAuthorityOf(userName, auth);
				}
				if (!sep)
				{
					break;
				}
				p = sep + 1;
			}
		}
		if (!hasAuthority)
		{
			trace("Reject websocket cmd=%d for user=%s: no %s authority\n",
				cmd, userName[0] ? userName : "<invalid-session>", requiredAuthority);
			WebSocket_Api_RetMessage(wsi, cmd, WEB_RET_FAILURE, "NoAuthority", objData);
			return false;
		}
	}

	switch (cmd)
	{
		case WEBSOCKET_CMD_REQUEST_VIDEO_PLAY: //
			rlt = WebSocket_Api_RequestPlayVideo(wsi, sJson, rspData);
		break;

		case WEBSOCKET_CMD_REQUEST_AUDIO_TALK:
			rlt = WebSocket_Api_RequestPlayAudio(wsi, sJson, rspData);
		break;

		case WEBSOCKET_CMD_FACE_META_SUBSCRIBE:
			rlt = WebSocket_Api_FaceMetaSubscribe(wsi, sJson, rspData);
		break;

		case WEBSOCKET_CMD_FACE_META_UNSUBSCRIBE:
			rlt = WebSocket_Api_FaceMetaUnsubscribe(wsi, sJson, rspData);
		break;
			
		case WEBSOCKET_CMD_GET_CAMERA_ENCODE: //
			rlt = WebSocket_Api_GetCameraEncodeInfo(wsi, sJson, rspData);
		break;

		case WEBSOCKET_CMD_REQUEST_RECORD_PLAY: //
			rlt = WebSocket_Api_RequestPlayRecord(wsi, sJson, rspData);
		break;

		case WEBSOCKET_CMD_RECORD_PLAY_CONTROL: //
			rlt = WebSocket_Api_PlayRecordControl(wsi, sJson, rspData);
		break;

		case WEBSOCKET_CMD_GET_CAMERA_OVERLAY:  //
			rlt = WebSocket_Api_GetVideoOSDPosition(wsi, sJson, rspData);
		break;

		case WEBSOCKET_CMD_MODIFY_CAMERA_OVERLAY: //OSD
			rlt = WebSocket_Api_SetVideoOSDPosition(wsi, sJson, rspData);
		break;

		case WEBSOCKET_CMD_RECORD_DOWLOAD: //
			rlt = WebSocket_Api_RequestRecordDownload(wsi, sJson, rspData);
		break;

		case WEBSOCKET_CMD_GET_CAMERA_PRIVACY_MASK: //

		break;

		case WEBSOCKET_CMD_SET_CAMERA_PRIVACY_MASK: //

		break;

		case WEBSOCKET_CMD_GET_CAMERA_MOTION_DETECT: //
			rlt = WebSocket_Api_GetVideoMotionDetect(wsi, sJson, rspData);
		break;

		case WEBSOCKET_CMD_SET_CAMERA_MOTION_DETECT: //
			rlt = WebSocket_Api_SetVideoMotionDetect(wsi, sJson, rspData);
		break;

		case WEBSOCKET_CMD_SET_CAMERA_PTZ_CTRL: //
			rlt = WebSocket_Api_SetCameraPTZCtrl(wsi, sJson, rspData);
		break;
		
		case WEBSOCKET_CMD_REMOTE_UPGRADE: //
			rlt = WebSocket_Api_RemoteUpgrade(wsi, sJson, rspData);
		break;
		
		case WEBSOCKET_CMD_EXPORT_SYS_CONFIG_PACK: //
			rlt = WebSocket_Api_Export_Cfg(wsi, sJson, rspData);
		break;
	
		case WEBSOCKET_CMD_IMPORT_SYS_CONFIG: //
			rlt = WebSocket_Api_Import_Cfg(wsi, sJson, rspData);
		break;
		
		default:
			WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_NONE, WEB_RET_CMD_UNKNOW, "Cmd Unknow", objData);
		break;
	}


	 return rlt;
}

bool CWebSocketServerManage::OnBinaryProcess(struct lws *wsi, char *buffer, int size, int flag) //flag 0:  1:  2:
{	
	bool rlt = false, isWriteBinaryFlag = false;
	int type = -1;
	unsigned short audioType = -1;
	string filename = "";
	void * pContext = NULL;
	unsigned int totalSize = 0;

	m_mutex.Enter();
	std::map<int, StWebClientInfo>::iterator it = m_webclientMap.find(lws_get_socket_fd(wsi));
	if(it != m_webclientMap.end())
	{
		isWriteBinaryFlag = it->second.stFileTransmitInfo.bTransmitBinary;
		type = it->second.stFileTransmitInfo.iFileType;
		pContext = it->second.stFileTransmitInfo.pContext;
		totalSize = it->second.stFileTransmitInfo.allRcvSize;
		audioType = it->second.stFileTransmitInfo.audioType;
		filename = it->second.stFileTransmitInfo.cFilename;
	}
	m_mutex.Leave();

	if(!isWriteBinaryFlag || type < 0 || type > 3 || size <= 0)
	{
		trace("no recive binary cmd!!!!");
		return rlt;
	}

	
	m_binaryWriteMute.Enter();
	switch (type)
	{
		case 0:  //
			rlt = WebSocket_Binary_ImportSystemConfig(wsi, buffer, size, flag,totalSize, pContext);
		break;

		case 1:  //NVR
			//rlt = WebSocket_Binary_UpgradeDVRSystem(wsi, buffer, size, flag, filename);
		break;

		case 2:  //IPC
			rlt = WebSocket_Binary_UpgradeIPCSystem(wsi, buffer, size, flag, filename);
		break;

		case 3:  //
			rlt = PutAuidoOutData(lws_get_socket_fd(wsi), (unsigned char*)buffer, size, audioType);
		break;

		default:
			trace("type error!!!!");
	}
	m_binaryWriteMute.Leave();
	
	return rlt;
}

bool CWebSocketServerManage::WebSocket_Api_RetMessage(struct lws *wsi, int cmd, WEBSOCKET_RET_CODE ret, string message, Json::Value &data)
{
	if(NULL == wsi)
	{
		lwsl_err("WebSocket_Api_RetMessage wsi is NULL\n");
		return false;
	}
	
	string rspJsonData;
	Json::Value retJson;
    retJson["message"]=Json::Value(message);
    retJson["result"]=Json::Value(ret);
	retJson["cmd"]=Json::Value(cmd+6000);
	retJson["data"] = Json::Value(data);
	if(retJson.size() > 0)
    {
		Json::FastWriter jsonWriter(rspJsonData);
		jsonWriter.write(retJson);
		int fd = lws_get_socket_fd(wsi);
		if (fd <= 0 || fd == (int)0xffffffff) {
			fd = FindSocketFdByWsi(wsi);
		} else {
			m_mutex.Enter();
			bool inMap = (m_webclientMap.find(fd) != m_webclientMap.end());
			m_mutex.Leave();
			if (!inMap) {
				int fd2 = FindSocketFdByWsi(wsi);
				if (fd2 >= 0) {
					fd = fd2;
				}
			}
		}
		if(fd >= 0)
		{
			if (!QueueTextMessage(fd, rspJsonData.c_str(), (int)rspJsonData.length())) {
				/*  */
				int wr = LWSL_SendTextMessage(cmd, wsi, rspJsonData.c_str(), (int)rspJsonData.length());
				if (wr < 0) {
					printf("[FaceMeta] RetMessage QueueText fail cmd=%d+6000 fd=%d, direct_write=%d\n",
						cmd, fd, wr);
					return false;
				}
			}
			/*
			if (cmd == WEBSOCKET_CMD_FACE_META_SUBSCRIBE
				|| cmd == WEBSOCKET_CMD_FACE_META_UNSUBSCRIBE) {
				printf("[FaceMeta] RetMessage ok cmd=%d result=%d fd=%d\n",
					cmd + 6000, (int)ret, fd);
			}
			*/
		}
		else
		{
			printf("[FaceMeta] RetMessage drop: no fd for cmd=%d+6000\n", cmd);
			return false;
		}
    }
	
	return true;
}

/* For non-lws threads: wsi is only compared, never dereferenced (it may already be freed after CLOSED) */
bool CWebSocketServerManage::WebSocket_Api_RetMessageToClient(int socket_fd, struct lws *wsi, int cmd, WEBSOCKET_RET_CODE ret, string message, Json::Value &data)
{
	m_mutex.Enter();
	std::map<int, StWebClientInfo>::iterator it = m_webclientMap.find(socket_fd);
	bool alive = (it != m_webclientMap.end() && it->second.wsi == wsi);
	m_mutex.Leave();
	if (!alive)
	{
		return false;
	}

	string rspJsonData;
	Json::Value retJson;
	retJson["message"] = Json::Value(message);
	retJson["result"] = Json::Value(ret);
	retJson["cmd"] = Json::Value(cmd + 6000);
	retJson["data"] = Json::Value(data);
	Json::FastWriter jsonWriter(rspJsonData);
	jsonWriter.write(retJson);
	return QueueTextMessage(socket_fd, rspJsonData.c_str(), (int)rspJsonData.length());
}

void CWebSocketServerManage::UnsubscribeFaceMetaByFd(int socket_fd)
{
	if (socket_fd < 0) {
		return;
	}
	m_faceSubMutex.Enter();
	std::map<int, StFaceWsSub>::iterator it = m_faceSubMap.find(socket_fd);
	if (it != m_faceSubMap.end()) {
		printf("[FaceMeta] unsubscribe on close/disconnect fd=%d (need re-send 820 after reconnect)\n",
			socket_fd);
		m_faceSubMap.erase(it);
	}
	m_faceSubMutex.Leave();
}

bool CWebSocketServerManage::WebSocket_Api_FaceMetaSubscribe(struct lws *wsi, string &reqData, string &rspData)
{
	(void)rspData;
	Json::Reader reader;
	Json::Value root;
	Json::Value objData;

#ifndef FACE_CAPTURE
	WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_FACE_META_SUBSCRIBE, WEB_RET_CMD_NOT_SUPPORT,
		"Face Capture Not Support", objData);
	return false;
#else
	if (!_isJsonData(reqData) || !reader.parse(reqData, root) || !root["data"].isObject()) {
		WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_FACE_META_SUBSCRIBE, WEB_RET_CMD_JSON_ERROR,
			"Json Error", objData);
		return false;
	}

	string sessionID;
	int chn = 0;
	if (root["data"]["sessionID"].isString()) {
		sessionID = root["data"]["sessionID"].asString();
	}
	if (root["data"]["chn"].isInt()) {
		chn = root["data"]["chn"].asInt();
	}
	if (sessionID.empty() || !checkWebSessionIdValid(sessionID.c_str())) {
		printf("[FaceMeta] subscribe fail: No Login session=%s\n", sessionID.c_str());
		WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_FACE_META_SUBSCRIBE, WEB_RET_CMD_NO_LOGIN,
			"No Login", objData);
		return false;
	}

	/*  fd wsi  */
	int fd = lws_get_socket_fd(wsi);
	if (fd <= 0 || fd == (int)0xffffffff) {
		fd = FindSocketFdByWsi(wsi);
	} else {
		m_mutex.Enter();
		bool inMap = (m_webclientMap.find(fd) != m_webclientMap.end());
		m_mutex.Leave();
		if (!inMap) {
			int fd2 = FindSocketFdByWsi(wsi);
			if (fd2 >= 0) {
				fd = fd2;
			}
		}
	}
	if (fd < 0) {
		printf("[FaceMeta] subscribe fail: Client Not Found session=%s\n", sessionID.c_str());
		WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_FACE_META_SUBSCRIBE, WEB_RET_FAILURE,
			"Client Not Found", objData);
		return false;
	}

	StFaceWsSub sub;
	sub.socket_fd = fd;
	sub.chn = chn;
	memset(sub.sessionID, 0, sizeof(sub.sessionID));
	strlcpy(sub.sessionID, sessionID.c_str(), sizeof(sub.sessionID));
	sub.types.clear();
	if (root["data"]["types"].isArray()) {
		Json::Value types = root["data"]["types"];
		for (Json::Value::ArrayIndex i = 0; i < types.size(); ++i) {
			if (types[i].isInt()) {
				sub.types.push_back(types[i].asInt());
			} else if (types[i].isUInt()) {
				sub.types.push_back((int)types[i].asUInt());
			}
		}
	}

	m_faceSubMutex.Enter();
	m_faceSubMap[fd] = sub;
	m_faceSubMutex.Leave();

	objData["chn"] = chn;
	objData["subscribed"] = 1;
	WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_FACE_META_SUBSCRIBE, WEB_RET_OK, "OK", objData);
	trace("FaceMeta subscribe ok fd=%d session=%s chn=%d types=%u\n",
		fd, sessionID.c_str(), chn, (unsigned)sub.types.size());
	return true;
#endif
}

bool CWebSocketServerManage::WebSocket_Api_FaceMetaUnsubscribe(struct lws *wsi, string &reqData, string &rspData)
{
	(void)rspData;
	Json::Reader reader;
	Json::Value root;
	Json::Value objData;

#ifndef FACE_CAPTURE
	WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_FACE_META_UNSUBSCRIBE, WEB_RET_CMD_NOT_SUPPORT,
		"Face Capture Not Support", objData);
	return false;
#else
	(void)reader;
	(void)root;
	(void)reqData;
	int fd = FindSocketFdByWsi(wsi);
	if (fd >= 0) {
		UnsubscribeFaceMetaByFd(fd);
	}
	objData["subscribed"] = 0;
	WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_FACE_META_UNSUBSCRIBE, WEB_RET_OK, "OK", objData);
	return true;
#endif
}

#ifdef FACE_CAPTURE
extern "C" int FaceMetaGetLastCrop(int *out6);
#endif

/*
 * FaceMeta binary push (subscribe/push on same WS):
 *   [32-byte LE fixed hdr][faceMax(=1) * 16-byte rect in JPEG pixels][JPEG]
 * magic 'FMB2'=0x32424D46, cmd=822.
 * Rects are already mapped to this JPEG; web crops without refW/refH.
 * Web: only panorama with a valid detect box (FMB2). No box => no WS push.
 * BSP/ONVIF face crop (255) unchanged and never pushed on this path.
 */
#define FACE_META_BIN_MAGIC   0x32424D46u
#define FACE_META_BIN_FIXED   32
#define FACE_META_BIN_FACE_MAX 1
#define FACE_META_BIN_RECT_SZ 16
#define FACE_META_BIN_HDR_LEN (FACE_META_BIN_FIXED + FACE_META_BIN_FACE_MAX * FACE_META_BIN_RECT_SZ)

static void FaceMetaBinPutU16(unsigned char *p, unsigned v)
{
	p[0] = (unsigned char)(v & 0xff);
	p[1] = (unsigned char)((v >> 8) & 0xff);
}

static void FaceMetaBinPutU32(unsigned char *p, unsigned v)
{
	p[0] = (unsigned char)(v & 0xff);
	p[1] = (unsigned char)((v >> 8) & 0xff);
	p[2] = (unsigned char)((v >> 16) & 0xff);
	p[3] = (unsigned char)((v >> 24) & 0xff);
}

static void FaceMetaBinPutI32(unsigned char *p, int v)
{
	FaceMetaBinPutU32(p, (unsigned)v);
}

/* Soft-parse baseline SOF for width/height. */
static int FaceMetaJpegSofSize(const unsigned char *jpeg, unsigned jpeg_len, int *out_w, int *out_h)
{
	unsigned i;

	if (!jpeg || jpeg_len < 4 || !out_w || !out_h) {
		return -1;
	}
	if (jpeg[0] != 0xFF || jpeg[1] != 0xD8) {
		return -1;
	}
	i = 2;
	while (i + 9 < jpeg_len) {
		unsigned seglen;
		unsigned char marker;

		if (jpeg[i] != 0xFF) {
			i++;
			continue;
		}
		while (i < jpeg_len && jpeg[i] == 0xFF) {
			i++;
		}
		if (i >= jpeg_len) {
			break;
		}
		marker = jpeg[i++];
		if (marker == 0xD9 || marker == 0xDA) {
			break;
		}
		if (i + 1 >= jpeg_len) {
			break;
		}
		seglen = ((unsigned)jpeg[i] << 8) | (unsigned)jpeg[i + 1];
		if (seglen < 2 || i + seglen > jpeg_len) {
			break;
		}
		if ((marker == 0xC0 || marker == 0xC1 || marker == 0xC2) && seglen >= 7) {
			*out_h = ((int)jpeg[i + 3] << 8) | (int)jpeg[i + 4];
			*out_w = ((int)jpeg[i + 5] << 8) | (int)jpeg[i + 6];
			return (*out_w > 0 && *out_h > 0) ? 0 : -1;
		}
		i += seglen;
	}
	return -1;
}

/* Map main/ref crop window onto this JPEG's pixel grid. */
static int FaceMetaMapCropToJpeg(const int crop6[6], int jpeg_w, int jpeg_h, int out_xywh[4])
{
	int x, y, w, h;
	int ref_w, ref_h;

	out_xywh[0] = out_xywh[1] = out_xywh[2] = out_xywh[3] = 0;
	if (!crop6 || !out_xywh || jpeg_w < 16 || jpeg_h < 16) {
		return 0;
	}
	ref_w = crop6[4];
	ref_h = crop6[5];
	if (ref_w <= 0 || ref_h <= 0 || crop6[2] < 8 || crop6[3] < 8) {
		return 0;
	}
	x = (int)(((long long)crop6[0] * jpeg_w) / ref_w);
	y = (int)(((long long)crop6[1] * jpeg_h) / ref_h);
	w = (int)(((long long)crop6[2] * jpeg_w) / ref_w);
	h = (int)(((long long)crop6[3] * jpeg_h) / ref_h);
	if (x < 0) {
		w += x;
		x = 0;
	}
	if (y < 0) {
		h += y;
		y = 0;
	}
	if (x + w > jpeg_w) {
		w = jpeg_w - x;
	}
	if (y + h > jpeg_h) {
		h = jpeg_h - y;
	}
	w &= ~1;
	h &= ~1;
	if (w < 16 || h < 16) {
		return 0;
	}
	out_xywh[0] = x;
	out_xywh[1] = y;
	out_xywh[2] = w;
	out_xywh[3] = h;
	return 1;
}

void CWebSocketServerManage::NotifyFaceMetaPush(CPacket *pPacket, const void *pFaceMetaData)
{
#ifdef FACE_CAPTURE
	if (!pPacket || !pFaceMetaData) {
		return;
	}
	const sFaceMetaData *pData = (const sFaceMetaData *)pFaceMetaData;
	if (pData->iImgLength <= 0 || (int)pPacket->GetLength() < pData->iImgLength) {
		return;
	}

	/* Web WS: panorama only. Face crop (255) stays on FaceMeta/ONVIF path. */
	if (pData->iFaceImgType != 0xfe) {
		return;
	}

	const unsigned char *jpeg = (const unsigned char *)pPacket->GetBuffer();
	const unsigned jpegLen = (unsigned)pData->iImgLength;
	int jpeg_w = 0, jpeg_h = 0;
	int crop6[6] = {0};
	int jpeg_xywh[4] = {0};

	(void)FaceMetaGetLastCrop(crop6);
	if (FaceMetaJpegSofSize(jpeg, jpegLen, &jpeg_w, &jpeg_h) != 0
		|| !FaceMetaMapCropToJpeg(crop6, jpeg_w, jpeg_h, jpeg_xywh)) {
		static int s_noRectSkip = 0;
		++s_noRectSkip;
		if ((s_noRectSkip % 20) == 1) {
			printf("[FaceMeta] WS skip: panorama without detect box cnt=%d jpeg=%dx%d crop=%d,%d,%d,%d ref=%d,%d\n",
				s_noRectSkip, jpeg_w, jpeg_h,
				crop6[0], crop6[1], crop6[2], crop6[3], crop6[4], crop6[5]);
		}
		return;
	}

	std::vector<int> fds;
	m_faceSubMutex.Enter();
	for (std::map<int, StFaceWsSub>::iterator it = m_faceSubMap.begin(); it != m_faceSubMap.end(); ++it) {
		const StFaceWsSub &sub = it->second;
		if (sub.chn != pData->iChannel) {
			continue;
		}
		/* New web protocol: no type filter; subscribed channel gets FMB2 scene+box only. */
		fds.push_back(sub.socket_fd);
	}
	m_faceSubMutex.Leave();

	if (fds.empty()) {
		return;
	}

	{
		static unsigned long long s_lastPushMs = 0;
		static int s_rateSkip = 0;
		struct timespec ts;
		clock_gettime(CLOCK_MONOTONIC, &ts);
		unsigned long long nowMs = (unsigned long long)ts.tv_sec * 1000ULL
			+ (unsigned long long)(ts.tv_nsec / 1000000L);
		if (s_lastPushMs != 0 && (nowMs - s_lastPushMs) < MAX_FACE_META_PUSH_INTERVAL_MS) {
			++s_rateSkip;
			if ((s_rateSkip % 20) == 1) {
				printf("[FaceMeta] WS bin push rate-limit skip cnt=%d interval_ms=%u\n",
					s_rateSkip, (unsigned)(nowMs - s_lastPushMs));
			}
			return;
		}
		bool allBusy = true;
		for (size_t i = 0; i < fds.size(); ++i) {
			unsigned int msgs = 0, bytes = 0;
			if (!GetClientQueueDepth(fds[i], &msgs, &bytes) || bytes < FACE_META_SKIP_QUEUE_BYTES) {
				allBusy = false;
				break;
			}
		}
		if (allBusy) {
			static int s_busySkip = 0;
			++s_busySkip;
			if ((s_busySkip % 20) == 1) {
				printf("[FaceMeta] WS bin push skip: client queue busy cnt=%d\n", s_busySkip);
			}
			return;
		}
		s_lastPushMs = nowMs;
	}

	SYSTEM_TIME stTime;
	memset(&stTime, 0, sizeof(stTime));
	DHTIME imgTime = pData->iImgTime;
	timedh2sys(&stTime, &imgTime);

	const unsigned char faceCount = 1;
	const unsigned total = FACE_META_BIN_HDR_LEN + jpegLen;
	unsigned char *buf = (unsigned char *)malloc(total);
	if (!buf) {
		return;
	}
	memset(buf, 0, FACE_META_BIN_HDR_LEN);
	FaceMetaBinPutU32(buf + 0, FACE_META_BIN_MAGIC);
	FaceMetaBinPutU16(buf + 4, (unsigned)WEBSOCKET_CMD_FACE_META_PUSH);
	FaceMetaBinPutU16(buf + 6, (unsigned)pData->iChannel);
	FaceMetaBinPutU32(buf + 8, jpegLen);
	FaceMetaBinPutU16(buf + 12, (unsigned)jpeg_w);
	FaceMetaBinPutU16(buf + 14, (unsigned)jpeg_h);
	buf[16] = faceCount;
	buf[17] = (unsigned char)FACE_META_BIN_FACE_MAX;
	FaceMetaBinPutI32(buf + 20, pData->itemperature);
	FaceMetaBinPutU16(buf + 24, (unsigned)stTime.year);
	buf[26] = (unsigned char)stTime.month;
	buf[27] = (unsigned char)stTime.day;
	buf[28] = (unsigned char)stTime.hour;
	buf[29] = (unsigned char)stTime.minute;
	buf[30] = (unsigned char)stTime.second;

	FaceMetaBinPutI32(buf + FACE_META_BIN_FIXED + 0, jpeg_xywh[0]);
	FaceMetaBinPutI32(buf + FACE_META_BIN_FIXED + 4, jpeg_xywh[1]);
	FaceMetaBinPutI32(buf + FACE_META_BIN_FIXED + 8, jpeg_xywh[2]);
	FaceMetaBinPutI32(buf + FACE_META_BIN_FIXED + 12, jpeg_xywh[3]);

	memcpy(buf + FACE_META_BIN_HDR_LEN, jpeg, jpegLen);

	for (size_t i = 0; i < fds.size(); ++i) {
		if (!QueueBinaryMessage(fds[i], buf, (int)total, false)) {
			static int s_qfail = 0;
			if ((++s_qfail % 10) == 1) {
				printf("[FaceMeta] WS QueueBinaryMessage fail jpeg=%u total=%u fd=%d cnt=%d\n",
					jpegLen, total, fds[i], s_qfail);
			}
		}
	}
	free(buf);
#else
	(void)pPacket;
	(void)pFaceMetaData;
#endif
}

static int WebSocket_get_cur_audio_format(void)
{
    int audioInFormat = 2;
    Em_AUDIO_FORMAT audioFormat = (Em_AUDIO_FORMAT)g_AudioManager.getAuidioInFormate(0);
    if (audioFormat != -1)
    {
        switch(audioFormat) {
            case AUDIO_FORMAT_PCM8K:
                audioInFormat = 5;
                break;
            case AUDIO_FORMAT_G711a:
                audioInFormat = 2;
                break;
            case AUDIO_FORMAT_G711u:
                audioInFormat = 1;
                break;
            case AUDIO_FORMAT_G726:
                audioInFormat = 8;
                break;
            case AUDIO_FORMAT_AACLC16K:
                audioInFormat = 4;
                break;
        }
    }
    return audioInFormat;
}

static int WebSocket_audio_hdr_to_ws_format(unsigned char audioHdr)
{
	switch(audioHdr)
	{
		case 0x0a: /* G711u */
			return 1;
		case 0x0E: /* G711a */
			return 2;
		case 0x15: /* PCM8K */
			return 5;
		case 0x07: /* PCM 8bit */
			return 5;
		default:
			return WebSocket_get_cur_audio_format();
	}
}

static Em_AUDIO_FORMAT WebSocket_ws_format_to_em(int wsFormat)
{
	switch (wsFormat) {
	case 1: /* WebSocket : G711u */
		return AUDIO_FORMAT_G711u;
	case 2: /* WebSocket : G711a */
		return AUDIO_FORMAT_G711a;
	case 4: /* WebSocket : AACAUDIO_FORMAT_G711u  4 G711U */
		return AUDIO_FORMAT_AACLC16K;
	default:
		return AUDIO_FORMAT_G711a;
	}
}
#ifdef USE_FAAC_ENCODER
#include "faac.h"
#include <G711_util.h>
#include <climits>
#define WEBSOCKET_AAC_SAMPLE_RATE 16000
static bool s_bResetAudioAacTranscoder = false;
static int websocket_ensure_u8_buffer(unsigned char **buf, unsigned int *buf_len, unsigned int need_len)
{
	unsigned char *new_buf = NULL;
	unsigned int alloc_len = 0;
	if (*buf && *buf_len >= need_len)
		return 0;
	alloc_len = need_len;
	if (alloc_len < 1024)
		alloc_len = 1024;
	new_buf = (unsigned char *)realloc(*buf, alloc_len);
	if (!new_buf)
		return -1;
	*buf = new_buf;
	*buf_len = alloc_len;
	return 0;
}
static int websocket_ensure_s16_buffer(short **buf, unsigned int *buf_len, unsigned int need_samples)
{
	if (need_samples > (UINT_MAX / sizeof(short)))
		return -1;
	unsigned int need_len = need_samples * sizeof(short);
	short *new_buf = NULL;
	unsigned int alloc_len = 0;
	if (*buf && *buf_len >= need_len)
		return 0;
	alloc_len = need_len;
	if (alloc_len < 2048)
		alloc_len = 2048;
	new_buf = (short *)realloc(*buf, alloc_len);
	if (!new_buf)
		return -1;
	*buf = new_buf;
	*buf_len = alloc_len;
	return 0;
}
static int websocket_ensure_faac_encoder(faacEncHandle *pfaac_handle,
	unsigned long *pfaac_in_samples,
	unsigned long *pfaac_max_out_bytes)
{
	faacEncConfigurationPtr config = NULL;
	if (*pfaac_handle)
		return 0;
	*pfaac_handle = faacEncOpen(WEBSOCKET_AAC_SAMPLE_RATE, 1, pfaac_in_samples, pfaac_max_out_bytes);
	if (!*pfaac_handle) {
		printf("Error: Failed to open websocket FAAC encoder\n");
		return -1;
	}
	config = faacEncGetCurrentConfiguration(*pfaac_handle);
	if (!config) {
		printf("Error: Failed to get websocket FAAC configuration\n");
		faacEncClose(*pfaac_handle);
		*pfaac_handle = NULL;
		*pfaac_in_samples = 0;
		*pfaac_max_out_bytes = 0;
		return -1;
	}
	config->inputFormat = FAAC_INPUT_16BIT;
	config->mpegVersion = FAAC_MPEG4;
	config->aacObjectType = LOW;
	config->allowMidside = 1;
	config->useLfe = 0;
	config->useTns = 1;
	config->bitRate = 32000;
	config->bandWidth = 0;
	config->quantqual = 100;
	config->outputFormat = 1;
	if (*pfaac_in_samples == 0 || *pfaac_max_out_bytes == 0) {
		printf("Error: Invalid websocket FAAC buffer size\n");
		faacEncClose(*pfaac_handle);
		*pfaac_handle = NULL;
		*pfaac_in_samples = 0;
		*pfaac_max_out_bytes = 0;
		return -1;
	}
	if (!faacEncSetConfiguration(*pfaac_handle, config)) {
		printf("Error: Failed to set websocket FAAC configuration\n");
		faacEncClose(*pfaac_handle);
		*pfaac_handle = NULL;
		*pfaac_in_samples = 0;
		*pfaac_max_out_bytes = 0;
		return -1;
	}
	return 0;
}
static int websocket_append_pcm16k_to_aac_adts(CABuffer *out_buf,
	faacEncHandle *pfaac_handle, unsigned long *pfaac_in_samples,
	unsigned long *pfaac_max_out_bytes, unsigned char **faac_buf,
	unsigned int *faac_buf_len, short **aac_fifo_buf,
	unsigned int *aac_fifo_buf_len, unsigned int *aac_fifo_samples,
	const short *pcm_data, unsigned int pcm_samples)
{
	int bytes_encoded = 0;
	int send_count = 0;
	if (!out_buf || !pcm_data || pcm_samples == 0)
		return 0;
	if (websocket_ensure_faac_encoder(pfaac_handle, pfaac_in_samples, pfaac_max_out_bytes) != 0)
		return -1;
	if (*pfaac_in_samples > UINT_MAX || *pfaac_max_out_bytes > UINT_MAX)
		return -1;
	if (pcm_samples > UINT_MAX - *aac_fifo_samples)
		return -1;
	if (websocket_ensure_u8_buffer(faac_buf, faac_buf_len, (unsigned int)(*pfaac_max_out_bytes)) != 0)
		return -1;
	if (websocket_ensure_s16_buffer(aac_fifo_buf, aac_fifo_buf_len, *aac_fifo_samples + pcm_samples) != 0)
		return -1;
	memcpy((*aac_fifo_buf) + (*aac_fifo_samples), pcm_data, pcm_samples * sizeof(short));
	*aac_fifo_samples += pcm_samples;
	while (*aac_fifo_samples >= *pfaac_in_samples) {
		bytes_encoded = faacEncEncode(*pfaac_handle,
			(int32_t *)(*aac_fifo_buf),
			*pfaac_in_samples,
			*faac_buf,
			*faac_buf_len);
		if (bytes_encoded < 0) {
			printf("%s:%d faacEncEncode fail, nRet=%d.\n", __func__, __LINE__, bytes_encoded);
			return -1;
		}
		if (bytes_encoded > 0) {
			if (out_buf->Append(*faac_buf, bytes_encoded) < 0)
				return -1;
			++send_count;
		}
		*aac_fifo_samples -= *pfaac_in_samples;
		if (*aac_fifo_samples > 0)
			memmove(*aac_fifo_buf, (*aac_fifo_buf) + *pfaac_in_samples, *aac_fifo_samples * sizeof(short));
	}
	return send_count;
}
static const int websocket_g726_quant_tbl32[8] = {
	-125, 79, 177, 245, 299, 348, 399, INT_MAX
};
static const short websocket_g726_iquant_tbl32[16] = {
	SHRT_MIN, 4, 135, 213, 273, 323, 373, 425,
	425, 373, 323, 273, 213, 135, 4, SHRT_MIN
};
static const short websocket_g726_w_tbl32[16] = {
	-12, 18, 41, 64, 112, 198, 355, 1122,
	1122, 355, 198, 112, 64, 41, 18, -12
};
static const unsigned char websocket_g726_f_tbl32[16] = {
	0, 0, 0, 1, 1, 1, 3, 7,
	7, 3, 1, 1, 1, 0, 0, 0
};
typedef struct {
	unsigned char sign;
	unsigned char exp;
	unsigned char mant;
} WebSocketG726Float11;
typedef struct {
	WebSocketG726Float11 sr[2];
	WebSocketG726Float11 dq[6];
	int a[2];
	int b[6];
	int pk[2];
	int ap;
	int yu;
	int yl;
	int dms;
	int dml;
	int td;
	int se;
	int sez;
	int y;
	int nibble_order;
} WebSocketG726Decoder32State;
static inline int websocket_g726_clip_int(int value, int min_value, int max_value)
{
	if (value < min_value)
		return min_value;
	if (value > max_value)
		return max_value;
	return value;
}
static inline int websocket_g726_clip_intp2(int value, int bits)
{
	const int min_value = -(1 << bits);
	const int max_value = (1 << bits) - 1;
	return websocket_g726_clip_int(value, min_value, max_value);
}
static inline int websocket_g726_log2_floor(unsigned int value)
{
	int exp = -1;
	while (value) {
		value >>= 1;
		++exp;
	}
	return (exp < 0) ? 0 : exp;
}
static inline WebSocketG726Float11 *websocket_g726_i2f(int value, WebSocketG726Float11 *out)
{
	unsigned int magnitude = 0;
	out->sign = (value < 0) ? 1 : 0;
	if (out->sign)
		magnitude = (unsigned int)(-value);
	else
		magnitude = (unsigned int)value;
	out->exp = magnitude ? (unsigned char)(websocket_g726_log2_floor(magnitude) + 1) : 0;
	out->mant = magnitude ? (unsigned char)((magnitude << 6) >> out->exp) : (1 << 5);
	return out;
}
static inline int websocket_g726_mult(const WebSocketG726Float11 *f1, const WebSocketG726Float11 *f2)
{
	int exp = f1->exp + f2->exp;
	int result = ((((int)f1->mant * (int)f2->mant) + 0x30) >> 4);
	result = (exp > 19) ? (result << (exp - 19)) : (result >> (19 - exp));
	return (f1->sign ^ f2->sign) ? -result : result;
}
static inline int websocket_g726_sign(int value)
{
	return (value < 0) ? -1 : 1;
}
static void websocket_g726_reset_decoder(WebSocketG726Decoder32State *state)
{
	int i = 0;
	if (!state)
		return;
	memset(state, 0, sizeof(*state));
	for (i = 0; i < 2; ++i) {
		state->sr[i].mant = 1 << 5;
		state->pk[i] = 1;
	}
	for (i = 0; i < 6; ++i)
		state->dq[i].mant = 1 << 5;
	state->yu = 544;
	state->yl = 34816;
	state->y = 544;
	state->nibble_order = 0;
}
static void websocket_release_g726_decoder_state(void **decoder_state)
{
	if (decoder_state && *decoder_state) {
		free(*decoder_state);
		*decoder_state = NULL;
	}
}
static inline int websocket_g726_inverse_quant(const WebSocketG726Decoder32State *state, int code)
{
	int dql = 0;
	int dex = 0;
	int dqt = 0;
	code &= 0x0F;
	dql = websocket_g726_iquant_tbl32[code] + (state->y >> 2);
	dex = (dql >> 7) & 0x0F;
	dqt = (1 << 7) + (dql & 0x7F);
	if (dql < 0)
		return 0;
	return (dqt << dex) >> 7;
}
static short websocket_g726_decode_code(WebSocketG726Decoder32State *state, int code)
{
	int dq = 0;
	int reconstructed = 0;
	int pk0 = 0;
	int fa1 = 0;
	int tr = 0;
	int ylint = 0;
	int ylfrac = 0;
	int thr2 = 0;
	int al = 0;
	int dq0 = 0;
	int sign = 0;
	int i = 0;
	WebSocketG726Float11 tmp;
	code &= 0x0F;
	sign = code >> 3;
	dq = websocket_g726_inverse_quant(state, code);
	ylint = (state->yl >> 15);
	ylfrac = (state->yl >> 10) & 0x1F;
	thr2 = (ylint > 9) ? (0x1F << 10) : ((0x20 + ylfrac) << ylint);
	tr = (state->td == 1 && dq > ((3 * thr2) >> 2));
	if (sign)
		dq = -dq;
	reconstructed = state->se + dq;
	pk0 = (state->sez + dq) ? websocket_g726_sign(state->sez + dq) : 0;
	dq0 = dq ? websocket_g726_sign(dq) : 0;
	if (tr) {
		state->a[0] = 0;
		state->a[1] = 0;
		for (i = 0; i < 6; ++i)
			state->b[i] = 0;
	} else {
		fa1 = websocket_g726_clip_intp2(((-state->a[0] * state->pk[0] * pk0) >> 5), 8);
		state->a[1] += 128 * pk0 * state->pk[1] + fa1 - (state->a[1] >> 7);
		state->a[1] = websocket_g726_clip_int(state->a[1], -12288, 12288);
		state->a[0] += 64 * 3 * pk0 * state->pk[0] - (state->a[0] >> 8);
		state->a[0] = websocket_g726_clip_int(state->a[0], -(15360 - state->a[1]), 15360 - state->a[1]);
		for (i = 0; i < 6; ++i)
			state->b[i] += 128 * dq0 * websocket_g726_sign(-state->dq[i].sign) - (state->b[i] >> 8);
	}
	state->pk[1] = state->pk[0];
	state->pk[0] = pk0 ? pk0 : 1;
	state->sr[1] = state->sr[0];
	websocket_g726_i2f(reconstructed, &state->sr[0]);
	for (i = 5; i > 0; --i)
		state->dq[i] = state->dq[i - 1];
	websocket_g726_i2f(dq, &state->dq[0]);
	state->dq[0].sign = (unsigned char)sign;
	state->td = state->a[1] < -11776;
	state->dms += (websocket_g726_f_tbl32[code] << 4) + ((-state->dms) >> 5);
	state->dml += (websocket_g726_f_tbl32[code] << 4) + ((-state->dml) >> 7);
	if (tr) {
		state->ap = 256;
	} else {
		state->ap += (-state->ap) >> 4;
		if (state->y <= 1535 || state->td || abs((state->dms << 2) - state->dml) >= (state->dml >> 3))
			state->ap += 0x20;
	}
	state->yu = websocket_g726_clip_int(state->y + websocket_g726_w_tbl32[code] + ((-state->y) >> 5), 544, 5120);
	state->yl += state->yu + ((-state->yl) >> 6);
	al = (state->ap >= 256) ? (1 << 6) : (state->ap >> 2);
	state->y = (state->yl + (state->yu - (state->yl >> 6)) * al) >> 6;
	state->se = 0;
	for (i = 0; i < 6; ++i) {
		websocket_g726_i2f(state->b[i] >> 2, &tmp);
		state->se += websocket_g726_mult(&tmp, &state->dq[i]);
	}
	state->sez = state->se >> 1;
	for (i = 0; i < 2; ++i) {
		websocket_g726_i2f(state->a[i] >> 2, &tmp);
		state->se += websocket_g726_mult(&tmp, &state->sr[i]);
	}
	state->se >>= 1;
	return (short)websocket_g726_clip_int(reconstructed * 4, -32768, 32767);
}
static inline void websocket_g726_decode_byte(WebSocketG726Decoder32State *state, unsigned char code,
	int low_first, short *first_sample, short *second_sample)
{
	if (low_first) {
		*first_sample = websocket_g726_decode_code(state, code & 0x0F);
		*second_sample = websocket_g726_decode_code(state, (code >> 4) & 0x0F);
	} else {
		*first_sample = websocket_g726_decode_code(state, (code >> 4) & 0x0F);
		*second_sample = websocket_g726_decode_code(state, code & 0x0F);
	}
}
static unsigned int websocket_g726_score_samples(const short *samples, unsigned int sample_count)
{
	unsigned long long score = 0;
	unsigned int i = 0;
	for (i = 1; i < sample_count; ++i)
		score += (unsigned int)abs((int)samples[i] - (int)samples[i - 1]);
	for (i = 2; i < sample_count; ++i) {
		int curvature = (int)samples[i] - ((int)samples[i - 1] << 1) + (int)samples[i - 2];
		score += (unsigned int)(abs(curvature) << 1);
	}
	return (score > 0xFFFFFFFFULL) ? 0xFFFFFFFFU : (unsigned int)score;
}
static int websocket_g726_detect_nibble_order(const WebSocketG726Decoder32State *state,
	const unsigned char *g726_data, unsigned int g726_len)
{
	enum { WEBSOCKET_G726_PROBE_BYTES = 64 };
	WebSocketG726Decoder32State low_state;
	WebSocketG726Decoder32State high_state;
	short low_samples[WEBSOCKET_G726_PROBE_BYTES * 2];
	short high_samples[WEBSOCKET_G726_PROBE_BYTES * 2];
	unsigned int probe_bytes = 0;
	unsigned int i = 0;
	unsigned int low_score = 0;
	unsigned int high_score = 0;
	if (!state || !g726_data || g726_len == 0)
		return 1;
	probe_bytes = (g726_len < WEBSOCKET_G726_PROBE_BYTES) ? g726_len : WEBSOCKET_G726_PROBE_BYTES;
	low_state = *state;
	high_state = *state;
	for (i = 0; i < probe_bytes; ++i) {
		websocket_g726_decode_byte(&low_state, g726_data[i], 1,
			&low_samples[i * 2], &low_samples[i * 2 + 1]);
		websocket_g726_decode_byte(&high_state, g726_data[i], 0,
			&high_samples[i * 2], &high_samples[i * 2 + 1]);
	}
	low_score = websocket_g726_score_samples(low_samples, probe_bytes * 2);
	high_score = websocket_g726_score_samples(high_samples, probe_bytes * 2);
	return (low_score <= high_score) ? 1 : 2;
}
static int websocket_decode_g726_to_pcm8k(void **decoder_state,
	int *cached_nibble_order, const unsigned char *g726_data,
	unsigned int g726_len, short **pcm8k_buf, unsigned int *pcm8k_buf_len)
{
	WebSocketG726Decoder32State *state = NULL;
	unsigned int out_samples = 0;
	unsigned int i = 0;
	int low_first = 1;
	if (!decoder_state || !g726_data || g726_len == 0)
		return -1;
	if (g726_len > (UINT_MAX / 2))
		return -1;
	if (!*decoder_state) {
		*decoder_state = calloc(1, sizeof(WebSocketG726Decoder32State));
		if (!*decoder_state)
			return -1;
		websocket_g726_reset_decoder((WebSocketG726Decoder32State *)(*decoder_state));
	}
	state = (WebSocketG726Decoder32State *)(*decoder_state);
	if (state->nibble_order == 0 && cached_nibble_order &&
		(*cached_nibble_order == 1 || *cached_nibble_order == 2))
		state->nibble_order = *cached_nibble_order;
	if (state->nibble_order == 0) {
		state->nibble_order = websocket_g726_detect_nibble_order(state, g726_data, g726_len);
		if (cached_nibble_order)
			*cached_nibble_order = state->nibble_order;
		printf("%s:%d websocket g726 nibble order=%s\n", __func__, __LINE__,
			(state->nibble_order == 1) ? "rfc3551-low-first" : "high-first");
	} else if (cached_nibble_order && *cached_nibble_order == 0) {
		*cached_nibble_order = state->nibble_order;
	}
	low_first = (state->nibble_order == 1);
	out_samples = g726_len * 2;
	if (websocket_ensure_s16_buffer(pcm8k_buf, pcm8k_buf_len, out_samples) != 0)
		return -1;
	for (i = 0; i < g726_len; ++i) {
		websocket_g726_decode_byte(state, g726_data[i], low_first,
			&(*pcm8k_buf)[i * 2], &(*pcm8k_buf)[i * 2 + 1]);
	}
	return (int)out_samples;
}
static inline void websocket_g711a_to_pcm(const unsigned char *g711a_data, short *pcm_data, int samples)
{
    G711_alaw2linear((long)samples, (unsigned char *)g711a_data, pcm_data);
}
static inline void websocket_g711u_to_pcm(const unsigned char *g711u_data, short *pcm_data, int samples)
{
    G711_ulaw2linear((long)samples, (unsigned char *)g711u_data, pcm_data);
}
static void websocket_resample_8k_to_16k(const short *input_8k, short *output_16k, int input_samples)
{
	for (int i = 0; i < input_samples - 1; ++i) {
		int output_index = i * 2;
		output_16k[output_index] = input_8k[i];
		output_16k[output_index + 1] = (input_8k[i] + input_8k[i + 1]) / 2;
	}
	if (input_samples > 0) {
		output_16k[(input_samples - 1) * 2] = input_8k[input_samples - 1];
		output_16k[(input_samples - 1) * 2 + 1] = input_8k[input_samples - 1];
	}
}
#endif
bool CWebSocketServerManage::WebSocket_Api_RequestPlayVideo(struct lws *wsi, string &reqData, string &rspData)
{
	Json::Reader reader;
	Json::Value root;

#ifdef HIFOCUS
	CConfigWebSocket ccfgWebSocket;
	ccfgWebSocket.update();
	CONFIG_WEB_SOCKET &cfgWebSocket = ccfgWebSocket.getConfig();
	if(!cfgWebSocket.bEnable){
		trace("WebSocket_Api_RequestPlayVideo VideoPlay config is %d !!!!!\n", cfgWebSocket.bEnable);
		return false;
	}
#endif
	int fd = lws_get_socket_fd(wsi);
	if(fd <= 0 || fd == 0xffffffff)
	{
		trace("WebSocket_Api_RequestPlayVideo socket is close !!!!!\n");
		return false;
	}
	trace("RequestPlayVideo fd=%d socketList=%d\n", fd, g_WebSocketVideoMonitor.GetSocketListSize());
	if(!_isJsonData(reqData))
	{
		trace("data not json format!!! data = %s\n", reqData.c_str());
		return false;
	}

	 if(reader.parse(reqData, root) == false)
	{
		trace("json parse error!!! data = %s\n", reqData.c_str());
		return false;
	}

	if(!root["data"].isObject())
	{
		return false;
	}

	int iChannel = -1, streamType = -1;
	if(root["data"]["chn"].isInt())
	{
		iChannel = root["data"]["chn"].asInt();
	}

	if(root["data"]["streamType"].isInt())
	{
		streamType = root["data"]["streamType"].asInt();
	}

	int preferLowLatency = 1;
	string codec = "";
	string resolution = "";
	string codecHint = "";
	if(root["data"]["preferLowLatency"].isInt())
	{
		preferLowLatency = root["data"]["preferLowLatency"].asInt();
	}
	if(root["data"]["codec"].isString())
	{
		codec = root["data"]["codec"].asString();
	}
	if(root["data"]["resolution"].isString())
	{
		resolution = root["data"]["resolution"].asString();
	}
	if(root["data"]["codecHint"].isString())
	{
		codecHint = root["data"]["codecHint"].asString();
	}

	if(streamType < 0 || streamType > 2)
	{
		trace("###channel error, channel = %d\n", iChannel);
		return false;
	}
	WebSocketRecordPlaybackCli *oldPlayer = NULL;
	WebSocketRecordDownloadCli *oldDownload = NULL;
	bool clientFound = false;
	m_mutex.Enter();
	std::map<int, StWebClientInfo>::iterator it = m_webclientMap.find(fd);
	if(it != m_webclientMap.end()) //
	{				
		clientFound = true;
		oldPlayer = it->second.pVideoRecordPlayer;
		oldDownload = it->second.pVideoRecordDownload;
		it->second.pVideoRecordPlayer = NULL;
		it->second.pVideoRecordDownload = NULL;
		it->second.isPreview = 1;
	}
	m_mutex.Leave();
	if(clientFound)
	{
		MarkClientQueueDrop(fd);
	}
	if(!clientFound)
	{
		trace("WebSocket_Api_RequestPlayVideo client not found fd=%d\\n", fd);
		return false;
	}
	RetireRecordClient(oldPlayer, oldDownload);
	trace("preview negotiate fd=%d streamType=%d codec=%s resolution=%s lowLatency=%d codecHint=%s\n",
		fd, streamType, codec.c_str(), resolution.c_str(), preferLowLatency, codecHint.c_str());
	// 
	g_WebSocketVideoMonitor.PopSocketFromList(fd, wsi);
	if(g_WebSocketVideoMonitor.StartPlay(wsi, streamType, fd, 0, preferLowLatency, codec, resolution, codecHint) == false)
	{
		trace("WebSocket_Api_RequestPlayVideo StartPlay failed, fd=%d streamType=%d\n", fd, streamType);
		return false;
	}
	return true;
}

bool CWebSocketServerManage::WebSocket_Api_RequestPlayAudio(struct lws *wsi, string &reqData, string &rspData)
{
	Json::Reader reader;
	Json::Value root;	
	Json::Value objData;

	int fd = LocateClientFd(wsi);
	if(fd < 0)
	{
		trace("WebSocket_Api_RequestPlayAudio client not found !!!!!\n");
		return false;
	}
	if(!_isJsonData(reqData))
	{
		trace("data not json format!!! data = %s\n", reqData.c_str());
		return false;
	}

	 if(reader.parse(reqData, root) == false)
	{
		trace("json parse error!!! data = %s\n", reqData.c_str());
		return false;
	}

	if(!root["data"].isObject())
	{
		return false;
	}

	int iChannel = -1, streamType = -1, fortmat = -1, enable = -1, volume = -1;
	bool volumeSpecified = false;
	/*
	if(root["data"]["chn"].isInt())
	{
		iChannel = root["data"]["chn"].asInt();
	}
	
	if(root["data"]["streamType"].isInt())
	{
		streamType = root["data"]["streamType"].asInt();
	}
	*/
	
	if(root["data"]["format"].isInt())
	{
		fortmat = root["data"]["format"].asInt();
	}

	if(root["data"]["enable"].isInt())
	{
		enable = root["data"]["enable"].asInt();
	}

	if(root["data"]["volume"].isInt())
	{
		volumeSpecified = true;
		volume = root["data"]["volume"].asInt();
		if(volume < 0 || volume > 100)
		{
			WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_REQUEST_AUDIO_TALK, WEB_RET_FAILURE, "Volume Out Of Range", objData);
			return false;
		}
		objData["volume"] = Json::Value(volume);
	}

    // printf("---> 1.0 fortmat:%d, enable: %d, volume: %d\n", fortmat, enable, volume);

	if(enable == 0)
	{
		bool wasAudioTalk = false;
		/* isPreview  1
		 *  -1  prevPreview!=1  */
		bool previewStillPlaying = g_WebSocketVideoMonitor.HasSocket(fd);
		m_mutex.Enter();
		std::map<int, StWebClientInfo>::iterator it = m_webclientMap.find(fd);
		if(it != m_webclientMap.end() && it->second.wsi == wsi)
		{
			StWebClientInfo *pStWebClientInfo = &(it->second);
			wasAudioTalk = (pStWebClientInfo->isPreview == 4 || pStWebClientInfo->stFileTransmitInfo.iFileType == 3);
			if(wasAudioTalk)
			{
				pStWebClientInfo->isPreview = previewStillPlaying ? 1 : -1;
				pStWebClientInfo->stFileTransmitInfo.bTransmitBinary = false;
				pStWebClientInfo->stFileTransmitInfo.iFileType = -1;
				pStWebClientInfo->stFileTransmitInfo.audioType = 0;
				pStWebClientInfo->stFileTransmitInfo.allRcvSize = 0;
			}
		}
		m_mutex.Leave();

		if(wasAudioTalk)
		{
			g_AudioManager.StopAudio(AUDIO_TALK_TYPE);
		}

		objData["enable"] = Json::Value(0);
		WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_REQUEST_AUDIO_TALK, WEB_RET_OK, "", objData);
		return true;
	}

	bool isCurrentAudioTalk = false;
	m_mutex.Enter();
	std::map<int, StWebClientInfo>::iterator curIt = m_webclientMap.find(fd);
	if(curIt != m_webclientMap.end() && curIt->second.wsi == wsi)
	{
		StWebClientInfo *pStWebClientInfo = &(curIt->second);
		isCurrentAudioTalk = (pStWebClientInfo->isPreview == 4 || pStWebClientInfo->stFileTransmitInfo.iFileType == 3);
	}
	m_mutex.Leave();

	if(isCurrentAudioTalk)
	{
		if(volumeSpecified && AudioOutSetVolume(volume) != 0)
		{
			WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_REQUEST_AUDIO_TALK, WEB_RET_FAILURE, "Set Volume Failed", objData);
			return false;
		}

		objData["enable"] = Json::Value(1);
		WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_REQUEST_AUDIO_TALK, WEB_RET_OK, "", objData);
		return true;
	}

	if(FindAudioPlaySocket(fd) != -1)
	{
		WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_REQUEST_AUDIO_TALK, WEB_RET_FAILURE, "Another client is already using the intercom!", objData);
		return false;
	}

	if(!volumeSpecified)
	{
		volume = 50;
		objData["volume"] = Json::Value(volume);
	}

	if(AudioOutSetVolume(volume) != 0)
	{
		WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_REQUEST_AUDIO_TALK, WEB_RET_FAILURE, "Set Volume Failed", objData);
		return false;
	}

	if(fortmat < 0)
		fortmat = WebSocket_get_cur_audio_format();
	if(root["data"]["streamType"].isInt())
		streamType = root["data"]["streamType"].asInt();
	if(streamType < CHL_MAIN_T || streamType > CHL_2END_T)
		streamType = CHL_MAIN_T;

	Em_AUDIO_FORMAT emFormat = WebSocket_ws_format_to_em(fortmat);
	trace("WebSocket_Api_RequestPlayAudio micFmt=%d talkDownFmt=%d wsFmt=%d\n",
		g_AudioManager.getAuidioInFormate(0), emFormat, fortmat);

	bool needStartPlay = true;
	bool marked = false;
	int prevPreview = 0;
	int prevFileType = 0;
	bool prevBinary = false;
	unsigned short prevAudioType = 0;
	m_mutex.Enter();
	std::map<int, StWebClientInfo>::iterator previewIt = m_webclientMap.find(fd);
	if(previewIt != m_webclientMap.end() && previewIt->second.wsi == wsi)
	{
		prevPreview = previewIt->second.isPreview;
		prevFileType = previewIt->second.stFileTransmitInfo.iFileType;
		prevBinary = previewIt->second.stFileTransmitInfo.bTransmitBinary;
		prevAudioType = previewIt->second.stFileTransmitInfo.audioType;
		if(prevPreview == 1)
			needStartPlay = false;
		previewIt->second.isPreview = 4;
		previewIt->second.stFileTransmitInfo.bTransmitBinary = true;
		previewIt->second.stFileTransmitInfo.audioType = emFormat;
		previewIt->second.stFileTransmitInfo.iFileType = 3;
		marked = true;
	}
	m_mutex.Leave();

	if(!marked)
	{
		trace("WebSocket_Api_RequestPlayAudio client lost before start, fd=%d\n", fd);
		WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_REQUEST_AUDIO_TALK, WEB_RET_FAILURE, "Client Not Found", objData);
		return false;
	}

	if(!g_AudioManager.StartAudio(AUDIO_TALK_TYPE, g_nCapture + 1))
	{
		trace("WebSocket_Api_RequestPlayAudio StartAudio failed, fd=%d\n", fd);
		RollbackAudioTalkMark(fd, wsi, prevPreview, prevFileType, prevBinary, prevAudioType);
		WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_REQUEST_AUDIO_TALK, WEB_RET_FAILURE, "Start Audio Talk Failed", objData);
		return false;
	}

	m_mutex.Enter();
	previewIt = m_webclientMap.find(fd);
	bool stillTalk = (previewIt != m_webclientMap.end() && previewIt->second.wsi == wsi
		&& (previewIt->second.isPreview == 4 || previewIt->second.stFileTransmitInfo.iFileType == 3));
	m_mutex.Leave();
	if(!stillTalk)
	{
		trace("WebSocket_Api_RequestPlayAudio client closed during start, fd=%d\n", fd);
		g_AudioManager.StopAudio(AUDIO_TALK_TYPE);
		WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_REQUEST_AUDIO_TALK, WEB_RET_FAILURE, "Client Not Found", objData);
		return false;
	}

	if(needStartPlay)
	{
		if(g_WebSocketVideoMonitor.StartPlay(wsi, streamType, fd, 0) == false)
		{
			trace("WebSocket_Api_RequestPlayAudio StartPlay failed, fd=%d streamType=%d\n", fd, streamType);
			g_AudioManager.StopAudio(AUDIO_TALK_TYPE);
			RollbackAudioTalkMark(fd, wsi, prevPreview, prevFileType, prevBinary, prevAudioType);
			WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_REQUEST_AUDIO_TALK, WEB_RET_FAILURE, "Start Audio Capture Failed", objData);
			return false;
		}
	}

	objData["enable"] = Json::Value(1);
	WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_REQUEST_AUDIO_TALK, WEB_RET_OK, "", objData);

	return true;
}



bool CWebSocketServerManage::WebSocket_Api_GetCameraEncodeInfo(struct lws *wsi, string &reqData, string &rspData)
{
	Json::Reader reader;
	Json::Value root;

	if(lws_get_socket_fd(wsi) <= 0 || lws_get_socket_fd(wsi) == 0xffffffff)
	{
		trace("WebSocket_Api_GetCameraEncodeInfo socket is close !!!!!\n");
		return false;
	}
	
	if(!_isJsonData(reqData))
	{
		trace("data not json format!!! data = %s\n", reqData.c_str());
		return false;
	}

	 if(reader.parse(reqData, root) == false)
	{
		trace("json parse error!!! data = %s\n", reqData.c_str());
		return false;
	}

	if(!root["data"].isObject())
	{
		return false;
	}

	int  streamType = -1;
	if(root["data"]["streamType"].isInt())
	{
		streamType = root["data"]["streamType"].asInt();
	}

	if(streamType < 0 || streamType > 2)
	{
		trace("###streamType error, streamType = %d\n", streamType);
		return false;
	}

	//  Em_AUDIO_FORMAT
	int audioInFormat = 4; // g711u;

	audioInFormat = WebSocket_get_cur_audio_format();
	Json::Value objData, mainStreamObj, subStreamObj;
	CConfigEncode	cCfgEncode;
	cCfgEncode.update();
	CONFIG_ENCODE &encode = cCfgEncode.getConfig(0);
	
	if(streamType == 0)
	{
		mainStreamObj["iCompression"] = encode.dstMainFmt[0].vfFormat.iCompression;
		mainStreamObj["iAudioInFormat"] = audioInFormat;
		mainStreamObj["nFPS"] = encode.dstMainFmt[0].vfFormat.nFPS;
	}else if(streamType == 1)
	{
		subStreamObj["iCompression"] = encode.dstExtraFmt[0].vfFormat.iCompression;
		subStreamObj["iAudioInFormat"] = audioInFormat;
		subStreamObj["nFPS"] = encode.dstExtraFmt[0].vfFormat.nFPS;
	}else if(streamType == 2)
	{
		mainStreamObj["iCompression"] = encode.dstMainFmt[0].vfFormat.iCompression;
		subStreamObj["iCompression"] = encode.dstExtraFmt[0].vfFormat.iCompression;
		mainStreamObj["iAudioInFormat"] = audioInFormat;
		subStreamObj["iAudioInFormat"] = audioInFormat;
        mainStreamObj["nFPS"] = encode.dstMainFmt[0].vfFormat.nFPS;
		subStreamObj["nFPS"] = encode.dstExtraFmt[0].vfFormat.nFPS;
	}

	objData["mainStreamParams"] = Json::Value(mainStreamObj);
	objData["subStreamParams"] = Json::Value(subStreamObj);

	string msg = "Get Camera Encode Info Success";
	WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_GET_CAMERA_ENCODE, WEB_RET_OK, msg, objData);
	
	return true;
}

bool CWebSocketServerManage::WebSocket_Api_RequestPlayRecord(struct lws *wsi, string &reqData, string &rspData)
{
	Json::Reader reader;
	Json::Value root;
	int fd = lws_get_socket_fd(wsi);
	if(fd <= 0 || fd == 0xffffffff)
	{
		trace("WebSocket_Api_RequestPlayRecord socket is close !!!!!\n");
		return false;
	}
	
	if(!_isJsonData(reqData))
	{
		trace("data not json format!!! data = %s\n", reqData.c_str());
		return false;
	}

	 if(reader.parse(reqData, root) == false)
	{
		trace("json parse error!!! data = %s\n", reqData.c_str());
		return false;
	}

	if(!root["data"].isObject())
	{
		return false;
	}

	int type = WEB_MODE_TIME;
	int iRecordType = 0;
	char recordType[20] = "*";
	SYSTEM_TIME	playTime = {0};
	if(root["data"]["type"].isInt()) //, 0 1
	{
		type = root["data"]["type"].asInt();
	}

	if(root["data"]["recordType"].isString()) //, 
	{
		snprintf(recordType,sizeof(recordType)-1, "%s", root["data"]["recordType"].asCString());  //{ 'R', 'A', 'M', 'C', 'H', 'E' };

		printf("recordType  =  %s\n", recordType);
		
		
		if (strstr(recordType, "*")) //
		{
#ifdef HIFOCUS
			/* HF: All = Normal + Event/Motion only */
			iRecordType  = (1 << F_COMMON);
			iRecordType |= (1 << F_DYNAMIC);
#else
			iRecordType  = (1 << F_COMMON);
			iRecordType |= (1 << F_ALERT);
			iRecordType |= (1 << F_DYNAMIC);
			iRecordType |= (1 << F_CARD);
			iRecordType |= (1 << F_HAND);
			iRecordType |= (1 << F_2SND);
#endif
		}
		if (strstr(recordType, "R")) //
		{
			iRecordType |= (1 << F_COMMON);
		}
		if (strstr(recordType, "M")) //
		{
			iRecordType |= (1 << F_DYNAMIC);
		}
		if (strstr(recordType, "A")) //
		{
			iRecordType  |= (1 << F_ALERT);
		}
		if (strstr(recordType, "H")) //
		{
			iRecordType |= (1 << F_HAND);
		}
		if (strstr(recordType, "I")) //
		{
			iRecordType |= (1 << F_CARD); //// 
		}
		if (strstr(recordType, "C"))
		{
			iRecordType |= (1 << F_CARD);
		}
		/* UI Event "E" = motion/event recordings only (F_DYNAMIC) */
		if (!strcmp(recordType, "E"))
		{
			iRecordType |= (1 << F_DYNAMIC);
		}
	}

	if(root["data"]["year"].isInt())
	{
		playTime.year = root["data"]["year"].asInt();
	}

	if(root["data"]["month"].isInt())
	{
		playTime.month = root["data"]["month"].asInt();
	}

	if(root["data"]["day"].isInt())
	{
		playTime.day = root["data"]["day"].asInt();
	}
	
	if(root["data"]["playTs"].isObject())
	{
		if(root["data"]["playTs"]["hour"].isInt())
		{
			playTime.hour = root["data"]["playTs"]["hour"].asInt();
		}

		if(root["data"]["playTs"]["minute"].isInt())
		{
			playTime.minute = root["data"]["playTs"]["minute"].asInt();
		}

		if(root["data"]["playTs"]["second"].isInt())
		{
			playTime.second = root["data"]["playTs"]["second"].asInt();
		}
	}

	int preferLowLatency = 1;
	string codec = "";
	string resolution = "";
	string codecHint = "";
	if(root["data"]["preferLowLatency"].isInt())
	{
		preferLowLatency = root["data"]["preferLowLatency"].asInt();
	}
	if(root["data"]["codec"].isString())
	{
		codec = root["data"]["codec"].asString();
	}
	if(root["data"]["resolution"].isString())
	{
		resolution = root["data"]["resolution"].asString();
	}
	if(root["data"]["codecHint"].isString())
	{
		codecHint = root["data"]["codecHint"].asString();
	}

	Json::Value objData;
	WebSocketRecordPlaybackCli *oldPlayer = NULL;
	WebSocketRecordDownloadCli *oldDownload = NULL;
	bool clientFound = false;
	m_mutex.Enter();
	std::map<int, StWebClientInfo>::iterator it = m_webclientMap.find(fd);
	if(it != m_webclientMap.end()) //
	{				
		clientFound = true;
		oldPlayer = it->second.pVideoRecordPlayer;
		oldDownload = it->second.pVideoRecordDownload;
		it->second.pVideoRecordPlayer = NULL;
		it->second.pVideoRecordDownload = NULL;
		it->second.isPreview = 2;
	}
	m_mutex.Leave();
	if(clientFound)
	{
		MarkClientQueueDrop(fd);
	}
	if(!clientFound)
	{
		WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_REQUEST_RECORD_PLAY, WEB_RET_FAILURE, "Client Not Found", objData);
		return true;
	}
	RetireRecordClient(oldPlayer, oldDownload);
	g_WebSocketVideoMonitor.PopSocketFromList(fd, wsi);
	g_WebSocketVideoMonitor.SwitchToRecord();
	WebSocketRecordPlaybackCli *newPlayer = new WebSocketRecordPlaybackCli(wsi, fd);
	if(NULL == newPlayer)
	{
		WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_REQUEST_RECORD_PLAY, WEB_RET_FAILURE, "Create Player Failed", objData);
		return true;
	}
	m_mutex.Enter();
	it = m_webclientMap.find(fd);
	if(it != m_webclientMap.end() && it->second.wsi == wsi)
	{
		it->second.pVideoRecordPlayer = newPlayer;
	}
	else
	{
		RetireRecordClient(newPlayer, NULL);
		newPlayer = NULL;
	}
	m_mutex.Leave();
	if(newPlayer)
	{
		LOG_ITEM_RECORD lirPlay;
		memset(&lirPlay, 0, sizeof(lirPlay));
		lirPlay.chan = 1;
		lirPlay.type = (uchar)(iRecordType & 0xff);
		timesys2dh(&lirPlay.time, &playTime);
		g_Log.Append(LOG_PLAYBACK, 0, &lirPlay, sizeof(LOG_ITEM_RECORD));

		trace("playback negotiate fd=%d codec=%s resolution=%s lowLatency=%d codecHint=%s\n",
			fd, codec.c_str(), resolution.c_str(), preferLowLatency, codecHint.c_str());
		newPlayer->SetPlayConfig(preferLowLatency, codec, resolution, codecHint);
		if (!newPlayer->Start(playTime, type, iRecordType, 0))
		{
			trace("playback Start failed fd=%d recordType=%s iRecordType=0x%x\n",
				fd, recordType, iRecordType);
			m_mutex.Enter();
			it = m_webclientMap.find(fd);
			if (it != m_webclientMap.end() && it->second.pVideoRecordPlayer == newPlayer)
			{
				it->second.pVideoRecordPlayer = NULL;
			}
			m_mutex.Leave();
			RetireRecordClient(newPlayer, NULL);
			WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_REQUEST_RECORD_PLAY, WEB_RET_FAILURE, "No Record Found", objData);
			return true;
		}
	}
	else
	{
		WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_REQUEST_RECORD_PLAY, WEB_RET_FAILURE, "Client Lost", objData);
	}
	return true;
}

bool CWebSocketServerManage::WebSocket_Api_PlayRecordControl(struct lws *wsi, string &reqData, string &rspData)
{
	Json::Reader reader;
	Json::Value root;

	if(lws_get_socket_fd(wsi) <= 0 || lws_get_socket_fd(wsi) == 0xffffffff)
	{
		trace("WebSocket_Api_PlayRecordControl socket is close !!!!!\n");
		return false;
	}


	if(!_isJsonData(reqData))
	{
		trace("data not json format!!! data = %s\n", reqData.c_str());
		return false;
	}

	 if(reader.parse(reqData, root) == false)
	{
		trace("json parse error!!! data = %s\n", reqData.c_str());
		return false;
	}

	if(!root["data"].isObject())
	{
		return false;
	}

	int type = 0;
	if(root["data"]["type"].isInt()) // 1: 2:  3: 4: 5:
	{
		type = root["data"]["type"].asInt();
	}

	Json::Value objData;
	WebSocketRecordPlaybackCli *player = NULL;
	m_mutex.Enter();
	std::map<int, StWebClientInfo>::iterator it = m_webclientMap.find(lws_get_socket_fd(wsi));
	if(it != m_webclientMap.end()) //
	{
		player = it->second.pVideoRecordPlayer;
	}
	m_mutex.Leave();
	if(player)
	{
		bool speedSet = false;
		if((type == 4 || type == 5) && root["data"].isMember("speed") && root["data"]["speed"].isNumeric())
		{
			player->PlayBackSetSpeed(root["data"]["speed"].asInt());
			speedSet = true;
		}
		if(!speedSet)
		{
			player->PlayBackControl(type);
		}
	}
	else
	{
		WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_RECORD_PLAY_CONTROL, WEB_RET_FAILURE, "Client Not Found", objData);
	}
	return true;
}

bool CWebSocketServerManage::WebSocket_Api_SetVideoOSDPosition(struct lws *wsi, string &reqData, string &rspData)
{
	Json::Reader reader;
    Json::Value root;
	Json::Value objData;

	if(!_isJsonData(reqData))
	{
		WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_MODIFY_CAMERA_OVERLAY, WEB_RET_CMD_JSON_ERROR, "Not Json String", objData);
		lwsl_err("data not json format!!! data = %s\n", reqData.c_str());
		return false;
	}

	if(reader.parse(reqData, root) == false)
    {
		lwsl_err("json parse error!!! data = %s\n", reqData.c_str());
		WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_MODIFY_CAMERA_OVERLAY, WEB_RET_CMD_JSON_ERROR, "Json Error", objData);
        return false;
    }

	if(!root["data"].isObject())
	{
		WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_MODIFY_CAMERA_OVERLAY, WEB_RET_CMD_JSON_ERROR, "No Data", objData);
        return false;
	}


	int  chnEnable = 1, timeEnable = 1, sStringlen = 0, customEnable = 0;
	string chnTile = "", customTile = "";
	if(root["data"]["chnTitleEnable"].isInt())
	{
		chnEnable = root["data"]["chnTitleEnable"].asInt();
	}

	if(root["data"]["chnTitle"].isString())
	{
		chnTile = root["data"]["chnTitle"].asString();
	}

	if(root["data"]["chnTimeEnable"].isInt())
	{
		timeEnable = root["data"]["chnTimeEnable"].asInt();
	}
	if(root["data"]["customTitle"].isString())
	{
		customTile = root["data"]["customTitle"].asString();
	}
	if(root["data"]["CustomEnable"].isInt())
	{
		customEnable = root["data"]["CustomEnable"].asInt();
	}
	
	CConfigChannelTitle pCfgTitle;
	pCfgTitle.update();
	CONFIG_CHANNELTITLE& ConfigTitle = pCfgTitle.getConfig();
	memset(ConfigTitle.strName, 0, sizeof(ConfigTitle.strName));
	snprintf(ConfigTitle.strName, sizeof(ConfigTitle.strName), "%s", chnTile.c_str());
	pCfgTitle.commit();

	CConfigCustomTitle pCustomTitle;
	pCustomTitle.update();
	CONFIG_CUSTOM_TITLE& customTitle = pCustomTitle.getConfig();
	memset(customTitle.strTitle, 0, sizeof(customTitle.strTitle));
	snprintf(customTitle.strTitle, sizeof(customTitle.strTitle), "%s", customTile.c_str());
	pCustomTitle.commit();
	CConfigVideoWidget _ccfgVW,* pccfgVW = &_ccfgVW;
	pccfgVW->update();
	CONFIG_VIDEOWIDGET&  cfgvw_t = pccfgVW->getConfig();

	cfgvw_t.TimeTitle.bEncodeBlend = timeEnable;
	cfgvw_t.TimeTitle.bPreviewBlend = timeEnable;

	cfgvw_t.ChannelTitle.bEncodeBlend = chnEnable;
	cfgvw_t.ChannelTitle.bPreviewBlend = chnEnable;

	cfgvw_t.CustomTitle.bEncodeBlend = customEnable;
	cfgvw_t.CustomTitle.bPreviewBlend = customEnable;

	if(root["data"]["timeRect"].isObject())  //
	{
		StOverlayRect rect = {0};
		bool flag = false;
		if(root["data"]["timeRect"]["top"].isInt())
		{
			rect.y = root["data"]["timeRect"]["top"].asInt();
			flag = true;
		}

		if(root["data"]["timeRect"]["left"].isInt())
		{
			rect.x = root["data"]["timeRect"]["left"].asInt();
			flag = true;
		}

		if(root["data"]["timeRect"]["right"].isInt())
		{
			rect.w = root["data"]["timeRect"]["right"].asInt();
			flag = true;
		}

		if(root["data"]["timeRect"]["bottom"].isInt())
		{
			rect.h = root["data"]["timeRect"]["bottom"].asInt();
			flag = true;
		}

		if(flag )
		{
			StOverlayRect tmp = _getCameraOverlayWebToDevMappingRange(rect, true, sStringlen);
			cfgvw_t.TimeTitle.rcRelativePos.left = tmp.x;				
			cfgvw_t.TimeTitle.rcRelativePos.top = tmp.y;
			cfgvw_t.TimeTitle.rcRelativePos.right = tmp.w;
			cfgvw_t.TimeTitle.rcRelativePos.bottom = tmp.h;
		}
	}
			
#if 1
	if(root["data"]["titleRect"].isObject())  //
	{
		StOverlayRect rect = {0};
		bool flag = false;
		if(root["data"]["titleRect"]["top"].isInt())
		{
			rect.y = root["data"]["titleRect"]["top"].asInt();
			flag = true;
		}

		if(root["data"]["titleRect"]["left"].isInt())
		{
			rect.x = root["data"]["titleRect"]["left"].asInt();
			flag = true;
		}

		if(root["data"]["titleRect"]["right"].isInt())
		{
			rect.w = root["data"]["titleRect"]["right"].asInt();
			flag = true;
		}

		if(root["data"]["titleRect"]["bottom"].isInt())
		{
			rect.h = root["data"]["titleRect"]["bottom"].asInt();
			flag = true;
		}

		if(flag )
		{
			sStringlen = strnlen(chnTile.c_str(),1024);
			StOverlayRect tmp = _getCameraOverlayWebToDevMappingRange(rect, false, sStringlen);
			cfgvw_t.ChannelTitle.rcRelativePos.left = tmp.x;				
			cfgvw_t.ChannelTitle.rcRelativePos.top = tmp.y;
			cfgvw_t.ChannelTitle.rcRelativePos.right =tmp.w;
			cfgvw_t.ChannelTitle.rcRelativePos.bottom = tmp.y;
		}
	}
#endif
	if(root["data"]["customRect"].isObject())
	{
		StOverlayRect rect = {0};
		bool flag = false;
		if(root["data"]["customRect"]["top"].isInt())
		{
			rect.y = root["data"]["customRect"]["top"].asInt();
			flag = true;
		}

		if(root["data"]["customRect"]["left"].isInt())
		{
			rect.x = root["data"]["customRect"]["left"].asInt();
			flag = true;
		}

		if(root["data"]["customRect"]["right"].isInt())
		{
			rect.w = root["data"]["customRect"]["right"].asInt();
			flag = true;
		}

		if(root["data"]["customRect"]["bottom"].isInt())
		{
			rect.h = root["data"]["customRect"]["bottom"].asInt();
			flag = true;
		}

		if(flag )
		{
			StOverlayRect tmp = _getCameraOverlayWebToDevMappingRange(rect, true, sStringlen);
			cfgvw_t.CustomTitle.rcRelativePos.left = tmp.x;				
			cfgvw_t.CustomTitle.rcRelativePos.top = tmp.y;
			cfgvw_t.CustomTitle.rcRelativePos.right = tmp.w;
			cfgvw_t.CustomTitle.rcRelativePos.bottom = tmp.h;
		}
	}

	pccfgVW->commit();
	
	return true;
}


bool CWebSocketServerManage::WebSocket_Api_GetVideoOSDPosition(struct lws *wsi, string &reqData, string &rspData)
{
	const CONFIG_VIDEOWIDGET& cfgVW = CConfigVideoWidget::getLatest();
	const VIDEO_WIDGET * pVideoWidget = NULL;

	Json::Value objData, timeRect, chnRect, customRect;

	int sStringLen = 0;
	StOverlayRect rect;
	
	pVideoWidget = &cfgVW.TimeTitle;
	rect.x = pVideoWidget->rcRelativePos.left;
	rect.y = pVideoWidget->rcRelativePos.top;
	rect.w = pVideoWidget->rcRelativePos.right;
	rect.h = pVideoWidget->rcRelativePos.bottom;
	
	StOverlayRect tmp = _getCameraOverlayDevToWebMappingRange(rect, true, sStringLen);
	timeRect["TimeEnable"] = Json::Value(pVideoWidget->bEncodeBlend?1:0);
	timeRect["left"] = tmp.x;
	timeRect["top"] = tmp.y;
	timeRect["right"] = tmp.w;
	timeRect["bottom"] = tmp.h;
	objData["timeRect"] = Json::Value(timeRect);

	pVideoWidget = &cfgVW.ChannelTitle;
	rect.x = pVideoWidget->rcRelativePos.left;
	rect.y = pVideoWidget->rcRelativePos.top;
	rect.w = pVideoWidget->rcRelativePos.right;
	rect.h = pVideoWidget->rcRelativePos.bottom;

	CConfigChannelTitle pCfgTitle;
	pCfgTitle.update();
	CONFIG_CHANNELTITLE& ConfigTitle = pCfgTitle.getConfig();
	chnRect["chnTitle"] = Json::Value(ConfigTitle.strName);
	sStringLen = strnlen(ConfigTitle.strName,1024);
	
	tmp = _getCameraOverlayDevToWebMappingRange(rect, false, sStringLen);

	chnRect["TitleEnable"] = Json::Value(pVideoWidget->bEncodeBlend?1:0);
	chnRect["left"] = tmp.x;
	chnRect["top"] = tmp.y;
	chnRect["right"] = tmp.w;
	chnRect["bottom"] = tmp.h;
	objData["titleRect"] = Json::Value(chnRect);

	pVideoWidget = &cfgVW.CustomTitle;
	rect.x = pVideoWidget->rcRelativePos.left;
	rect.y = pVideoWidget->rcRelativePos.top;
	rect.w = pVideoWidget->rcRelativePos.right;
	rect.h = pVideoWidget->rcRelativePos.bottom;

	CConfigCustomTitle pCustomTitle;
	pCustomTitle.update();
	CONFIG_CUSTOM_TITLE& CustomTitle = pCustomTitle.getConfig();
	customRect["customTitle"] = Json::Value(CustomTitle.strTitle);
	sStringLen = strnlen(CustomTitle.strTitle,1024);
	
	tmp = _getCameraOverlayDevToWebMappingRange(rect, false, sStringLen);

	customRect["CustomEnable"] = Json::Value(pVideoWidget->bEncodeBlend?1:0);
	customRect["left"] = tmp.x;
	customRect["top"] = tmp.y;
	customRect["right"] = tmp.w;
	customRect["bottom"] = tmp.h;
	objData["customRect"] = Json::Value(customRect);

	WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_GET_CAMERA_OVERLAY, WEB_RET_OK, "Get Video Overlay Success", objData);
	return true;
}

bool CWebSocketServerManage::WebSocket_Api_RequestRecordDownload(struct lws *wsi, string &reqData, string &rspData)
{
	Json::Reader reader;
	Json::Value root;
	
	Json::Value objData;
	int fd = lws_get_socket_fd(wsi);
	if(fd <= 0 || fd == 0xffffffff)
	{
		trace("WebSocket_Api_RequestPlayRecord socket is close !!!!!\n");
		return false;
	}
	trace("RequestRecordDownload fd=%d socketList=%d\n", fd, g_WebSocketVideoMonitor.GetSocketListSize());
	if(!_isJsonData(reqData))
	{
		trace("data not json format!!! data = %s\n", reqData.c_str());
		return false;
	}

	 if(reader.parse(reqData, root) == false)
	{
		trace("json parse error!!! data = %s\n", reqData.c_str());
		return false;
	}

	if(!root["data"].isObject())
	{
		return false;
	}

	SYSTEM_TIME	playTime = {0};
	SYSTEM_TIME	playEndTime = {0};
	
	int iRecordType = 0;
	char recordType[20] = "*";
	if(root["data"]["recordType"].isString()) {
		snprintf(recordType, sizeof(recordType)-1, "%s", root["data"]["recordType"].asCString());  //{ 'R', 'A', 'M', 'C', 'H', 'E' };
		if(strstr(recordType, "*")) {
#ifdef HIFOCUS
			/* HF: All = Normal + Event/Motion only */
			iRecordType  = (1 << F_COMMON);
			iRecordType |= (1 << F_DYNAMIC);
#else
			iRecordType  = (1 << F_COMMON);
			iRecordType |= (1 << F_ALERT);
			iRecordType |= (1 << F_DYNAMIC);
			iRecordType |= (1 << F_CARD);
			iRecordType |= (1 << F_HAND);
			iRecordType |= (1 << F_2SND);
#endif
		}
		if(strstr(recordType, "R")) {
			iRecordType |= (1 << F_COMMON);
		}
		if(strstr(recordType, "M")) {
			iRecordType |= (1 << F_DYNAMIC);
		}
		if(strstr(recordType, "A")) {
			iRecordType  |= (1 << F_ALERT);
		}
		if(strstr(recordType, "H")) {
			iRecordType |= (1 << F_HAND);
		}
		if(strstr(recordType, "I")) {
			iRecordType |= (1 << F_CARD); //// 
		}
		if(strstr(recordType, "C")) {
			iRecordType |= (1 << F_CARD);
		}
		/* UI Event "E" = motion/event recordings only (F_DYNAMIC) */
		if(!strcmp(recordType, "E")) {
			iRecordType |= (1 << F_DYNAMIC);
		}
	}

	if(root["data"]["year"].isInt())
	{
		playTime.year = root["data"]["year"].asInt();
		playEndTime.year = root["data"]["year"].asInt();
	}

	if(root["data"]["month"].isInt())
	{
		playTime.month = root["data"]["month"].asInt();
		playEndTime.month = root["data"]["month"].asInt();
	}

	if(root["data"]["day"].isInt())
	{
		playTime.day = root["data"]["day"].asInt();
		playEndTime.day = root["data"]["day"].asInt();
	}
	
	if(root["data"]["playTs"].isObject())
	{
		if(root["data"]["playTs"]["hour"].isInt())
		{
			playTime.hour = root["data"]["playTs"]["hour"].asInt();
		}

		if(root["data"]["playTs"]["minute"].isInt())
		{
			playTime.minute = root["data"]["playTs"]["minute"].asInt();
		}

		if(root["data"]["playTs"]["second"].isInt())
		{
			playTime.second = root["data"]["playTs"]["second"].asInt();
		}
	}

	
	if(root["data"]["playEndTs"].isObject())
	{
		if(root["data"]["playEndTs"]["hour"].isInt())
		{
			playEndTime.hour = root["data"]["playEndTs"]["hour"].asInt();
		}

		if(root["data"]["playEndTs"]["minute"].isInt())
		{
			playEndTime.minute = root["data"]["playEndTs"]["minute"].asInt();
		}

		if(root["data"]["playEndTs"]["second"].isInt())
		{
			playEndTime.second = root["data"]["playEndTs"]["second"].asInt();
		}
	}
	WebSocketRecordPlaybackCli *oldPlayer = NULL;
	WebSocketRecordDownloadCli *oldDownload = NULL;
	bool clientFound = false;
	m_mutex.Enter();
	std::map<int, StWebClientInfo>::iterator it = m_webclientMap.find(fd);
	if(it != m_webclientMap.end()) //
	{
		clientFound = true;
		oldPlayer = it->second.pVideoRecordPlayer;
		oldDownload = it->second.pVideoRecordDownload;
		it->second.pVideoRecordPlayer = NULL;
		it->second.pVideoRecordDownload = NULL;
		it->second.isPreview = 3;
	}
	m_mutex.Leave();
	if(clientFound)
	{
		MarkClientQueueDrop(fd);
	}
	if(!clientFound)
	{
		WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_RECORD_DOWLOAD, WEB_RET_FAILURE, "Client Not Found", objData);
		return true;
	}
	RetireRecordClient(oldPlayer, oldDownload);
	g_WebSocketVideoMonitor.PopSocketFromList(fd, wsi);
	g_WebSocketVideoMonitor.SwitchToRecord();
	WebSocketRecordDownloadCli *newDownload = new WebSocketRecordDownloadCli(wsi, fd);
	if(NULL == newDownload)
	{
		WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_RECORD_DOWLOAD, WEB_RET_FAILURE, "Create Download Failed", objData);
		return true;
	}
	m_mutex.Enter();
	it = m_webclientMap.find(fd);
	if(it != m_webclientMap.end() && it->second.wsi == wsi)
	{
		it->second.pVideoRecordDownload = newDownload;
	}
	else
	{
		RetireRecordClient(NULL, newDownload);
		newDownload = NULL;
	}
	m_mutex.Leave();
	if(newDownload)
	{
		LOG_ITEM_RECORD lirDownload;
		memset(&lirDownload, 0, sizeof(lirDownload));
		lirDownload.chan = 1;
		lirDownload.type = (uchar)(iRecordType & 0xff);
		timesys2dh(&lirDownload.time, &playTime);
		g_Log.Append(LOG_DOWNLOAD, 0, &lirDownload, sizeof(LOG_ITEM_RECORD));
		newDownload->Start(playTime, playEndTime);
	}
	else
	{
		WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_RECORD_DOWLOAD, WEB_RET_FAILURE, "Client Lost", objData);
	}
	return true;
}

bool CWebSocketServerManage::WebSocket_Api_GetVideoMotionDetect(struct lws *wsi, string &reqData, string &rspData)
{
	
	Json::Reader reader;
	Json::Value root;

	if(lws_get_socket_fd(wsi) <= 0 || lws_get_socket_fd(wsi) == 0xffffffff)
	{
		trace("WebSocket_Api_GetVideoMotionDetect socket is close !!!!!\n");
		return false;
	}


	if(!_isJsonData(reqData))
	{
		trace("data not json format!!! data = %s\n", reqData.c_str());
		return false;
	}

	 if(reader.parse(reqData, root) == false)
	{
		trace("json parse error!!! data = %s\n", reqData.c_str());
		return false;
	}

	Json::Value objData, reginCoordinateList, coordinateInfo;

	CConfigMotionDetect config;
	config.update();
	CONFIG_MOTIONDETECT& cfgNew = config.getConfig(0);
	 
	MOTION_DETECT_CAPS detectCapInfo;
	memset(&detectCapInfo, 0, sizeof(MOTION_DETECT_CAPS));
	MotionDetectGetCaps(&detectCapInfo);

	printf("detectCapInfo GridLines = %d, GridRows = %d\n", detectCapInfo.GridLines, detectCapInfo.GridRows);

	int total_row = detectCapInfo.GridRows;
	int total_col = detectCapInfo.GridLines;
	for(int row = 0; row < total_row; ++row)
	{
		for(int col = 0; col < total_col; ++col)
		{
			coordinateInfo.clear();
			coordinateInfo["row"] = Json::Value(row);
			coordinateInfo["col"] = Json::Value(col);
			//coordinateInfo["row"] = Json::Value(col);
			//coordinateInfo["col"] = Json::Value(row);
			coordinateInfo["value"] = Json::Value(BitGet(col, cfgNew.mRegion[row])== 1?1:0);
			reginCoordinateList.append(coordinateInfo);
		}
	}
	objData["region"] = Json::Value(reginCoordinateList);
	objData["lines"] = Json::Value(detectCapInfo.GridLines);
	objData["rows"] = Json::Value(detectCapInfo.GridRows);
	
	
	WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_GET_CAMERA_MOTION_DETECT, WEB_RET_OK, "Get Detect Region Success", objData);
	return true;
}

bool CWebSocketServerManage::WebSocket_Api_SetVideoMotionDetect(struct lws *wsi, string &reqData, string &rspData)
{
	Json::Value objData;
	Json::Reader reader;
	
	WEBSOCKET_RET_CODE code = WEB_RET_OK;
	string msg = "Modify Success";
	
	Json::Value root;
	
	if(reader.parse(reqData, root) == false)
    {
		lwsl_err("json parse error!!! data = %s\n", reqData.c_str());
		WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_SET_CAMERA_MOTION_DETECT, WEB_RET_CMD_JSON_ERROR, "Json Error", objData);
        return false;
    }

	if(!root["data"].isObject())
	{
		WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_SET_CAMERA_MOTION_DETECT, WEB_RET_CMD_JSON_ERROR, "No Data", objData);
        return false;
	}
	
	if(!root["data"]["region"].isArray())
	{
		WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_SET_CAMERA_MOTION_DETECT, WEB_RET_FAILURE, "Region Error", objData);
		return false;
	}

	CConfigMotionDetect config;
	config.update();
	CONFIG_MOTIONDETECT& cfgNew = config.getConfig(0);
	
	MOTION_DETECT_CAPS detectCapInfo;
	memset(&detectCapInfo, 0, sizeof(MOTION_DETECT_CAPS));
	MotionDetectGetCaps(&detectCapInfo);

	uint* m_pRegion; //	
	int total_row = 0, total_col = 0;
	m_pRegion = &cfgNew.mRegion[0];
	
	int x = 0, y = 0, v = 0;
	for(uint i = 0; i < root["data"]["region"].size(); i++)
	{
		x = -1;
		y = -1;
		v = -1;
		if(root["data"]["region"][i]["row"].isInt())
		{
			x = root["data"]["region"][i]["row"].asInt();
		}

		if(root["data"]["region"][i]["col"].isInt())
		{
			y = root["data"]["region"][i]["col"].asInt();
		}

		if(root["data"]["region"][i]["value"].isInt())
		{
			v = root["data"]["region"][i]["value"].asInt();
		}

		//trace("x = %d, y = %d, v = %d, GridRows = %d, GridLines = %d\n", x, y, v, detectCapInfo.GridRows, detectCapInfo.GridLines);
		if(x >= 0 && y >= 0 && v >= 0 && x < detectCapInfo.GridRows && y < detectCapInfo.GridLines)
		{
			if(v == 1)
			{
				//m_pRegion[x] |= (v << y);
				BitSet(y, m_pRegion[x]);
			}else{
				//m_pRegion[x] &= (v << y);
				BitClr(y, m_pRegion[x]);
			}
		}
		
	}

	config.commit();
	
	WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_SET_CAMERA_MOTION_DETECT, WEB_RET_OK, "Set Detect Region Success", objData);
	return true;
}

bool CWebSocketServerManage::WebSocket_Api_SetCameraPTZCtrl(struct lws *wsi, string &reqData, string &rspData)
{
	Json::Value objData;
	Json::Reader reader;
	
	WEBSOCKET_RET_CODE code = WEB_RET_OK;
	string msg = "Success";
	
	Json::Value root;
	
	if(reader.parse(reqData, root) == false)
    {
		lwsl_err("json parse error!!! data = %s\n", reqData.c_str());
		WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_SET_CAMERA_PTZ_CTRL, WEB_RET_CMD_JSON_ERROR, "Json Error", objData);
        return false;
    }

	if(!root["data"].isObject())
	{
		WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_SET_CAMERA_PTZ_CTRL, WEB_RET_CMD_JSON_ERROR, "No Data", objData);
        return false;
	}

	int ctrl = WEB_PTZ_STOP;
	if(root["data"]["control"].isInt())
	{
		ctrl = root["data"]["control"].asInt();
	}

#ifdef SUPPORTPTZ
	enum{
		PTZ_RIGHT = 1,
		PTZ_LEFT = 2,
		PTZ_UP	 = 3,
		PTZ_DOWN = 4,
		PTZ_STOP  = 5,
	};

	switch (ctrl)
	{
		case WEB_PTZ_UP:
			///motor_cmd_set(UP, 0);
			///motor_cmd_start(UP);
			motor_set_direction(PTZ_UP, 0, 0);
			//usleep(100);
			//motor_cmd_stop(5);
			break;
		case WEB_PTZ_DOWN:
			///motor_cmd_set(DOWN, 0);
			///motor_cmd_start(DOWN);
			motor_set_direction(PTZ_DOWN, 0, 0);
			//usleep(100);
			//motor_cmd_stop(5);
			break;
		case WEB_PTZ_LEFT:
			///motor_cmd_set(LEFT, 0);
			///motor_cmd_start(LEFT);
			motor_set_direction(PTZ_LEFT, 0, 0);
			//usleep(100);
			//motor_cmd_stop(5);
			break;
		case WEB_PTZ_RIGHT:
			///motor_cmd_set(RIGHT, 0);
			///motor_cmd_start(RIGHT);
			motor_set_direction(PTZ_RIGHT, 0, 0);
			//usleep(100);
			//motor_cmd_stop(5);
			break;
		case WEB_PTZ_STOP:
			///motor_cmd_stop(5);
			motor_set_direction(PTZ_STOP, 5, 0);
			break;
		default:
			break;
	}

	WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_SET_CAMERA_PTZ_CTRL, WEB_RET_OK, "Control PTZ Success", objData);
#else
	WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_SET_CAMERA_PTZ_CTRL, WEB_RET_FAILURE, "Unsupport PTZ", objData);
#endif	
	return true;
}



bool CWebSocketServerManage::WebSocket_Binary_ImportSystemConfig(struct lws *wsi, char *buffer, int size, int flag,unsigned int totalSize,void * pContext)
{
	Json::Value objData;
	
	WEBSOCKET_RET_CODE ret = WEB_RET_OK;
	string msg = "Write Success";
	CPacket * pPack = (CPacket *)pContext;
	
	int len = pPack->GetLength();

	bool bRet = false;
	if(flag == 3 || flag == 2)
	{
		if((len + size) > CInExport::enum_configbuf_len)
		{
			ret = WEB_RET_FAILURE;
			msg = "Uploading data err.";

		}
		else
		{
			memcpy_s(pPack->GetBuffer()+ len,size, buffer, size);
			len +=size;
			pPack->SetLength(len);
			//int iInExportRet = CInExport::instance()->InportConfig(CInExport::InExportFileLocal, pPack, len);
			
			// if(bRet)
			// {
			// 	ret = WEB_RET_CMD_OK_REBOOT;
			// 	msg = "Update Config Success, Device Will Restart!!!";
			// }
			// else
			// {
			// 	ret = WEB_RET_FAILURE;
			// 	msg = "Update Config File Failure!!!";
			// }
			ret = WEB_RET_CMD_OK_REBOOT;
			msg = "Update Config Success, Device Will Restart!!!";
			
		}
		

	}
	else
	{
		if((len + size) > CInExport::enum_configbuf_len)
		{
			ret = WEB_RET_FAILURE;
			msg = "Uploading data err.";

		}
		else
		{
			memcpy_s(pPack->GetBuffer()+ len,size, buffer, size);
			ret = WEB_RET_CMD_UPLOADING;
			msg = "Uploading....";
			len += size;
			pPack->SetLength(len);
		}
		
		
	}

	objData["size"] = Json::Value(len);
	objData["totleSize"] = Json::Value(totalSize);

	WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_IMPORT_SYS_CONFIG_PROGRESS, ret, msg, objData);

	return true;
}

bool CWebSocketServerManage::WebSocket_Api_Export_Cfg(struct lws *wsi, string &reqData, string &rspData)
{
	Json::Value objData;
	Json::Value root;
	Json::Reader reader;
	int iRetLen = 0;
	CPacket *pPacket = g_PacketManager.GetPacket(CInExport::enum_configbuf_len);    
    if (NULL == pPacket)
    {
        errorf("CVNConfig::ExportCfg pPacket == NULL.\n");
		WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_EXPORT_SYS_CONFIG_PACK, WEB_RET_FAILURE, "malloc err", objData);
    }
	else
	{ 
		if ((iRetLen = CInExport::instance()->ExportConfig(CInExport::InExportFileLocal, pPacket)) <= 0)
		{
			errorf("CVNConfig::ExportCfg Export %d Config error.\n", CInExport::InExportFileLocal);
			
			WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_EXPORT_SYS_CONFIG_PACK, WEB_RET_FAILURE, "config export err", objData);
		} 
		else
		{
			objData["fileSize"] = iRetLen;
			WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_EXPORT_SYS_CONFIG_PACK, WEB_RET_OK, "Preper send mesg", objData);
			LWSL_SendBinaryMessage(wsi,pPacket->GetBuffer(),iRetLen);	
		}
		pPacket->Release();
	}
	
	return true;

}
bool CWebSocketServerManage::WebSocket_Api_Import_Cfg(struct lws *wsi, string &reqData, string &rspData)
{
	Json::Value objData;
	Json::Value root;
	Json::Reader reader;
	int cfgSize = 0;
	
	if(reader.parse(reqData, root) == false)
    {
		lwsl_err("json parse error!!! data = %s\n", reqData.c_str());
		WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_IMPORT_SYS_CONFIG, WEB_RET_CMD_JSON_ERROR, "Json Error", objData);
        return false;
    }

	if(!root["data"].isObject())
	{
		WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_IMPORT_SYS_CONFIG, WEB_RET_CMD_JSON_ERROR, "No Data", objData);
        return false;
	}
	if(root["data"]["fileSize"].isUInt())
	{
		cfgSize = root["data"]["fileSize"].asUInt();
	}
	else if(root["data"]["fileSize"].isInt())
	{
		cfgSize = root["data"]["fileSize"].asInt();
	}
	else
	{
		
		WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_IMPORT_SYS_CONFIG, WEB_RET_CMD_JSON_ERROR, "no file size", objData);
        return false;
	}

	if(cfgSize >CInExport::enum_configbuf_len )
	{
		WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_IMPORT_SYS_CONFIG, WEB_RET_FAILURE, "file is too big ,max: 64k.", objData);
        return false;

	}
	CPacket *pPacket = g_PacketManager.GetPacket(CInExport::enum_configbuf_len); 
	if(!pPacket)
	{
		WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_IMPORT_SYS_CONFIG, WEB_RET_FAILURE, "malloc failed.", objData);
        return false;
	}


	
	//
	m_mutex.Enter();
	StWebClientInfo *pStWebClientInfo;
	std::map<int, StWebClientInfo>::iterator it;
	
	it = m_webclientMap.begin();
	it = m_webclientMap.find(lws_get_socket_fd(wsi));
	if(it != m_webclientMap.end())//
	{
		pStWebClientInfo = &(it->second);	
		pStWebClientInfo->stFileTransmitInfo.bTransmitBinary = true;
		pStWebClientInfo->stFileTransmitInfo.iFileType = 0; 
		pStWebClientInfo->stFileTransmitInfo.allRcvSize = cfgSize;
		if(pStWebClientInfo->stFileTransmitInfo.pContext)
		{
			CPacket *pPacketOld = (CPacket *)pStWebClientInfo->stFileTransmitInfo.pContext;
			pPacketOld->Release();	
		}
		pStWebClientInfo->stFileTransmitInfo.pContext = pPacket;
	}
	m_mutex.Leave();

	WEBSOCKET_RET_CODE ret = WEB_RET_OK;;
	string msg  = "Wait for cfg data!";
	WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_IMPORT_SYS_CONFIG, ret, msg, objData);	
	return true;
}

bool CWebSocketServerManage::WebSocket_Api_RemoteUpgrade(struct lws *wsi, string &reqData, string &rspData)
{
	Json::Value objData;	
	Json::Value root;
	Json::Reader reader;
	if(reader.parse(reqData, root) == false)
    {
		lwsl_err("json parse error!!! data = %s\n", reqData.c_str());
		WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_SET_CAMERA_PTZ_CTRL, WEB_RET_CMD_JSON_ERROR, "Json Error", objData);
        return false;
    }

	if(!root["data"].isObject())
	{
		WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_SET_CAMERA_PTZ_CTRL, WEB_RET_CMD_JSON_ERROR, "No Data", objData);
        return false;
	}

	WEBSOCKET_RET_CODE ret = WEB_RET_OK;
	string msg = "Recive Cmd Success";
	
	string filename = "", md5Str = "";
	if(root["data"]["filename"].isString())
	{
		filename = root["data"]["filename"].asString();
	}

	int size = -1;
	if(root["data"]["size"].isInt())
	{
		size = root["data"]["size"].asInt();
	}

	
	if(root["data"]["md5"].isString())
	{
		md5Str = root["data"]["md5"].asString();
	}

	if(!filename.empty() && size > 0)
	{
		//
		m_mutex.Enter();
		StWebClientInfo *pStWebClientInfo;
		std::map<int, StWebClientInfo>::iterator it;
		
		it = m_webclientMap.begin();
		it = m_webclientMap.find(lws_get_socket_fd(wsi));
		if(it != m_webclientMap.end())//
		{
			pStWebClientInfo = &(it->second);	
			pStWebClientInfo->stFileTransmitInfo.bTransmitBinary = true;
			snprintf(pStWebClientInfo->stFileTransmitInfo.cFilename, 128, "%s", filename.c_str());
			pStWebClientInfo->stFileTransmitInfo.iFileType = 2;  //IPC
		}
		m_mutex.Leave();
		
	}else{
		ret = WEB_RET_FAILURE;
		msg = "Filename Or Size Error!";
	}


	WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_REMOTE_UPGRADE, ret, msg, objData);	
	return true;
}


int CWebSocketServerManage::LWSL_SendTextMessage(int cmd, struct lws *wsi, const char *data, int size)
{
	if(data == NULL || size <= 0)
	{
		return -1;
	}

	if(lws_get_socket_fd(wsi) == 0xffffffff || lws_get_socket_fd(wsi) == 0)
	{
		lwsl_err("LWSL_SendTextMessage ERROR not find ws[%x] socket\n", lws_get_socket_fd(wsi));
		return -1;
	}

	int ret = 0;

	char *pData = NULL;

	int len = LWS_PRE + size;  //:bufferLWS_PRElwsl
		
	pData = (char *)malloc(len+1);
	if(NULL == pData)
	{
		return -1;
	}
		
	memset(pData, 0x0, len);

	memcpy_s(pData+LWS_PRE,size, data, size);
	pData[len] = '\0';
		
	/* notice we allowed for LWS_PRE in the payload already */
	ret= lws_write(wsi, ((unsigned char *)pData) + LWS_PRE, size, LWS_WRITE_TEXT);

	if(ret < 0)
	{
		lwsl_err("ERROR %d writing to ws socket[%d], ret = %d\n", size, lws_get_socket_fd(wsi), ret);
		const char * caller = "localhost";
		lws_close_free_wsi(wsi, LWS_CLOSE_STATUS_UNACCEPTABLE_OPCODE, caller);
	}

	if(pData)
	{
		free(pData);
	}
	return 0;
}

int CWebSocketServerManage::LWSL_SendBinaryMessage(struct lws *wsi, unsigned char *data, int size)
{
	int ret = 0;
	if(data == NULL || size <= 0)
	{
		return -1; 
	}

	// int fd = lws_get_socket_fd(wsi);
    // if(fd <= 0 || fd == 0xffffffff) 
    // {
    //     lwsl_err("LWSL_SendBinaryMessage ERROR not find ws[%x] socket\n", fd);
    //     return -2;
    // }	

	//long long remain = -1;
	int len = LWS_PRE + size;  //:bufferLWS_PRElwsl
	unsigned char *pData = (unsigned char *)malloc(len);
	if(NULL == pData)
	{
		ret = -1;
		goto Exit;
	}
	memset(pData, 0x0, len);

	memcpy_s(pData+LWS_PRE,size, data, size);

	if(lws_get_socket_fd(wsi) == 0xffffffff || lws_get_socket_fd(wsi) == 0)
	{
		lwsl_err("LWSL_SendBinaryMessage ERROR not find ws[%x] socket\n", lws_get_socket_fd(wsi));
		ret = -2;
		goto Exit;
	}
	
	if(1 == lws_send_pipe_choked(wsi))
	{
		//printf("lws_send_pipe_choked is 1\n");
		ret = -3;
		goto Exit;
	}

	
	/* notice we allowed for LWS_PRE in the payload already */
	ret= lws_write(wsi, pData + LWS_PRE, size, LWS_WRITE_BINARY);
	//printf("lws_write  ret = %d, size = %d\n", ret, size);
	if (ret < size) 
	{
		//lwsl_err("ERROR %d writing to ws[%x] socket\n", size, lws_get_socket_fd(wsi));
		ret = -1;
		goto Exit;
	}

Exit:
	if(pData)
	{
		free(pData);
	}
	return ret;
}
bool CWebSocketServerManage::HasActiveAudioTalk()
{
	bool active = false;
	m_mutex.Enter();
	for(std::map<int, StWebClientInfo>::iterator it = m_webclientMap.begin(); it != m_webclientMap.end(); ++it)
	{
		if(it->second.isPreview == 4 || it->second.stFileTransmitInfo.iFileType == 3)
		{
			active = true;
			break;
		}
	}
	m_mutex.Leave();
	return active;
}

bool WebSocketHasActiveAudioTalk(void)
{
	return g_CWebSocketServerManage.HasActiveAudioTalk();
}

int CWebSocketServerManage::LocateClientFd(struct lws *wsi)
{
	if(wsi == NULL)
		return -1;

	int fd = lws_get_socket_fd(wsi);
	m_mutex.Enter();
	if(fd > 0 && fd != (int)0xffffffff)
	{
		std::map<int, StWebClientInfo>::iterator it = m_webclientMap.find(fd);
		if(it != m_webclientMap.end() && it->second.wsi == wsi)
		{
			m_mutex.Leave();
			return fd;
		}
	}
	fd = -1;
	for(std::map<int, StWebClientInfo>::iterator it = m_webclientMap.begin(); it != m_webclientMap.end(); ++it)
	{
		if(it->second.wsi == wsi)
		{
			fd = it->first;
			break;
		}
	}
	m_mutex.Leave();
	return fd;
}

void CWebSocketServerManage::RollbackAudioTalkMark(int fd, struct lws *wsi, int prevPreview, int prevFileType, bool prevBinary, unsigned short prevAudioType)
{
	m_mutex.Enter();
	std::map<int, StWebClientInfo>::iterator it = m_webclientMap.find(fd);
	if(it != m_webclientMap.end() && it->second.wsi == wsi
		&& (it->second.isPreview == 4 || it->second.stFileTransmitInfo.iFileType == 3))
	{
		it->second.isPreview = prevPreview;
		it->second.stFileTransmitInfo.iFileType = prevFileType;
		it->second.stFileTransmitInfo.bTransmitBinary = prevBinary;
		it->second.stFileTransmitInfo.audioType = prevAudioType;
	}
	m_mutex.Leave();
}

int CWebSocketServerManage::FindSocketFdByWsi(struct lws *wsi)
{
	int fd = -1;
	m_mutex.Enter();
	for(std::map<int, StWebClientInfo>::iterator it = m_webclientMap.begin(); it != m_webclientMap.end(); ++it)
	{
		if(it->second.wsi == wsi)
		{
			fd = it->first;
			break;
		}
	}
	m_mutex.Leave();
	return fd;
}
int CWebSocketServerManage::FindAudioPlaySocket(int ignoreFd)
{
	int fd = -1;
	m_mutex.Enter();
	for(std::map<int, StWebClientInfo>::iterator it = m_webclientMap.begin(); it != m_webclientMap.end(); ++it)
	{
		if(it->second.isPreview == 4 && it->first != ignoreFd)
		{
			fd = it->first;
			break;
		}
	}
	m_mutex.Leave();
	return fd;
}

bool CWebSocketServerManage::QueueBinaryMessage(int socket_fd, unsigned char *data, int size, bool drop_on_overflow)
{
	if(data == NULL || size <= 0)
	{
		return false;
	}
	struct msg amsg;
	memset(&amsg, 0, sizeof(amsg));
	int len = LWS_PRE + size;
	amsg.payload = malloc(len);
	if(!amsg.payload)
	{
		return false;
	}
	memset(amsg.payload, 0, len);
	memcpy_s(((unsigned char *)amsg.payload) + LWS_PRE, size, data, size);
	amsg.len = size;
	amsg.binary = 1;
	amsg.first = 1;
	amsg.final = 1;
	struct lws_context *ctx = NULL;
	int n = 0;
	bool queue_overflow = false;
	bool has_ring = false;
	bool hard_overflow = false; /*  */
	m_mutex.Enter();
	std::map<int, StWebClientInfo>::iterator it = m_webclientMap.find(socket_fd);
	if(it != m_webclientMap.end() && it->second.ring)
	{
		it->second.write_pending = true;
		ctx = it->second.context;
		m_ringMutex.Enter();
		struct lws_ring *ring = it->second.ring;
		unsigned int waiting = (unsigned int)lws_ring_get_count_waiting_elements(ring, NULL);
		unsigned int free_n = (unsigned int)lws_ring_get_count_free_elements(ring);
		if (waiting >= MAX_CLIENT_QUEUE_MSGS || free_n < 1)
		{
			queue_overflow = true;
			hard_overflow = true;
		}
		else if ((it->second.queued_bytes + (unsigned int)size) > MAX_CLIENT_QUEUE_BYTES)
		{
			queue_overflow = true;
			hard_overflow = false;
		}
		else
		{
			n = lws_ring_insert(ring, &amsg, 1);
			if(n == 1)
			{
				it->second.queued_bytes += (unsigned int)size;
			}
		}
		m_ringMutex.Leave();
		has_ring = true;
	}
	m_mutex.Leave();
	if(!has_ring)
	{
		free(amsg.payload);
		g_WebSocketVideoMonitor.PopSocketFromList(socket_fd, NULL);
		return false;
	}
	if(queue_overflow)
	{
		free(amsg.payload);
		if(drop_on_overflow && hard_overflow)
		{
			MarkClientQueueDrop(socket_fd);
		}
		return false;
	}
	if(n != 1)
	{
		free(amsg.payload);
		g_WebSocketVideoMonitor.PopSocketFromList(socket_fd, NULL);
		return false;
	}
	if(ctx)
	{
		SetWritablePumpPending(ctx);
		lws_cancel_service(ctx);
	}
	return true;
}
bool CWebSocketServerManage::GetClientQueueDepth(int socket_fd, unsigned int *waiting_msgs, unsigned int *queued_bytes)
{
	if(waiting_msgs)
	{
		*waiting_msgs = 0;
	}
	if(queued_bytes)
	{
		*queued_bytes = 0;
	}
	bool found = false;
	struct lws_context *kick_ctx = NULL;
	m_mutex.Enter();
	std::map<int, StWebClientInfo>::iterator it = m_webclientMap.find(socket_fd);
	if(it != m_webclientMap.end() && it->second.ring)
	{
		found = true;
		if(queued_bytes)
		{
			*queued_bytes = it->second.queued_bytes;
		}
		{
			m_ringMutex.Enter();
			unsigned int waiting = (unsigned int)lws_ring_get_count_waiting_elements(it->second.ring, NULL);
			m_ringMutex.Leave();
			if(waiting_msgs)
			{
				*waiting_msgs = waiting;
			}
			/* [B011] Only the download/drain wait loops poll the queue depth. The writable callback clears write_pending
			 * after it saw an empty ring, which can overwrite a flag a producer set in between (more likely under heavy
			 * CPU/DDR load). The ring then holds messages nobody asks lws to write, the producer waits for it to drain
			 * and the download stalls until the browser gives up (30s idle) with a truncated file. Re-arm the writer. */
			if(waiting > 0)
			{
				it->second.write_pending = true;
				kick_ctx = it->second.context;
			}
		}
	}
	m_mutex.Leave();
	if(kick_ctx)
	{
		SetWritablePumpPending(kick_ctx);
		lws_cancel_service(kick_ctx);
	}
	return found;
}

bool CWebSocketServerManage::WaitClientSendQueueSpace(int socket_fd,
	unsigned int high_msgs, unsigned int high_bytes,
	unsigned int low_msgs, unsigned int low_bytes,
	int *exit_flag)
{
	bool over_high = false;
	while(exit_flag == NULL || *exit_flag == 0)
	{
		unsigned int msgs = 0;
		unsigned int bytes = 0;
		if(!GetClientQueueDepth(socket_fd, &msgs, &bytes))
		{
			return false;
		}
		if(!over_high)
		{
			if(msgs < high_msgs && bytes < high_bytes)
			{
				return true;
			}
			over_high = true;
		}
		else if(msgs <= low_msgs && bytes <= low_bytes)
		{
			return true;
		}
		SystemMsSleep(20);
	}
	return false;
}
bool CWebSocketServerManage::QueueTextMessage(int socket_fd, const char *data, int size)
{
	if(data == NULL || size <= 0)
	{
		return false;
	}
	struct msg amsg;
	memset(&amsg, 0, sizeof(amsg));
	int len = LWS_PRE + size;
	amsg.payload = malloc(len);
	if(!amsg.payload)
	{
		return false;
	}
	memset(amsg.payload, 0, len);
	memcpy_s(((unsigned char *)amsg.payload) + LWS_PRE, size, data, size);
	amsg.len = size;
	amsg.binary = 0;
	amsg.first = 1;
	amsg.final = 1;
	struct lws_context *ctx = NULL;
	int n = 0;
	bool queue_overflow = false;
	bool has_ring = false;
	m_mutex.Enter();
	std::map<int, StWebClientInfo>::iterator it = m_webclientMap.find(socket_fd);
	if(it != m_webclientMap.end() && it->second.ring)
	{
		it->second.write_pending = true;
		ctx = it->second.context;
		m_ringMutex.Enter();
		struct lws_ring *ring = it->second.ring;
		unsigned int waiting = (unsigned int)lws_ring_get_count_waiting_elements(ring, NULL);
		unsigned int free_n = (unsigned int)lws_ring_get_count_free_elements(ring);
		if (waiting >= MAX_CLIENT_QUEUE_MSGS || free_n < 1
			|| (it->second.queued_bytes + (unsigned int)size) > MAX_CLIENT_QUEUE_BYTES)
		{
			queue_overflow = true;
		}
		else
		{
			n = (int)lws_ring_insert(ring, &amsg, 1);
			if(n == 1)
			{
				it->second.queued_bytes += (unsigned int)size;
			}
		}
		m_ringMutex.Leave();
		has_ring = true;
	}
	m_mutex.Leave();
	if(!has_ring)
	{
		free(amsg.payload);
		g_WebSocketVideoMonitor.PopSocketFromList(socket_fd, NULL);
		return false;
	}
	if(queue_overflow)
	{
		free(amsg.payload);
		/*  6820  */
		return false;
	}
	if(n != 1)
	{
		free(amsg.payload);
		return false;
	}
	if(ctx)
	{
		SetWritablePumpPending(ctx);
		lws_cancel_service(ctx);
	}
	return true;
}
void CWebSocketServerManage::PumpWritable(struct lws_context *ctx)
{
	m_mutex.Enter();
	for(std::map<int, StWebClientInfo>::iterator it = m_webclientMap.begin(); it != m_webclientMap.end(); ++it)
	{
		StWebClientInfo &cli = it->second;
		if(cli.write_pending && cli.wsi && cli.ring)
		{
			if(cli.context != ctx)
				continue;
			lws_callback_on_writable(cli.wsi);
		}
	}
	m_mutex.Leave();
}
void CWebSocketServerManage::SetWritablePumpPending(struct lws_context *ctx)
{
	if(!ctx)
	{
		return;
	}
	if(ctx == m_ws_context)
	{
		m_wsPumpPending = true;
	}
	else
	{
		m_wssPumpPending = true;
	}
}
bool CWebSocketServerManage::ReadWritablePumpPending(struct lws_context *ctx)
{
	if(!ctx)
	{
		return false;
	}
	if(ctx == m_ws_context)
	{
		bool pending = m_wsPumpPending;
		m_wsPumpPending = false;
		return pending;
	}
	bool pending = m_wssPumpPending;
	m_wssPumpPending = false;
	return pending;
}
void CWebSocketServerManage::MarkClientQueueDrop(int socket_fd)
{
	struct lws_context *ctx = NULL;
	m_mutex.Enter();
	std::map<int, StWebClientInfo>::iterator it = m_webclientMap.find(socket_fd);
	if(it != m_webclientMap.end())
	{
		it->second.drop_pending = true;
		it->second.write_pending = true;
		ctx = it->second.context;
	}
	m_mutex.Leave();
	if(ctx)
	{
		SetWritablePumpPending(ctx);
		lws_cancel_service(ctx);
	}
}
bool CWebSocketServerManage::_isJsonData(string &data)
{
    if (data[0] != '{')
        return false;

    int num = 1;
    for (unsigned int i=1; i < data.length(); ++i)
    {
        if (data[i] == '{')
        {
            ++num;
        }
        else if (data[i] == '}')
        {
            --num;
        }

        if (num == 0)
        {
            return true;
        }
    }

    return false;
}

StOverlayRect CWebSocketServerManage::_getCameraOverlayDevToWebMappingRange(StOverlayRect rect, bool isTimeSet, int sStringLen)
{
	int webStringWith = 0, webStringHight = 0;

	//web
	if(isTimeSet)
	{
		webStringWith = 150;
		webStringHight = 50;
	}else{
		webStringWith = sStringLen * 8;
		webStringHight = 40;
	}
	
	StOverlayRect tmp;
	if(rect.x <= 0) rect.x = 0;
	if(rect.y <= 0)	rect.y = 0;
	if(rect.w <= 0)	rect.w = 0;
	if(rect.h <= 0)	rect.h = 0;
	if(rect.x >= 8192)	rect.x = 8192;
	if(rect.y >= 8192)	rect.y = 8192;
	if(rect.w >= 8192)	rect.w = 8192;
	if(rect.h >= 8192)	rect.h = 8192;
	
	printf("DevToWeb rect.x = %d, rect.y = %d, rect.w = %d, rect.h = %d\n", rect.x, rect.y, rect.w, rect.h );

	float maxWith = 0, maxHeight = 0;
	if(isTimeSet)
	{
		maxWith = 8192.0;
		maxHeight = 8192.0;
	}else{
		maxWith = 8192.0;
		maxHeight = 8192.0;
	}

	if(rect.x == maxWith)
		tmp.x = 450;
	else
		tmp.x = (rect.x*450)/maxWith;

	if(rect.y == maxHeight)
		tmp.y = 253;
	else
		tmp.y = (rect.y*253)/maxHeight;

	if(rect.w > 7900)
	{
		tmp.w = 450;
		tmp.x = tmp.w - webStringWith;
	}
	else
		tmp.w = (rect.w*450)/maxWith;

	if(rect.h > 8000 && rect.y > 8000)
	{
		tmp.h = 253;
		tmp.y = tmp.h - webStringHight; 
	}
	else
		tmp.h = (rect.h*253)/maxHeight;
	
	printf("DevToWeb tmp.x = %d, tmp.y = %d, tmp.w = %d, tmp.h = %d\n", tmp.x, tmp.y, tmp.w, tmp.h);

	return tmp;

}

StOverlayRect CWebSocketServerManage::_getCameraOverlayWebToDevMappingRange(StOverlayRect rect, bool isTimeSet, int sStringLen)
{
	int webStringWith = 0, webStringHight = 0;
	//
	if(isTimeSet)
	{
		webStringWith = 150;
		webStringHight = 50;
	}else{
		webStringWith = sStringLen * 8;
		webStringHight = 40;
	}
	
	StOverlayRect tmp;
	if(rect.x <= 0) rect.x = 0;
	if(rect.y <= 0)	rect.y = 0;
	if(rect.w <= 0)	rect.w = 0;
	if(rect.h <= 0)	rect.h = 0;
	if(rect.x >= 440)	rect.x = 450;
	if(rect.y >= 248)	rect.y = 253;
	if(rect.w >= 440)	rect.w = 450;
	if(rect.h >= 248)	rect.h = 253;

	float maxWith = 0, maxHeight = 0;
	if(isTimeSet)
	{
		maxWith = 8192.0;
		maxHeight = 8192.0;
	}else{
		maxWith = 8192.0;
		maxHeight = 8192.0;
	}
	
	int x_diff = (maxWith/450.0), y_diff = (maxHeight/253.0);
	printf("x_diff = %d, y_diff = %d\n", x_diff, y_diff);
	
	printf("WebToDev rect.x = %d, rect.y = %d, rect.w = %d, rect.h = %d\n", rect.x, rect.y, rect.w, rect.h);

	if(rect.x == 450) 
	{
		tmp.x = maxWith;
	}
	else 
		tmp.x = rect.x * x_diff; 	

	if(rect.w == 450)
	{
		tmp.w = maxWith;
		tmp.x = tmp.w - webStringWith;
	}
	else{
		//tmp.w = rect.w * x_diff;
		tmp.w = rect.w + webStringWith;
	}
	
	if(rect.y == 253)
		tmp.y = maxHeight;
	else
	{
		tmp.y = rect.y * y_diff;
		printf("liuxq  tmp.y = %d \n", tmp.y);
		if(tmp.y > 3000 && tmp.y < 5000)
		{
			tmp.y += 300;
		}
		else if(tmp.y > 5000 && tmp.y < 7000)
		{
			tmp.y += 600;
		}
	}

	if(rect.h == 253)
	{
		tmp.h = maxHeight;
		tmp.y = tmp.h - webStringHight;
	}
	else
	{
		tmp.h  = rect.h * y_diff;
	}
		
	printf("WebToDev tmp.x = %d, tmp.y = %d, tmp.w = %d, tmp.h = %d\n", tmp.x, tmp.y, tmp.w, tmp.h);

	return tmp;
}


bool CWebSocketServerManage::WebSocket_Binary_UpgradeIPCSystem(struct lws *wsi, char *buffer, int size, int flag, const string &filename)
{
	Json::Value objData;
	
	WEBSOCKET_RET_CODE ret = WEB_RET_OK;
	string msg = "Write Success";
	
	if(filename.empty())
	{
		ret = WEB_RET_FAILURE;
		msg = "Filename Empty!!!";
		trace("No Filename!!!!\n");
		WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_REMOTE_UPGRADE_PROGRESS, ret, msg, objData);
		return false;
	}
	
	string path = "/var/" + filename;
	//string path = "/mnt/mtd/Log/" + filename;  //
	bool rlt = true;
	FILE *fp = NULL;
	
	if(flag == 0 || flag == 3) //
	{
		//
		fp = fopen(path.c_str(), "w+");
	}else if(flag == 1 || flag == 2)
	{
		fp = fopen(path.c_str(), "a+");
	}

	if(NULL == fp)
	{
		trace("fopen %s failure!!!\n", path.c_str());
		return false;
	}

	int writeRet = fwrite((void*)buffer, 1, size, fp);
	if(writeRet != size)
	{
		rlt = false;
		trace("WebSocket_Binary_UpgradeIPCSystem fwrite error!, size = %d, ret = %d\n", size, writeRet);
	}

	if(fp)
	{
		fclose(fp);
	}
		
	if(!rlt)
	{
		ret = WEB_RET_FAILURE;
		msg = "Write Upgrade File Error!!!";
	}

	int  bRet = 1;
	if(flag == 3 || flag == 2)
	{
		//
		bRet = UpgradeSystem(path);
		if(bRet == 1)
		{
			ret = WEB_RET_CMD_OK_REBOOT;
			msg = "Upgrade Success, Device Will Restart!!!";
		}else if(bRet == -1)
		{
			remove(path.c_str());
			ret = WEB_RET_CMD_UPGRADE_INVALID;
			msg = "Upgrade Check Invalid!!!";
		}
		else 
		{
			remove(path.c_str());
			ret = WEB_RET_CMD_UPGRADE_FAILURE;
			msg = "Upgrade Failure!!!";
		}
	}else if(!rlt){
		remove(path.c_str());
	}else{
		ret = WEB_RET_CMD_UPLOADING;
		msg = "Uploading....";
	}

	objData["size"] = Json::Value(writeRet);


	WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_REMOTE_UPGRADE_PROGRESS, ret, msg, objData);
	
	return true;
}


int CWebSocketServerManage::UpgradeSystem(string &filepath)
{
	if(access(filepath.c_str(), F_OK) != 0)
	{
		trace("%s not exist!!!", filepath.c_str());
		return -2;
	}

	trace("Upgrade FileName:%s\n", filepath.c_str());

	CPacket *packet;
	const int bufSize = 32*1024;
	CFile file;
	bool headValid = false;
	packet = g_PacketManager.GetPacket(bufSize);

	//
	if (packet && file.Open(filepath.c_str(), CFile::modeRead))
	{
		int nReaded = 0;
		nReaded = file.Read(packet->GetBuffer(), bufSize);
		file.Close();
		if (nReaded > 0)
		{
			headValid = CUpgrader::instance()->CheckUpgradeHeade((char*)packet->GetBuffer(), nReaded);
			{
				#define SEND_PIPE_PATH "/var/Cloud/daemonfifo"
				char szCmd[32];
				snprintf(szCmd,sizeof(szCmd)-1, "mkdir -p %s", "/var/Cloud");
				system(szCmd);
				unlink( SEND_PIPE_PATH );
				int ret = mkfifo(SEND_PIPE_PATH,0777);
				if(ret != 0)
				{
					printf("mkfifo failed ...\n");
					goto err;
				}
				if (access(SEND_PIPE_PATH, F_OK) == -1)
					goto err;
				printf("%s,%d\n",__func__,__LINE__);
				
				FILE *pfd = fopen(filepath.c_str(), "rb");
				if(NULL == pfd)
					goto err;
				
				fseek(pfd, 0, SEEK_END);
				long local_file_size = ftell(pfd); 
				fseek(pfd, 0, SEEK_SET);
				fclose(pfd);
												
				int fd = open(SEND_PIPE_PATH, O_WRONLY );
				if(fd < 0)
				{
					printf("AppUpgradeInfo: open fifo error, ignore\n");
					goto err;
				}
				printf("%s,%d\n",__func__,__LINE__);
				UpgraderMsg *Sendmsg =(UpgraderMsg *)malloc(sizeof(UpgraderMsg));
				if(Sendmsg==NULL)
				{
					close(fd);
					goto err;
				}
				
				Sendmsg->cmd=1;
				Sendmsg->isHead=1;//
				Sendmsg->fileLen=local_file_size;
				snprintf(Sendmsg->filename,sizeof(Sendmsg->filename)-1,"%s",filepath.c_str());
				printf("filename=%s,%s,%d\n",Sendmsg->filename,__func__,__LINE__);
				write(fd,(void*)Sendmsg,sizeof(UpgraderMsg));
				free(Sendmsg);
				Sendmsg=NULL;
				close(fd);
			}
		}
	}
err:
	if (packet)
	{
		packet->Release();
	}
	if(headValid == 0)
			return -1;
		else
			return 0;

	return 1;
}

int CWebSocketServerManage::PutAuidoOutData(int socket_fd, const unsigned char *buf, unsigned int len, unsigned short codec_id)
{
#if 0
	QLOG_INFO("pFrameInfo->codec_id = %d\n", pFrameInfo->codec_id);

	FILE *fp = fopen("/mnt/mtd/Log/audio.pcm", "a");
	if(fp)
	{
		fwrite((buf), 1, (size_t)len, fp);
		fclose(fp);
	}

	return 0;
#endif	

	const unsigned int kMaxTalkBinaryChunk = 4096;
	int format = AUDIO_FORMAT_G711a;
	uchar audioHeader = 0x0E;

	if(socket_fd < 0 || buf == NULL || len == 0)
	{
		return -1;
	}

	if(len > kMaxTalkBinaryChunk)
	{
		trace("talk audio chunk too large, fd:%d len:%u\n", socket_fd, len);
		return -1;
	}

	if(codec_id == AUDIO_FORMAT_PCM8K)
	{
		audioHeader = 0x15;
		format = AUDIO_FORMAT_PCM8K;
	}
	else if(codec_id == AUDIO_FORMAT_G711a)
	{
		audioHeader = 0x0E;
		format = AUDIO_FORMAT_G711a;
	}
	else if(codec_id == AUDIO_FORMAT_G711u)
	{
		audioHeader = 0x0a;
		format = AUDIO_FORMAT_G711u;
	}
	else if(codec_id == AUDIO_FORMAT_AACLC16K)
	{
		audioHeader = 0x11;
		format = AUDIO_FORMAT_AACLC16K;
	}
	else
	{
		trace("unsupported talk audio codec:%d\n", codec_id);
		return -1;
	}

	uchar VoiceBuf[kMaxTalkBinaryChunk + 8] = {0};

	VoiceBuf[0]=0x00;
	VoiceBuf[1]=0x00;
	VoiceBuf[2]=0x01;
	VoiceBuf[3]=0xF0;
	VoiceBuf[4]=audioHeader;
	VoiceBuf[5]=0x02;
	memcpy(VoiceBuf + 8, buf, len);

	int iRet = g_AudioManager.PlayVoice(VoiceBuf, len + 8, AUDIO_TALK_TYPE, format);
	if (-1 == iRet)
	{
		trace("Play voice error\n");
	}
	else if (-2 == iRet)
	{
		usleep(1000*500);
		iRet = g_AudioManager.PlayVoice(VoiceBuf, len + 8, AUDIO_TALK_TYPE, format);
	}

	return 0;
}

/*********************************************************************************************************************/
PATTERN_SINGLETON_IMPLEMENT(WebSocketVideoMonitor);
WebSocketVideoMonitor::WebSocketVideoMonitor():CThread("WebSocketVideoMonitor", 20, g_nLogicNum)
{
	m_ptkBufMain.Reset(true);
	m_ptkBufSub.Reset(true);
	m_ptkBufAudio.Reset(true);
	m_ptkBufAudioTmp.Reset(true);

	m_streamType = CHL_MAIN_T;
	m_MainPts = 0;
	m_SubPts = 0;
	m_AudioPts = 0;
	m_packet_count = 0;

	m_bMainStreamStart = false;
	m_bSubStreamStart = false;
	
	m_cCfgEncode.update();
	m_cCfgEncode.attach(this, ((TCONFIG_PROC)&WebSocketVideoMonitor::onConfigEncode));
	CONFIG_ENCODE& ConfigEncode = m_cCfgEncode.getConfig(0);
	m_MainFps = ConfigEncode.dstMainFmt[0].vfFormat.nFPS;
	m_MainAudio = ConfigEncode.dstMainFmt[0].bAudioEnable;
	m_SubFps = ConfigEncode.dstExtraFmt[0].vfFormat.nFPS;
	m_SubAudio = ConfigEncode.dstExtraFmt[0].bAudioEnable;

	m_encodeType = CAPTURE_COMP_H265;
	m_useH265Fmp4 = false;
	m_useH264Fmp4 = false;
	m_useHsdkPriProto = false;
	m_hsdkPriVideoEncodeType = 1;
	m_videoPtsMs = 0;
#ifdef USE_FAAC_ENCODER
	m_WebAudioSrcType = -1;
	m_WebAudioFaacHandle = NULL;
	m_WebAudioFaacInSamples = 0;
	m_WebAudioFaacMaxOutBytes = 0;
	m_WebAudioFaacBuff = NULL;
	m_WebAudioFaacBuffLen = 0;
	m_WebAudioPcmInBuff = NULL;
	m_WebAudioPcmInBuffLen = 0;
	m_WebAudioPcm16kBuff = NULL;
	m_WebAudioPcm16kBuffLen = 0;
	m_WebAudioAacFifoBuff = NULL;
	m_WebAudioAacFifoBuffLen = 0;
	m_WebAudioAacFifoSampleCount = 0;
	m_WebAudioG726NibbleOrder = 0;
	m_WebAudioG726DecoderState = NULL;
#endif
}

WebSocketVideoMonitor::~WebSocketVideoMonitor()
{
	printf("free  ~WebSocketVideoMonitor \n");	
	DestroyThread();
#ifdef USE_FAAC_ENCODER
	ResetAudioAacTranscoder(true);
#endif
}

void WebSocketVideoMonitor::UpdateQueuePolicy(int preferLowLatency, const string &codec, const string &resolution, const string &codecHint)
{
	(void)preferLowLatency;
	(void)resolution;

	bool isHevc = (codec.find("hevc") != string::npos) || (codec.find("HEVC") != string::npos) ||
		(codec.find("h265") != string::npos) || (codec.find("H265") != string::npos);
	bool isH264 = (codec.find("h264") != string::npos) || (codec.find("H264") != string::npos) ||
		(codec.find("avc") != string::npos) || (codec.find("AVC") != string::npos) ||
		(codec.find("avc1") != string::npos);
	bool useHsdk = (codecHint.find("hwdec") != string::npos) || (codecHint.find("HWDEC") != string::npos);

	m_useHsdkPriProto = useHsdk;
	m_useH265Fmp4 = isHevc && !useHsdk;
	m_useH264Fmp4 = (!isHevc) && isH264 && !useHsdk;
	if(isHevc)
	{
		m_hsdkPriVideoEncodeType = 1;
	}
	else if(isH264)
	{
		m_hsdkPriVideoEncodeType = 0;
	}
	else
	{
		m_hsdkPriVideoEncodeType = 1;
	}
}

void WebSocketVideoMonitor::FlushStreamCodecState()
{
	m_videoPtsMs = 0;
	if(m_useH265Fmp4 || m_useH264Fmp4)
	{
		m_h265Fmp4Muxer.Reset();
		m_h264Fmp4Muxer.Reset();
	}
	m_Mutex.Enter();
	for(std::list<StReqSocketInfo>::iterator iter = m_socketList.begin();
		iter != m_socketList.end(); ++iter)
	{
		iter->h265Fmp4InitSent = false;
		iter->h265Fmp4WaitKeyFrame = true;
	}
	m_Mutex.Leave();
}

bool WebSocketVideoMonitor::StartPlay(struct lws * wsi, int streamType, int fd, int isAudio, int preferLowLatency, const string &codec, const string &resolution, const string &codecHint)
{
	if(NULL == wsi || fd <=0 || streamType < CHL_MAIN_T || streamType > CHL_2END_T)
	{
		trace("SetPlayChnStreamType ERRROR !!!! wsi = %x fd = %d stream type = %d\n", long(wsi), fd, streamType);
		return false;
	}

	if(isAudio == 0)
	{
		UpdateQueuePolicy(preferLowLatency, codec, resolution, codecHint);
	}

	bool isFind = false;
	int oldStreamType = -1;
	bool oldStreamStillUsed = false;
	bool hadAnyClient = false;

	m_Mutex.Enter();
	hadAnyClient = !m_socketList.empty();
	std::list<StReqSocketInfo>::iterator iter;
	for(iter = m_socketList.begin(); iter != m_socketList.end(); ++iter)
	{
		StReqSocketInfo *pStReqSocketInfo = &(*iter);
		if(!pStReqSocketInfo)
			continue;
		if(pStReqSocketInfo->socket_fd == fd)
		{
			oldStreamType = pStReqSocketInfo->streamType;
			pStReqSocketInfo->wsi = wsi;
			pStReqSocketInfo->streamType = streamType;
			pStReqSocketInfo->needKeyFrame = 1;
			pStReqSocketInfo->startTimeTick = sys_getTimeTick();
			if(isAudio == 0)
			{
				pStReqSocketInfo->h265Fmp4InitSent = false;
				pStReqSocketInfo->h265Fmp4WaitKeyFrame = true;
			}
			isFind = true;
		}
	}

	if(!isFind)
	{
		StReqSocketInfo stReqSocketInfo;
		stReqSocketInfo.socket_fd = fd;
		stReqSocketInfo.wsi = wsi;
		stReqSocketInfo.streamType = streamType;
		stReqSocketInfo.needKeyFrame = 1;
		stReqSocketInfo.startTimeTick = sys_getTimeTick();
		stReqSocketInfo.h265Fmp4InitSent = false;
		stReqSocketInfo.h265Fmp4WaitKeyFrame = true;
		lwsl_notice("WebSocketVideoMonitor push_back socketfd = %d success\n", fd);
		m_socketList.push_back(stReqSocketInfo);
	}
	if(oldStreamType >= CHL_MAIN_T && oldStreamType <= CHL_2END_T && oldStreamType != streamType)
	{
		for(iter = m_socketList.begin(); iter != m_socketList.end(); ++iter)
		{
			StReqSocketInfo *pStReqSocketInfo = &(*iter);
			if(pStReqSocketInfo && pStReqSocketInfo->streamType == oldStreamType)
			{
				oldStreamStillUsed = true;
				break;
			}
		}
	}
	m_Mutex.Leave();

	if(isAudio == 0 && !hadAnyClient)
	{
		FlushStreamCodecState();
	}

	ICapture *pCapture = ICapture::instance(0);
	if (NULL == pCapture)
	{
		_printd("Icapture::instance Error");
		return false;
	}

	if(oldStreamType >= CHL_MAIN_T && oldStreamType <= CHL_2END_T && oldStreamType != streamType && !oldStreamStillUsed)
	{
		VD_BOOL stopRet = pCapture->Stop(this, (CDevCapture::SIG_DEV_CAP_BUFFER)&WebSocketVideoMonitor::OnCapture, DATA_MONITOR, oldStreamType);
		if (stopRet == VD_TRUE)
		{
			if(oldStreamType == CHL_MAIN_T) m_bMainStreamStart = false;
			else if(oldStreamType == CHL_2END_T) m_bSubStreamStart = false;
		}
		else
		{
			trace("StartPlay stop old stream failed, fd=%d old=%d new=%d\n", fd, oldStreamType, streamType);
		}
	}

	/* m_bMainStreamStart  Start  Clear 
	 *  SetIFrame + Start Attach  -2 */
	pCapture->SetIFrame(streamType);
	_printd("Icapture::instance ok");
	VD_BOOL bRet = pCapture->Start(this, (CDevCapture::SIG_DEV_CAP_BUFFER)&WebSocketVideoMonitor::OnCapture, DATA_MONITOR, streamType);
	if (bRet != VD_TRUE)
	{
		trace("StartPlay start stream failed, fd=%d streamType=%d\n", fd, streamType);
		return false;
	}

	m_streamType = streamType;
	if(streamType == CHL_MAIN_T)
		m_bMainStreamStart = true;
	else if (streamType == CHL_2END_T)
		m_bSubStreamStart = true;

	if(false == m_bLoop)
	{
		Start();
	}
	
	return true;
}

bool WebSocketVideoMonitor::PopSocketFromList(int socketfd, struct lws *wsi)
{
	bool rlt = false;
	bool listEmpty = false;
	bool hadMain = false;
	bool hadSub = false;

	m_Mutex.Enter();
	hadMain = m_bMainStreamStart;
	hadSub = m_bSubStreamStart;
	std::list<StReqSocketInfo>::iterator iter;
	for(iter = m_socketList.begin(); iter != m_socketList.end(); )
	{
		StReqSocketInfo *pStReqSocketInfo = &(*iter);
		bool match = false;
		if(pStReqSocketInfo)
		{
			if(pStReqSocketInfo->socket_fd == socketfd) match = true;
			else if(wsi && pStReqSocketInfo->wsi == wsi) match = true;
		}
		if(match)
		{
			iter = m_socketList.erase(iter);
			rlt = true;
			continue;
		}
		++iter;
	}
	listEmpty = m_socketList.empty();
	m_Mutex.Leave();

	if(rlt && listEmpty)
	{
		ClearPacketList();
		FlushStreamCodecState();
		bool stopOk = true;
		if(hadMain)
			stopOk = StopStreamCapture(CHL_MAIN_T) && stopOk;
		if(hadSub)
			stopOk = StopStreamCapture(CHL_2END_T) && stopOk;
		if(stopOk)
		{
			m_bMainStreamStart = false;
			m_bSubStreamStart = false;
		}
		else
		{
			trace("PopSocketFromList StopStreamCapture failed, keep stream flags. socketfd=%d\n", socketfd);
		}
#ifdef USE_FAAC_ENCODER
		m_mutex_list.Enter();
		s_bResetAudioAacTranscoder = true;
		m_mutex_list.Leave();
#endif
	}

	return rlt;
}
int WebSocketVideoMonitor::GetSocketListSize(void)
{
	int size = 0;
	m_Mutex.Enter();
	size = (int)m_socketList.size();
	m_Mutex.Leave();
	return size;
}
bool WebSocketVideoMonitor::HasSocket(int socketfd)
{
	bool found = false;
	m_Mutex.Enter();
	for(std::list<StReqSocketInfo>::iterator iter = m_socketList.begin(); iter != m_socketList.end(); ++iter)
	{
		if(iter->socket_fd == socketfd)
		{
			found = true;
			break;
		}
	}
	m_Mutex.Leave();
	return found;
}
void WebSocketVideoMonitor::Stop(void)
{
	trace(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>Client Stop, free deque!!!!! <<<<<<<<<<<<<<<<<<<<<<<<\n");	
}

bool WebSocketVideoMonitor::Start(void)
{
	bool bRet = CreateThread();
    if (true != bRet)
    {
        return false;
    }
	
	return true;
}

bool WebSocketVideoMonitor::PacketCompleteVideoFrame(CPacket *pPacket)
{
	if(!pPacket) return false;

	PKT_HEAD_INFO *pHead = (PKT_HEAD_INFO *)pPacket->GetHeader();
	if(!pHead) return false;

	for(int i = 0; i < FRAME_MAX_NUM; i++) {
		uchar frameType = pHead->FrameInfo[i].FrameType;
		if(frameType == PACK_TYPE_FRAME_NULL) break;
		if(frameType == PACK_TYPE_FRAME_AUDIO) continue;

		uchar frameFlag = pHead->FrameInfo[i].FrameFlag;
		if(frameFlag == PACK_CONTAIN_FRAME_TRAIL || frameFlag == PACK_CONTAIN_FRAME_HEADTRAIL)
			return true;
	}

	return false;
}

void WebSocketVideoMonitor::ThreadProc()
{	
	m_exit = false;
	while(m_bLoop) {		
#ifdef USE_FAAC_ENCODER
		bool bResetAudioAacTranscoder = false;
#endif
		m_mutex_list.Enter();
#ifdef USE_FAAC_ENCODER
		if(s_bResetAudioAacTranscoder) {
			s_bResetAudioAacTranscoder = false;
			bResetAudioAacTranscoder = true;
		}
#endif
		const int packetMax = 36;
		PACKET_CAPTURE packets[36] = {0};
		int processed = 0;
		bool completeFrame = false;
		while(processed < packetMax && !completeFrame && !m_packet_list.empty()) {
			packets[processed] = m_packet_list.front();
			m_packet_list.pop_front();
			if(m_packet_count > 0) m_packet_count--;
			
			completeFrame = PacketCompleteVideoFrame(packets[processed].pPacket);
			processed++;
		}
		m_mutex_list.Leave();

#ifdef USE_FAAC_ENCODER
		if(bResetAudioAacTranscoder)
			ResetAudioAacTranscoder(true);
#endif

		for(int i = 0; i < processed; i++) {
			if(packets[i].pPacket) {
				OnVideoData(packets[i].chn, packets[i].dwStreamType, packets[i].pPacket);
				packets[i].pPacket->Release();
			}
		}

		if (processed) {
			usleep(20);
		} else { 
			usleep(10000);
		}
	}
	
	m_bLoop = false;
	m_exit = true;
}

bool WebSocketVideoMonitor::StartStreamCapture()
{
	bool bRet = false;
	
	ICapture *pCapture = ICapture::instance(0);
	if (NULL != pCapture)
	{
		_printd("Icapture::instance ok");
		pCapture->SetIFrame(m_streamType);
		bRet = pCapture->Start(this, (CDevCapture::SIG_DEV_CAP_BUFFER)&WebSocketVideoMonitor::OnCapture, DATA_MONITOR, m_streamType);
		if (bRet == true)
		{
			 
		}
	}else{
		_printd("Icapture::instance Error");
		bRet = false;
	}
	

	return bRet;
}
void WebSocketVideoMonitor::SwitchToRecord()
{
	ClearPacketList();
	StopStreamCapture(CHL_MAIN_T);
	StopStreamCapture(CHL_2END_T);
#ifdef USE_FAAC_ENCODER
	m_mutex_list.Enter();
	s_bResetAudioAacTranscoder = true;
	m_mutex_list.Leave();
#endif
}
bool WebSocketVideoMonitor::StopStreamCapture(int streamType)
{
	if(streamType < CHL_MAIN_T || streamType > CHL_2END_T)
		return false;

	if ((streamType == CHL_MAIN_T && !m_bMainStreamStart) || (streamType == CHL_2END_T && !m_bSubStreamStart))
		return true;

	ICapture *pCapture = ICapture::instance(0);
	if (NULL != pCapture)
	{
		_printd("Icapture::instance Stop");
		VD_BOOL bRet = pCapture->Stop(this, (CDevCapture::SIG_DEV_CAP_BUFFER)&WebSocketVideoMonitor::OnCapture,  DATA_MONITOR, streamType);
		if (bRet == VD_TRUE)
		{
			if(streamType == CHL_MAIN_T) m_bMainStreamStart = false;
			else if(streamType == CHL_2END_T) m_bSubStreamStart = false;
		}
		return (bRet == VD_TRUE);
	}
	_printd("Icapture::instance ERror");
	return false;
}

int WebSocketVideoMonitor::OnVideoData(int iChannel, uint iCodeType, CPacket *pPacket)
{
	if(m_socketList.size() <= 0)
	{
		return -1;
	}

	#ifdef PLATFORM_FH885XV20X_DE
	if(iChannel >= N_SYS_CH)
		return -1;
	#endif

	if (!pPacket) 
	{
        _printd("%s:pPacket is NULL\n",__FUNCTION__);
	    return -1;
	}
	PKT_HEAD_INFO *pPacketHead = (PKT_HEAD_INFO *)(pPacket->GetHeader());

	unsigned char * pBufSend = NULL;
	unsigned char ucFrameType = PACK_TYPE_FRAME_NULL;  /*  */
	unsigned char ucFrameFlag = 0;                     /*  */
	int usFramePos = 0;                     /*  */
	uint usCFrameLength = 0;                 /*  */  
	uint usFrameLength = 0;
	pBufSend = pPacket->GetBuffer();
	
	for ( int iIndex = 0; iIndex < FRAME_MAX_NUM; iIndex++)
	{        
		ucFrameType = pPacketHead->FrameInfo[iIndex].FrameType;
		ucFrameFlag = pPacketHead->FrameInfo[iIndex].FrameFlag;
		usFramePos = pPacketHead->FrameInfo[iIndex].FramePos;
		usCFrameLength = pPacketHead->FrameInfo[iIndex].DataLength;
		usFrameLength = pPacketHead->FrameInfo[iIndex].FrameLength;        
		if (ucFrameType == PACK_TYPE_FRAME_NULL)
		{
			break;
		}

		if(PACK_TYPE_FRAME_AUDIO == ucFrameType)
		{
            // 
            bool bMainAudioSource = (m_MainAudio != 0 && m_bMainStreamStart);
            bool bSubAudioSource = (m_SubAudio != 0 && m_bSubStreamStart);
            if ((iCodeType == CHL_MAIN_T && !bMainAudioSource) ||
                (iCodeType == CHL_2END_T && (!bSubAudioSource || bMainAudioSource)))
			{
				continue;
			}
			
			// if(m_ptkBufAudioTmp.Buf() == NULL)
			// {
			// 	continue;
			// }
			
			if (PACK_CONTAIN_FRAME_HEADTRAIL == ucFrameFlag)
			{
				m_ptkBufAudioTmp.Reset();
				m_ptkBufAudioTmp.Append(pBufSend + usFramePos, usCFrameLength);
				if (-2 == SendVideoData((unsigned char *)(m_ptkBufAudioTmp.Buf()+8), m_ptkBufAudioTmp.Size()-8, iChannel, iCodeType,ucFrameType)){
					_printd("Err=== addr[0x%s] len[%d] FrameType[%d]", pBufSend + usFramePos, m_ptkBufMain.Size() ,ucFrameType);
				}
				m_ptkBufAudioTmp.Reset(TRUE);
				continue;
			}
			else if (PACK_CONTAIN_FRAME_HEAD == ucFrameFlag)
			{
				m_ptkBufAudioTmp.Reset();
				m_ptkBufAudioTmp.Append(pBufSend + usFramePos, usCFrameLength);
				continue;
			}
			else if (PACK_CONTAIN_FRAME_TRAIL == ucFrameFlag)
			{
				if (m_ptkBufAudioTmp.Size() > 0)
				{
					m_ptkBufAudioTmp.Append(pBufSend + usFramePos, usCFrameLength);
					if (-2 == SendVideoData((unsigned char *)(m_ptkBufAudioTmp.Buf()+8), m_ptkBufAudioTmp.Size()-8, iChannel, iCodeType,ucFrameType)){
						_printd("Err=== addr[0x%s] len[%d] FrameType[%d]", pBufSend + usFramePos, m_ptkBufMain.Size() ,ucFrameType);
					}
					m_ptkBufAudioTmp.Reset(TRUE);
				} else {
					tracepoint();
					_printd("streamtype[%d] length[%u] total[%u] type[%d]",iCodeType, usCFrameLength, usFrameLength, ucFrameType);
					m_ptkBufAudioTmp.Reset();
				}
				continue;
			}
			else if (PACK_CONTAIN_FRAME_NONHT == ucFrameFlag)
			{
				/*  */
				if (m_ptkBufAudioTmp.Size() > 0)
				{
					m_ptkBufAudioTmp.Append(pBufSend + usFramePos, usCFrameLength);
				}
				else
				{
					tracepoint();
					m_ptkBufAudioTmp.Reset();
				}
			}
			continue;
		}
		
		//printf("iCodeType=%d,ucFrameType=%d,ucFrameFlag=%d,usFramePos=%d,usCFrameLength=%d,usFrameLength=%d\n",iCodeType,ucFrameType,ucFrameFlag,usFramePos,usCFrameLength,usFrameLength);
		if (CHL_MAIN_T == iCodeType)
		{
			if (PACK_CONTAIN_FRAME_HEADTRAIL == ucFrameFlag)
			{
				m_ptkBufMain.Reset();
				m_ptkBufMain.Append(pBufSend + usFramePos, usCFrameLength);
				/**/
				if(m_ptkBufMain.Buf() ==NULL)
				{
					m_ptkBufMain.Reset();
					continue;
				}
				if (-2 == SendVideoData((unsigned char *)(m_ptkBufMain.Buf()),m_ptkBufMain.Size(), iChannel, iCodeType,ucFrameType)) {
					_printd("add  Err=== addr[0x%s] len[%d] FrameType[%d]", pBufSend + usFramePos, m_ptkBufMain.Size() ,ucFrameType);
				}
				m_ptkBufMain.Reset();
				continue;
			}
			else if (PACK_CONTAIN_FRAME_HEAD == ucFrameFlag)
			{
				m_ptkBufMain.Reset();
				m_ptkBufMain.Append(pBufSend + usFramePos, usCFrameLength);
				//_printd("Head  addr[0x%X] len[%d] FrameType[%d]", pBufSend + usFramePos, m_ptkBufMain.Size() ,ucFrameType);
				continue;
			}
			else if (PACK_CONTAIN_FRAME_TRAIL == ucFrameFlag)
			{
				/*  */
				if (m_ptkBufMain.Size() > 0) {
                	m_ptkBufMain.Append(pBufSend + usFramePos, usCFrameLength);
					/**/
					if(m_ptkBufMain.Buf() ==NULL)
					{
						m_ptkBufMain.Reset();
						continue;
					}
					if (-2 == SendVideoData((unsigned char *)(m_ptkBufMain.Buf()),m_ptkBufMain.Size(), iChannel, iCodeType,ucFrameType)) {
						_printd("Tail Err=== addr[0x%s] len[%d] FrameType[%d]", pBufSend + usFramePos, m_ptkBufMain.Size() ,ucFrameType);
					}
					m_ptkBufMain.Reset();
				} else {
					tracepoint();
					_printd("streamtype[%d] length[%u] total[%u] type[%d]",iCodeType, usCFrameLength, usFrameLength, ucFrameType);
					m_ptkBufMain.Reset();
				}
				continue;
			}
			else if (PACK_CONTAIN_FRAME_NONHT == ucFrameFlag)
			{
				/*  */
				if (m_ptkBufMain.Size() > 0) {
					m_ptkBufMain.Append(pBufSend + usFramePos, usCFrameLength);
				} else {
					tracepoint();
					//_printd("NONHT Rtsp streamtype[%d] length[%lu] total[%lu] type[%d]",iCodeType, usCFrameLength, usFrameLength, ucFrameType);
					m_ptkBufMain.Reset();
					
				}
				continue;
			}
		} 
		else if (CHL_2END_T == iCodeType)
		{
			if (PACK_CONTAIN_FRAME_HEADTRAIL == ucFrameFlag)
			{
				m_ptkBufSub.Reset();
				m_ptkBufSub.Append(pBufSend + usFramePos, usCFrameLength);
				if(m_ptkBufSub.Buf() ==NULL)
				{
					m_ptkBufSub.Reset(TRUE);
					continue;
				}
				if (-2 == SendVideoData((unsigned char *)(m_ptkBufSub.Buf()), m_ptkBufSub.Size(), iChannel, iCodeType,ucFrameType)) {
					_printd("Err=== addr[0x%s] len[%d] FrameType[%d]", pBufSend + usFramePos, m_ptkBufMain.Size() ,ucFrameType);
				}
				m_ptkBufSub.Reset(TRUE);
				continue;
			}
			else if (PACK_CONTAIN_FRAME_HEAD == ucFrameFlag)
			{
				m_ptkBufSub.Reset();
				m_ptkBufSub.Append(pBufSend + usFramePos, usCFrameLength);
				continue;
			}
			else if (PACK_CONTAIN_FRAME_TRAIL == ucFrameFlag)
			{
				if (m_ptkBufSub.Size() > 0) {
                	m_ptkBufSub.Append(pBufSend + usFramePos, usCFrameLength);
					if(m_ptkBufSub.Buf() ==NULL)
					{
						continue;
					}
					if (-2 == SendVideoData((unsigned char *)(m_ptkBufSub.Buf()), m_ptkBufSub.Size(), iChannel, iCodeType, ucFrameType)) {
						_printd("Err=== addr[0x%s] len[%d] FrameType[%d]", pBufSend + usFramePos, m_ptkBufMain.Size(), ucFrameType);
					}
					m_ptkBufSub.Reset(TRUE);
				} else {
					tracepoint();
					_printd("streamtype[%d] length[%u] total[%u] type[%d]",iCodeType, usCFrameLength, usFrameLength, ucFrameType);
					m_ptkBufSub.Reset();
				}
				continue;
			}
			else if (PACK_CONTAIN_FRAME_NONHT == ucFrameFlag)
			{
				/*  */
				if (m_ptkBufSub.Size() > 0) {
					m_ptkBufSub.Append(pBufSend + usFramePos, usCFrameLength);
				} else {
					tracepoint();
					m_ptkBufSub.Reset();
				}
			}
		}
    }
    return 0;
}

void WebSocketVideoMonitor::OnCapture(int iChannel, uint iStreamType, CPacket *pPacket)
{
	if(pPacket==NULL)
		return;
	
	PACKET_CAPTURE packet_capture;
	packet_capture.chn = iChannel;
	packet_capture.pPacket = pPacket;
	packet_capture.dwStreamType = iStreamType;
	int iCount = g_nLogicNum;
	
	if (m_packet_count > (uint)(iCount*64)) 
	{
		debugf("WebSocketVideoMonitor capture list is too large discard it, size:%d, chn:%d!type:%d, sockets:%d\n", m_packet_count, iChannel, iStreamType, (int)m_socketList.size());
		ClearPacketList();
		std::list<StReqSocketInfo>::iterator iter;
		for(iter = m_socketList.begin(); iter != m_socketList.end(); iter++)
		{
			StReqSocketInfo *pStReqSocketInfo = &(*iter);
			if(pStReqSocketInfo)
			{
				pStReqSocketInfo->needKeyFrame = 1;
			}
		}
		return ;
	}
	m_mutex_list.Enter();
	pPacket->AddRef();
	m_packet_list.push_back(packet_capture);
	m_packet_count++;
	m_mutex_list.Leave();
}


int WebSocketVideoMonitor::ClearPacketList()
{
	trace(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>ClearPacketList!!!!! <<<<<<<<<<<<<<<<<<<<<<<<\n");
	
	PACKET_LIST dropped;
	m_mutex_list.Enter();
	dropped.swap(m_packet_list);
	m_packet_count = 0;
	m_mutex_list.Leave();

	/* Release  */
	for (PACKET_LIST::iterator it = dropped.begin(); it != dropped.end(); ++it)
	{
		if (it->pPacket)
		{
			it->pPacket->Release();
		}
	}
	
	return 0;
}

void WebSocketRequestAudioTranscoderReset(void)
{
#ifdef USE_FAAC_ENCODER
	s_bResetAudioAacTranscoder = true;
#endif
}

#ifdef USE_FAAC_ENCODER
void WebSocketVideoMonitor::ResetAudioAacTranscoder(bool releaseBuffers)
{
	m_WebAudioSrcType = -1;
	m_WebAudioAacFifoSampleCount = 0;
	m_WebAudioG726NibbleOrder = 0;
	websocket_release_g726_decoder_state(&m_WebAudioG726DecoderState);
	m_ptkBufAudio.Reset();
	if (releaseBuffers)
		m_ptkBufAudioTmp.Reset(TRUE);
	if (!releaseBuffers)
		return;
	if (m_WebAudioFaacHandle) {
		faacEncClose((faacEncHandle)m_WebAudioFaacHandle);
		m_WebAudioFaacHandle = NULL;
	}
	m_WebAudioFaacInSamples = 0;
	m_WebAudioFaacMaxOutBytes = 0;
	if (m_WebAudioFaacBuff) {
		free(m_WebAudioFaacBuff);
		m_WebAudioFaacBuff = NULL;
		m_WebAudioFaacBuffLen = 0;
	}
	if (m_WebAudioPcmInBuff) {
		free(m_WebAudioPcmInBuff);
		m_WebAudioPcmInBuff = NULL;
		m_WebAudioPcmInBuffLen = 0;
	}
	if (m_WebAudioPcm16kBuff) {
		free(m_WebAudioPcm16kBuff);
		m_WebAudioPcm16kBuff = NULL;
		m_WebAudioPcm16kBuffLen = 0;
	}
	if (m_WebAudioAacFifoBuff) {
		free(m_WebAudioAacFifoBuff);
		m_WebAudioAacFifoBuff = NULL;
		m_WebAudioAacFifoBuffLen = 0;
	}
}
int WebSocketVideoMonitor::BuildWebSocketAacAudioPacket(const unsigned char *pData, unsigned int iLen, int audioType)
{
	unsigned char audio_tag = 1;
	int send_count = 0;
	if (!pData || iLen == 0)
		return -1;
	if (iLen > (UINT_MAX / 2))
		return -1;
	if (m_WebAudioSrcType != audioType) {
		m_WebAudioAacFifoSampleCount = 0;
		m_WebAudioG726NibbleOrder = 0;
		websocket_release_g726_decoder_state(&m_WebAudioG726DecoderState);
		if (m_WebAudioFaacHandle) {
			faacEncClose((faacEncHandle)m_WebAudioFaacHandle);
			m_WebAudioFaacHandle = NULL;
		}
		m_WebAudioFaacInSamples = 0;
		m_WebAudioFaacMaxOutBytes = 0;
		m_WebAudioSrcType = audioType;
	}
	m_ptkBufAudio.Reset();
	if (m_ptkBufAudio.Append(&audio_tag, 1) < 0)
		return -1;
	switch (audioType)
	{
	case AUDIO_FORMAT_AACLC16K:
	case AUDIO_FORMAT_AACLC44K:
		if (m_ptkBufAudio.Append((unsigned char *)pData, iLen) < 0)
			return -1;
		send_count = 1;
		break;
	case AUDIO_FORMAT_G711a:
	case AUDIO_FORMAT_G711u:
		if (websocket_ensure_s16_buffer(&m_WebAudioPcmInBuff, &m_WebAudioPcmInBuffLen, iLen) != 0 ||
			websocket_ensure_s16_buffer(&m_WebAudioPcm16kBuff, &m_WebAudioPcm16kBuffLen, iLen * 2) != 0) {
			printf("%s:%d alloc websocket pcm buffer fail\n", __func__, __LINE__);
			return -1;
		}
		if (audioType == AUDIO_FORMAT_G711a)
			websocket_g711a_to_pcm(pData, m_WebAudioPcmInBuff, iLen);
		else
			websocket_g711u_to_pcm(pData, m_WebAudioPcmInBuff, iLen);
		websocket_resample_8k_to_16k(m_WebAudioPcmInBuff, m_WebAudioPcm16kBuff, iLen);
		send_count = websocket_append_pcm16k_to_aac_adts(&m_ptkBufAudio,
			&m_WebAudioFaacHandle, &m_WebAudioFaacInSamples, &m_WebAudioFaacMaxOutBytes,
			&m_WebAudioFaacBuff, &m_WebAudioFaacBuffLen,
			&m_WebAudioAacFifoBuff, &m_WebAudioAacFifoBuffLen,
			&m_WebAudioAacFifoSampleCount, m_WebAudioPcm16kBuff, iLen * 2);
		if (send_count < 0)
			return -1;
		break;
	case AUDIO_FORMAT_PCM8K:
		{
			unsigned int pcm_samples = 0;
			if (iLen & 0x01) {
				printf("%s:%d invalid websocket PCM8K len:%u\n", __func__, __LINE__, iLen);
				return -1;
			}
			pcm_samples = iLen / sizeof(short);
			if (websocket_ensure_s16_buffer(&m_WebAudioPcmInBuff, &m_WebAudioPcmInBuffLen, pcm_samples) != 0 ||
				websocket_ensure_s16_buffer(&m_WebAudioPcm16kBuff, &m_WebAudioPcm16kBuffLen, pcm_samples * 2) != 0) {
				printf("%s:%d alloc websocket PCM8K buffer fail\n", __func__, __LINE__);
				return -1;
			}
			memcpy(m_WebAudioPcmInBuff, pData, iLen);
			websocket_resample_8k_to_16k(m_WebAudioPcmInBuff, m_WebAudioPcm16kBuff, pcm_samples);
			send_count = websocket_append_pcm16k_to_aac_adts(&m_ptkBufAudio,
				&m_WebAudioFaacHandle, &m_WebAudioFaacInSamples, &m_WebAudioFaacMaxOutBytes,
				&m_WebAudioFaacBuff, &m_WebAudioFaacBuffLen,
				&m_WebAudioAacFifoBuff, &m_WebAudioAacFifoBuffLen,
				&m_WebAudioAacFifoSampleCount, m_WebAudioPcm16kBuff, pcm_samples * 2);
			if (send_count < 0)
				return -1;
		}
		break;
	case AUDIO_FORMAT_PCM16K:
		{
			unsigned int pcm_samples = 0;
			if (iLen & 0x01) {
				printf("%s:%d invalid websocket PCM16K len:%u\n", __func__, __LINE__, iLen);
				return -1;
			}
			pcm_samples = iLen / sizeof(short);
			if (websocket_ensure_s16_buffer(&m_WebAudioPcmInBuff, &m_WebAudioPcmInBuffLen, pcm_samples) != 0) {
				printf("%s:%d alloc websocket PCM16K buffer fail\n", __func__, __LINE__);
				return -1;
			}
			memcpy(m_WebAudioPcmInBuff, pData, iLen);
			send_count = websocket_append_pcm16k_to_aac_adts(&m_ptkBufAudio,
				&m_WebAudioFaacHandle, &m_WebAudioFaacInSamples, &m_WebAudioFaacMaxOutBytes,
				&m_WebAudioFaacBuff, &m_WebAudioFaacBuffLen,
				&m_WebAudioAacFifoBuff, &m_WebAudioAacFifoBuffLen,
				&m_WebAudioAacFifoSampleCount, m_WebAudioPcmInBuff, pcm_samples);
			if (send_count < 0)
				return -1;
		}
		break;
	case AUDIO_FORMAT_G726:
		{
			int decoded_samples = websocket_decode_g726_to_pcm8k(&m_WebAudioG726DecoderState,
				&m_WebAudioG726NibbleOrder, pData, iLen, &m_WebAudioPcmInBuff, &m_WebAudioPcmInBuffLen);
			if (decoded_samples <= 0) {
				printf("%s:%d websocket_decode_g726_to_pcm8k fail\n", __func__, __LINE__);
				return -1;
			}
			if (websocket_ensure_s16_buffer(&m_WebAudioPcm16kBuff, &m_WebAudioPcm16kBuffLen, decoded_samples * 2) != 0) {
				printf("%s:%d alloc websocket g726 pcm16k buffer fail\n", __func__, __LINE__);
				return -1;
			}
			websocket_resample_8k_to_16k(m_WebAudioPcmInBuff, m_WebAudioPcm16kBuff, decoded_samples);
			send_count = websocket_append_pcm16k_to_aac_adts(&m_ptkBufAudio,
				&m_WebAudioFaacHandle, &m_WebAudioFaacInSamples, &m_WebAudioFaacMaxOutBytes,
				&m_WebAudioFaacBuff, &m_WebAudioFaacBuffLen,
				&m_WebAudioAacFifoBuff, &m_WebAudioAacFifoBuffLen,
				&m_WebAudioAacFifoSampleCount, m_WebAudioPcm16kBuff, decoded_samples * 2);
			if (send_count < 0)
				return -1;
		}
		break;
	default:
		printf("%s:%d unsupported websocket audioType:%d\n", __func__, __LINE__, audioType);
		return -1;
	}
	if (send_count <= 0 || m_ptkBufAudio.Size() <= 1) {
		m_ptkBufAudio.Reset();
		return 0;
	}
	return send_count;
}
#endif
#define likely(x)   __builtin_expect(!!(x), 1)
#define unlikely(x) __builtin_expect(!!(x), 0)
int WebSocketVideoMonitor::SendVideoData(uchar *pData, unsigned int iLen, unsigned char iChannel, unsigned char iStreamType, unsigned char FrameType)
{
    if (__builtin_expect(!pData || iLen == 0, 0))
        return -1;
    if (PACK_TYPE_FRAME_AUDIO == FrameType)
    {
        std::vector<int> socketFds;
        m_Mutex.Enter();
        if (m_socketList.empty())
        {
            m_Mutex.Leave();
            return 0;
        }
        socketFds.reserve(m_socketList.size());
        for (std::list<StReqSocketInfo>::iterator iter = m_socketList.begin();
             iter != m_socketList.end(); ++iter)
        {
            StReqSocketInfo *pStReqSocketInfo = &(*iter);
            if (pStReqSocketInfo && pStReqSocketInfo->wsi)
            {
                if ((pStReqSocketInfo->streamType == CHL_MAIN_T && m_MainAudio == 0) ||
                    (pStReqSocketInfo->streamType == CHL_2END_T && m_SubAudio == 0))
                {
                    continue;
                }
                socketFds.push_back(pStReqSocketInfo->socket_fd);
            }
        }
        m_Mutex.Leave();
        if (socketFds.empty())
            return 0;
#ifdef USE_FAAC_ENCODER
        int audioType = g_AudioManager.getAuidioInFormate(0);
        int buildRet = BuildWebSocketAacAudioPacket(pData, iLen, audioType);
        if (buildRet < 0)
        {
            _printd("%s BuildWebSocketAacAudioPacket fail, audioType=%d len=%u", __FUNCTION__, audioType, iLen);
            ResetAudioAacTranscoder(true);
            return 0;
        }
        if (buildRet == 0)
            return 0;
#else
        m_ptkBufAudio.Reset();
        unsigned char audio_tag = 1;
        m_ptkBufAudio.Append(&audio_tag, 1);
        m_ptkBufAudio.Append(pData, iLen);
#endif
        for (std::vector<int>::iterator iter = socketFds.begin(); iter != socketFds.end(); ++iter)
        {
            g_CWebSocketServerManage.QueueBinaryMessage(*iter, (unsigned char*)m_ptkBufAudio.Buf(), m_ptkBufAudio.Size());
        }
        return 0;
    }

    // ---  ---
    int frameType = 0;
    unsigned int frameLen = 0;
    int frameHeadLen = 0;

    // 
    int pos = GetFrameHeadInfo(pData, iLen, &frameType, &frameLen, &frameHeadLen);

    if (unlikely(pos < 0 || (unsigned int)(pos + frameHeadLen) > iLen))
        return -1;

    // Pts ( I )
    if (PACK_TYPE_FRAME_I == FrameType)
    {
        unsigned long dt = 0;
        //  4  dt
        if (frameHeadLen == 20)
        { // H265 
            m_encodeType = CAPTURE_COMP_H265;
            // 
            dt = pData[12] | (pData[13] << 8) | (pData[14] << 16) | (pData[15] << 24);
        }
        else
        { // H264 
            m_encodeType = CAPTURE_COMP_H264;
            dt = pData[8] | (pData[9] << 8) | (pData[10] << 16) | (pData[11] << 24);
        }

        //  I  mktime 95%  Pts 
        struct tm tm_val;
        tm_val.tm_sec = dt & 0x3f;
        tm_val.tm_min = (dt >> 6) & 0x3f;
        tm_val.tm_hour = (dt >> 12) & 0x1f;
        tm_val.tm_mday = (dt >> 17) & 0x1f;
        tm_val.tm_mon = ((dt >> 22) & 0xf) - 1;
        tm_val.tm_year = (2000 + (dt >> 26)) - 1900;
        tm_val.tm_isdst = -1;
        time_t unixTime = mktime(&tm_val);
        if (CHL_MAIN_T == iStreamType)
        {
            m_MainPts = (unsigned long)unixTime;
            m_AudioPts = (unsigned long long)unixTime * 1000;
        }
        else
        {
            m_SubPts = (unsigned long)unixTime;
        }
    }
    else
    {
        // P
        if (CHL_MAIN_T == iStreamType)
        {
            if (m_MainFps > 0)
                m_MainPts += (1000 / m_MainFps);
        }
        else
        {
            if (m_SubFps > 0)
                m_SubPts += (1000 / m_SubFps);
        }
    }

    // 
    if (likely(pos + frameHeadLen > 0))
    {
        const unsigned char *annexb = pData + pos + frameHeadLen;
        unsigned int annexbLen = iLen - pos - frameHeadLen;
        bool isKeyFrame = (FrameType == PACK_TYPE_FRAME_I);
        bool useLegacy = !m_useH265Fmp4 && !m_useH264Fmp4 && !m_useHsdkPriProto;

        unsigned char *sendDataPtr = NULL;
        unsigned int sendDataLen = 0;
        std::vector<unsigned char> encodedPayload;

        if(useLegacy)
        {
            sendDataPtr = pData + pos + frameHeadLen - 1;
            sendDataLen = annexbLen + 1;
            sendDataPtr[0] = 0;
        }
        else if(annexbLen > 0)
        {
            unsigned int hdrFps = 25;
            unsigned int width = 0;
            unsigned int height = 0;
            if(isKeyFrame)
            {
                ParseIpcVideoFrameMeta(pData + pos, frameHeadLen, hdrFps, width, height);
            }
            unsigned int fpsVal = isKeyFrame ? hdrFps :
                ((CHL_MAIN_T == iStreamType) ? (unsigned int)m_MainFps : (unsigned int)m_SubFps);
            if(fpsVal == 0)
            {
                fpsVal = 25;
            }
            if(!isKeyFrame)
            {
                m_videoPtsMs += 1000 / fpsVal;
            }
            unsigned long long ptsMs = m_videoPtsMs;

            if(m_useH265Fmp4)
            {
                if(!m_h265Fmp4Muxer.AppendVideoFrame(
                    annexb, (int)annexbLen, isKeyFrame, (int)width, (int)height, fpsVal, ptsMs, encodedPayload))
                {
                    return 0;
                }
            }
            else if(m_useH264Fmp4)
            {
                if(!m_h264Fmp4Muxer.AppendVideoFrame(
                    annexb, (int)annexbLen, isKeyFrame, (int)width, (int)height, fpsVal, ptsMs, encodedPayload))
                {
                    return 0;
                }
            }
            else if(m_useHsdkPriProto)
            {
                unsigned char enc = HsdkPriVideoEncodeType(
                    (m_encodeType == CAPTURE_COMP_H265) ? 4 : 2, m_hsdkPriVideoEncodeType);
                if(!BuildHsdkPriVideoPacket(
                    encodedPayload, annexb, (int)annexbLen,
                    (unsigned int)(ptsMs & 0xffffffffULL), fpsVal, width, height, enc, isKeyFrame))
                {
                    return 0;
                }
            }
            if(encodedPayload.empty())
            {
                return 0;
            }
            sendDataPtr = &encodedPayload[0];
            sendDataLen = (unsigned int)encodedPayload.size();
        }
        else
        {
            return -1;
        }

        struct StSendSnap {
            int fd;
            bool waitLegacyI;
            bool waitFmp4I;
            bool fmp4InitSent;
        };
        std::vector<StSendSnap> tasks;

        m_Mutex.Enter();
        for (std::list<StReqSocketInfo>::iterator iter = m_socketList.begin();
            iter != m_socketList.end(); ++iter)
        {
            if(iter->streamType != iStreamType)
            {
                continue;
            }
            StSendSnap snap;
            snap.fd = iter->socket_fd;
            snap.waitLegacyI = iter->needKeyFrame;
            snap.waitFmp4I = iter->h265Fmp4WaitKeyFrame;
            snap.fmp4InitSent = iter->h265Fmp4InitSent;
            tasks.push_back(snap);
        }
        m_Mutex.Leave();

        for (std::vector<StSendSnap>::iterator task = tasks.begin(); task != tasks.end(); ++task)
        {
            if(useLegacy)
            {
                if(task->waitLegacyI && !isKeyFrame)
                {
                    continue;
                }
            }
            else if(m_useH265Fmp4 || m_useH264Fmp4)
            {
                if(!task->fmp4InitSent)
                {
                    const std::vector<unsigned char> *initSeg = NULL;
                    if(m_useH265Fmp4 && m_h265Fmp4Muxer.HasInitSegment())
                    {
                        initSeg = &m_h265Fmp4Muxer.GetInitSegment();
                    }
                    else if(m_useH264Fmp4 && m_h264Fmp4Muxer.HasInitSegment())
                    {
                        initSeg = &m_h264Fmp4Muxer.GetInitSegment();
                    }
                    if(initSeg && !initSeg->empty())
                    {
                        g_CWebSocketServerManage.QueueBinaryMessage(
                            task->fd, (unsigned char*)&((*initSeg)[0]), (int)initSeg->size());
                        m_Mutex.Enter();
                        for (std::list<StReqSocketInfo>::iterator iter = m_socketList.begin();
                            iter != m_socketList.end(); ++iter)
                        {
                            if(iter->socket_fd == task->fd)
                            {
                                iter->h265Fmp4InitSent = true;
                                break;
                            }
                        }
                        m_Mutex.Leave();
                    }
                }
                if(task->waitFmp4I && !isKeyFrame)
                {
                    continue;
                }
            }
            else if(m_useHsdkPriProto)
            {
                if(task->waitLegacyI && !isKeyFrame)
                {
                    continue;
                }
            }

            bool nRet = g_CWebSocketServerManage.QueueBinaryMessage(task->fd, sendDataPtr, sendDataLen);

            if (unlikely(!nRet)) {
                m_Mutex.Enter();
                for (std::list<StReqSocketInfo>::iterator iter = m_socketList.begin();
                    iter != m_socketList.end(); ++iter)
                {
                    if (iter->socket_fd == task->fd)
                    {
                        iter->needKeyFrame = 1;
                        /* B210: in the fMP4 path a dropped video packet must also wait for the next I frame */
                        if (m_useH265Fmp4 || m_useH264Fmp4)
                        {
                            iter->h265Fmp4WaitKeyFrame = true;
                        }
                        break;
                    }
                }
                m_Mutex.Leave();
            } else {
                if(isKeyFrame)
                {
                    m_Mutex.Enter();
                    for (std::list<StReqSocketInfo>::iterator iter = m_socketList.begin();
                        iter != m_socketList.end(); ++iter)
                    {
                        if (iter->socket_fd == task->fd)
                        {
                            if(useLegacy && task->waitLegacyI)
                            {
                                iter->needKeyFrame = 0;
                            }
                            if(m_useHsdkPriProto && task->waitLegacyI)
                            {
                                iter->needKeyFrame = 0;
                            }
                            if((m_useH265Fmp4 || m_useH264Fmp4) && task->waitFmp4I)
                            {
                                iter->h265Fmp4WaitKeyFrame = false;
                            }
                            break;
                        }
                    }
                    m_Mutex.Leave();
                }
            }
        }
    }
    return 0;
}
#if 0
int WebSocketVideoMonitor::SendVideoData(uchar *pData, unsigned int iLen, unsigned char iChannel, unsigned char iStreamType, unsigned char FrameType)
{
	int  frameType = 0;
	unsigned int  frameLen = 0;
	int  FrameHeadLen = 0;
	int  pos = 0;

	int i = 0;
	uint32_t writesize=0;
    uint32_t readsize=0;
	unsigned long nRet;
    if (PACK_TYPE_FRAME_AUDIO == FrameType)
    {
        m_ptkBufAudio.Reset();
        unsigned char type = 1;
        m_ptkBufAudio.Append(&type, 1);
#if 0
        extern int AudioTypeForRtsp;
        if (AudioTypeForRtsp == AUDIO_FORMAT_PCM8K)
        {
            int count = iLen >> 1;
            for (int i = 0; i < count; i++)
            {
                pData[i] = __builtin_bswap16(pData[i]);
            }
        }
#endif
        m_ptkBufAudio.Append(pData, iLen);
        m_Mutex.Enter();
        if (m_socketList.empty())
        {
            m_Mutex.Leave();
            return 0;
        }
        std::list<StReqSocketInfo>::iterator iter;
        for (iter = m_socketList.begin(); iter != m_socketList.end(); iter++)
        {
            StReqSocketInfo *pStReqSocketInfo = &(*iter);
            if (pStReqSocketInfo && pStReqSocketInfo->wsi)
            {
				g_CWebSocketServerManage.QueueBinaryMessage(pStReqSocketInfo->socket_fd, (unsigned char*) m_ptkBufAudio.Buf(), m_ptkBufAudio.Size());
            }
        }
        m_Mutex.Leave();

#if 0
        extern int AudioTypeForRtsp; // 
        uint32_t frameDuration = 0;
        if (AudioTypeForRtsp == AUDIO_FORMAT_AACLC44K)
        {
            frameDuration = 1024000 / 44100; //  23.21ms
        }
        else if (AudioTypeForRtsp == AUDIO_FORMAT_AACLC16K)
        {
            frameDuration = 1024000 / 16000; // 64ms
        }
        else
        {
            frameDuration = (iLen / 8); //  8k, 1=1, 
        }
        m_AudioPts += frameDuration;
#endif
        return 0;
    }
#if 0
	if (PACK_TYPE_FRAME_AUDIO == FrameType)
	{
		if (iLen == 256|| iLen == 257)
		{
			unsigned char type = 1;
			m_ptkBufAudio.Append(&type, 1);
			m_ptkBufAudio.Append(pData, iLen);
			//TODO Audio send
			m_Mutex.Enter();
			std::list<StReqSocketInfo>::iterator iter;
			for(iter = m_socketList.begin(); iter != m_socketList.end(); iter++)
			{
				StReqSocketInfo *pStReqSocketInfo = &(*iter);

				if(pStReqSocketInfo)
				{
					g_CWebSocketServerManage.QueueBinaryMessage(pStReqSocketInfo->socket_fd, (unsigned char*) m_ptkBufAudio.Buf(), m_ptkBufAudio.Size());
				}
			}
			m_Mutex.Leave();

			m_ptkBufAudio.Reset();
		}
		else
		{
			if (m_ptkBufAudio.Size() == 0)//320
			{
				unsigned char type = 1;
				m_ptkBufAudio.Reset();
				m_ptkBufAudio.Append(&type, 1);
				m_ptkBufAudio.Append(pData, iLen);
				return 0;
			}
			else
			{
				m_ptkBufAudio.Append(pData, iLen);
			}

			m_AudioPts += 1000/25;
			//TODO Audio send
			m_Mutex.Enter();
			std::list<StReqSocketInfo>::iterator iter;
			for(iter = m_socketList.begin(); iter != m_socketList.end(); iter++)
			{
				StReqSocketInfo *pStReqSocketInfo = &(*iter);

				if(pStReqSocketInfo)
				{
					g_CWebSocketServerManage.QueueBinaryMessage(pStReqSocketInfo->socket_fd,(unsigned char*) m_ptkBufAudio.Buf(), m_ptkBufAudio.Size());
				}
			}
			m_Mutex.Leave();
			m_ptkBufAudio.Reset();
		}

		return 0;
	}
#endif


	pos = GetFrameHeadInfo(pData,iLen,&frameType,&frameLen,&FrameHeadLen);
	if (PACK_TYPE_FRAME_I == FrameType)
	{
		SYSTEM_TIME sysTime = {0};
		unsigned long dt = 0;
		if (FrameHeadLen == 20)//H265
		{
			m_encodeType = CAPTURE_COMP_H265;
			dt = pData[12] | pData[13] << 8 | pData[14] << 16 | pData[15] << 24;
		}
		else
		{
			m_encodeType = CAPTURE_COMP_H264;
			dt = pData[8] | pData[9] << 8 | pData[10] << 16 | pData[11] << 24;
		}
		sysTime.second = dt & 0x3f;
		sysTime.minute = (dt >> 6) & 0x3f;
		sysTime.hour = (dt >> 12) & 0x1f;
		sysTime.day = (dt >> 17) & 0x1f;
		sysTime.month = (dt >> 22) & 0xf;
		sysTime.year = 2000 + (dt >> 26);

		struct tm	tm;
		tm.tm_sec	= sysTime.second;
		tm.tm_min	= sysTime.minute;
		tm.tm_hour	= sysTime.hour;
		tm.tm_mday	= sysTime.day;
		tm.tm_mon	= sysTime.month - 1;
		tm.tm_year	= sysTime.year - 1900;
		tm.tm_isdst = -1;

		if (CHL_MAIN_T == iStreamType){
			m_MainPts = mktime(&tm);// - m_time_zone;//UTC
			//m_MainPts *= 1000;//1000,int
			m_AudioPts = mktime(&tm);//
			m_AudioPts *= 1000;
		}
		else{
			m_SubPts = mktime(&tm);// - m_time_zone;//UTC
			//m_SubPts *= 1000;
		}
	}
	else
	{
		if (CHL_MAIN_T == iStreamType)
			m_MainPts += 1000/m_MainFps;
		else
			m_SubPts += 1000/m_SubFps;
	}

	m_Mutex.Enter();
	std::list<StReqSocketInfo>::iterator iter;
	for(iter = m_socketList.begin(); iter != m_socketList.end(); iter++)
	{
		StReqSocketInfo *pStReqSocketInfo = &(*iter);

		if(pStReqSocketInfo)
		{		
			if(pStReqSocketInfo->streamType == CHL_MAIN_T && CHL_MAIN_T == iStreamType)
			{
				//I
				if(pStReqSocketInfo->needKeyFrame && PACK_TYPE_FRAME_I != FrameType)
				{
					continue;
				}else if(pStReqSocketInfo->needKeyFrame && PACK_TYPE_FRAME_I == FrameType)
				{
					pStReqSocketInfo->needKeyFrame = 0;
				}
#if 0			
				static FILE *fp = NULL; 
				if(access("/mnt/mtd/Log/video.h265", F_OK) != 0)
				{
					if(fp)
					{
						fclose(fp);
						fp = NULL;
					}
						
				}
				
				if(!fp)
				{
					fp = fopen("/mnt/mtd/Log/video.h265", "a");
				}
				
				if(fp)
				{
					fwrite(pData+pos+FrameHeadLen, 1, iLen-pos-FrameHeadLen, fp);
					//fclose(fp);
				}
				
#endif				
				//printf("\033[1;31m lfdebug func:%s line:%d  len:%d \n\033[0m",__func__,__LINE__,iLen-pos-FrameHeadLen);
				pData[pos+FrameHeadLen -1] = 0;
				g_CWebSocketServerManage.QueueBinaryMessage(pStReqSocketInfo->socket_fd, pData+pos+FrameHeadLen-1, iLen-pos-FrameHeadLen+1);
			}
			else if(pStReqSocketInfo->streamType == CHL_2END_T && CHL_2END_T == iStreamType)
			{
				//I
				if(pStReqSocketInfo->needKeyFrame && PACK_TYPE_FRAME_I != FrameType)
				{
					continue;
				}else if(pStReqSocketInfo->needKeyFrame && PACK_TYPE_FRAME_I == FrameType)
				{
					pStReqSocketInfo->needKeyFrame = 0;
				}
				pData[pos+FrameHeadLen -1] = 0;
				g_CWebSocketServerManage.QueueBinaryMessage(pStReqSocketInfo->socket_fd, pData+pos+FrameHeadLen-1, iLen-pos-FrameHeadLen+1);
#if 0
				std::vector<uint8_t> videodata((pData+pos+FrameHeadLen)[0], iLen-pos-FrameHeadLen);
				std::shared_ptr<std::vector<uint8_t>> file_data = std::make_shared<std::vector<uint8_t>>(std::move(videodata));
				std::unique_ptr<MediaSourceItf> media_source;
				if(m_encodeType == CAPTURE_COMP_H264)
				{
					media_source = MakeH264RawSourceImp(file_data);
				}else if(m_encodeType == CAPTURE_COMP_H265)
				{
					media_source = MakeH265RawSourceImp(file_data);
				}else{
					break;
				}
#endif				
			}
		}
	}
	m_Mutex.Leave();
	
	return 0;
}
#endif

void WebSocketVideoMonitor::onConfigEncode(CConfigEncode& cConfigEncode, int& iRet)
{
	CONFIG_ENCODE &oldEncode = m_cCfgEncode.getConfig(0);
    CONFIG_ENCODE &newEncode = cConfigEncode.getConfig(0);
    oldEncode = newEncode;

	m_MainFps = newEncode.dstMainFmt[0].vfFormat.nFPS;
	m_MainAudio = newEncode.dstMainFmt[0].bAudioEnable;
	
	m_SubFps = newEncode.dstExtraFmt[0].vfFormat.nFPS;
	m_SubAudio = newEncode.dstExtraFmt[0].bAudioEnable;

	if (m_MainFps <= 0 || m_SubFps <= 0)
	{
		printf("WebSocketVideoMonitor:m_MainFps=%d, m_SubFps=%d, Please Check! \n", m_MainFps, m_SubFps);
		m_MainFps = 25;
		m_SubFps = 25;
	}
}

/***************************************************************************************************************************************************/
WebSocketRecordPlaybackCli::WebSocketRecordPlaybackCli(struct lws * wsi, int fd):CThread("WebSocketRecordPlaybackCli", 20, g_nLogicNum)
{
	m_wsi = wsi;
	m_cbBusy = 0;
	m_cbStage = 0;
	m_exitFlag = 0;
	m_socket_fd = fd;
	m_chn = 0;
	m_hour = -1;
	m_minute = -1;
	m_second = -1;	
	m_width = -1; 
	m_height = -1;
	m_streamType = CAPTURE_COMP_H265;
	m_playMode = WEB_MODE_TIME;

	m_bFinish = false;
	m_bStart = false;

	m_pHDiskReader = NULL;
	m_playStatus = WEB_STATUS_STOP;
	m_playSpeed = WEB_SPEED_NORMAL;

	m_videoParsePtk.Reset(true);
	m_audioParsePtk.Reset(true);

	CConfigLocation pCfgLocation;
	pCfgLocation.update(); 
	CONFIG_LOCATION& cfgLocation = pCfgLocation.getConfig();
	m_iMaxFPS = (cfgLocation.iVideoFormat == 0) ? 25 : 30;

	memset(&m_startTime, 0, sizeof(SYSTEM_TIME));
	memset(&m_endTime, 0, sizeof(SYSTEM_TIME));
	memset(&m_searchEndTime, 0, sizeof(SYSTEM_TIME));

	m_useH265Fmp4 = false;
	m_useH264Fmp4 = false;
	m_useHsdkPriProto = false;
	m_hsdkPriVideoEncodeType = 1;
	m_h265Fmp4InitSent = false;
	m_h265Fmp4WaitKeyFrame = true;
	m_recordAudioFormat = WebSocket_get_cur_audio_format();
	m_audioFormatReady = false;
}

void WebSocketRecordPlaybackCli::SetPlayConfig(int preferLowLatency, const string &codec, const string &resolution, const string &codecHint)
{
	UpdateQueuePolicy(preferLowLatency, codec, resolution, codecHint);
	FlushStreamCodecState();
}

void WebSocketRecordPlaybackCli::UpdateQueuePolicy(int preferLowLatency, const string &codec, const string &resolution, const string &codecHint)
{
	(void)preferLowLatency;
	(void)resolution;

	bool isHevc = (codec.find("hevc") != string::npos) || (codec.find("HEVC") != string::npos) ||
		(codec.find("h265") != string::npos) || (codec.find("H265") != string::npos);
	bool isH264 = (codec.find("h264") != string::npos) || (codec.find("H264") != string::npos) ||
		(codec.find("avc") != string::npos) || (codec.find("AVC") != string::npos) ||
		(codec.find("avc1") != string::npos);
	bool useHsdk = (codecHint.find("hwdec") != string::npos) || (codecHint.find("HWDEC") != string::npos);

	m_useHsdkPriProto = useHsdk;
	m_useH265Fmp4 = isHevc && !useHsdk;
	m_useH264Fmp4 = (!isHevc) && isH264 && !useHsdk;
	if(isHevc)
	{
		m_hsdkPriVideoEncodeType = 1;
	}
	else if(isH264)
	{
		m_hsdkPriVideoEncodeType = 0;
	}
	else
	{
		m_hsdkPriVideoEncodeType = 1;
	}
}

void WebSocketRecordPlaybackCli::FlushStreamCodecState()
{
	if(m_useH265Fmp4 || m_useH264Fmp4)
	{
		m_h265Fmp4Muxer.Reset();
		m_h264Fmp4Muxer.Reset();
	}
	m_h265Fmp4InitSent = false;
	m_h265Fmp4WaitKeyFrame = true;
}

/* B221: never free the parse buffers / delete the object while a DevHDiskReader callback is still inside OnPlayback. */
void WebSocketRecordPlaybackCli::PlaybackSleep(int ms)
{
	if (ms > 2000)
		ms = 2000;
	while (ms > 0 && 1 != m_exitFlag)
	{
		int slice = ms > 20 ? 20 : ms;
		SystemMsSleep(slice);
		ms -= slice;
	}
}

/* B221/B229: never free the parse buffers / delete the object while a DevHDiskReader callback is still inside OnPlayback.
 * B228 crashed (use-after-free in the DevHDiskReader thread) because the 3s cap expired while the callback was still
 * running 13s after the socket closed. The callback now polls m_exitFlag everywhere, so wait long and log the stage. */
void WebSocketRecordPlaybackCli::WaitPlaybackCallbackIdle()
{
	m_exitFlag = 1;
	int waited = 0;
	int nextLog = 3000;
	while (m_cbBusy > 0 && waited < 30000)
	{
		usleep(5000);
		waited += 5;
		if (m_cbBusy > 0 && waited >= nextLog)
		{
			printf("[WS] OnPlayback still busy after %dms (cb=%d stage=%d)\n", waited, (int)m_cbBusy, (int)m_cbStage);
			fflush(stdout);
			nextLog += 3000;
		}
	}
	if (m_cbBusy > 0)
	{
		printf("[WS] OnPlayback GIVE UP after %dms (cb=%d stage=%d), leaking reader\n", waited, (int)m_cbBusy, (int)m_cbStage);
		fflush(stdout);
	}
	else if (waited >= 1000)
	{
		printf("[WS] OnPlayback idle after %dms\n", waited);
		fflush(stdout);
	}
}

void WebSocketRecordPlaybackCli::RequestExit()
{
	m_exitFlag = 1;
	if (m_pHDiskReader)
	{
		m_pHDiskReader->DestroyThread(FALSE);
	}
}

bool WebSocketRecordPlaybackCli::CanReclaim()
{
	if (m_pHDiskReader && g_ThreadManager.HasThread(m_pHDiskReader))
	{
		return false;
	}
	return m_cbBusy == 0;
}

WebSocketRecordPlaybackCli::~WebSocketRecordPlaybackCli()
{
	WaitPlaybackCallbackIdle();
	printf("\033[31m[112233]======~WebSocketRecordPlaybackCli=========FILE:%s,FUC:%s,LINE:%d\033[0m\n",__FILE__,__func__,__LINE__);
	if(m_pHDiskReader)
    {
       if (m_cbBusy > 0)
       {
           m_pHDiskReader = NULL; /* B229: callback still running - leak the reader rather than free it under a live thread */
       }
       else
       {
           delete m_pHDiskReader;
           m_pHDiskReader= NULL;
       }
 	}
}

bool WebSocketRecordPlaybackCli::Start(SYSTEM_TIME startTime, int playMode, int recordType, int chn)
{
	//CGuard guard(m_Mutex);
	
	printf("WebSocketRecordPlaybackCli Start channel=%d. \n", chn);
	
	if (0 != chn)
	{
		printf("Open unsupport channel=%d, please check. \n", chn);
		return false;
	}
	
	if(m_bStart)
	{
		printf("PlaybackCli already start. \n");
		return false;
	}
	m_bStart = true;
	m_exitFlag = 0;
	m_bFinish = false;
	m_audioFormatReady = false;
	m_recordAudioFormat = WebSocket_get_cur_audio_format();
	m_hour = -1;
	m_minute = -1;
	m_second = -1;

	m_chn = chn;
	m_playMode = playMode;
	m_recordType = recordType;
	m_startTime = startTime;
	m_endTime = startTime;
	m_endTime.hour = 23;
	m_endTime.minute = 59;
	m_endTime.second = 59;

	if (m_pHDiskReader == NULL)
    {
       m_pHDiskReader = new CDevHDiskReader;
 	}

	if (GetFirstRecord(m_recordType))
	{
		SYSTEM_TIME stBegTime, stEndTime;
		timedh2sys(&stBegTime, &m_fileInfo.start_time);
		timedh2sys(&stEndTime, &m_fileInfo.end_time);

		if (timecompare(&m_startTime, &stBegTime) > 0)//
		{
			stBegTime = m_startTime;
		}

		//,
		m_videoParsePtk.Reset(true);
		m_audioParsePtk.Reset(true);
		FlushStreamCodecState();
		usleep(1000*80);
		if (m_pHDiskReader->NewLocate(m_fileInfo.disk_no, m_fileInfo.disk_part, m_fileInfo.first_clus_no, &stBegTime, &stEndTime))
		{
			StartDiskReader(chn);
			return true;
		}
		printf("PlaybackCli NewLocate failed.\n");
	}
	else
	{
		printf("PlaybackCli GetFirstRecord failed type=0x%x\n", m_recordType);
	}
	m_bStart = false;
	return false;
}

bool WebSocketRecordPlaybackCli::ReStart(SYSTEM_TIME startTime, int recordType, int chn)
{
	//
	Stop();

	Start(startTime, recordType, chn);
	return true;
}


bool WebSocketRecordPlaybackCli::Stop(bool bWaited)
{	
	//CGuard guard(m_Mutex);

	m_exitFlag = 1;	//
	
	StopDiskReader();
	usleep(1000*80);
	m_bStart = 0;
	WaitPlaybackCallbackIdle();
	
	if (m_pHDiskReader != NULL)
    {
       if (m_cbBusy > 0)
       {
           m_pHDiskReader = NULL; /* B229: leak instead of use-after-free */
       }
       else
       {
           delete m_pHDiskReader;
           m_pHDiskReader= NULL;
       }
 	}
	
	m_videoParsePtk.Reset(true);
	m_audioParsePtk.Reset(true);

	return true;
}

/* B251: the web slider sends the target speed (-4..4, 0 = 1x) in "speed". Old firmware only stepped +-1 per command
 * (and wrapped to 1x), so jumping to 2/3/4 or -2/-3/-4 never reached the target. Map directly: index = NORMAL + speed. */
bool WebSocketRecordPlaybackCli::PlayBackSetSpeed(int speed)
{
	if (speed < -4) speed = -4;
	if (speed > 4) speed = 4;
	m_playSpeed = WEB_SPEED_NORMAL + speed;
	if (m_playSpeed == WEB_SPEED_FAST_2 || m_playSpeed == WEB_SPEED_FAST_3 || m_playSpeed == WEB_SPEED_FAST_4)
	{
		m_bIFrame = false;
	}
	return true;
}

bool WebSocketRecordPlaybackCli::PlayBackControl(int type)
{	
	switch (type)
	{
		case WEB_CONTROL_PLAY:
			m_playStatus = WEB_STATUS_START;
		break;

		case WEB_CONTROL_PAUSE:
			m_playStatus = WEB_STATUS_PAUSE;
		break;

		case WEB_CONTROL_STOP:
			m_playStatus = WEB_STATUS_STOP;
		break;

		case WEB_CONTROL_SLOW:
			m_playSpeed--;
			if(m_playSpeed < WEB_SPEED_SLOW_4)
			{
				m_playSpeed = WEB_SPEED_NORMAL;
			}
		break;

		case WEB_CONTROL_FAST:
			m_playSpeed++;
			if(m_playSpeed >= WEB_SPEED_NUM)
			{
				m_playSpeed = WEB_SPEED_NORMAL;
			}
		break;
	}

	//printf("m_playStatus = %d , m_playSpeed = %d \n", m_playStatus, m_playSpeed);
	return true;
}


void WebSocketRecordPlaybackCli::ThreadProc()
{

}

bool WebSocketRecordPlaybackCli::GetFirstRecord(int recordType, uint hint, uint driver_type)
{
	uint fileNum = 1;
	CDHFile	dhFile;
	memset(&m_fileInfo, 0, sizeof(m_fileInfo));
	if(dhFile.GetList(m_chn, &m_startTime, &m_endTime, recordType, &fileNum, &m_fileInfo, hint, driver_type) && fileNum == 1)
	{
	
		printf("\033[31m[112233]==start_time:<%d:%d:%d>===end_time:<%d:%d:%d>====FILE:%s,FUC:%s,LINE:%d\033[0m\n",
		m_fileInfo.start_time.hour,m_fileInfo.start_time.minute,m_fileInfo.start_time.second,
		m_fileInfo.end_time.hour,m_fileInfo.end_time.minute,m_fileInfo.end_time.second,__FILE__,__func__,__LINE__);
		
		return true;
	}
	
	printf("\033[31m[112233]======return false;===fileNum:%d=========FILE:%s,FUC:%s,LINE:%d\033[0m\n",fileNum,__FILE__,__func__,__LINE__);
	return false;
}

bool WebSocketRecordPlaybackCli::StartDiskReader(int channel)
{
	bool bRet = true;
	int iChannel = 0;

	if (0 != channel)
	{
		printf("StartDiskReader unsupport channel=%d, please check. \n", channel);
	}

	m_chn = channel;
	m_bIFrame = false;
	
	if (WEB_STATUS_STOP == m_playStatus)
	{
		bRet = m_pHDiskReader->Start(this, (CDevHDiskReader::SIG_DEV_HDISK_READER)&WebSocketRecordPlaybackCli::OnPlayback,  channel);
		if(bRet)
		{
			printf("StartDiskReader channel:%d \n",channel);
		}
		else
		{
			printf("StartDiskReader channel:%d  failed\n",channel);
		}
	}

	m_playStatus = WEB_STATUS_START;
	m_playSpeed = WEB_SPEED_NORMAL;
	
	return bRet;
}

bool WebSocketRecordPlaybackCli::StopDiskReader(int channel)
{
	bool bRet = false;
	m_chn = channel;

	if (0 != channel)
	{
		printf("StopDiskReader unsupport channel=%d, please check. \n", channel);
	}

	if(WEB_STATUS_STOP != m_playStatus)
	{
		m_exitFlag = 1;
		m_playStatus = WEB_STATUS_PAUSE;
		
		if(m_pHDiskReader)
		{			
   	 		bRet = m_pHDiskReader->Stop(this,
                 (CDevHDiskReader::SIG_DEV_HDISK_READER)&WebSocketRecordPlaybackCli::OnPlayback);				 
		}

		if(bRet)
		{
			m_playStatus = WEB_STATUS_STOP;
			printf("StopDiskReader iChannel:%d\n",channel);
		}
		else
		{
			printf("StopDiskReader iChannel:%d failed\n",channel);
		}
	}
	
	return bRet;
}


void WebSocketRecordPlaybackCli::OnPlayback(int iCMD, CPacket *pPacket, int iCh)
{
	struct CbBusyGuard
	{
		volatile int *p;
		CbBusyGuard(volatile int *q) : p(q) { __sync_fetch_and_add(p, 1); }
		~CbBusyGuard() { __sync_fetch_and_sub(p, 1); }
	} cbBusyGuard(&m_cbBusy);
	m_cbStage = 1;
	if (1 == m_exitFlag)
	{
		return;
	}

	m_cbStage = 2;
	while(WEB_STATUS_PAUSE == m_playStatus)
	{
		if (1 == m_exitFlag)
		{
			return;
		}
		PlaybackSleep(100);
	}

	if (m_playStatus != WEB_STATUS_START)
	{
		PlaybackSleep(100);
		return;
	}
	m_cbStage = 3;

	if (HDISKREADER_CMD_FINISHED == iCMD || NULL == pPacket)
	{
		if (1 == m_exitFlag)
		{
			return;
		}
		if (false == m_bFinish)
		{
			Finish();
		}
		return;
	}
		
	m_videoParsePtk.Append(pPacket->GetBuffer(), pPacket->GetLength());	
	while(0 == m_exitFlag)
   	{
		int pos = 0;
		unsigned int iFrameLen = 0;
		int iHeadLen = 0;
		int iFrameType = 0;

		if(m_videoParsePtk.Size() <= 0)
			break;
		
		pos = GetFrameHeadInfo((uchar*)m_videoParsePtk.Buf(), m_videoParsePtk.Size(), &iFrameType, &iFrameLen, &iHeadLen);
		if(-1 == pos || iFrameLen == 0 || m_videoParsePtk.Size() < 20)
		{
			break;
		}
		/* +20320 */
		{
			unsigned int frameEnd = (unsigned int)(pos + iHeadLen) + iFrameLen;
			if(iFrameType == PACK_TYPE_FRAME_AUDIO)
			{
				if(m_videoParsePtk.Size() < frameEnd)
				{
					break;
				}
			}
			else if(m_videoParsePtk.Size() <= frameEnd + 20)
			{
				break;
			}
		}
#ifdef STQC_CRYPTO
		g_RtsCryptoTool.decrypt_video_frame(false, (uchar*)m_videoParsePtk.Buf() + pos, m_videoParsePtk.Size() - pos);
#endif

		//I
		if (m_bIFrame == false)
		{
			if (iFrameType == PACK_TYPE_FRAME_I)
			{

				int posChecck = 0;
				int a = 0;
				unsigned int b = 0;
				int c = 0;
				posChecck = GetFrameHeadInfo((uchar*)m_videoParsePtk.Buf()+iFrameLen+iHeadLen+pos,m_videoParsePtk.Size()-(int)(iFrameLen+iHeadLen+pos), &a, &b, &c);
				if (-1 == posChecck)
				{
					tracef("GetFrameHeadInfo get last Frame Info failed, m_videoParsePtk Reset. \n");
					m_videoParsePtk.Reset(true);
					m_audioParsePtk.Reset(true);
					break;
				}
				m_bIFrame = true;
			}
			else
			{
				m_videoParsePtk.Pop(NULL, iFrameLen+iHeadLen+pos);
				continue;
			}
		}
		bool streamTypeFlag = false;
		if(iFrameType == PACK_TYPE_FRAME_I)
		{
			if(m_videoParsePtk.Buf() ==NULL)
			{
				break;
			}
			uchar *head = (uchar *)m_videoParsePtk.Buf()+pos;
			if(head[5] > 1 && head[5] <= 25)
			{
		    	m_iFPS = head[5];
			}
			int streamType = m_streamType;
			if(((head[iHeadLen+4] >> 1) & 0x3F) == 32)
			{
				m_streamType = CAPTURE_COMP_H265;
			}
			else if((head[iHeadLen+4] & 0x1f) == 7)
			{
				m_streamType = CAPTURE_COMP_H264;
			}
			if(streamType != m_streamType) {
				streamTypeFlag = true;
			}
			if(m_videoParsePtk.Buf() ==NULL)
			{
				break;
			}
			m_VideoTimeStamp = GetTimeStamp((uchar*)m_videoParsePtk.Buf()+pos);
			m_VideoTimeStamp *= 1000;
			m_AudioTimeStamp = m_VideoTimeStamp;//
			
		}
		
		if(iFrameType == PACK_TYPE_FRAME_I || iFrameType == PACK_TYPE_FRAME_P || iFrameType == PACK_TYPE_FRAME_B)
		{
			m_VideoTimeStamp += 1000/m_iFPS;
		}
		else if (iFrameType == PACK_TYPE_FRAME_AUDIO)
		{

		}
		else
		{
			m_videoParsePtk.Reset(true);
			tracef("not support iFrameType=%d \n", iFrameType);
			break;
		}

		//
		
		SYSTEM_TIME st;
		GetFormatTimeSt((time_t)(m_VideoTimeStamp/1000), st);
		if(streamTypeFlag == true || m_hour != st.hour || m_minute != st.minute || m_second != st.second /*|| m_width != pFrameInfo->nWidth || m_height != pFrameInfo->nHeight*/)
		{
			m_hour = st.hour;
			m_minute = st.minute;
			m_second = st.second;

			// 
			int audioInFormat = m_audioFormatReady ? m_recordAudioFormat : WebSocket_get_cur_audio_format();

			Json::Value objData;
			objData.clear();
			objData["hour"] = Json::Value(m_hour);
			objData["minute"] = Json::Value(m_minute);
			objData["second"] = Json::Value(m_second);
			objData["streamType"] = Json::Value(m_streamType);
			objData["iAudioInFormat"] = Json::Value(audioInFormat);
			//objData["width"] = Json::Value(m_width);
			//objData["height"] = Json::Value(m_height);
			//tracef("time=========%d:%d:%d----%d \n", m_hour,m_minute,m_second,m_streamType);
			m_cbStage = 6;
			if(m_wsi && 0 == m_exitFlag)
			{
				g_CWebSocketServerManage.WebSocket_Api_RetMessageToClient(m_socket_fd, m_wsi, WEBSOCKET_CMD_SYNC_RECORD_TIMETICK, WEB_RET_OK, "update timetick sync", objData);
			}
		}

		if(m_videoParsePtk.Size() < 8 || m_videoParsePtk.Size() < pos+iHeadLen+iFrameLen)
		{
			break;
		}
		
		if (iFrameType == PACK_TYPE_FRAME_AUDIO)
		{
			uchar *audioHead = (uchar*)m_videoParsePtk.Buf() + pos;
			if(iHeadLen >= 5 && audioHead != NULL)
			{
				int fmt = WebSocket_audio_hdr_to_ws_format(audioHead[4]);
				if(!m_audioFormatReady || m_recordAudioFormat != fmt)
				{
					m_recordAudioFormat = fmt;
					m_audioFormatReady = true;
					/*  */
					m_second = -1;
				}
			}

			/*  type=1 
			 * 320256web */
			m_audioParsePtk.Reset();
			unsigned char type = 1;
			m_audioParsePtk.Append(&type, 1);
			m_audioParsePtk.Append((uchar*)m_videoParsePtk.Buf() + pos + iHeadLen, iFrameLen);
			m_cbStage = 4;
			SendVideoFrame(iFrameType, (uchar*)m_audioParsePtk.Buf(), m_audioParsePtk.Size());
			m_audioParsePtk.Reset();
		}
		else
		{
			unsigned int hdrFps = (unsigned int)m_iFPS;
			unsigned int width = 0;
			unsigned int height = 0;
			if(iFrameType == PACK_TYPE_FRAME_I)
			{
				ParseIpcVideoFrameMeta((unsigned char*)m_videoParsePtk.Buf() + pos, iHeadLen, hdrFps, width, height);
			}
			m_cbStage = 4;
			SendVideoFrame(
				iFrameType,
				(uchar*)m_videoParsePtk.Buf() + pos + iHeadLen,
				iFrameLen,
				iFrameType == PACK_TYPE_FRAME_I,
				width,
				height,
				hdrFps,
				m_VideoTimeStamp);

			//()
			int nFPS = (m_iFPS < 0 || m_iFPS > m_iMaxFPS) ? m_iMaxFPS : m_iFPS;
			if (0 == nFPS)
			{
				nFPS = m_iMaxFPS;
			}
			int ExSleep = 0;
			if (nFPS > 0)
			{
				ExSleep = S_PLAY_SPEED[m_playSpeed] * m_iMaxFPS / nFPS;
			}
			
			m_cbStage = 5;
			PlaybackSleep(ExSleep);
			if (m_playSpeed == WEB_SPEED_FAST_2 || m_playSpeed == WEB_SPEED_FAST_3 || m_playSpeed == WEB_SPEED_FAST_4)
			{
				m_bIFrame = false;
			}
		}

		m_videoParsePtk.Pop(NULL, iFrameLen+iHeadLen+pos);
		
   	} 
}

void WebSocketRecordPlaybackCli::SendVideoFrame(int FrameType, uchar *buf, int size, bool isKeyFrame, unsigned int width, unsigned int height, unsigned int fps, unsigned long long ptsMs)
{
	if (buf == NULL || size <= 0)
	{
		return;
	}

	if (PACK_TYPE_FRAME_AUDIO == FrameType)
	{
		g_CWebSocketServerManage.QueueBinaryMessage(m_socket_fd, buf, size);
		return;
	}

	bool useLegacy = !m_useH265Fmp4 && !m_useH264Fmp4 && !m_useHsdkPriProto;
	unsigned char *sendPtr = buf;
	int sendLen = size;
	std::vector<unsigned char> encodedPayload;

	if(!useLegacy)
	{
		unsigned int fpsVal = fps > 0 ? fps : (unsigned int)m_iMaxFPS;
		if(fpsVal == 0)
		{
			fpsVal = 25;
		}

		if(m_useH265Fmp4)
		{
			if(!m_h265Fmp4Muxer.AppendVideoFrame(
				buf, size, isKeyFrame, (int)width, (int)height, fpsVal, ptsMs, encodedPayload))
			{
				return;
			}
		}
		else if(m_useH264Fmp4)
		{
			if(!m_h264Fmp4Muxer.AppendVideoFrame(
				buf, size, isKeyFrame, (int)width, (int)height, fpsVal, ptsMs, encodedPayload))
			{
				return;
			}
		}
		else if(m_useHsdkPriProto)
		{
			unsigned char enc = HsdkPriVideoEncodeType(
				(m_streamType == CAPTURE_COMP_H265) ? 4 : 2, m_hsdkPriVideoEncodeType);
			if(!BuildHsdkPriVideoPacket(
				encodedPayload, buf, size,
				(unsigned int)(ptsMs & 0xffffffffULL), fpsVal, width, height, enc, isKeyFrame))
			{
				return;
			}
		}

		if(encodedPayload.empty())
		{
			return;
		}
		sendPtr = &encodedPayload[0];
		sendLen = (int)encodedPayload.size();
	}

	if(m_useH265Fmp4 || m_useH264Fmp4)
	{
		if(!m_h265Fmp4InitSent)
		{
			const std::vector<unsigned char> *initSeg = NULL;
			if(m_useH265Fmp4 && m_h265Fmp4Muxer.HasInitSegment())
			{
				initSeg = &m_h265Fmp4Muxer.GetInitSegment();
			}
			else if(m_useH264Fmp4 && m_h264Fmp4Muxer.HasInitSegment())
			{
				initSeg = &m_h264Fmp4Muxer.GetInitSegment();
			}
			if(initSeg && !initSeg->empty())
			{
				g_CWebSocketServerManage.QueueBinaryMessage(
					m_socket_fd, (unsigned char*)&((*initSeg)[0]), (int)initSeg->size());
				m_h265Fmp4InitSent = true;
			}
		}
		if(m_h265Fmp4WaitKeyFrame && !isKeyFrame)
		{
			return;
		}
	}
	else if(m_useHsdkPriProto)
	{
		if(m_h265Fmp4WaitKeyFrame && !isKeyFrame)
		{
			return;
		}
	}

	g_CWebSocketServerManage.QueueBinaryMessage(m_socket_fd, sendPtr, sendLen);

	if(isKeyFrame)
	{
		if((m_useH265Fmp4 || m_useH264Fmp4 || m_useHsdkPriProto) && m_h265Fmp4WaitKeyFrame)
		{
			m_h265Fmp4WaitKeyFrame = false;
		}
	}

#if 0
	static FILE *fp = NULL; 
	if(access("/mnt/mtd/Log/video_playback.h265", F_OK) != 0)
	{
		if(fp)
		{
			fclose(fp);
			fp = NULL;
		}
			
	}
	
	if(!fp)
	{
		fp = fopen("/mnt/mtd/Log/video_playback.h265", "a");
	}
	
	if(fp)
	{
		fwrite(buf, 1, size, fp);
		//fclose(fp);
	}
				
#endif
}

bool WebSocketRecordPlaybackCli::Finish()
{
	bool eof = false;
	if (WEB_MODE_TIME == m_playMode)
	{
		//
		if (!PlayNextRecord())
		{
			eof = true;
		}
	}
	else
	{
		eof = true;
	}
	
	if (eof)  //,
	{	
		if(WEB_MODE_NAME == m_playMode)
		{
			Json::Value objData;
			if(m_wsi && 0 == m_exitFlag)
			{
				g_CWebSocketServerManage.WebSocket_Api_RetMessageToClient(m_socket_fd, m_wsi, WEBSOCKET_CMD_RECORD_PLAY_END, WEB_RET_OK, "play end", objData);
			}
		}
		m_playStatus = WEB_STATUS_PAUSE;
		m_bFinish = true;
		m_bStart = false;
	}

	return eof;
}


bool WebSocketRecordPlaybackCli::PlayNextRecord()
{
	if (1 == m_exitFlag)
	{
		return false;
	}

	DHTIME newTime = add_time(m_fileInfo.end_time, 1);
	if (m_startTime.day != newTime.day) //2
	{
		return false;
	}

	m_startTime = m_endTime;

	if (m_searchEndTime.hour == 0 && m_searchEndTime.minute == 0 && m_searchEndTime.second == 0)
	{
		m_searchEndTime.hour = 23;
		m_searchEndTime.minute = 59;
		m_searchEndTime.second = 59;
	}
	
	m_startTime.hour = newTime.hour;
	m_startTime.minute = newTime.minute;
	m_startTime.second = newTime.second;

	m_endTime.hour = m_searchEndTime.hour;
	m_endTime.minute = m_searchEndTime.minute;
	m_endTime.second = m_searchEndTime.second;
	//m_endTime.hour = 23;
	//m_endTime.minute = 59;
	//m_endTime.second = 59;
	
	printf("\033[31m[112233]==m_startTime:<%d:%d:%d>===m_endTime:<%d:%d:%d>====FILE:%s,FUC:%s,LINE:%d\033[0m\n",
		m_startTime.hour,m_startTime.minute,m_startTime.second,
		m_endTime.hour,m_endTime.minute,m_endTime.second,__FILE__,__func__,__LINE__);	

	printf("\033[31m[112233]==m_startTime:<%d:%d:%d>===m_searchEndTime:<%d:%d:%d>====FILE:%s,FUC:%s,LINE:%d\033[0m\n",
		m_startTime.hour,m_startTime.minute,m_startTime.second,
		m_searchEndTime.hour,m_searchEndTime.minute,m_searchEndTime.second,__FILE__,__func__,__LINE__);	
	
	if(timecompare(&m_startTime, &m_endTime) > 0)//
	{
		return false;
	}
	
	//printf("\033[31m[112233]==start_time:<%d:%d:%d>===end_time:<%d:%d:%d>====FILE:%s,FUC:%s,LINE:%d\033[0m\n",
	//	m_fileInfo.start_time.hour,m_fileInfo.start_time.minute,m_fileInfo.start_time.second,
	//	m_fileInfo.end_time.hour,m_fileInfo.end_time.minute,m_fileInfo.end_time.second,__FILE__,__func__,__LINE__);
	
	if (1 == m_exitFlag)
	{
		return false;
	}

	if (GetFirstRecord(m_recordType))
	{
		if (1 == m_exitFlag)
		{
			return false;
		}
		SYSTEM_TIME stBegTime, stEndTime;
		timedh2sys(&stBegTime, &m_fileInfo.start_time);
		timedh2sys(&stEndTime, &m_fileInfo.end_time);
		if (timecompare(&stEndTime, &m_endTime) > 0)
		{
			stEndTime = m_endTime;
		}
		if (m_pHDiskReader->NewLocate(m_fileInfo.disk_no, m_fileInfo.disk_part, m_fileInfo.first_clus_no, &stBegTime, &stEndTime))
		{
			m_bIFrame = false;
			m_videoParsePtk.Reset(true);
			m_audioParsePtk.Reset(true);
			FlushStreamCodecState();
			return true;
		}
	}
	
	return false;
}

uint WebSocketRecordPlaybackCli::GetTimeStamp(uchar *datebuf)
{
    uint tmpTime = 0;

	if (0xAD010000 == *((uint *)(datebuf)))//H265
	{
		tmpTime = *((uint *)(datebuf + 12));
	}
	else
	{
		tmpTime = *((uint *)(datebuf + 8));
	}
	
    SYSTEM_TIME st;
    st.year = 2000 + (tmpTime>>26&0x3f);
    st.month = tmpTime>>22&0xf;
    st.day = tmpTime>>17&0x1f;
    st.hour = tmpTime>>12&0x1f;
    st.minute = tmpTime>>6&0x3f;
    st.second = tmpTime&0x3f;
	
	struct tm	tm;
	tm.tm_sec	= st.second;
	tm.tm_min	= st.minute;
	tm.tm_hour	= st.hour;
	tm.tm_mday	= st.day;
	tm.tm_mon	= st.month - 1;
	tm.tm_year	= st.year - 1900;
	tm.tm_isdst = -1;

	//printf("\033[1;31m[112233]=time:<%d:%d:%d %d:%d:%d>===FILE:%s,FUC:%s,LINE:%d\033[0;39m\n",
	//	st.year,st.month,st.day,st.hour,st.minute,st.second, __FILE__,__func__,__LINE__); 

    return mktime(&tm);//
}

void WebSocketRecordPlaybackCli::GetFormatTimeSt(time_t t, SYSTEM_TIME &st)
{
  struct tm *tm_t;
  tm_t = localtime(&t);
  //printf(" t = %d tm_min = %d, tm_min = %d, tm_sec = %d\n", t, tm_t->tm_hour, tm_t->tm_min, tm_t->tm_sec);
  st.year = tm_t->tm_year + 1900;
  st.month = tm_t->tm_mon + 1;
  st.day = tm_t->tm_mday;
  st.hour = tm_t->tm_hour;
  st.minute = tm_t->tm_min;
  st.second = tm_t->tm_sec;
}

/*********************************************************************************************************************************/
WebSocketRecordDownloadCli::WebSocketRecordDownloadCli(struct lws * wsi, int fd):CThread("WebSocketRecordDownloadCli", 20, g_nLogicNum)
{
	m_wsi = wsi;
	m_socket_fd = fd;
	m_bFinish = false;
	m_exitFlag = 1;
	
	memset(&m_startTime, 0, sizeof(SYSTEM_TIME));
	memset(&m_endTime, 0, sizeof(SYSTEM_TIME));

	m_pHDiskReader = NULL;
	m_playStatus = WEB_STATUS_STOP;
	m_bIFrame = false;
	m_iFPS = 25;
	m_fpsNotified = false;
	m_firstISec = -1;
	m_lastISec = -1;
	m_videoFrames = 0;
	m_framesAtLastI = 0;
}

void WebSocketRecordDownloadCli::RequestExit()
{
	m_exitFlag = 1;
	if (m_pHDiskReader)
	{
		m_pHDiskReader->DestroyThread(FALSE);
	}
}

bool WebSocketRecordDownloadCli::CanReclaim()
{
	return !(m_pHDiskReader && g_ThreadManager.HasThread(m_pHDiskReader));
}

WebSocketRecordDownloadCli::~WebSocketRecordDownloadCli()
{
	m_videoParsePtk.Reset(true);
}

bool WebSocketRecordDownloadCli::Start(SYSTEM_TIME startTime, SYSTEM_TIME endTime)
{
	m_startTime = startTime;
	m_endTime = endTime;
	m_exitFlag = 0;
	m_bFinish = false;
	m_bIFrame = false;
	m_iFPS = 25;
	m_fpsNotified = false;
	m_firstISec = -1;
	m_lastISec = -1;
	m_videoFrames = 0;
	m_framesAtLastI = 0;
	m_videoParsePtk.Reset(true);

	if (m_pHDiskReader == NULL)
    {
       m_pHDiskReader = new CDevHDiskReader;
 	}

	if (GetFirstRecord())
	{
		SYSTEM_TIME stBegTime, stEndTime;
		timedh2sys(&stBegTime, &m_fileInfo.start_time);
		timedh2sys(&stEndTime, &m_fileInfo.end_time);

		if (timecompare(&m_startTime, &stBegTime) > 0)//
		{
			stBegTime = m_startTime;
		}

		if (m_pHDiskReader->NewLocate(m_fileInfo.disk_no, m_fileInfo.disk_part, m_fileInfo.first_clus_no, &stBegTime, &stEndTime))
		{
			StartDiskReader(0);
		}
		
	}
	else
	{
		if(m_wsi)
		{
			Json::Value objData;
			g_CWebSocketServerManage.WebSocket_Api_RetMessage(m_wsi, WEBSOCKET_CMD_RECORD_DOWLOAD_END, WEB_RET_FAILURE, "Not Found Record", objData);
			return false;
		}
	}
	
	return true;
}

bool WebSocketRecordDownloadCli::Stop(bool bWaited)
{
	m_exitFlag = 1;	//
	
	StopDiskReader();
	
	if (m_pHDiskReader != NULL)
    {
       delete m_pHDiskReader;
	   
       m_pHDiskReader= NULL;
 	}
	return true;
}

void WebSocketRecordDownloadCli::ThreadProc()
{


}

bool WebSocketRecordDownloadCli::GetFirstRecord(uint hint, uint driver_type)
{
	/* [B018] chained segments touch end-to-start: pick the first file that really covers the start time */
	FILE_INFO cand[4];
	uint fileNum = 4;
	CDHFile	dhFile;
	memset(cand, 0, sizeof(cand));
	memset(&m_fileInfo, 0, sizeof(m_fileInfo));
	if(dhFile.GetList(0, &m_startTime, &m_endTime, ANY_FILE_TYPE, &fileNum, cand, hint, driver_type) && fileNum >= 1)
	{
		uint pick = 0;
		for(uint k = 0; k < fileNum && k < 4; k++)
		{
			SYSTEM_TIME fileEnd;
			timedh2sys(&fileEnd, &cand[k].end_time);
			if(timecompare(&fileEnd, &m_startTime) > 0)
			{
				pick = k;
				break;
			}
		}
		m_fileInfo = cand[pick];
	
		printf("\033[31m[112233]==start_time:<%d:%d:%d>===end_time:<%d:%d:%d>====FILE:%s,FUC:%s,LINE:%d\033[0m\n",
		m_fileInfo.start_time.hour,m_fileInfo.start_time.minute,m_fileInfo.start_time.second,
		m_fileInfo.end_time.hour,m_fileInfo.end_time.minute,m_fileInfo.end_time.second,__FILE__,__func__,__LINE__);
		
		return true;
	}
	
	printf("\033[31m[112233]======return false;===fileNum:%d=========FILE:%s,FUC:%s,LINE:%d\033[0m\n",fileNum,__FILE__,__func__,__LINE__);
	return false;
}

bool WebSocketRecordDownloadCli::StartDiskReader(int channel)
{
	bool bRet = true;
	int iChannel = 0;

	if (0 != channel)
	{
		printf("StartDiskReader unsupport channel=%d, please check. \n", channel);
	}

	if (WEB_STATUS_STOP == m_playStatus)
	{
		bRet = m_pHDiskReader->Start(this, (CDevHDiskReader::SIG_DEV_HDISK_READER)&WebSocketRecordDownloadCli::OnPlayback,  channel);
		if(bRet)
		{
			printf("StartDiskReader channel:%d \n",channel);
			m_playStatus = WEB_STATUS_START;
		}
		else
		{
			printf("StartDiskReader channel:%d  failed\n",channel);
		}
	}
	return bRet;
}

bool WebSocketRecordDownloadCli::StopDiskReader(int channel)
{
	bool bRet = false;
	//m_chn = channel;

	if (0 != channel)
	{
		printf("StopDiskReader unsupport channel=%d, please check. \n", channel);
	}

	if (WEB_STATUS_STOP != m_playStatus)
	{
		if(m_pHDiskReader)
		{			
		 		bRet = m_pHDiskReader->Stop(this,
	             (CDevHDiskReader::SIG_DEV_HDISK_READER)&WebSocketRecordDownloadCli::OnPlayback);	
				 usleep(1000*80);			 
		}

		if(bRet)
		{
			printf("StopDiskReader iChannel:%d\n",channel);
			m_playStatus = WEB_STATUS_STOP;
		}
		else
		{
			printf("StopDiskReader iChannel:%d failed\n",channel);
		}
	}
	
	return bRet;
}


bool WebSocketRecordDownloadCli::QueueDownloadFrame(unsigned char *buf, int size)
{
	if(buf == NULL || size <= 0 || 1 == m_exitFlag)
	{
		return false;
	}
	/* SDWebWait 30s idle */
	if(!g_CWebSocketServerManage.WaitClientSendQueueSpace(
			m_socket_fd,
			DOWNLOAD_QUEUE_HIGH_MSGS, DOWNLOAD_QUEUE_HIGH_BYTES,
			DOWNLOAD_QUEUE_LOW_MSGS, DOWNLOAD_QUEUE_LOW_BYTES,
			&m_exitFlag))
	{
		return false;
	}
	if(1 == m_exitFlag)
	{
		return false;
	}
	for(int retry = 0; retry < 200 && 0 == m_exitFlag; ++retry)
	{
		if(g_CWebSocketServerManage.QueueBinaryMessage(m_socket_fd, buf, size, false))
		{
			return true;
		}
		SystemMsSleep(20);
	}
	return false;
}

void WebSocketRecordDownloadCli::OnPlayback(int iCMD, CPacket *pPacket, int iCh)
{
	if (1 == m_exitFlag)
	{
		return;
	}

	while(WEB_STATUS_PAUSE == m_playStatus)
	{
		if (1 == m_exitFlag)
		{
			return;
		}
		SystemMsSleep(100);
	}
	
	if (HDISKREADER_CMD_FINISHED == iCMD || NULL == pPacket)
	{
		if (1 == m_exitFlag)
		{
			return;
		}
		if (false == m_bFinish)
		{
			PumpDownloadFrames(0);
			Finish();
		}
		return;
	}

	if(1 == m_exitFlag || NULL == m_wsi)
	{
		return;
	}

	/*  Annex-B 8  */
	m_videoParsePtk.Append(pPacket->GetBuffer(), pPacket->GetLength());
	PumpDownloadFrames(1);
}

/* I-frame header datetime (FormStdHead): sec:6 min:6 hour:5 mday:5 mon:4 year-2000:6.
 * Only differences are used, so a plain day count is enough (no time zone). */
static long long DownloadIFrameSeconds(const uchar *head)
{
	unsigned int dt = 0;
	memcpy(&dt, head + (head[3] == 0xAD ? 12 : 8), sizeof(dt));
	int sec = dt & 0x3f;
	int min = (dt >> 6) & 0x3f;
	int hour = (dt >> 12) & 0x1f;
	int mday = (dt >> 17) & 0x1f;
	int mon = (dt >> 22) & 0x0f;
	int year = 2000 + ((dt >> 26) & 0x3f);
	if (mon < 1 || mon > 12 || mday < 1 || sec > 59 || min > 59 || hour > 23)
	{
		return -1;
	}
	int y = year - (mon <= 2 ? 1 : 0);
	int era = y / 400;
	int yoe = y - era * 400;
	int doy = (153 * (mon + (mon > 2 ? -3 : 9)) + 2) / 5 + mday - 1;
	int doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
	long long days = (long long)era * 146097 + doe;
	return days * 86400LL + hour * 3600 + min * 60 + sec;
}

void WebSocketRecordDownloadCli::PumpDownloadFrames(int strictTail)
{
	while(0 == m_exitFlag)
	{
		int pos = 0;
		unsigned int iFrameLen = 0;
		int iHeadLen = 0;
		int iFrameType = 0;
		unsigned int frameEnd = 0;

		if(m_videoParsePtk.Size() <= 0)
		{
			break;
		}

		pos = GetFrameHeadInfo((uchar*)m_videoParsePtk.Buf(), m_videoParsePtk.Size(), &iFrameType, &iFrameLen, &iHeadLen);
		if(-1 == pos || iFrameLen == 0 || m_videoParsePtk.Size() < 8)
		{
			/* [B018] an invalid/odd frame header (bad fps byte, zero or oversize length) used to stall the whole
			 * download: the buffer never advanced, so nothing after that frame was ever sent although the file plays.
			 * Once enough data is buffered, drop the bad sync (or the garbage) and resynchronise on the next frame. */
			if(m_videoParsePtk.Size() >= 65536)
			{
				unsigned char *rb = (unsigned char *)m_videoParsePtk.Buf();
				unsigned int rn = (unsigned int)m_videoParsePtk.Size();
				unsigned int ri = 0;
				bool rfound = false;
				for(ri = 0; ri + 4 <= rn; ri++)
				{
					if(rb[ri] == 0x00 && rb[ri + 1] == 0x00 && rb[ri + 2] == 0x01)
					{
						unsigned char t = rb[ri + 3];
						if(t == 0xFD || t == 0xAD || t == 0xFC || t == 0xAC || t == 0xF0 || t == 0xA0)
						{
							rfound = true;
							break;
						}
					}
				}
				trace("download resync fd=%d buf=%u sync=%d at=%u pos=%d len=%u\n",
					m_socket_fd, rn, rfound ? 1 : 0, ri, pos, iFrameLen);
				m_videoParsePtk.Pop(NULL, rfound ? (ri + 4) : (rn > 24 ? rn - 24 : rn));
				continue;
			}
			break;
		}
		frameEnd = (unsigned int)(pos + iHeadLen) + iFrameLen;
		if(m_videoParsePtk.Size() < frameEnd)
		{
			break;
		}
		/*  20  */
		if(strictTail && iFrameType != PACK_TYPE_FRAME_AUDIO
			&& m_videoParsePtk.Size() <= frameEnd + 20)
		{
			break;
		}

#ifdef STQC_CRYPTO
		g_RtsCryptoTool.decrypt_video_frame(false, (uchar*)m_videoParsePtk.Buf() + pos, m_videoParsePtk.Size() - pos);
#endif

		if(false == m_bIFrame)
		{
			if(iFrameType != PACK_TYPE_FRAME_I)
			{
				m_videoParsePtk.Pop(NULL, iFrameLen + iHeadLen + pos);
				continue;
			}
			m_bIFrame = true;
		}

		if(iFrameType == PACK_TYPE_FRAME_I)
		{
			uchar *head = (uchar *)m_videoParsePtk.Buf() + pos;
			if(head != NULL && head[5] > 1 && head[5] <= 25)
			{
				m_iFPS = head[5];
			}
			if(!m_fpsNotified && m_wsi && 0 == m_exitFlag)
			{
				Json::Value objData;
				objData["nFPS"] = m_iFPS;
				g_CWebSocketServerManage.WebSocket_Api_RetMessageToClient(
					m_socket_fd, m_wsi, WEBSOCKET_CMD_RECORD_DOWLOAD, WEB_RET_OK, "download start", objData);
				m_fpsNotified = true;
			}
			long long isec = (head != NULL) ? DownloadIFrameSeconds(head) : -1;
			if(isec >= 0)
			{
				if(m_firstISec < 0)
				{
					m_firstISec = isec;
					m_videoFrames = 0;
				}
				if(isec >= m_firstISec)
				{
					m_lastISec = isec;
					m_framesAtLastI = m_videoFrames;
				}
			}
		}

		if(iFrameType == PACK_TYPE_FRAME_I || iFrameType == PACK_TYPE_FRAME_P || iFrameType == PACK_TYPE_FRAME_B)
		{
			QueueDownloadFrame(
				(uchar*)m_videoParsePtk.Buf() + pos + iHeadLen,
				(int)iFrameLen);
			m_videoFrames++;
		}
		else if(iFrameType == PACK_TYPE_FRAME_AUDIO)
		{
			QueueDownloadFrame(
				(uchar*)m_videoParsePtk.Buf() + pos,
				iHeadLen + (int)iFrameLen);
		}
		else
		{
			trace("download skip unknown frame type=%d pos=%d remain=%u\n", iFrameType, pos, (unsigned)m_videoParsePtk.Size());
			m_videoParsePtk.Pop(NULL, pos + 1);
			continue;
		}

		m_videoParsePtk.Pop(NULL, iFrameLen + iHeadLen + pos);
	}
}

bool WebSocketRecordDownloadCli::Finish()
{
	bool eof = false;

	eof = true;
	
	if (eof)  //,
	{	
		m_playStatus = WEB_STATUS_PAUSE;

		/*  */
		int waited_ms = 0;
		while(0 == m_exitFlag && waited_ms < DOWNLOAD_QUEUE_DRAIN_TIMEOUT_MS)
		{
			unsigned int msgs = 0;
			unsigned int bytes = 0;
			if(!g_CWebSocketServerManage.GetClientQueueDepth(m_socket_fd, &msgs, &bytes))
			{
				break;
			}
			if(0 == msgs)
			{
				break;
			}
			SystemMsSleep(50);
			waited_ms += 50;
		}
		
		Json::Value objData;
		/* The fps byte in the I-frame header is the configured rate; slow shutter / encoder drops can halve
		 * the real rate, which made the browser-side MP4 half as long as the recording. */
		if(m_firstISec >= 0 && m_lastISec - m_firstISec >= 10 && m_framesAtLastI > 0)
		{
			double realFps = (double)m_framesAtLastI / (double)(m_lastISec - m_firstISec);
			if(realFps >= 1.0 && realFps <= 60.0)
			{
				objData["fRealFps"] = realFps;
			}
			trace("download end fd=%d frames=%u span=%llds realFps=%.2f hdrFps=%d\n",
				m_socket_fd, m_framesAtLastI, m_lastISec - m_firstISec, realFps, m_iFPS);
		}
		if(m_wsi && 0 == m_exitFlag)
		{
			g_CWebSocketServerManage.WebSocket_Api_RetMessageToClient(m_socket_fd, m_wsi, WEBSOCKET_CMD_RECORD_DOWLOAD_END, WEB_RET_OK, "download end", objData);
		}
		
		m_bFinish = true;
		m_videoParsePtk.Reset(true);
	}

	return eof;
}