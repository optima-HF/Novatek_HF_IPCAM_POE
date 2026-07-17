#ifndef __EDMPSDK_STRUCT_H__
#define __EDMPSDK_STRUCT_H__

#ifdef __cplusplus
extern "C"
{
#endif

#include "edmpsdk_define.h"

    struct EDMPSDKSubDeviceInfo{
        char subId[32];
        char subPid[32];
        char subSecret[40];
        char subAuth[32];
        char subName[128];
        int channel;
    };

    struct EDMPSDKDeviceInfo
    {
        /** product identification **/
        char productKey[32];
        /** Device identification **/
        char deviceKey[32];
        /** device key **/
        char deviceSecret[40];
		char gid[32];
        /** short link **/
        char url[64];
        /** Maximum number of channels **/
        unsigned int maxChannel;
        /** Device Model **/
        char model[32];
        /** Firmware version **/
        char version[32];
        /** minor version*/
        char minorVersion[32];
        /** hardware code **/
        char hwcode[32];
        /** hardware version **/
        char hwVersion[32];
        /** ODM logo **/
        char odm[32];
        /** Device manufacturer **/
        char vendor[32];
        /** MAC address, priority wired WIRE, if not, use wireless NIC **/
        char mac[20];
        /** Writable region path for SDK to save configuration information **/
        char configPath[128];
        /** Device name**/
        char deviceName[32];
        /** Setting the stream buffer size **/
        int bufferSize;
        /* Time zone seconds offset, + for east, - for west*/
        int32_t tm_gmtoff;
        /** Does the device have PTZ **/
        int ptz;
        /**oss day stream type look like EDMPSDKStreamType_en**/
        int ossTimeStream;
        /**oss max event playtime in a continue event unit:ms**/
        int ossEventMaxPlaytime;
    };
    struct EDMPSDKLogInfo
    {
        char logPath[128];
        int logMaxKbytes;
        int logLevel;
    };

    struct EDMPSDKNgwInfo
    {
        char address[128];
        int port;
        char dnsFailIp[32];
    };

    typedef struct
    {
        uint32_t frameType;
        uint32_t channel;
        uint32_t frameSeq;
        uint64_t ts_ms;
        union
        {
            struct
            {
                EDMPSDKVideoEncType_en enc;
                uint32_t fps;
                uint32_t width;
                uint32_t height;
                uint32_t rateKbps;
                uint32_t gopLen;
            } v;
            struct
            {
                EDMPSDKAudioEncType_en enc;
                uint32_t samplerate;
                uint32_t samplewidth;
                uint32_t channels;
                float compress;
            } a;
        };
    } EDMPSDKStreamInfo_st;

    struct EDMPSDKRecRecord
    {
        uint32_t chn;
        uint32_t type;
        uint32_t startTime;
        uint32_t endTime;
        uint32_t quality;
    };

    typedef struct
    {
        uint32_t recordIdx;
        uint32_t maxRecord;
        uint32_t recordCnt;
        uint32_t recordTotal;
        struct EDMPSDKRecRecord *pRecord;
    } EDMPSDKRecList_st;

    typedef struct
    {
        char bssid[128];
        char ssid[128];
        char password[128];
        char timeZone[16];
        char language[16];
        uint32_t signal;
        EDMPSDKWifiEncryptMode_en encrypt_mode;
    } EDMPSDKWifiInfo_st;

    typedef struct
    {
        char ip[16];
        char gw[16];
        char mask[16];
    } EDMPSDKAPInfo_st;

    typedef struct
    {
        EDMPSDKDataType_en paramType;
        char *paramName;
        unsigned int paramSize;
        void *paramValue;
        EDMPSDKDataType_en outputParamType;
        unsigned int outputParamSize;
        void *outputParamValue;
    } EDMPSDKParamItem_st;

    typedef struct
    {
        int width;
        int height;
        EDMPSDKVideoEncType_en encType;
        EDMPSDKVIDEO_QUANT_MODE_en encMode;
        int encFps;
        int encBps;
        int encInterval;
        int encQuality;
        int encGop;
        int encProfile;
    } EDMPSDKVideoEnc_st;

    typedef struct
    {
        int timeZone;
        int daylight;
        int ntpEnable;
        char ntpServer[128];
    } EDMPSDKSystemTime_st;

    typedef struct
    {
        char ipv4[20];
        char gateWay[20];
        char netMask[20];
        char dns1[20];
        char dns2[20];
        int dhcp;
    } EDMPSDKNetworkInfo_st;

    typedef struct
    {
        int valueMin;
        int valueMax;
    } EDMPSDKOptInt_st;

    typedef struct
    {
        float valueMin;
        float valueMax;
    } EDMPSDKOptFloat_st;

    typedef struct
    {
        int width;
        int height;
    } EDMPSDKResolutionInt_st;

    typedef struct
    {
        EDMPSDKOptInt_st encQuality;
        EDMPSDKOptInt_st encFps;
        EDMPSDKOptInt_st encBps;
        EDMPSDKOptInt_st encGop;
        EDMPSDKOptInt_st encInterval;
        int arrayResolutionCnt;
        EDMPSDKResolutionInt_st resolution[20];
        int arrayProfileCnt;
        int profile[5];
        int arrayCodingFmtCnt;
        int codingFmt[5];
    } EDMPSDKVideoEncOpt_st;

    typedef struct
    {
        float sharpness;
        float hue;
        float contrast;
        float brightness;
        float saturation;
    } EDMPSDKImageColor_st;

    typedef struct
    {
        EDMPSDKIRCUT_MODE_en controlMode;
        EDMPSDKIRCUT_WORKMODE_en workMode;
    } EDMPSDKIrcutMode_st;

    typedef struct
    {
        int wdrEnable;
        int wdrStrength;
    } EDMPSDKWdr_st;

    typedef struct
    {
        int enable;
        int sharpnessLv;
    } EDMPSDKSharpness_st;

    typedef struct
    {
        int enable;
        int denoise3dStrength;
    } EDMPSDKDenoise_st;

    typedef struct
    {
        float fps;
        EDMPSDKResolutionInt_st resolution;
        EDMPSDKImageColor_st image;
        EDMPSDKIrcutMode_st ircut;
        EDMPSDKWdr_st wdr;
        EDMPSDKSharpness_st sharpness;
        EDMPSDKDenoise_st denoise;
    } EDMPSDKVideoSrc_st;

    typedef struct
    {
        EDMPSDKImageColor_st image;
        EDMPSDKIrcutMode_st ircut;
        EDMPSDKWdr_st wdr;
        EDMPSDKSharpness_st sharpness;
        EDMPSDKDenoise_st denoise;
    } EDMPSDKImage_st;

    typedef struct
    {
        int ircutworkModeCnt;
        int ircutworkMode[32];
    } EDMPSDKIrcutOpt_st;

    typedef struct
    {
        EDMPSDKOptFloat_st sharpness;
        EDMPSDKOptFloat_st hue;
        EDMPSDKOptFloat_st contrast;
        EDMPSDKOptFloat_st brightness;
        EDMPSDKOptFloat_st saturation;
        EDMPSDKIrcutOpt_st ircutOpt;
    } EDMPSDKVideoSrcOpt_st;

    typedef struct
    {
        int rectX;
        int rectY;
        int rectWidth;
        int rectHeight;
    } EDMPSDKVideoRect_st;

    typedef struct
    {
        int enable;
        int rotateDegree;
    } EDMPSDKVideoRotate_st;

    typedef struct
    {
        EDMPSDKVideoRect_st videoRect;
        int enableRect;
        EDMPSDKVideoRotate_st videoRotate;
        int fixMode;
        int showMode;
        int enableMode;
    } EDMPSDKVideoSrcCfg_st;

    typedef struct
    {
        char userName[64];
        char password[64];
    } EDMPSDKOnvifAuth_st;

    typedef struct
    {
        int rowGranularity;
        int columnGranularity;
        unsigned int granularity[64];
        float sensitivity;
        float threshold;
    } EDMPSDKMdGranularity_st;

    typedef struct
    {
        int enable;
        float regionX;
        float regionY;
        float regionWidth;
        float regionHeight;
        float sensitivity;
        float threshold;
    } EDMPSDKMdRegion_st;

    typedef struct
    {
        int enable;

        int delayOnAlarm;
        int delayOffAlarm;

        int motionType;
        EDMPSDKMdGranularity_st motionGrid;
        EDMPSDKMdRegion_st regionsArray[10];
    } EDMPSDKMotion_st;

    typedef struct
    {
        EDMPSDKAudioEncType_en encType;
        int channel;
        int sampleRate;
        int sampleSize;
    } EDMPSDKAudio_st;
    typedef struct
    {
        int alarmType; // alarm type,refer to EDMPSDKAlarmType_en
        char *msgType; //
        int channel;
        int appShow;
        int ossEventPlayTime;           
        int ossEventtime;               
        int alarmInterval;              
        int checkAttachTime;            
        int dstOffset;                  
        EDMPSDKStreamType_en streamType;
        char language[32];
        char timeZone[32];
        char *exParam; // extra alarm params , just string,it is define by device and App, eg: {"latitude": 39.9042, "longitude": 116.4074, "altitude": 43.2, "speed": 25.0, "timestamp": 1609459200000, "status": 1 }
    } EDMPSDKAlarmStartParams_st;

    typedef struct
    {
        unsigned long long resultTime;    
        EDMPSDKRESULT_TYPE_en resultType; 
        int resultCode;                   
        char *resultMsg;                  
    } EDMPSDKResultParams_st;

    typedef struct
    {
        char domain[256];
        char ipv4[20];
        char ipv6[64];
        int ipv4Port;
        int ipv6Port;
    } EDMPSDKServerAddress_st;

    typedef struct EDMPSDKSoftprobeUpload_s
    {
        char *softprobeTopic;
        char *softprobeSource;
        char *softprobeKey[32];
        int softprobeKeyLen[32];
        char *softprobeValue[32];
        int softprobeValueLen[32];
        int softprobeCnt; // key value
        int retryCnt;     // failed retry count
        int conTimeout;   // connect timeout
        int dataTimeout;  // operation timeout
    } EDMPSDKSoftprobeUpload_t;
    typedef struct
    {
        char *picBuf;                      //
        int picSize;                       //
        DMPSDK_ALAMR_PIC_TYPE_E picSuffix; //
        char warmingType[32];              //
        int eventUtcTime;                  //
        int channel;
        int appShow;
        int ossEventPlayTime;            //
        int ossEventtime;                //
        int alarmInterval;               //
        int checkAttachTime;             //
        EDMPSDKStreamType_en streamType; // stream type
        char language[32];               //
        char timeZone[32];               // eg: +08:00
        int isDST;                       // 
        char *dstOffset;                 // Daylight Saving Timeminuteseg:60.
        char *exParam;                   // extra alarm params , just string,it is define by device and App, eg: {"latitude": 39.9042, "longitude": 116.4074, "altitude": 43.2, "speed": 25.0, "timestamp": 1609459200000, "status": 1 }
        int pushPrior;                   // push evnet prior 0 push pic first 1 push msg first
    } EDMPSDKAlarmStartV2Params_st;

    typedef struct
    {
        char *picBuf;                      //
        int picSize;                       //
        DMPSDK_ALAMR_PIC_TYPE_E picSuffix; //
        char warmingType[32];              //
        int eventUtcTime;                  //
        int channel;
        int appShow;
        int ossEventPlayTime;            //
        int ossEventtime;                //
        int alarmInterval;               //
        int checkAttachTime;             //
        EDMPSDKStreamType_en streamType; // stream type
        char language[32];               //
        char timeZone[32];               // eg: +08:00
        int isDST;                       // 
        char *dstOffset;                 // minutes
        char *exParam;                   // extra alarm params , just string,it is define by device and App, eg: {"latitude": 39.9042, "longitude": 116.4074, "altitude": 43.2, "speed": 25.0, "timestamp": 1609459200000, "status": 1 }
        int pushPrior;                   // push evnet prior 0 push pic first 1 push msg first
        char subDeviceId[32];
        char subDeviceName[64];
    } EDMPSDKAlarmStartV3Params_st;    

    struct EDMPSDKCallback
    {
        /**
         * @brief Server Time Notification
         * @param ctx
         * @param timestamp
         *
         */
        void (*OnServerTime)(void *ctx, unsigned int timestamp);

        /**
         * @brief Notification device goes live
         *
         * @param ctx
         * @param eid
         * @return int
         */
        int (*OnDevOnline)(void *ctx, const char *eid);
        /**
         * @brief Notify device offline
         *
         * @param ctx
         * @param eid
         * @return int
         */
        int (*OnDevOffline)(void *ctx, const char *eid);

        /**
         * @brief Notify customers of successful connections
         * If 0 is returned, the connection is allowed. Otherwise the connection is not allowed.
         *
         * @param ctx
         * @param session
         * @return int
         */
        int (*OnConnected)(void *ctx, void *session);
        /**
         * @brief Notification that a customer has closed the connection
         *
         * @param ctx
         * @param session
         * @return void
         */
        void (*OnClosed)(void *ctx, void *session);

        /**
         * @brief Notify a client to open the stream
         * @param ctx
         * @param session
         */
        void (*OnOpenStream)(void *ctx, void *session, int channel, EDMPSDKStreamType_en stream);

        /**
         * @brief Notify clients to turn off streaming
         * @param ctx
         * @param session
         *
         */
        void (*OnCloseStream)(void *ctx, void *session, int channel, EDMPSDKStreamType_en stream);

        /**
         * @brief Initiate acquisition of live streams
         *
         * @param ctx
         * @return void*
         */
        void *(*OnAttachStream)(void *ctx, int channel, EDMPSDKStreamType_en stream, EDMPSDKAttachType_en attachType);

        /**
         * @brief Start reading frames.
         *
         * @param liveCtx
         * @param streamInfo
         * @param frame
         * @return int
         */
        int (*OnReadFrame)(void *liveCtx, EDMPSDKStreamInfo_st *streamInfo, void **frame);

        /**
         * @brief End frame reading
         *
         * @param liveCtx
         * @param frame
         * @return int
         */
        int (*OnAfterReadFrame)(void *liveCtx, void *frame);

        /**
         * @brief Stop Live Streaming
         *
         * @param liveCtx
         * @return int
         */
        int (*OnDetachStream)(void *liveCtx);

        /**
         * @brief Forced I-frame.
         *
         * @param ctx
         * @return void
         */
        void (*OnForceIFrame)(void *ctx, int channel, EDMPSDKStreamType_en stream);

        /**
         * @brief Switching Clarity
         * @param ctx
         * @param channel
         * @param streamType
         *
         */
        void (*OnChangeStreamType)(void *ctx, int channel, EDMPSDKStreamType_en streamType);

        /**
         * @brief Read streaming information
         * @return
         *
         */
        int (*OnGetMediaInfo)(void *ctx, int channel, EDMPSDKStreamType_en streamType, EDMPSDKStreamInfo_st *videoInfo, EDMPSDKStreamInfo_st *audioInfo);

        /**
         * @brief Read video streaming information
         * @return
         *
         */
        int (*OnGetVideoInfo)(void *ctx, int channel, EDMPSDKStreamType_en streamType, EDMPSDKVideoEnc_st *videoInfo);

        /**
         * @brief Read audio streaming information
         * @return
         *
         */
        int (*OnGetVideoOptInfo)(void *ctx, int channel, EDMPSDKStreamType_en streamType, EDMPSDKVideoEncOpt_st *videoOpt);

        /**
         * @brief
         * @return
         *
         */
        int (*OnGetVideoSrcInfo)(void *ctx, int channel, EDMPSDKStreamType_en streamType, EDMPSDKVideoSrc_st *videoSrc);

        /**
         * @brief
         * @return
         *
         */
        int (*OnGetVideoSrcOptInfo)(void *ctx, int channel, EDMPSDKStreamType_en streamType, EDMPSDKVideoSrcOpt_st *videoSrcOpt);

        /**
         * @brief
         * @return
         *
         */
        int (*OnGetVideoSrcCfgInfo)(void *ctx, int channel, EDMPSDKStreamType_en streamType, EDMPSDKVideoSrcCfg_st *videoSrcCfg);
        /**
         * @brief
         * @return
         *
         */
        int (*OnGetImageInfo)(void *ctx, int channel, EDMPSDKStreamType_en streamType, EDMPSDKImage_st *imageInfo);
        /**
         * @brief
         * @return
         *
         */
        int (*OnGetAudioInfo)(void *ctx, int channel, EDMPSDKStreamType_en streamType, EDMPSDKAudio_st *audioInfo);
        /**
         * @brief
         * @return
         *
         */
        int (*OnGetAuthInfo)(void *ctx, int channel, EDMPSDKOnvifAuth_st *authInfo);

        /**
         * @brief
         * @return
         *
         */
        int (*OnGetSystemTimeInfo)(void *ctx, int channel, EDMPSDKSystemTime_st *timeInfo);

        /**
         * @brief
         * @return
         *
         */
        int (*OnGetMdInfo)(void *ctx, int channel, EDMPSDKMotion_st *mdInfo);

        /**
         * @brief
         * @return
         *
         */
        int (*OnGetNetworkInfo)(void *ctx, int channel, EDMPSDKNetworkInfo_st *netInfo);
        /**
         * @brief
         * @return
         *
         */
        int (*OnGetOnvifCfg)(void *ctx, int channel, char *xmlBuf, int maxSize);

        /**
         * @brief
         * @return
         *
         */
        int (*OnSetVideoInfo)(void *ctx, int channel, EDMPSDKStreamType_en streamType, EDMPSDKVideoEnc_st *videoInfo);

        /**
         * @brief
         * @return
         *
         */
        int (*OnSetVideoSrcInfo)(void *ctx, int channel, EDMPSDKStreamType_en streamType, EDMPSDKVideoSrc_st *vidoeSrc);

        /**
         * @brief
         * @return
         *
         */
        int (*OnSetVideoSrcCfgInfo)(void *ctx, int channel, EDMPSDKStreamType_en streamType, EDMPSDKVideoSrcCfg_st *videoSrcCfg);
        /**
         * @brief
         * @return
         *
         */
        int (*OnSetImageInfo)(void *ctx, int channel, EDMPSDKStreamType_en streamType, EDMPSDKImage_st *imageInfo);
        /**
         * @brief
         * @return
         *
         */
        int (*OnSetMdInfo)(void *ctx, int channel, EDMPSDKMotion_st *mdInfo);

        /**
         * @brief Search for video files
         *
         * @param ctx
         * @param channel
         * @param type
         * EVENT_TYPE_ALL = 0xFFFFFFFF;
         * EVENT_TYPE_CONTINUOUS = 1 << 0; // Timing video
         * EVENT_TYPE_MOTION = 1 << 1; // Event video
         * EVENT_TYPE_ALARM = 1 << 2; // Alarm videos
         * EVENT_TYPE_MANUAL = 1 << 3;  // Manual video
         * EVENT_TYPE_HUMAN = 1 << 4;  // Humanoid detection video
         * EVENT_TYPE_FACE = 1 << 5;  // Face detection video
         * EVENT_TYPE_VEHICLE = 1 << 6;  // Vehicle video
         * EVENT_TYPE_PETS = 1 << 7; // Pet video
         * EVENT_TYPE_PACKAGE = 1 << 8;  // Parcel video
         * EVENT_TYPE_BABY = 1 << 9; // Baby video
         * EVENT_TYPE_CRYING = 1 << 10; // Crying video
         * EVENT_TYPE_ABNORMAL = 1 << 11; // Abnormal video
         * EVENT_TYPE_DOORBELL = 1 << 12; // Doorbell video
         * EVENT_TYPE_PARKING = 1 << 20; // Parking
         * EVENT_TYPE_TIME_LAPSE = 1 << 21; // Time-lapse
         * @param beginTime
         * @param endTime
         * @param recList
         * @return int
         */
        int (*OnFindRecFile)(void *ctx, uint32_t channel, uint32_t type, time_t beginTime, time_t endTime, EDMPSDKRecList_st *recList);
        int (*OnFindRecFile_v2)(void *ctx, uint32_t channel, uint32_t type, uint32_t quality, time_t beginTime, time_t endTime, EDMPSDKRecList_st *recList);

        /**
         * @brief Open the video file
         *
         * @param ctx
         * @param channel
         * @param type
         * @param beginTime
         * @param endTime
         * @param quality
         * @param openType refer to macro EDMP_OPENTYPE_XXX
         * @return void*
         */
        void *(*OnOpenRecFile)(void *ctx, uint32_t channel, uint32_t type, time_t beginTime, time_t endTime, uint32_t quality, uint32_t openType);

        /**
         * @brief Recorded audio and video frame data.
         *
         * @param replayCtx
         * @param streamInfo
         * @param frame
         * @return int
         */
        int (*OnReadRecFrame)(void *replayCtx, EDMPSDKStreamInfo_st *streamInfo, void **frame);

        /**
         * @brief Ends the reading of video audio and video frame data.
         *
         * @param replayCtx
         * @param frame
         * @return int
         */
        int (*OnAfterReadRecFrame)(void *replayCtx, void *frame);

        /**
         * @brief Close the video file
         *
         * @param replayCtx
         * @return int
         */
        int (*OnCloseRecFile)(void *replayCtx);

        /**
         * @brief Start talking
         * 
         */
        void *(*OnVoP2PCall)(void *ctx, uint32_t channel, int *errcode);
        /**
         * @brief Receive intercom audio data
         * 
         */
        int (*OnVoP2PTalkRecv)(void *talkCtx, EDMPSDKStreamInfo_st *stremInfo, const void *voiceData, size_t voiceDataSize);
        /**
         * @brief Hang up the intercom
         * 
         */
        int (*OnVoP2PHangup)(void *talkCtx);

        /**
         * @brief Read property values based on the object model
         * 
         */
        int (*OnMqttGetValue)(void *ctx, const unsigned int key, const char *keyName, const EDMPSDKDataType_en valueType, void *value, int *valueSize);
        /**
         * @brief Set property values based on the object model
         * 
         */
        int (*OnMqttSetValue)(void *ctx, const unsigned int key, const char *keyName, const EDMPSDKDataType_en valueType, const void *value, const int valueSize);
        /**
         * @brief Perform actions based on the object model
         * 
         */
        int (*OnMqttExecuteAction)(void *ctx, const unsigned int action, const char *actionName, const int paramCount, EDMPSDKParamItem_st *params);
        /**
         * @brief Begin reporting all physical model attributes
         * 
         */
        void (*OnMqttPublishBegin)(void *ctx);
        /**
         * @brief Reporting of all physical model attributes completed
         * 
         */
        void (*OnMqttPublishEnd)(void *ctx);
        /**
         * @brief MQTT Connection Status Notification
         * If the status is 0, success.
         */
        void (*OnMqttStatus)(void *ctx, int status);
        /**
         * @brief OTA Notification Begins
         * If NULL is returned, the firmware is downloaded externally. Otherwise, the SDK downloads the firmware internally.
         */
        void *(*OnOTABegin)(void *ctx, const char *url, const char *md5, const size_t pkgSize, bool silence);
        /**
         * @brief Download OTA Firmware
         * If the firmware is downloaded externally, this callback is not triggered.
         */
        int (*OnOTADownload)(void *OTACtx, const char *data, const unsigned int dataSize);
        /**
         * @brief Firmware download complete
         * If the firmware is downloaded externally, this callback is not triggered.
         */
        void (*OnOTADownloadComplet)(void *OTACtx, int errCode);

        /**
         * @brief The app has started binding devices.
         * 
         */
        void (*OnBindStart)(void *ctx, void *data);
        /**
         * @brief Distribution Network Information
         * 
         */
        void (*OnBindWifiData)(void *ctx, EDMPSDKWifiInfo_st *wifi);

        /**
         * @brief Retrieve network status. A return value of 0 indicates a normal network connection. 
         * Network-related operations will only execute after the network is confirmed to be functioning properly.
         */
        int (*OnBindGetNetworkStatus)(void *ctx);
        /**
         * @brief Device binding completed
         * 
         */
        void (*OnBindComplet)(void *ctx, EDMPSDKBindStatus_en bindStatus, char *msg);

        /**
         * @brief Trigger the screenshot action
         * 
         */
        int (*OnCapturePicture)(void *ctx, int channel, char **pic, int *picSize, EDMPSDKStreamType_en streamType, EDMPSDKPicType_en picType, DMPSDK_CAPTURE_FROM_en readFrom);
        /**
         * @brief Screenshot capture complete. Release resources.
         * 
         */
        void (*OnCapturePictureEnd)(void *ctx, char *pic, int picSize);

        /**
         * @brief Deprecated
         * 
         */
        int (*OnVconRecv)(void *ctx, void *session, uint32_t channel, const void *data, uint32_t dataSize);

        /**
         * @brief 
         * 
         */
        int (*OnOnvifPTZ)(void *ctx, uint32_t channel, EDMPSDKPTZAction_en action, int speed, int preset);

        /**
         * @brief Begin reading video snapshots
         * 
         */
        void *(*OnRecSnapshotStart)(void *ctx, uint32_t channel, uint32_t beginTime, uint32_t endTime, uint32_t snapshotType, uint32_t *picCount);

        /**
         * @brief Load a single video snapshot based on the timestamp
         * 
         */
        int (*OnRecSnapshotRead)(void *snapshot_ctx, char **snapshotData, uint32_t *picType, uint32_t *recBeginTime, uint32_t *recEndTime);

        /**
         * @brief Single-frame video snapshot read complete
         * 
         */
        void (*OnRecSnapshotEndRead)(void *snapshot_ctx, char *snapshotData);

        /**
         * @brief Video Snapshot Read Complete
         * 
         */
        void (*OnRecSnapshotStop)(void *snapshot_ctx);
        /**
         * @brief result notice callback
         *
         * @param ctx user context handle
         * @param result operation resutl notice
         * @return unneed
         */
        void (*OnResultNotice)(void *ctx, EDMPSDKResultParams_st *result);

        /**
         * @brief Device performs encryption
         * 
         */
        int (*OnEncode)(void *ctx, const char *data, const int dataSize, char **encodeData, int *encodeDataSize);

        /**
         * @brief Device encryption completed.
         * 
         */
        void (*OnEncodeEnd)(void *ctx, char *encodeData, int encodeDataSize);

        /**
         * @brief The device performs decryption, corresponding to the encryption described above.
         * 
         */
        int (*OnDecode)(void *ctx, const char *data, const int dataSize, char **decodeData, int *decodeDataSize);

        /**
         * @brief Device decryption completed.
         * 
         */
        void (*OnDecodeEnd)(void *ctx, char *decodeData, int decodeDataSize);

        /**
         * @brief 
         * The device generates a random number. If it returns -1, the SDK generates a random number internally.
         */
        int (*OnGetRandom)(void *ctx, unsigned char *random, size_t random_len);

        /**
         * @brief Load certificates and keys for LAN services
         * 
         */
        int (*OnLanServiceCACert)(void *ctx, char *ca, int caLen, char *caKey, int caKeyLen);
        /**
         * @brief Start reading frames
         * @param liveCtx 
         * @param streamInfo
         * @param reserveSize
         * @param frame
         * @return 
         */
        int (*OnReadFrameV2)(void *liveCtx, EDMPSDKStreamInfo_st *streamInfo, int reserveSize, void **frame);
        /**
         * @brief Load object models from the server
         *
         */
        int (*OnMqttLoadModelFromServer)(void *ctx, const char *modelStr);

        /**
         * @brief Sub-device performs action
         * @param ctx Callback context passed during SDK initialization
         * @param subID Child Device ID
         * @param actionId Action Object Model ID
         * @param actionName Action Object Model Name
         * @param paramCount Number of parameters, maximum 16
         * @param params 
         * @return Returns a value greater than or equal to 0 for the number of output parameters; returns a value less than 0 for errors.
         */
        int (*OnSubExecuteAction)(void *ctx, const char *subId, const unsigned int actionId, const char *actionName, const int paramCount, EDMPSDKParamItem_st *params);

        /**
         * @brief Set Subdevice Properties
         * @param ctx Callback context passed during SDK initialization
         * @param subId Child Device ID
         * @param propertyId Attribute Object Model ID
         * @param propertyName Attribute Object Model Name
         * @param value Value pointer, which requires conversion to different pointer types based on valueType.
         * @param valueType Value data type
         * @param valueSize 
         * @return Return 0 on success, return other values on failure. If successful, the SDK will report the current property value to the server.
         * 
         */
        int (*OnSubSetProperty)(void *ctx, const char *subId, const unsigned int propertyId, const char *propertyName, const char *value, const EDMPSDKDataType_en valueType, const int valueSize);

        /**
         * @brief Output subdevice information, triggering the output of one subdevice at a time.
         * @param ctx Callback context passed during SDK initialization
         * @param index Subdevice Sequence Number of Callback
         * @param subId Child Device ID
         * @param subPid Child Device Product ID
         * @param subSecret Child Device Secret
         * @param subAuth Child Device Auth code
         * @param subName Child Device Name
         * @param channel channel of Child Device
         * @param count Total number of child devices
         * 
         */
        void (*OnSubDeviceList)(void *ctx, const int index, const char *subId, const char *subPid, const char *subSecret, const char *subAuth, const char *subName, const int subNameLen, const int channel, const int count);

        /**
         * @brief Sub-device OTA result check
         * @param ctx Callback context passed during SDK initialization
         * @param subId Child Device ID
         * @param http_url HTTP download link. If not null, the download link is available.
         * @param https_url HTTPS download link. If not null, the download link is available.
         * @param md5 Firmware MD5 hash value
         * @param fwSize Total size of the firmware, in bytes
         * @param upgradeType Upgrade Type: 1: In-app upgrade; 2: Device automatic upgrade; 3: Device silent upgrade
         * @return If NULL is returned, the SDK does not download the firmware, and the device can handle it independently. If a non-NULL value is returned, the SDK downloads the firmware.
         */
        void *(*OnSubOTABegin)(void *ctx, const char *subId, const char *http_url, const char *https_url, const char *md5, const unsigned int fwSize, const int upgradeType);

        /**
         * @brief Download Sub-Device Firmware. During the download process, the callback will be triggered multiple times.
         * @param OTACtx The return value of OnSubOTABegin
         * @param data Current download data pointer
         * @param dataSize Current download data length 
         * @return None
         */
        void (*OnSubOTADownload)(void *OTACtx, const char *data, const unsigned int dataSize);

        /**
         * @brief Sub-device firmware download complete
         * @param OTACtx The return value of OnSubOTABegin
         * @param errCode When the download succeeds, the errCode value is 1; when the download fails, the errCode value is 2.
         * @return None
         */
        void (*OnSubOTADownloadComplet)(void *OTACtx, int errCode);

        /**
         * @brief Device Local User List Callback
         * @param ctx Callback context passed during SDK initialization
         * @param index User Sequence Number
         * @param effectiveStartTime Validity Start Timestamp; Unit: Seconds
         * @param effectiveEndTime Expiration timestamp; unit: seconds
         * @param userType User Type;1: Administrator;2: Regular User;3: Periodic Temporary User;4: One-Time Temporary User;5: Local Dynamic Key;N: Other Extensible;
         * @param ext Extended fields; JSON string format
         * @param userNo User ID
         * @param userName User Name
         * @param count Total number of users
         * @return None
         */
        void (*OnLocalUserList)(void *ctx, const int index, const int effectiveStartTime, const int effectiveEndTime, const int userType, const char *ext, const char *userNo, const char *userName, const int count);
        /**
         * @brief Network Congestion Status Notification
         * @param ctx Callback context passed during SDK initialization
         * @param state state If 0, the network is idle; otherwise, it is busy.
         * @param totalBytes Total number of bytes to be sent
         * @param notSendBytes Number of bytes not yet sent
         */
        void (*OnNetworkState)(void *ctx, const int state,const uint32_t totalBytes, const uint32_t sendedBytes);        
		/**
		 * @brief Bitrate Transmission Status Notification
		 * @param ctx Callback context passed during SDK initialization
		 * @param session Connection handle
		 * @param bufSize Send buffer size
		 * @param preSendBytes Number of characters to be sent
		 * @param preSendFrames Number of frames to be sent
		 */
		void (*OnSendState)(void *ctx, void *session, const uint32_t bufSize, const uint32_t preSendBytes, const uint32_t preSendFrames);
 
		/**
 		 * @brief device id info
 		 * @param ctx Callback context passed during SDK initialization
 		 * @param deviceId
 		 * @param productId
 		 * @param deviceSecret
 		 * @param qrCode
 		 * @param ngwDomain
 		 * @param deviceCode
 		 */
		void (*OnResolvDeviceInfo)(void *ctx, const char *deviceId, const char *productId, const char *deviceSecret, const char *qrCode, const char *ngwDomain, const char *deviceCode);
    };

#ifdef __cplusplus
}
#endif

#endif
