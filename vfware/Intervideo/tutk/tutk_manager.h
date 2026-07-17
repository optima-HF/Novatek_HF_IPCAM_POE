#ifndef __TUTK_MANAGR_H__
#define __TUTK_MANAGR_H__

#include "System/ABuffer.h"
#include <unistd.h>
#include "Main.h"
#include "System/Object.h"
#include "System/Packet.h"
#include "System/AppEvent.h"			/**/
#include "Functions/Record.h"
#include "Functions/Snap.h"
#include "Functions/DriverManager.h"
#include "MultiTask/Thread.h"
#include "Configs/ConfigManager.h"
#include "Configs/ConfigEvents.h"
#include "APIs/Ptz.h"
#include "Functions/SDRecord.h"
#include "Devices/DevHDiskReader.h"
#include "Configs/ConfigRecord.h"
#include "ez_libs/ezutil/md5.h"
#include "Functions/Upgrader.h"
#include "MultiTask/Thread.h"

#include "IOTCAPIs.h"
#include "AVAPIs.h"
#include "P2PCam/AVFRAMEINFO.h"
#include "P2PCam/AVIOCTRLDEFs.h"
#include "tutk_playback.h"
#include "tutk_push_msg.h"

#define MAX_CLIENT_NUMBER	5
#define MAX_UID_LENGTH 32
#define VIDEO_BUF_SIZE	(1024 * 300)
#define AUDIO_BUF_SIZE	1024

#define ENABLE_DTLS 1        // enable/disable DTLS encryption of AV data
#define ENABLE_RESEND 1      // enable/disable reliable data transfer

#define ENABLE_EMULATOR 0    // enable/disable the emulator stream for sample use only
#define ENABLE_DASA 0        // enable/disable the function of DASA 
#define ENABLE_TOKEN_AUTH 0  // enable/disable the function relate to token auth

#define SERVTYPE_STREAM_SERVER 0

#define FPS 30   // Video FPS

#define AUDIO_FORMAT_PCM  // modify this define for test which audio format

#ifdef AUDIO_FORMAT_PCM
#define AUDIO_FRAME_SIZE 640
#define AUDIO_FPS 25
#define AUDIO_CODEC 0x8C

#elif defined (AUDIO_FORMAT_ADPCM)
#define AUDIO_FRAME_SIZE 160
#define AUDIO_FPS 25
#define AUDIO_CODEC 0x8B

#elif defined (AUDIO_FORMAT_SPEEX)
#define AUDIO_FRAME_SIZE 38
#define AUDIO_FPS 56
#define AUDIO_CODEC 0x8D

#elif defined (AUDIO_FORMAT_MP3)
#define AUDIO_FRAME_SIZE 380
#define AUDIO_FPS 32
#define AUDIO_CODEC 0x8E

#elif defined (AUDIO_FORMAT_SPEEX_ENC)
#define AUDIO_FRAME_SIZE 160
#define AUDIO_ENCODED_SIZE 160
#define AUDIO_FPS 56
#define AUDIO_CODEC 0x8D

#elif defined (AUDIO_FORMAT_G726_ENC)
#define AUDIO_FRAME_SIZE 320
#define AUDIO_ENCODED_SIZE 40
#define AUDIO_FPS 50
#define AUDIO_CODEC 0x8F

#elif defined (AUDIO_FORMAT_G726)
#define AUDIO_FRAME_SIZE 40
#define AUDIO_FPS 50
#define AUDIO_CODEC 0x8F
#endif

//#define QLOG_INFO(fmt,args...) printf ("\033[1;32;40m[LOG]%s[%d]\033[0m"fmt ,__FUNCTION__,__LINE__, ##args)
#define QLOG_INFO(fmt, args...) \
    do { \
        time_t rawtime; \
        struct tm *timeinfo; \
        char timebuf[20]; \
        time(&rawtime); \
        timeinfo = localtime(&rawtime); \
        strftime(timebuf, sizeof(timebuf), "%Y-%m-%d %H:%M:%S", timeinfo); \
        printf("\033[1;32;40m[LOG][%d][%s]\033[0m" fmt, __LINE__, timebuf, ##args); \
    } while (0)

//#define QLOG_WAR(fmt,args...) printf ("\033[1;33;40m[WAR]%s[%d]\033[0m"fmt ,__FUNCTION__,__LINE__, ##args)
#define QLOG_WAR(fmt, args...) \
    do { \
        time_t rawtime; \
        struct tm *timeinfo; \
        char timebuf[20]; \
        time(&rawtime); \
        timeinfo = localtime(&rawtime); \
        strftime(timebuf, sizeof(timebuf), "%Y-%m-%d %H:%M:%S", timeinfo); \
        printf ("\033[1;33;40m[WAR]%s[%d][%s]\033[0m" fmt ,__FUNCTION__,__LINE__, timebuf, ##args); \
    } while (0)
    

//#define QLOG_ERR(fmt,args...) printf ("\033[1;31;40m[ERR]%s[%d]\033[0m"fmt ,__FUNCTION__,__LINE__, ##args)
#define QLOG_ERR(fmt, args...) \
    do { \
        time_t rawtime; \
        struct tm *timeinfo; \
        char timebuf[20]; \
        time(&rawtime); \
        timeinfo = localtime(&rawtime); \
        strftime(timebuf, sizeof(timebuf), "%Y-%m-%d %H:%M:%S", timeinfo); \
        printf ("\033[1;31;40m[ERR]%s[%d][%s]\033[0m" fmt ,__FUNCTION__,__LINE__, timebuf, ##args); \
    } while (0)


typedef struct _AV_Client
{
	int avIndex;
	unsigned char bEnableAudio;
	unsigned char bEnableVideo;
	unsigned char bEnableSpeaker;
	unsigned char bStopPlayBack;
	unsigned char bPausePlayBack;
    unsigned char bTwoWayStream;
	unsigned char bPlayBack;
	unsigned char bWaitKeyFrame;
	int speakerCh;
	int playBackCh;
	pthread_t speakerThreadId;
	SMsgAVIoctrlPlayRecord playRecord;
	TUTKPlayBackCli *pPlayBackRecord;
	TUTKRecordDownloadCli *pRecordDownload;
	pthread_rwlock_t sLock;
	unsigned char bStreamType;
	unsigned char bPlayPause; 
	unsigned char bDownload;
#if ENABLE_DASA
    int doCleanBuffer;
    int doCleanBufferDone;
#endif
}AV_Client;

typedef struct{
	int isspeak;
    char uid[32];
	char model[16];//
	char vendor[12];//
	char verison[32];
	char verNum[4];
	char name[24];
}StDevInfo;


void regedit_client_to_video(int SID, int avIndex);
void unregedit_client_from_video(int SID);
void regedit_client_to_audio(int SID, int avIndex);
void unregedit_client_from_audio(int SID);
void regedit_client_stream_mode(int SID, int streamMode);

class TUTKCloud: public CThread
{
public:
	PATTERN_SINGLETON_DECLARE(TUTKCloud);
    TUTKCloud();
    ~TUTKCloud();

	bool Start();
	bool Stop(bool bWaited = false);
	int SetSdStatus(int sdStatus);

	int SetIrisServerUrl(const char *realm, const char *sessionId, const char *region);
	
	static void Handle_IOCTRL_Cmd(int SID, int avIndex, char *buf, int type);
	static int TUTKCmd_Api_StartVideoLive(int SID, int avIndex, char *buf);
	static int TUTKCmd_Api_StopVideoLive(int SID, int avIndex, char *buf);
	static int TUTKCmd_Api_StartAudioLive(int SID, int avIndex, char *buf);
	static int TUTKCmd_Api_StopAudioLive(int SID, int avIndex, char *buf);
	static int TUTKCmd_Api_GetAudioFormat(int SID, int avIndex, char *buf);
	static int TUTKCmd_Api_SpeakerStart(int SID, int avIndex, char *buf);
	static int TUTKCmd_Api_SpeakerStop(int SID, int avIndex, char *buf);
	static int TUTKCmd_Api_SetRecordMode(int SID, int avIndex, char *buf);
	static int TUTKCmd_Api_GetRecordMode(int SID, int avIndex, char *buf);
	
	static int TUTKCmd_Api_GetDeviceInfo(int SID, int avIndex, char *buf);	
	static int TUTKCmd_Api_GetDeviceInfoEx(int SID, int avIndex, char *buf);
	static int TUTKCmd_Api_SetDeviceStreamCtrl(int SID, int avIndex, char *buf); 
	static int TUTKCmd_Api_GetDeviceStreamCtrl(int SID, int avIndex, char *buf);
	static int TUTKCmd_Api_SetMotionDetect(int SID, int avIndex, char *buf);
	static int TUTKCmd_Api_GetMotionDetect(int SID, int avIndex, char *buf);
	static int TUTKCmd_Api_GetSupportStream(int SID, int avIndex, char *buf);
	static int TUTKCmd_Api_SetPassword(int SID, int avIndex, char *buf);
	static int TUTKCmd_Api_GetVideoMode(int SID, int avIndex, char *buf);
	static int TUTKCmd_Api_SetVideoMode(int SID, int avIndex, char *buf);
	
	static int TUTKCmd_Api_SetRebootDevice(int SID, int avIndex, char *buf);
	static int TUTKCmd_Api_CheckOTASupport(int SID, int avIndex, char *buf);
	
	static int TUTKCmd_Api_GetHumanDetectConfig(int SID, int avIndex, char *buf);
	static int TUTKCmd_Api_SetHumanDetectConfig(int SID, int avIndex, char *buf);

	static int TUTKCmd_Api_GetPilotLamp(int SID, int avIndex, char *buf);
	static int TUTKCmd_Api_SetPilotLamp(int SID, int avIndex, char *buf);

	static int TUTKCmd_Api_GetNightVision(int SID, int avIndex, char *buf);
	static int TUTKCmd_Api_SetNightVision(int SID, int avIndex, char *buf);

	static int TUTKCmd_Api_GetSummerTime(int SID, int avIndex, char *buf);
	static int TUTKCmd_Api_SetSummerTime(int SID, int avIndex, char *buf);

	static int TUTKCmd_Api_GetProfile(int SID, int avIndex, char *buf);
	
	static int TUTKCmd_Api_GetTimeZone(int SID, int avIndex, char *buf);
	static int TUTKCmd_Api_SetTimeZone(int SID, int avIndex, char *buf);

	static int TUTKCmd_Api_GetIntelligentDetection(int SID, int avIndex, char *buf);
	static int TUTKCmd_Api_SetIntelligentDetection(int SID, int avIndex, char *buf);

	static int TUTKCmd_Api_FormatExtStorage(int SID, int avIndex, char *buf);
	static int TUTKCmd_Api_GetMotionTracking(int SID, int avIndex, char *buf);
	static int TUTKCmd_Api_SetMotionTracking(int SID, int avIndex, char *buf);
	static int TUTKCmd_Api_PTZCommand(int SID, int avIndex, char *buf);
	static int TUTKCmd_Api_SupportCloud(int SID, int avIndex, char *buf);
	static int TUTKCmd_Api_SetTimeSync(int SID, int avIndex, char *buf);
	static int TUTKCmd_Api_GetWifiScanfResultInfo(int SID, int avIndex, char *buf);
	static int TUTKCmd_Api_SetWifiConnectInfo(int SID, int avIndex, char *buf);
	static int TUTKCmd_Api_ResetDevice(int SID, int avIndex, char *buf);
	static int TUTKCmd_Api_GetVoiceFileList(int SID, int avIndex, char *buf);
	static int TUTKCmd_Api_GetSupportDoubleVideo(int SID, int avIndex, char *buf);
	static int TUTKCmd_Api_GetSDInfo(int SID, int avIndex, char *buf);
	static int TUTKCmd_Api_GetChannelName(int SID, int avIndex, char *buf);
	static int TUTKCmd_Api_SetChannelName(int SID, int avIndex, char *buf);
	static int TUTKCmd_Api_OTAUpgrade(int SID, int avIndex, char *buf);
	
	//UTC
	static void DeviceTimeToUTCManual(SYSTEM_TIME *stDeviceTime, SYSTEM_TIME *stUTCManualTime, int timezone);
	//APPUTC
	static void AppUTCManualToDeviceTime(STimeDay *stTimeDay, SYSTEM_TIME *stDeviceTime, int offsetSec = 0);
	
private:
	void InitAVInfo();
	void DeInitAVInfo();
	bool InitDeviceInfo();
	static int Get_Storage_Info(unsigned int &total, unsigned int &free);

	void onAppEvent(appEventCode code, int index, appEventAction action, EVENT_HANDLER *param, const CConfigTable* data);

private:
	void ThreadProc();

public:
    MD5_CTX             m_Md5Ctx;
    T_TarHeader         m_pakHead;
	char				m_bleName[64];
	bool 				m_IsConnect;

	char gAbilityFile[128];
	char gCertKey[21]; 
	char gUID[MAX_UID_LENGTH+1]; //PZYMLP9VU714EJLV333C
	char gAvAccount[NEW_MAXSIZE_VIEWACC];
	char gIotcAuthkey[IOTC_AUTH_KEY_LENGTH+1]; //use "00000000" as default authkey

	char gPushImgFilePath[TUTK_MSG_PUSH_IMG_PATH_LENGTH]; // DM push size < 300KB
	char gStrPushUrl[100];
	char gStrPushToken[200];

	char bleServiceUid[128];	//tutk ble uid
	char bleFeatureUid[128];	//tutk ble uid
private:
	static int m_currentSdStatus;
	static int					m_sdStatusCount;//TF
	static unsigned long long	m_VoicePromptsLockTimetick;//TF,

};

#define g_tutkManage (*TUTKCloud::instance())

#endif //__TUTK_MANAGR_H__
