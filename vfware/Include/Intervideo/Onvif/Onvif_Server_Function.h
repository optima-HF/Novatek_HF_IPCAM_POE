#ifndef __ONVIF_SERVER_FUNCTION_H__
#define __ONVIF_SERVER_FUNCTION_H__


#define ONVIF_SUCCESS	0

#ifndef CHANNEL_STREAMTYPE_BASE
#define CHANNEL_STREAMTYPE_BASE				10
#endif

#ifndef ONVIF_SERVER_PRESETS_NAME_LEN
#define ONVIF_SERVER_PRESETS_NAME_LEN		32	//
#endif

#ifndef ONVIF_SERVER_DNS_JUMP_LEN		
#define ONVIF_SERVER_DNS_JUMP_LEN			20//DNSdns
#endif

#ifndef ONVIF_USER_MAX_NUM		
#define ONVIF_USER_MAX_NUM					8	//
#endif

#ifndef ONVIF_USER_NAME_PASSW_LEN		
#define ONVIF_USER_NAME_PASSW_LEN			24	//
#endif

enum{
/*********************************/
	DEVICE_IP 		= 0x00,				//IP
    DEVICE_MASK,						//
    DEVICE_GETWAY,						//
    DEVICE_DNS,							//DNS,20DNS
    DEVICE_MAC,							//MAC
    DEVICE_NAME,						//
    DEVICE_SOFTWARE, 					//
    DEVICE_MODEL,						//
    DEVICE_MANUFACTURER,				//
    DEVICE_HARDWAREID,					//
    DEVICE_SERIALNUMBER,				//
    DEVICE_TIME,						//:2015:03:19-20:30:10
    DEVICE_REBOOT,						//
    DEVICE_USER_NAME,					//
    DEVICE_USER_PASSWORD,				//
    DEVICE_USER_NUM,					//
    DEVICE_USER_LEVEL,					//
    DEVICE_DELETE_USER_NAME,			//
    DEVICE_VENC_CONFIG_NUM,				//
    DEVICE_SERVER_PORT,					//,8080
    DEVICE_SERVER_IPV4_DHCP,			//IPv4;	1:DHCP; 0:DHCP
/********************************/
	VIDEO_BRIGHTNESS = 0x30,			//
	VIDEO_CONTRACT,				//
	VIDEO_SATURATE,				//
	VIDEO_HUE,					//
	VIDEO_BRIGHTNESS_MAX,		//
	VIDEO_BRIGHTNESS_MIN,		//
	VIDEO_CONTRACT_MAX,			//
	VIDEO_CONTRACT_MIN,			//
	VIDEO_SATURATE_MAX,			//
	VIDEO_SATURATE_MIN,			//
	VIDEO_HUE_MAX,				//
	VIDEO_HUE_MIN,				//
	VIDEO_SHARPNESS,			//
	VIDEO_VIDEOFORMAT,                      //
/*******************************/
//
	VENC_RESOLUTION = 0x40,			//
	VENC_FRAMERATE,				//
	VENC_ENCODING,				//JPEG = 0,  MPEG4 = 1,  H264 = 2
	VENC_BITRATE,				//
	VENC_GOP,					//I
	VENC_QUALITY,				//0~8
	VENC_CVBR,					//VBR,CBR 0  1
//
	//H264
	H264_RESOLUTION_NUM = 0x50, //
	H264_RESOLUTION_VALUE,		//,Width*Height, 10
	H264_FRAMERATE_MAX,			//
	H264_FRAMERATE_MIN,			//
	H264_ENCODING_MAX,			//
	H264_ENCODING_MIN,			//
	H264_BITRATE_MAX,			////
	H264_BITRATE_MIN,			////
	H264_GOP_MAX,				//I
	H264_GOP_MIN,				//I
	H264_PROFILESSUPPORTED_NUM,	//XXX
	H264_PROFILESSUPPORTED,		//XXX
	//JPEG
	JPEG_RESOLUTION_NUM = 0x5f, //
	JPEG_RESOLUTION_VALUE,		//,Width*Height, 10
	JPEG_FRAMERATE_MAX,			//
	JPEG_FRAMERATE_MIN,			//
	JPEG_ENCODING_MAX,			//
	JPEG_ENCODING_MIN,			//
	JPEG_BITRATE_MAX,			////
	JPEG_BITRATE_MIN,			////
	JPEG_GOP_MAX,				//I
	JPEG_GOP_MIN,				//I
	
	CPB_QUALITY_MAX = 0x6b,		//
	CPB_QUALITY_MIN,			//
//	
	AENC_ENABLE = 0x70,			//
	AENC_SAMPLERATE,			//8K8000
	AENC_ENCODING,				//G711 = 0,  G726 = 1,  AAC = 2
	AENC_BITRATE,				//
	AENC_CHANNEL,				//12
	AENC_DATABIT,				//
	ADEC_SAMPLERATE,			//
	ADEC_HANNEL,				//12
	ADEC_DATABIT,				//
/*******************************/ 
	PTZ_BAUDRATE = 0xa0,				//48004800
	PTZ_STOPBIT,				// 
	PTZ_DATABIT,				// 
	PTZ_CHECKNUM,				// (N-O-E-)
/***************** OSD   **************/ 
//OSDOptions
	OSDOP_MAXOFOSDS_TOTAL = 0xb0,		//OSDs (MAXOFOSDS )
	OSDOP_MAXOFOSDS_IMAGE,		//OSDs Image 
	OSDOP_MAXOFOSDS_PLAINTEX,	//OSDs PlainText 
	OSDOP_MAXOFOSDS_DATA,		//OSDs Date 
	OSDOP_MAXOFOSDS_TIME,		//OSDs Time 
	OSDOP_MAXOFOSDS_DATAANDTIME,//OSDs DateAndTime 
	OSDOP_POSITION_SIZE,		//OSDs 
	OSDOP_POSITION,				//OSDs ,10
	OSDOP_TEXT_TYPE_SIZE,		//text type 
	OSDOP_TEXT_TYPE,			//text type ,20
	OSDOP_TEXT_DATAFORMAT_SIZE,	//text data 
	OSDOP_TEXT_DATAFORMAT,		//text data ,20
	OSDOP_TEXT_TIMEFORMAT_SIZE,	//text time 
	OSDOP_TEXT_TIMEFORMAT,		//text time ,20
//OSD 
	OSD_T_POSITION_TYPE = 0xcc,		//OSD ( Custom)
	OSD_T_POSITION_POS,			//OSD (:XxY,  :0.297033x0.915761)
	OSD_T_TEXTSTRING_TYP,		//OSD ()
	OSD_T_TEXTSTRING_DATAFORMAT,//OSD 
	OSD_T_TEXTSTRING_TIMEFORMAT,//OSD 
	OSD_T_FONT_SIZE,
	OSD_T_FONT_COLOR_SPACE,
	OSD_T_FONT_COLOR_TRANSP,
	OSD_T_FONT_COLOR,
	OSD_T_BACKGROUND_COLOR_SPACE,
	OSD_T_BACKGROUND_COLOR_TRANSP,
	OSD_T_BACKGROUND_COLOR,
//OSD
	OSD_P_POSITION_TYPE,		//OSD ( Custom)
	OSD_P_POSITION_POS,			//OSD (:XxY,  :0.297033x0.915761)
	OSD_P_TEXTSTRING_TYP,		//OSD ()
	OSD_P_TEXTSTRING_PLAINTEXT, //OSD 
	OSD_P_FONT_SIZE,            //OSD 
	OSD_P_FONT_COLOR_SPACE,     //OSD 
	OSD_P_FONT_COLOR_TRANSP,	//OSD 
	OSD_P_FONT_COLOR,			//OSD 
	OSD_P_BACKGROUND_COLOR_SPACE,//OSD 
	OSD_P_BACKGROUND_COLOR_TRANSP,//OSD  
	OSD_P_BACKGROUND_COLOR,		  //OSD 
 //OSD 
	OSD_IMAGE,
//Onvif Server
	ONVIF_ADD_USER,      //onvif
	ONVIF_DEL_USER,             //onvif
	ONVIF_LIST_USER,            //onvif
	ONVIF_ALTER_USER,           //onvif
	ONVIF_SAYHELLO,              //onvifsay hello
	ONVIF_MASK_ADD,
	ONVIF_MASK_GET,
	ONVIF_MASK_SET,
	ONVIF_MASK_DEL,
	/**/
	VIDEO_EXPOUSE,				//
	VIDEO_WB,					//
	VIDEO_WDR,					//wdr
	VIDEO_NR,					//nr
	VIDEO_IR,					//IR CUT
	VIDEO_BLC,					//
	VIDEO_ROTA,					//
	VIDEO_DAYNIGHT,					//
	VIDEO_LAMP_SOURCE
};

enum{
	CVBR_CBR = 0,				//cbr 
	CVBR_VBR,					//vbr	
};

enum{
	MD_ENABLE = 0x00,			//, 0:1:
	MD_SENSITIVITY_NAME,		//
	MD_SENSITIVITY_TYPE,		//
	MD_SENSITIVITY,				//
	MD_AREASET_NAME,			//
	MD_AREASET_TYPE,			//
	MD_AREASET,					//				
};
enum{
	 MD_ENABLE_FALSE = 0,		//
	 MD_ENABLE_TRUE,			//
};
enum{
	MD_ALARM_FALSE = 0,			//
	MD_ALARM_TRUE,				//
};

enum
{
    NO_ANY_ALARM 		= 0,				//
    IOPORT_ALARM,						//IO
    MD_ALARM,							//
    VIDEO_LOST,      					//
};

enum{
	GETURL_URL = 0,				//URL
	GETURL_SNAPURL ,			//snap URL
	GETURL_TIMEOUT,				//
	GETURL_REBOOTTIME,			//
	GETURL_CONNECTTIME,			//
};

typedef enum
{
	PTZ_COMMAND_UNKNOWN = 0x00, 	/// 
	PTZ_STOP			= 0x01,		//// 
	////
	LEFT_START			= 0x02,		//// 
	LEFT_STOP,						//// 
	RIGHT_START,					//// 
	RIGHT_STOP,						//// 
	UP_START,						//// 
	UP_STOP,						//// 
	DOWN_START,						//// 
	DOWN_STOP,						//// 
	////
	LEFT_UP_START,					//// 
	LEFT_UP_STOP,					//// 
	RIGHT_UP_START,					//// 
	RIGHT_UP_STOP,					//// 
	LEFT_DOWN_START,				//// 
	LEFT_DOWN_STOP,					//// 
	RIGHT_DOWN_START,				//// 
	RIGHT_DOWN_STOP,				//// 
	////
	SCAN_ON             =  0x20,	//// 
	SCAN_OFF,						//// 
	TRACK_ON,						//// 
	TRACK_OFF,						//// 

	ABSOLUTE_MOVE,					//// 
	RELATIVE_MOVE,					//// 
	ABSOLUTE_FOCUS,					//// 
	//// skip

	IRIS_OPEN_START		= 0x40,		//// 
	IRIS_OPEN_STOP,					//// 
	IRIS_CLOSE_START,				//// 
	IRIS_CLOSE_STOP,				//// 
	FOCUS_NEAR_START,				//// 
	FOCUS_NEAR_STOP,				//// 
	FOCUS_FAR_START,				//// 
	FOCUS_FAR_STOP,					//// 
	ZOOM_WIDE_START,				//// 
	ZOOM_WIDE_STOP,					//// 
	ZOOM_TELE_START,				//// 
	ZOOM_TELE_STOP,					//// 

	//// skip

	CAMERA_ON			= 0x60,		//// 
	CAMERA_OFF,						//// 
	LAMP_ON,						//// 
	LAMP_OFF,						//// 
	WIPER_ON,						//// 
	WIPER_OFF,						//// 
	IO_ON,							//// 
	IO_OFF,							//// 

	//// skip

	PRESET_POINT		= 0x80,		//// 
	SET_POINT,						//// 
	CLEAR_POINT,					//// 
	GET_PRESET_NUM,					//// 
        GET_PRESET,						//// 

	//// skip
	GET_PRESET_TOURS_NUM = 0x90,	////
	GET_PRESET_TOURS_TOKEN,			////token,4token
	GET_PRESET_TOURS_POINT_NUM,		////
	GET_PRESET_TOURS_POINT_TOKEN,	////token,4token
	PRESET_TOURS_ADD,				////,token
	PRESET_TOURS_ADD_POINT,			////,token:token:Speed:Time()
	PRESET_TOURS_DELET_POINT,		////,token:token
	PRESET_TOURS_GOTO_STATRT,		////
	PRESET_TOURS_GOTO_STOP,			////
	PRESET_TOURS_DELETE,			////

	SET_PTZ_CONFIG,
	GET_PTZ_CONFIG,
	GET_PTZ_CONFIG_OPTIONS,
	//// .....
} X_PTZ_COMMAND;

typedef struct {
	unsigned char	PresetsId;
	char			PresetsName[ONVIF_SERVER_PRESETS_NAME_LEN];
}OnvifServerPresets; 

enum DingcanCommandsStruct{
	NET_DNS,
	NET_WAY,
	NET_NTP,
	DiscoveryMode,
	HostName,
	NetworkInterface,
	verifyNetworkInterface,
	SystemTime,
	ReBoot,
	CreateUser,
	DeleteUser,
	SetUser,
	GetIPFilter,
	addIPFilter,
	RemoveIPFilter,
	setIPFilter,
	Log,
	DefaultConfig,
	SetSerialPort,
	SetDigitalInput,
	SetRelayOutputSettings,
	SetRelayOutputState,
};
enum RECORDMEDIATYPE
{	
	TYPEFA=-1,
	VIDEO,
	AUDIO,
	METADATA
};

enum ONVIFRECORDCMD
{
	SUMMARY = 0x44,
	STARTANDENDTIME,
	TRACKINFORMATION,
	TRACKALIVETIME,
	MEDIAATTRIBUTES,
	RECORDINGINFORMATION,
	MAXIMUNRETENTIONTIME,
	RECORDCONTENT,
	RECORDADDRESS,
	RECORDSOURCEDESCRIPTION,
	RECORDSOURCELOCATION,
	RECORDSOURCENAME,
	RECORDSOURCESOURCEID,
	RECORDJOBMODEL,
	RECOEDTRACKTYPE
};

typedef struct 
{
	//
	int (*pPushAlarmSignal)(int cmd, char *value);  
}OnvifServerSsaiLib,*pOnvifServerSsaiLib; 

typedef struct
{
	// 
	int (*pGetConfigEncodeParam)(int StreamType,int cmd,char *value); 
	int (*pSetConfigEncodeParam)(int StreamType,int cmd,char *value);
	//
	int	(*pGetConfigMotionDetecParam)(int cmd,char *value);
	int	(*pSetConfigMotionDetecParam)(int cmd,char *value);

	//
	int (*pGetConfigBlindMotionDetecParam)(int cmd,char *value);
	int (*pSetConfigBlindMotionDetecParam)(int cmd,char *value);
	
	//ptz
	int (*pGetConfigPtzParam)(int StreamType, int cmd,char *value);
	int (*pSetConfigPtzParam)(int StreamType, int cmd,char *value);
	
	//Media
	int (*pSetVideoAnalyticsParam)(int cmd,char *value);
	int (*pAddVideoAnalyticsConfiguretion)(int cmd,char *ProfileToken,char *ConfigToken);
	int (*pRemoveVideoAnalyticsConfiguretion)(int cmd,char *ProfileToken);

	int (*pSetAudioOutputConfiguretion)(void *arg);
	int (*pSetAudioDecodeConfiguration)(void *arg);
	int (*pAddAudioDecodeConfiguration)(void *arg);
	int (*pSetAudioSourceConfiguration)(void *arg);

	int (*pCreateOSDsConfiguretion)(int type);
	int (*pDeleteOSDsConfiguretion)(int type);
	int (*pGetOSDIsEnableStates)(int type,int *state);
	
	int (*pStartMulticastStreaming)(void *arg);
	int (*pStopMulticastStreaming)(void *arg);
	int (*pSetMulticastControlConfiguretion)(void *arg);
	int (*pSetSynchronizationPoint)(void);
	int (*pGetConfigServerPort)(int cmd,char *value);
	int (*pReinitServiceXaddr)(void);
	int (*pGetRecordInformations)(int cmd,void *arg,int type);
	int (*pGetReplayUri)(char *Uri);
	int (*pSetRecordingConfiguration)(int cmd,char *value);

	/*add by dingcan*/
	int (*SreverGETNet)(int cmd,void * arg);
	int (*SreverSetNet)(int cmd,void * arg);
	/*  IP 0  3  */
	int (*pDiscoveryApplyNetwork)(const char *ip, int prefix, const char *gateway);
	int (*SreverUpdateUser)(int cmd,void* arg);
	int (*SreverUpdateDeviceIo)(int cmd,void* arg);
	int (*ServerUpdateIPfilte)(int cmd,void* arg);


}OnvifServerFuc,*OnvifServerFucPointer;

#ifdef  __cplusplus
extern "C"{
#endif
	OnvifServerFuc *OnvifGetCommands();
	int Onvif_Send_VideoDate(unsigned char *Date,int Date_len,int Sockfd);
	int onvif_discovery_apply_network(const char *ip, int prefix, const char *gateway);
#ifdef  __cplusplus
}
#endif

#endif 





