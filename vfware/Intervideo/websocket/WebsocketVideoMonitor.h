/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: WebsocketVideoMonitor.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __WEBSOCKET_VIDEO_MONITOR_H__
#define __WEBSOCKET_VIDEO_MONITOR_H__

#include "MultiTask/Thread.h"
#include "System/Object.h"
#include "Configs/ConfigManager.h"
#include "System/DevSearch.h"
#include "Functions/Snap.h"
#include "System/ABuffer.h"
#include "Devices/DevHDiskReader.h"
#include "Configs/ConfigRecord.h"
#include "H265Fmp4Muxer.h"
#include "H264Fmp4Muxer.h"
#include <vector>
#include <map>

#if defined(EDMPCLOUD) || defined(TUTK)
#include "libwebsockets_edmp/libwebsockets.h"
#include "libwebsockets_edmp/lws_config.h"
#else
#include "libwebsockets.h"
#include "lws_config.h"
#endif

using std::string;

class WebSocketVideoMonitor;
class WebSocketRecordPlaybackCli;
class WebSocketRecordDownloadCli;

#ifdef LIBACC
#ifndef USE_FAAC_ENCODER
#define USE_FAAC_ENCODER
#endif
#else
#undef USE_FAAC_ENCODER
#endif
#undef USE_FAAC_ENCODER

typedef enum{
    WEB_RET_OK              = 0,  /**/
    WEB_RET_FAILURE         = 1,  /**/
    WEB_RET_ERR_PWD         = 2,  /**/
    WEB_RET_CMD_UNKNOW      = 3,  /**/
    WEB_RET_CMD_JSON_ERROR      = 4,  /*Json*/
 	WEB_RET_CMD_NO_LOGIN      = 5,  /**/
 	WEB_RET_CMD_ERR_DEVMAX      = 6,  /**/
 	WEB_RET_CMD_NOT_SUPPORT 	= 7, /**/
 	WEB_RET_CMD_OK_REBOOT 	= 8, /*,*/
 	WEB_RET_CMD_USERNAME_ERROR 	= 9, /**/
 	WEB_RET_CMD_UPLOADING 	= 10, /**/
 	WEB_RET_CMD_CONNECTED_TIMEOUT 	= 11, /**/
 	WEB_RET_CMD_UPGRADE_FAILURE 	= 12, /**/
 	WEB_RET_CMD_UPGRADE_INVALID 	= 13, /**/
 	WEB_RET_CMD_CHANNEL_ISPLAYING 	= 14, /**/
 	WEB_RET_CMD_LOGOUT 	= 15, /*web*/
}WEBSOCKET_RET_CODE;

typedef enum{
	WEB_PTZ_STOP = 0,
	WEB_PTZ_UP = 1,
	WEB_PTZ_DOWN = 2,
	WEB_PTZ_RIGHT = 3,
	WEB_PTZ_LEFT = 4,
}WEB_CMD_PTZ;


//
typedef enum {
	WEBSOCKET_CMD_NONE = 0,
	//
	WEBSOCKET_CMD_GET_CAMERA_ENCODE = 1, //
	
	WEBSOCKET_CMD_GET_CAMERA_PRIVACY_MASK = 2, //
	WEBSOCKET_CMD_SET_CAMERA_PRIVACY_MASK = 3, //
	
	WEBSOCKET_CMD_GET_CAMERA_MOTION_DETECT = 4,	//
	WEBSOCKET_CMD_SET_CAMERA_MOTION_DETECT = 5,	//

	WEBSOCKET_CMD_GET_CAMERA_OVERLAY = 22,//
	WEBSOCKET_CMD_MODIFY_CAMERA_OVERLAY = 23,//

	WEBSOCKET_CMD_SET_CAMERA_PTZ_CTRL = 24, //

	//
	WEBSOCKET_CMD_EXPORT_SYS_CONFIG_PACK = 259,//
	//
	WEBSOCKET_CMD_IMPORT_SYS_CONFIG = 261,//
	WEBSOCKET_CMD_IMPORT_SYS_CONFIG_PROGRESS = 262,//

	//
	WEBSOCKET_CMD_REMOTE_UPGRADE = 270,//
	WEBSOCKET_CMD_REMOTE_UPGRADE_PROGRESS = 271,//

	//
	WEBSOCKET_CMD_REQUEST_VIDEO_PLAY = 800, //
	//
	WEBSOCKET_CMD_REQUEST_AUDIO_TALK = 801, //

	//Target Information
	WEBSOCKET_CMD_FACE_META_SUBSCRIBE = 820,   //
	WEBSOCKET_CMD_FACE_META_UNSUBSCRIBE = 821, //
	WEBSOCKET_CMD_FACE_META_PUSH = 822,        //
	
	//
	WEBSOCKET_CMD_REQUEST_RECORD_PLAY = 900, //
	WEBSOCKET_CMD_SYNC_RECORD_TIMETICK = 901, //
	WEBSOCKET_CMD_RECORD_PLAY_CONTROL = 902, //
	WEBSOCKET_CMD_RECORD_PLAY_END = 903, //

	//
	WEBSOCKET_CMD_RECORD_DOWLOAD = 910, //
	WEBSOCKET_CMD_RECORD_DOWLOAD_END = 911, //

	WEBSOCKET_CMD_REQ_CLOSE_SOCKET = 999, //
}WEBSOCKET_CMDID;


typedef struct{
	bool bTransmitBinary;
	char cFilename[128];
	int iFileType; /*0:   1:NVR 2:IPC 3:*/
	int allRcvSize;
	unsigned short audioType;
	void *pContext;
}StFileTransmitInfo;


/**/
typedef struct{
	struct lws *wsi;
	struct lws_context *context;
	int socket_fd;
	int isPreview; /*1 2 3 4*/
	char clientIP[32];
	char webSessionID[32];
	WebSocketRecordPlaybackCli *pVideoRecordPlayer;
	WebSocketRecordDownloadCli *pVideoRecordDownload;
	struct lws_ring *ring; // LWS_CALLBACK_SERVER_WRITEABLE
	bool write_pending;    // 
	bool drop_pending;     // 
	unsigned int queued_bytes; // ringpayload(LWS_PRE)
	StFileTransmitInfo stFileTransmitInfo;
}StWebClientInfo;

typedef struct _overlay_rect{
	int x;
	int y;
	int w;
	int h;
}StOverlayRect;



class CWebSocketServerManage:public CThread
{
public:
	PATTERN_SINGLETON_DECLARE(CWebSocketServerManage);
	CWebSocketServerManage();
	~CWebSocketServerManage();

	bool Start();
	bool Stop(bool bWaited = false);

public:	
	static int callback_minimal_server_echo(struct lws *wsi, enum lws_callback_reasons reason, void *user, void *in, size_t len);
	static void __minimal_destroy_message(void *_msg);

	int LWSL_SendTextMessage(int cmd, struct lws *wsi, const char *data, int size);
	
	int LWSL_SendBinaryMessage(struct lws *wsi, unsigned char *data, int size);
	
	bool WebSocket_Api_RetMessage(struct lws *wsi, int cmd, WEBSOCKET_RET_CODE ret, string message, Json::Value &data);
	bool WebSocket_Api_RetMessageToClient(int socket_fd, struct lws *wsi, int cmd, WEBSOCKET_RET_CODE ret, string message, Json::Value &data);
	void RetireRecordClient(WebSocketRecordPlaybackCli *pPlayer, WebSocketRecordDownloadCli *pDownload);
	// 
	bool QueueBinaryMessage(int socket_fd, unsigned char *data, int size, bool drop_on_overflow = true);
	bool QueueTextMessage(int socket_fd, const char *data, int size);
	// (/)false
	bool GetClientQueueDepth(int socket_fd, unsigned int *waiting_msgs, unsigned int *queued_bytes);
	// exit_flagfalse
	bool WaitClientSendQueueSpace(int socket_fd,
		unsigned int high_msgs, unsigned int high_bytes,
		unsigned int low_msgs, unsigned int low_bytes,
		int *exit_flag);
	void PumpWritable(struct lws_context *ctx);
	void MarkClientQueueDrop(int socket_fd);
	void SetWritablePumpPending(struct lws_context *ctx);
	bool ReadWritablePumpPending(struct lws_context *ctx);

	/**  WS FACE_CAPTURE */
	void NotifyFaceMetaPush(CPacket *pPacket, const void *pFaceMetaData);
	/**  */
	void UnsubscribeFaceMetaByFd(int socket_fd);
	/**  */
	bool HasActiveAudioTalk();
	
private:
	void ThreadProc();

	//
	bool OnMessageProcess(struct lws *wsi, string &reqData);

	bool WebSocket_Api_FaceMetaSubscribe(struct lws *wsi, string &reqData, string &rspData);
	bool WebSocket_Api_FaceMetaUnsubscribe(struct lws *wsi, string &reqData, string &rspData);

	//
	bool WebSocket_Api_RequestPlayVideo(struct lws *wsi, string &reqData, string &rspData);
	//
	bool WebSocket_Api_RequestPlayAudio(struct lws *wsi, string &reqData, string &rspData);

	//
	bool WebSocket_Api_GetCameraEncodeInfo(struct lws *wsi, string &reqData, string &rspData);

	//
	bool WebSocket_Api_RequestPlayRecord(struct lws *wsi, string &reqData, string &rspData);

	//
	bool WebSocket_Api_PlayRecordControl(struct lws *wsi, string &reqData, string &rspData);

	bool WebSocket_Api_SetVideoOSDPosition(struct lws *wsi, string &reqData, string &rspData);

	bool WebSocket_Api_GetVideoOSDPosition(struct lws *wsi, string &reqData, string &rspData);

	//
	bool WebSocket_Api_RequestRecordDownload(struct lws *wsi, string &reqData, string &rspData);

	bool WebSocket_Api_GetVideoMotionDetect(struct lws *wsi, string &reqData, string &rspData);
	
	bool WebSocket_Api_SetVideoMotionDetect(struct lws *wsi, string &reqData, string &rspData);

	bool WebSocket_Api_SetCameraPTZCtrl(struct lws *wsi, string &reqData, string &rspData);
	bool WebSocket_Api_RemoteUpgrade(struct lws *wsi, string &reqData, string &rspData);
	bool WebSocket_Api_Import_Cfg(struct lws *wsi, string &reqData, string &rspData);
	bool WebSocket_Api_Export_Cfg(struct lws *wsi, string &reqData, string &rspData);
	bool WebSocket_Binary_ImportSystemConfig(struct lws *wsi, char *buffer, int size, int flag,unsigned int totalSize,void * pContext);


	// WSS (WebSocket Secure) 
	bool isWSSConnection(struct lws *wsi);
	bool checkAppwebHttpsStatus();

private:
	bool _isJsonData(string &data);
	int FindSocketFdByWsi(struct lws *wsi);
	int LocateClientFd(struct lws *wsi);
	int FindAudioPlaySocket(int ignoreFd = -1);
	void RollbackAudioTalkMark(int fd, struct lws *wsi, int prevPreview, int prevFileType, bool prevBinary, unsigned short prevAudioType);
	StOverlayRect _getCameraOverlayDevToWebMappingRange(StOverlayRect rect, bool isTimeSet, int sStringLen);
	StOverlayRect _getCameraOverlayWebToDevMappingRange(StOverlayRect rect, bool isTimeSet, int sStringLen);
	bool OnBinaryProcess(struct lws *wsi, char *buffer, int size, int flag) ;
	bool WebSocket_Binary_UpgradeIPCSystem(struct lws *wsi, char *buffer, int size, int flag, const string &filename);
	int UpgradeSystem(string &filepath);
	int PutAuidoOutData(int socket_fd, const unsigned char *buf, unsigned int len, unsigned short codec_id);

private:
	typedef struct {
		int socket_fd;
		int chn;
		char sessionID[32];
		std::vector<int> types; /* empty = all types */
	} StFaceWsSub;

	static std::map<int, StWebClientInfo> m_webclientMap; //
	static CMutex m_mutex;
	CMutex m_binaryWriteMute;
	CMutex m_ringMutex;
	CMutex m_faceSubMutex;
	std::map<int, StFaceWsSub> m_faceSubMap; /* key: socket_fd */
	struct lws_context *m_ws_context; 
	volatile bool m_wsPumpPending;
	volatile bool m_wssPumpPending;
};

#define g_CWebSocketServerManage (*CWebSocketServerManage::instance())

// WSS
class CWebSocketServerManageWSS : public CThread
{
public:
	PATTERN_SINGLETON_DECLARE(CWebSocketServerManageWSS);
	
	CWebSocketServerManageWSS();
	~CWebSocketServerManageWSS();

	bool Start();
	bool Stop(bool bWaited = false);

private:
	virtual void ThreadProc() override;
	
	struct lws_context *m_wss_context;
};

#define g_CWebSocketServerManageWSS (*CWebSocketServerManageWSS::instance())

/***************************************************************************************************************/
// Frame type
typedef enum
{
    WEB_E_VIDEO_PB_FRAME = 0,
    WEB_E_VIDEO_I_FRAME,
    WEB_E_VIDEO_TS_FRAME,
    WEB_E_AUDIO_FRAME,
    WEB_E_MEDIA_FRAME_TYPE_MAX
}WEB_MEDIA_FRAME_TYPE_E;


class WebSocketVideoMonitor:public CThread
{
		/*socket*/
	typedef struct{
		struct lws *wsi;
		int socket_fd;
		int streamType;
		bool needKeyFrame;
		bool h265Fmp4InitSent;
		bool h265Fmp4WaitKeyFrame;
		unsigned long long startTimeTick;//,10
	}StReqSocketInfo;

	typedef struct PACKET_CAPTURE {
		int chn;
		CPacket* pPacket;
		uint dwStreamType;
	}PACKET_CAPTURE;

	typedef std::list<PACKET_CAPTURE> PACKET_LIST;
	
public:
	PATTERN_SINGLETON_DECLARE(WebSocketVideoMonitor);
	
	WebSocketVideoMonitor();
	~WebSocketVideoMonitor();
	
	bool StartPlay(struct lws * wsi, int streamType, int fd, int isAudio = 0, int preferLowLatency = 1, const string &codec = "", const string &resolution = "", const string &codecHint = "");

	bool PopSocketFromList(int socketfd, struct lws *wsi);

	int GetSocketListSize(void);

	bool HasSocket(int socketfd);

	void Stop(void);

	void SwitchToRecord();


	
private:	
	bool Start(void);

	virtual void ThreadProc();

	bool PacketCompleteVideoFrame(CPacket *pPacket);

	bool StartStreamCapture();

	bool StopStreamCapture(int streamType);

	int OnVideoData(int iChannel, uint iCodeType, CPacket *pPacket);
	
	void OnCapture(int iChannel, uint iStreamType, CPacket *pPacket);

	int ClearPacketList();

	int SendVideoData(uchar *pData, unsigned int iLen, unsigned char iChannel, unsigned char iStreamType, unsigned char FrameType);
#ifdef USE_FAAC_ENCODER
	void ResetAudioAacTranscoder(bool releaseBuffers = false);
	int BuildWebSocketAacAudioPacket(const unsigned char *pData, unsigned int iLen, int audioType);
#endif

	void onConfigEncode(CConfigEncode& cConfigEncode, int& iRet);

	void UpdateQueuePolicy(int preferLowLatency, const string &codec, const string &resolution, const string &codecHint);
	void FlushStreamCodecState();

private:
	int m_streamType;
	bool m_exit;
	CMutex m_Mutex;
	std::list<StReqSocketInfo> m_socketList; //socket

	uint		m_packet_count;
	PACKET_LIST m_packet_list;
	CMutex		m_mutex_list;

	bool		m_bMainStreamStart;//
	bool		m_bSubStreamStart;//

	unsigned int m_MainPts; //,
	unsigned int m_AudioPts; //,
	unsigned int m_SubPts; //,

	CConfigEncode	m_cCfgEncode;
	int			m_MainFps;  //
	int			m_MainAudio;//

	int			m_SubFps;  //
	int			m_SubAudio;//
	
	CABuffer	m_ptkBufMain;
	CABuffer	m_ptkBufSub;
	CABuffer	m_ptkBufAudio;//,320
	CABuffer	m_ptkBufAudioTmp;//
#ifdef USE_FAAC_ENCODER
	int m_WebAudioSrcType;
	void *m_WebAudioFaacHandle;
	unsigned long m_WebAudioFaacInSamples;
	unsigned long m_WebAudioFaacMaxOutBytes;
	unsigned char *m_WebAudioFaacBuff;
	unsigned int m_WebAudioFaacBuffLen;
	short *m_WebAudioPcmInBuff;
	unsigned int m_WebAudioPcmInBuffLen;
	short *m_WebAudioPcm16kBuff;
	unsigned int m_WebAudioPcm16kBuffLen;
	short *m_WebAudioAacFifoBuff;
	unsigned int m_WebAudioAacFifoBuffLen;
	unsigned int m_WebAudioAacFifoSampleCount;
	int m_WebAudioG726NibbleOrder;
	void *m_WebAudioG726DecoderState;
#endif

private:
	int m_encodeType;
	bool m_useH265Fmp4;
	bool m_useH264Fmp4;
	bool m_useHsdkPriProto;
	unsigned char m_hsdkPriVideoEncodeType;
	H265Fmp4Muxer m_h265Fmp4Muxer;
	H264Fmp4Muxer m_h264Fmp4Muxer;
	unsigned long long m_videoPtsMs;

};

#define g_WebSocketVideoMonitor (*WebSocketVideoMonitor::instance())

void WebSocketRequestAudioTranscoderReset(void);

/***********************************************************************************************************************************************/


typedef enum web_play_speed
{
	WEB_SPEED_NORMAL = 4,
	WEB_SPEED_FAST_1 = 5,
	WEB_SPEED_FAST_2 = 6,
	WEB_SPEED_FAST_3 = 7,
	WEB_SPEED_FAST_4 = 8,
	WEB_SPEED_SLOW_1 = 3,
	WEB_SPEED_SLOW_2 = 2,
	WEB_SPEED_SLOW_3 = 1,
	WEB_SPEED_SLOW_4 = 0,
	WEB_SPEED_NUM = 9
}WEB_PLAY_SPEED;

typedef enum web_play_status
{
	WEB_STATUS_START,
	WEB_STATUS_PAUSE,
	WEB_STATUS_RESUME,
	WEB_STATUS_STOP,
	WEB_STATUS_NR
}WEB_PLAY_STATUS;


typedef enum web_play_mode
{
	WEB_MODE_NAME,
	WEB_MODE_TIME,
	WEB_MODE_NR
}WEB_PLAY_MODE;
	
static int S_PLAY_SPEED[WEB_SPEED_NUM] = {200, 160, 120, 80, 27, 15, 400, 200, 100}; //
class WebSocketRecordPlaybackCli:public CThread
{
	typedef enum web_play_control
	{
		// 1: 2:  3: 4: 5:
		WEB_CONTROL_NONE = 0,
		WEB_CONTROL_PLAY,
		WEB_CONTROL_PAUSE,
		WEB_CONTROL_STOP,  
		WEB_CONTROL_SLOW,
		WEB_CONTROL_FAST,
		WEB_CONTROL_NR
	}WEB_PLAY_CONTROL;

public:
	WebSocketRecordPlaybackCli(struct lws * wsi, int fd);
	~WebSocketRecordPlaybackCli();
	void RequestExit();
	bool CanReclaim();
	bool Start(SYSTEM_TIME startTime, int playMode = WEB_MODE_TIME, int recordType = ANY_FILE_TYPE, int chn = 0);

	bool ReStart(SYSTEM_TIME startTime, int recordType, int chn);

	bool Stop(bool bWaited = false);

	bool PlayBackControl(int type);
	bool PlayBackSetSpeed(int speed);

	void SetPlayConfig(int preferLowLatency = 1, const string &codec = "", const string &resolution = "", const string &codecHint = "");
	
private:
	virtual void ThreadProc();

	bool GetFirstRecord(int recordType = ANY_FILE_TYPE, uint hint = 0, uint driver_type = 3);

	bool StartDiskReader(int channel = 0);

	bool StopDiskReader(int channel = 0);

	void WaitPlaybackCallbackIdle();
	void OnPlayback(int iCMD, CPacket *pPacket, int iCh);

	void SendVideoFrame(int FrameType, uchar *buf, int size, bool isKeyFrame = false, unsigned int width = 0, unsigned int height = 0, unsigned int fps = 25, unsigned long long ptsMs = 0);

	bool Finish();

	bool PlayNextRecord();

	uint GetTimeStamp(uchar *datebuf);

	void GetFormatTimeSt(time_t t, SYSTEM_TIME &st);

	void UpdateQueuePolicy(int preferLowLatency, const string &codec, const string &resolution, const string &codecHint);
	void FlushStreamCodecState();
	
private:
	struct lws * m_wsi;
	int m_socket_fd;
	CMutex m_Mutex;
	
	int m_chn;
	int m_recordType;
	FILE_INFO				m_fileInfo;
	SYSTEM_TIME				m_startTime;//
	SYSTEM_TIME				m_endTime;//

	SYSTEM_TIME				m_searchEndTime;//
	
	CABuffer				m_videoParsePtk;//
	CABuffer				m_audioParsePtk;//

	int						m_iFPS;
	uint					m_iMaxFPS;

	unsigned long long int	m_VideoTimeStamp;//,
	unsigned long long int	m_AudioTimeStamp;//,

	int						m_playStatus;	//
	int						m_playSpeed;	//
	int						m_playMode; 	//
	int						m_exitFlag;
	volatile int			m_cbBusy;	/* B221: OnPlayback in flight, Stop/dtor wait for 0 before freeing buffers */
	volatile int			m_cbStage;	/* B229: where OnPlayback currently is (1 enter 2 pause 3 parse 4 send 5 pace 6 tick) */
	void PlaybackSleep(int ms);	/* B229: sleep in 20ms slices, returns early on m_exitFlag */
	
	CDevHDiskReader			*m_pHDiskReader;
	bool					m_bStart; //
	bool					m_bIFrame;//I
	bool					m_bFinish; //

	int m_hour , m_minute, m_second;  //
	int m_width, m_height;  //
	int m_streamType;  //
	int m_recordAudioFormat; // (web iAudioInFormat)
	bool m_audioFormatReady;

	unsigned long long m_timetick;

	bool m_useH265Fmp4;
	bool m_useH264Fmp4;
	bool m_useHsdkPriProto;
	unsigned char m_hsdkPriVideoEncodeType;
	bool m_h265Fmp4InitSent;
	bool m_h265Fmp4WaitKeyFrame;
	H265Fmp4Muxer m_h265Fmp4Muxer;
	H264Fmp4Muxer m_h264Fmp4Muxer;
};

/********************************************************************************************************************************/

class WebSocketRecordDownloadCli:public CThread
{
public:
	WebSocketRecordDownloadCli(struct lws * wsi, int fd);
	~WebSocketRecordDownloadCli();
	void RequestExit();
	bool CanReclaim();
	
	bool Start(SYSTEM_TIME startTime, SYSTEM_TIME endTime);

	bool Stop(bool bWaited = false);

private:
	virtual void ThreadProc();

	bool GetFirstRecord(uint hint = 0, uint driver_type = 3);

	bool StartDiskReader(int channel = 0);

	bool StopDiskReader(int channel = 0);

	void OnPlayback(int iCMD, CPacket *pPacket, int iCh);

	/* strictTail=1  20  0  */
	void PumpDownloadFrames(int strictTail);

	/*  Annex-B 8  MP4 */
	bool QueueDownloadFrame(unsigned char *buf, int size);

	bool Finish();
	
private:
	struct lws * m_wsi;
	int m_socket_fd;
	bool m_bFinish;
	int m_exitFlag;
	SYSTEM_TIME				m_startTime;//
	SYSTEM_TIME				m_endTime;//

	int						m_playStatus;	//
	CDevHDiskReader			*m_pHDiskReader;
	FILE_INFO				m_fileInfo;

	CABuffer				m_videoParsePtk;	//
	bool					m_bIFrame;		//I
	int						m_iFPS;
	bool					m_fpsNotified;
	long long				m_firstISec;		/* wall clock of the first / latest I frame sent, -1 = none */
	long long				m_lastISec;
	unsigned int			m_videoFrames;
	unsigned int			m_framesAtLastI;	/* video frames sent before the latest I frame */
	
};


#endif