#ifndef __EDMPMANAGER_H__
#define __EDMPMANAGER_H__

#include "include/edmpsdk.h"
#include "include/edmpsdk_define.h"
#include "include/edmpsdk_struct.h"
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




#define CUSTOM_ALARM_AUDIO_FILE  "/mnt/SDdir/v_alarm.pcm"  
#define TEST_DEVICE_MAX_CHANNEL         36
#define TEST_DEVICE_REC_MAX_FILES       200

typedef struct 
{
	int wpa_state; //0:disconnected 1:completed  2:scanning  3:inactive  -1:error
	int freq;
	std::string bssid;
	std::string ssid;
	int network_id;
	int mode; //0:ap  1:sta	
}JWIFI_CONNECT_STATUS;

typedef struct media_ctx_s {
    uint32_t frame_seq;
    uint32_t channel;
    uint32_t stream;
    uint32_t stream_bsp;
    uint32_t video_type;
    uint32_t video_width;
    uint32_t video_height;

    uint8_t *audio_buf;

    uint64_t ts_ms;

    uint32_t rec_type;
    uint32_t rec_quality;

    uint8_t read_type_flag;

    uint8_t *frame_buf;
    uint64_t play_back_ts;
    int  play_back_fps;
    int  playback_zone_offeset;
    int  live_fps;
    void * userCtx;
    
    uint8_t open_type;

    int index ;
} media_ctx_t;

typedef struct  {
    uint8_t bBusy;
    void *talkSession;
    void*  userCtx;
    int talkChn;
    uint64_t ts_ms;
} TalkCtx_t;


typedef struct media_ctx_s1 {
    uint32_t frame_seq;
    uint32_t channel;
    uint32_t stream;
    uint8_t *video_buf;
    uint8_t *video_read_index;
    size_t video_left_size;
    uint32_t video_size;
    uint32_t video_type;
    uint32_t video_width;
    uint32_t video_height;

    uint8_t *audio_buf;

    uint64_t ts_ms;

    uint32_t rec_type;
    uint32_t rec_quality;

    uint8_t read_type_flag;

    uint8_t open_type;

    uint8_t *frame_buf;
    void * userCtx;
} media_ctx_t1;



typedef struct {
    void *pullSession;
    int chn;
    time_t ticket;
    int type;
    size_t imgSz;
    char *imgBuf;
}AlarmMsgCtx_t;


/*  */
#define EDMP_MIN_FRAME_SEQ   0x0001
#define EDMP_MAX_FRAME_SEQ   0xFFFF

typedef struct find_file_context_s {
    /*  */
    uint32_t channel;
    /*  */
    uint8_t type;
    /*  */
    time_t start_time;
    /*  */
    time_t stop_time;
    uint32_t index;
    uint32_t count;
} find_file_context_t;

/* P2P */
typedef enum {
    /*  */
    EDMP_HEADTYPE_LIVE,
    /*  */
    EDMP_HEADTYPE_REPLAY,
    /*  */
    EDMP_HEADTYPE_VOP2P,
    /*  */
    EDMP_HEADTYPE_ALARMMSG,
}EDMPSDKHeadType_en;

typedef struct edmp_ota_info_s
{
	char *devModel;//
	char *swVersion;//
	char *HWCode;//
	char *FWCode;//
    char DevMagic[64];//ota
}edmp_ota_info_t;

/*OTA*/
typedef struct OTAHandle_ctx_s{
    char url[512];
    char md5[64];
    FILE *upgradeFile;
    size_t size;
}OTAHandle_ctx_t;

/*
cx api
*/

class EdmpCloud:public CObject
{
public:
	PATTERN_SINGLETON_DECLARE(EdmpCloud);
    EdmpCloud();
    ~EdmpCloud();
    
    int initEdmpSdk();
    int DeinitEdmpSdk();
	int SetSdStatus(int sdStatus);

    

    static   void        OnServerTime(void *ctx, unsigned int timestamp);
    static   int         OnDevOnline(void *ctx, const char *eid);
    static   int         OnDevOffline(void *ctx, const char *eid);
    static   int         OnConnected(void *ctx, void *session);
    static   void        OnClosed(void *ctx, void *session);
    static   void        OnOpenStream(void *ctx, void *session, int channel, EDMPSDKStreamType_en stream);
    static   void        OnCloseStream(void *ctx, void *session, int channel, EDMPSDKStreamType_en stream);
    static   void*       OnAttachStream(void *ctx, int channel, EDMPSDKStreamType_en stream, EDMPSDKAttachType_en attachType);
    static   int         OnReadFrame(void *liveCtx, EDMPSDKStreamInfo_st *streamInfo, void **frame);
    static   int         onReadFrameV2(void *liveCtx, EDMPSDKStreamInfo_st *streamInfo, int reserveSize, void **frame);
    static   int         OnAfterReadFrame(void *liveCtx, void *frame);
    static   int         OnDetachStream(void *liveCtx);
    static   void        OnForceIFrame(void *ctx, int channel, EDMPSDKStreamType_en stream);
    static   void        OnChangeStreamType(void *ctx, int channel, EDMPSDKStreamType_en streamType);
    static   int         OnGetMediaInfo(void *ctx, int channel, EDMPSDKStreamType_en streamType, EDMPSDKStreamInfo_st *videoInfo, EDMPSDKStreamInfo_st *audioInfo);
    static   int         OnGetAudioInfo(void *ctx, int channel, EDMPSDKStreamType_en streamType, EDMPSDKAudio_st *audioInfo);
    static   int         OnGetVideoInfo(void *ctx, int channel, EDMPSDKStreamType_en streamType, EDMPSDKVideoEnc_st *videoInfo); 

    static   int         OnGetVideoInfoCb(void *ctx, int channel, EDMPSDKStreamType_en streamType, EDMPSDKVideoEnc_st *videoInfo);   
    static   int         OnGetVideoOptInfoCb(void *ctx, int channel,EDMPSDKStreamType_en streamType, EDMPSDKVideoEncOpt_st *videoOpt);        
    static   int         OnGetVideoSrcInfoCb(void *ctx, int channel,EDMPSDKStreamType_en streamType, EDMPSDKVideoSrc_st *videoSrc);        
    static   int         OnGetVideoSrcOptInfoCb(void *ctx, int channel,EDMPSDKStreamType_en streamType, EDMPSDKVideoSrcOpt_st *videoSrcOpt);        
    static   int         OnGetVideoSrcCfgInfoCb(void *ctx, int channel,EDMPSDKStreamType_en streamType, EDMPSDKVideoSrcCfg_st *videoSrcCfg);        
    static   int         OnGetImageInfoCb(void *ctx, int channel,EDMPSDKStreamType_en streamType, EDMPSDKImage_st *imageInfo);        
    static   int         OnGetAudioInfoCb(void *ctx, int channel, EDMPSDKStreamType_en streamType, EDMPSDKAudio_st *audioInfo);        
    static   int         OnGetAuthInfoCb(void *ctx, int channel, EDMPSDKOnvifAuth_st *authInfo);        
    static   int         OnGetSystemTimeInfoCb(void *ctx, int channel, EDMPSDKSystemTime_st *timeInfo);        
    static   int 		 OnGetMdInfoCb(void *ctx, int channel, EDMPSDKMotion_st *mdInfo);    
    static   int         OnGetNetworkInfoCb(void *ctx, int channel, EDMPSDKNetworkInfo_st *netInfo);    
    static   int 		 OnGetOnvifCfgCb(void *ctx, int channel, char *xmlBuf,int maxSize);    
    static   int         OnSetVideoInfoCb(void *ctx, int channel, EDMPSDKStreamType_en streamType, EDMPSDKVideoEnc_st *videoInfo);    
    static   int         OnSetVideoSrcInfoCb(void *ctx, int channel,EDMPSDKStreamType_en streamType, EDMPSDKVideoSrc_st *vidoeSrc);        
    static   int         OnSetVideoSrcCfgInfoCb(void *ctx, int channel,EDMPSDKStreamType_en streamType, EDMPSDKVideoSrcCfg_st *videoSrcCfg);        
    static   int         OnSetImageInfoCb(void *ctx, int channel,EDMPSDKStreamType_en streamType, EDMPSDKImage_st *imageInfo);        
    static   int 		 OnSetMdInfoCb(void *ctx, int channel, EDMPSDKMotion_st *mdInfo);  
      
    static   int         OnFindRecFile(void *ctx, uint32_t channel, uint32_t type, time_t beginTime, time_t endTime, EDMPSDKRecList_st *recList);
    static   void*       OnOpenRecFile(void *ctx, uint32_t channel, uint32_t type, time_t beginTime, time_t endTime, uint32_t quality, uint32_t openType);
    static   int         OnReadRecFrame(void *replayCtx, EDMPSDKStreamInfo_st *streamInfo, void **frame);
    static   int         OnAfterReadRecFrame(void *replayCtx, void *frame);
    static   int         OnCloseRecFile(void *replayCtx);
    static   void*       OnVoP2PCall(void *ctx, uint32_t channel, int *errcode);
    static   int         OnVoP2PTalkRecv(void *talkCtx, EDMPSDKStreamInfo_st *stremInfo, const void *voiceData, size_t voiceDataSize);
    static   int         OnVoP2PHangup(void *talkCtx); 
    static   int         OnMqttGetValue(void *ctx, const unsigned int key, const char *keyName, const EDMPSDKDataType_en valueType, void *value, int *valueSize);
    static   int         OnMqttSetValue(void *ctx, const unsigned int key, const char *keyName, const EDMPSDKDataType_en valueType, const void *value, const int valueSize);
    static   int         OnMqttExecuteAction(void *ctx, const unsigned int action, const char *actionName, const int paramCount, EDMPSDKParamItem_st *params);
    static   void*       OnOTABegin(void *ctx, const char *url, const char *md5, const size_t pkgSize, bool silence);
    static   int         OnOTADownload(void *OTACtx, const char *data, const unsigned int dataSize);
    static   void        OnOTADownloadComplet(void *OTACtx, int errCode); 
    static   void        OnBindStart(void *ctx, void* data);
    static   void        OnBindWifiData(void *ctx, EDMPSDKWifiInfo_st *wifi);
    static   int         OnBindGetNetworkStatus(void *ctx);
    static   void        OnBindComplet(void *ctx, EDMPSDKBindStatus_en bindStatus, char *msg);
    static   int         OnCapturePicture(void *ctx, int channel, char **pic, int *picSize, EDMPSDKStreamType_en streamType, EDMPSDKPicType_en picType,DMPSDK_CAPTURE_FROM_en readFrom);
    static   void        OnCapturePictureEnd(void *ctx, char *pic, int picSize);
    static   int         OnVconRecv(void *ctx, void *session, uint32_t channel, const void *data, uint32_t dataSize);
    static   int         OnOnvifPTZ(void *ctx, uint32_t channel,  EDMPSDKPTZAction_en action, int speed, int preset);
    static   void* 		 OnRecSnapshotStart(void *ctx, uint32_t channel, uint32_t beginTime, uint32_t endTime, uint32_t snapshotType, uint32_t *picCount);
    static   int 		 OnRecSnapshotRead(void *snapshot_ctx, char **snapshotData, uint32_t *picType, uint32_t *recBeginTime, uint32_t *recEndTime);
    static   void 		 OnRecSnapshotEndRead(void *snapshot_ctx, char *snapshotData);
    static   void 		 OnRecSnapshotStop(void *snapshot_ctx); 
    
    static   int         OnGetRandom(void *ctx, unsigned char *output, size_t output_len);
    static   int         OnEncode(void *ctx, const char *data, const int dataSize, char **encodeData, int *encodeDataSize);
    static   void        OnEncodeEnd(void *ctx, char *encodeData, int encodeDataSize);   
    static   int         OnDecode(void *ctx, const char *data, const int dataSize, char **decodeData, int *decodeDataSize);
    static   void        OnDecodeEnd(void *ctx, char *decodeData, int decodeDataSize);

    static   int        OnLanServiceCACert(void *ctx, char *ca, int caLen,char *caKey,int caKeyLen); 
    static   int        OnGetNetworkStatus(void *ctx);   
    static   int        OnMqttLoadModelFromServer(void *ctx, const char *modelStr);    

	bool Start();
	bool Stop();
    void OnAlarmTime(uint arg);
    void OnLightLed(uint arg);
    void OnAlarmAudio(uint arg);
    void OnAlarmAudioManCtrl(uint arg);
    void OnwifiConncetTime(uint arg);
    bool StartSnapShot();
    bool StopSnapShot();
    void JpegOnSnap(int iChannel, uint dwStreamType, CPacket *pPacket);
    static void *detectHandel(void *param);
    int atAlarmTime(int* sch,unsigned sizeSch,unsigned day,unsigned hour);
    int atAlarmTime(int* sch,unsigned sizeSch);
    int atAlarmTime(TIMESECTION (*sch)[6], unsigned sizeSch);

private:
	static bool IsJsonData(char* data);
    static bool CleanAllWiFi();
    static int AddWiFi();
    static bool SetSSID(char *ssid , int id);
    static bool  SetPassword(char *psk , int id);
    static bool SetProtocol(int id , int en_crypt);
    static bool SetScanSSID(int id) ;
    static bool EnableWiFi(int id);
    static bool DisableWiFi(int id);
    static bool SaveConfigWiFi();
    static bool SetAutoConnetctWifi();
    static bool CheckWifiConnectStatus(JWIFI_CONNECT_STATUS &status);
    static bool CheckCommandWithOk(char *cmd);
    static bool RemoveConnectNetworkID(int id);
	
public:
	typedef struct PACKET_CAPTURE {
			int chn;
			CABuffer *pPacket;
			uint dwStreamType;
            uint64_t  interval;
            int fps;
            }PACKET_CAPTURE;
	typedef std::list<PACKET_CAPTURE> PACKET_LIST;

    ssize_t read_media_frame(media_ctx_t *ctx, int type, EDMPSDKStreamInfo_st *streamInfo, void **raw_frame);
    ssize_t read_media_frame_v2(media_ctx_t *ctx, int headSize, int type, EDMPSDKStreamInfo_st *streamInfo, void **raw_frame);
    /*
        flag : 0:auto 1: video 2:audio 3:I video
    */
    int get_frame_data(media_ctx_t *ctx,PACKET_LIST &list,unsigned char* buf,size_t *readsize, uint32_t *frametype,int flag=0);
    bool ClearPacketList(PACKET_LIST &list);
	void OnCapture(int iChannel, uint iStreamType, CPacket *pPacket);
    void OnRecordDate(int iCMD, CPacket *pPacket, int iCh);
    bool PlayNextRecord();
    uint GetTimeStamp(uchar *datebuf);
    int fillOtaInfo(edmp_ota_info_t &info);
    const char* getSysmodel(int bcustom = 0);
	/**/
	void onAppEvent(appEventCode code, int index, appEventAction action, EVENT_HANDLER *param, const CConfigTable* data = NULL);
    int PtzCtrl(uint32_t action, uint32_t param1, uint32_t param2);
    void get_TimeZomeByNtpCfg(int val, char *timzone);//,

    struct EDMPSDKCallback m_device = {0};
    int m_bStreamStart[2];
    
	PACKET_LIST	m_packet_list[2];
	CMutex		m_mutex_list;
    int         m_start_IFrame[2];//buffI

    media_ctx_t m_mediaCtx[2];
    TalkCtx_t   m_talkCtx;
    unsigned char* m_bufferCache[2];
    CTimer m_Timer;
    CTimer m_connectTimer;
    CTimer m_lightLed;
    CTimer m_audioAlarm;
    CTimer m_audioAlarmManCtrl;
    int     m_alarm_stat;
    

	int m_AudioInInit;
    CABuffer				m_ptkBufAudio;//,320
    #define MAX_BUFF_CACHE_MAIN   490*1024
    #define MAX_BUFF_CACHE_SUB   256*1024
    FILE_INFO   *m_fileList;
    int         m_fileListMax;
    int         m_fileListNum;
    
	CDevHDiskReader			*m_pHDiskReader;
	CABuffer				m_videoParsePtk;//
	CABuffer				m_audioParsePtk;//
    int                     m_readeStat;//0: 1 2  3:
    PACKET_LIST	            m_recordPacket_list;
    media_ctx_t             m_mediaRecordCtx;
    int                     m_playback_stat;//0: 1 
    uint32_t                m_playback_type;//0:  1
    time_t                  m_playback_endtime;
    time_t                  m_playback_curtime;
    time_t                  m_playback_offeset;
    int                     m_iFPS;

    
	unsigned long long	m_eventMotionStartTime;//
	unsigned long long	m_eventMotionEndTime;//
	unsigned long long	m_eventHumanStartTime;//
	unsigned long long	m_eventCryStartTime;//
	unsigned long long	m_eventAbnormalSoundStartTime;//
	CPacket* 		    m_pPicPkt;//
	int 			    m_PicWriteLength;			//
	CMutex			    m_SnapMutex;	
	int                 m_pPictureFlag;//0- 1 2
    int                 m_alarm_type;//-1:  0: 1md 2



	unsigned long long	m_eventBeginTime;
	unsigned long long	m_motionBeginBackupTime;
	unsigned long long	m_motionBeginBackupUsetime;//
    
	CConfigMotionDetect	m_cfgMotion;
	CConfigRecord 		m_CfgRecord;
	CConfigFaceSnap 	m_cfgFaceSnap;
    std::string         m_sn;

    long                m_upgradeSize;
    FILE *              m_upgradeFileData;
    int                 m_upgradeFlag;//ota
    char                m_version[64];
    char                m_model[64];
    edmp_ota_info_t     m_otaIinfo;
    OTAHandle_ctx_t     m_otaHandleCtx;
    char                m_devPassword[64];
    int                 m_user_count; // 


	int					m_sdStatusCount;//TF
	unsigned long long	m_VoicePromptsLockTimetick;//TF,


    FILE *              m_customAlarmFile;
    int                 m_lightStat;
    int                 m_baudioAlarmStat;
    int                 m_qrStat;
    int                 m_privateMode;//, mode 0-(), 1- 
    int                 m_ptzspeed;

    MD5_CTX             m_Md5Ctx;
    T_TarHeader         m_pakHead;
    char                m_bleName[64];
};



#define g_EdmpCloud (*EdmpCloud::instance())



#endif //__EDMPMANAGER_H__
