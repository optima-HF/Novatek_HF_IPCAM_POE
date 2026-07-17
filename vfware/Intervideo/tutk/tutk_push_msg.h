#ifndef __TUTK_PUSH_MESSAGE_H__
#define __TUTK_PUSH_MESSAGE_H__

#include "MultiTask/Thread.h"
#include "System/BaseTypedef.h"
#include "System/Object.h"
#include "System/Packet.h"
#include "Main.h"
#include <sys/prctl.h>
#include "IOTCAPIs.h"
#include "AVAPIs.h"
//#include "AVCommon.h"
#include "P2PCam/AVFRAMEINFO.h"
#include "P2PCam/AVIOCTRLDEFs.h"

#include "Functions/base64.h"
#include <curl/curl.h>
#include <sys/time.h>
#include <pthread.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>

typedef enum {
	/** dm push  */
	DM_PUSH_HUMAN_DETECTION = 0,
	/** dm push  */
	DM_PUSH_MOTION_DETECTION,
	/** dm push  */
	DM_PUSH_DOORBELL_RING,
	/** dm push  */
	DM_PUSH_FACE_RECOGNITION,
	/** dm push  */
	DM_PUSH_FALL_DETECTION,
	/** dm push  */
	DM_PUSH_VIDEO_CALL = 5,
	/** dm push  */
	DM_PUSH_CRY_DETECTION,
	/**  */
	DM_PUSH_RARE_SOUND,
	/** dm push  */
	DM_PUSH_ANIMAL_DETECTION,
	/**  */
	DM_PUSH_PHONE_ALARM,
	/**  */
	DM_PUSH_DEVICE_OFFLINE = 10,
	/**  */
	DM_PUSH_NO_TAPPEAR,
	/**  */
	DM_PUSH_INTELLIGENT_WATCHER,
	/**  */
	DM_PUSH_PERIMETER_INTRUSION,
	/**  */
	DM_PUSH_LINE_CROSSING,
	/** dm push, tag flag parameter */
	DM_PUSH_FLAG_MESSAGE = 15,
	DM_PUSH_FLAG_VIDEO,
	DM_PUSH_FLAG_IMAGE,
	/** dm push tag mode parameter */
	DM_PUSH_MODE_CLOUD,
	DM_PUSH_MODE_LOCAL,

	DM_PUSH_MSG_TYPE_MAX
}TUTKPushMsgEventType;

//PushMsgEventTypeNamePushMsgEventType
static const char PushMsgEventTypeName[DM_PUSH_MSG_TYPE_MAX][128] = {
	/** dm push  */
	{"human"},
	/** dm push  */
	{"motionSensor"},
	/** dm push  */
	{"doorbellRing"},
	/** dm push  */
	{"face"},
	/** dm push  */
	{"fallDetection"},
	/** dm push  */
	{"videoCall"},
	/** dm push  */
	{"babyCry"},
	/**  */
	{"rareSound"},
	/** dm push  */
	{"animal"},
	/**  */
	{"telephoneAlarm"},
	/**  */
	{"deviceOffline"},
	/**  */
	{"notappear"},
	/**  */
	{"intelligentWatcher"},
	/**  */
	{"perimeterIntrusion"},
	/**  */
	{"lineCrossing"},
	/** dm push, tag flag parameter */
	{"message"},
	{"video"},
	{"image"},
	/** dm push tag mode parameter */
	{"cloud"},
	{"local"}
	
};

/** 
* dm push  
*/
typedef enum {    
	TUTK_MSG_PUSH_URL_MAX          = 200, ///< http url length    
	TUTK_MSG_PUSH_TOKEN_MAX        = 250, ///< dm push token length    
	TUTK_MSG_PUSH_IMG_PATH_LENGTH  = 50, ///< dm push image path length    
	TUTK_MSG_PUSH_UDID_LENGTH      = 40, ///< dm push udid length    
	TUTK_MSG_PUSH_TYPE_LENGTH      = 20, ///< dm push type string length    
	TUTK_MSG_PUSH_TIMESTAMP_LENGTH = 20, ///< dm push timestamp length    
	TUTK_MSG_PUSH_TAG_LENGTH       = 200, ///< dm push tag length
} ENUM_DM_PUSH_TYPE;

typedef struct St_CurlHttpReqInfoNode {    
	char url[TUTK_MSG_PUSH_URL_MAX];    
	char img_path[TUTK_MSG_PUSH_IMG_PATH_LENGTH];    
	char token[TUTK_MSG_PUSH_TOKEN_MAX];    
	char udid[TUTK_MSG_PUSH_UDID_LENGTH + 1];    
	char timestamp_str[TUTK_MSG_PUSH_TIMESTAMP_LENGTH];    
	char tag[TUTK_MSG_PUSH_TAG_LENGTH];
} CurlHttpReqInfoNode;


typedef struct {
    CURL *curl;
    curl_mime *mime;
    struct curl_slist *headers;
    int initialized;
	int json_len;
	char json_body[256];
	long response_code;
} CurlContext;

class TUTKPushMessage
{
public:
	PATTERN_SINGLETON_DECLARE(TUTKPushMessage);
	TUTKPushMessage();
	~TUTKPushMessage();

	int CreateCurlEasy(CurlContext *ctx);
	int SendCurlEasy(CurlContext *ctx);
	int DeleteCurlEasy(CurlContext *ctx);

	int SetAlarmMessagePush(int MsgEventType, bool img_upload);

	int SetIrisSvrMessagePush(void);
	
private:
	
	void SendAlarmEasyOption(CurlContext *ctx, struct St_CurlHttpReqInfoNode *curl_info_node);
	int SendIrisSvrEasyOption(CurlContext *ctx);

public:
	char m_IsirSvrUrl[256];
		
private:
	static TUTKPushMessage *m_Instance;
	static CMutex m_mutex;
};

#define g_tutkPush (*TUTKPushMessage::instance())

#endif

