/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: ConfigEvents.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __CONFIG_DEVICEEXCEPTION__
#define __CONFIG_DEVICEEXCEPTION__

#include "ConfigBase.h"
#include "APIs/Analyse.h"
#include "APIs/va.h"
#include "APIs/smart_event.h"

static ENUM_MAP em_sensorType[] =
{
	{"NC", FALSE},
	{"NO", TRUE},
	{NULL, }
};


enum ptz_link_type
{
	PTZ_LINK_NONE,			/*!<  */
	PTZ_LINK_PRESET,			/*!<  */
	PTZ_LINK_TOUR,			/*!<  */
	PTZ_LINK_PATTERN			/*!<  */
};
	static ENUM_MAP emPTZLinkType[] = 
	{
		{"None", PTZ_LINK_NONE},
		{"Preset", PTZ_LINK_PRESET},
		{"Tour", PTZ_LINK_TOUR},
		{"Pattern", PTZ_LINK_PATTERN},
		{NULL,	}
	};

//! 
typedef struct tagPTZ_LINK
{
	int iType;				/*!<  */
	int iValue;				/*!<  */
}PTZ_LINK;

//! 
typedef struct tagEVENT_HANDLER
{
	uint	dwRecord;				/*!<  */
	int		iRecordLatch;			/*!< 10300 sec */ 	
	uint	dwTour;					/*!<  */	
	uint	dwSnapShot;				/*!<  */
	uint	dwAlarmOut;				/*!<  */
	int		iAOLatch;				/*!< 10300 sec */ 
	PTZ_LINK PtzLink[N_SYS_CH];		/*!<  */

	VD_BOOL	bRecordEn;				/*!<  */
	VD_BOOL	bTourEn;				/*!<  */
	VD_BOOL	bSnapEn;				/*!<  */	
	VD_BOOL	bAlarmOutEn;			/*!<  */
	VD_BOOL	bPtzEn;					/*!<  */
	VD_BOOL	bTip;					/*!<  */	
	VD_BOOL	bMail;					/*!<  */	
	VD_BOOL	bAttachPicEn;			/*!<  */
	VD_BOOL	bMessage;				/*!<  */	
	VD_BOOL	bBeep;					/*!<  */	
	VD_BOOL	bVoice;					/*!<  */		
	VD_BOOL	bFTP;					/*!< FTP */

	int		iWsName;				/*!<  */
	uint	dwMatrix;				/*!<  */
	VD_BOOL	bMatrixEn;				/*!<  */
	VD_BOOL	bLog;					/*!< WTN */
	int		iEventLatch;			/*!< s */
	VD_BOOL	bMessagetoNet;			/*!<  */
	VD_BOOL bLightEn;				/*!<  */
	uint	dwReserved[6]; 			/*!<  */
} EVENT_HANDLER;

//!
typedef struct tagCONFIG_GENERIC_EVENT
{
	//!
	VD_BOOL enable;
	//!
	EVENT_HANDLER handler;
} CONFIG_GENERIC_EVENT;

//!
typedef struct tagCONFIG_ALARM_X
{
	//!
	VD_BOOL	bEnable;
	//! or 
	int		iSensorType;
	//!
	EVENT_HANDLER hEvent;
} CONFIG_ALARM;

#define MAX_ALARMDECODER_NUM 8	//
#define ALARMDEC_OUT_SLOTS_NUM 8
#define ALARMDEC_IN_SLOTS_NUM 8
#define ALARMDEV_OUT_SLOT_MAP_NUM 32 // 
//!
typedef struct tagCONFIG_ALARMDECODER
{
	//!
	int iAddress;
	//!
	VD_BOOL bEnable;
	//!
	int iOutSlots[ALARMDEC_OUT_SLOTS_NUM];
	//!
	CONFIG_ALARM InSlots[ALARMDEC_IN_SLOTS_NUM];
} CONFIG_ALARMDECODER;

//!
typedef struct tagCONFIG_BLINDDETECT
{
	//!
	VD_BOOL	bEnable;
	//!16
	int		iLevel;
	//!
	EVENT_HANDLER hEvent;
} CONFIG_BLINDDETECT;

//!
typedef struct CONFIG_REGION_DETECT
{
	VD_BOOL bEnable;							/*!<  */
	ushort iSensitivity;						/*!<  */
	ushort time_cooldown;						/*!<  */
	ushort invasion_duration;					/*!<  */
	ushort event_mask;							/*!< 0: none 0x02:pedes 0x04:vehicle 0x06: pedes and vehicle*/
	smartev_pt_t pt[4];							/*  */
}CONFIG_REGION_DETECT;

typedef struct tagCONFIG_REGIONDETECT
{
	VD_BOOL bEnable;
	ushort rule_num;
	CONFIG_REGION_DETECT rule[SMARTEV_REG_MAX_NUMS];                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                          
	EVENT_HANDLER hEvent;						/*!<  */
} CONFIG_REGIONDETECT;

//!
enum TRIPWIRE_METHOD
{
	TRIPWIRE_METHOD_ANY,	//
	TRIPWIRE_METHOD_L2R,	//
	TRIPWIRE_METHOD_R2L		//
};

typedef struct CONFIG_TRIPWIRE
{
	VD_BOOL bEnable;
	ushort iSensitivity;	/*  */
	ushort TriggerMethod;	/*  TRIPWIRE_METHOD */
	smartev_pt_t pt[2];		/*  */
}CONFIG_TRIPWIRE;

typedef struct tagCONFIG_TRIPWIRE_DETECT
{
	VD_BOOL bEnable;
	ushort rule_num;
	CONFIG_TRIPWIRE rule[SMARTEV_CRL_MAX_NUMS];
	EVENT_HANDLER hEvent;
}CONFIG_TRIPWIRE_DETECT;

//!
#define MD_REGION_ROW 32
typedef struct tagCONFIG_MOTIONDETECT
{
	VD_BOOL bEnable;							/*!<  */
	int iLevel;								/*!<  */
	uint mRegion[MD_REGION_ROW];			/*!<  */	
	EVENT_HANDLER hEvent;					/*!<  */
} CONFIG_MOTIONDETECT;

//!
#ifdef _SUVA
typedef struct tagCONFIG_SUVA
{
	struct
	{
		unsigned char state;//RECTTYPE	
		union
		{
			VA_RECT mrect;
			VA_LINE mline;
		}type_t;
	} stSUVACFG[16];
	unsigned char rev[48];
}CONFIG_SUVA;

typedef struct tagNET_CONFIG_SUVA
{
	VA_RECT_LINE stSUVACFG[16];
	unsigned char rev[48];
#ifdef WIN32
}NET_CONFIG_SUVA;
#else	
} __attribute__ ((packed)) NET_CONFIG_SUVA;
#endif

typedef struct tagCONFIG_SUVA_DETECT
{
	VD_BOOL bEnable;							/*!<  */
	int iLevel;								/*!<  */
	CONFIG_SUVA suva;			            /*!<  */	
	EVENT_HANDLER hEvent;					/*!<  */
} CONFIG_SUVA_DETECT;
#endif

#ifdef FUNCTION_SAVIA_INTELLIGENT  //add langzi 2009-12-17 savia
//! add langzi 2009-12-9
typedef struct tagCONFIG_INTELLIGENTDETECT
{
	int iIntelEnable;							/**/
	IPADDR IntelIPaddr;			/*IP */	
	EVENT_HANDLER hEvent;					/* */
} CONFIG_INTELLIGENTDETECT;
#endif
#ifdef FUNCTION_INTELLIGENT 
typedef struct tagCONFIG_INTELLIGENTRED
{
	int bEnable;							/**/
	int iLevel;								/*!<  */
	int iRectNum;
	ANALYSE_REGION mRect[MAX_RED_RIGION_NUM];	/*!< */	
	EVENT_HANDLER hEvent;					/* */
} CONFIG_INTELLIGENTRED;
#endif//end langzi

//!
typedef struct tagCONFIG_STORAGE_SPACE_EVENT
{
	//!
	VD_BOOL enable;
	//!, 
	int lowerLimit;
	//!
	EVENT_HANDLER handler;
} CONFIG_STORAGE_SPACE_EVENT;
	
//!
typedef struct tagCONFIG_ONEKEY_DISARM
{
	VD_BOOL bEnable;
	int iTimerMode;		/* 0: 1: */
	
	VD_BOOL	bMail;			/*!<  */	
	VD_BOOL	bVoice;			/*!<  */	
	VD_BOOL	bLight;			/*!<  */
	
	SYSTEM_TIME startTime;		/*  */
	SYSTEM_TIME endTime;		/*  */
	
	TIMESECTION	tsSchedule[N_WEEKS][N_TSECT];	/*  */

}CONFIG_ONEKEY_DISARM;

typedef TConfig<CONFIG_ONEKEY_DISARM, N_SYS_CH, 4> CConfigOneKeyDisarm;

typedef TConfig<CONFIG_ALARM, N_ALM_IN, 4, appEventAlarmLocal> CConfigAlarm;
typedef TConfig<CONFIG_ALARM, N_ALM_IN, 4, appEventAlarmNet> CConfigNetAlarm;
typedef TConfig<CONFIG_GENERIC_EVENT, N_SYS_CH, 4, appEventAlarmDecoder> CConfigDecoderAlarm;
typedef TConfig<CONFIG_BLINDDETECT, N_SYS_CH, 4, appEventVideoBlind> CConfigBlindDetect;
typedef TConfig<CONFIG_GENERIC_EVENT, N_SYS_CH, 4, appEventVideoLoss> CConfigLossDetect;
typedef TConfig<CONFIG_TRIPWIRE_DETECT, N_SYS_CH, SMARTEV_CRL_MAX_NUMS, appEventVideoTripWire> CConfigTripWireDetect;
typedef TConfig<CONFIG_REGIONDETECT, N_SYS_CH, SMARTEV_REG_MAX_NUMS, appEventVideoRegion> CConfigRegionDetect;
typedef TConfig<CONFIG_MOTIONDETECT, N_SYS_CH, 4, appEventVideoMotion> CConfigMotionDetect;
typedef TConfig<CONFIG_GENERIC_EVENT, 1, 4, appEventStorageNotExist> CConfigStorageNotExist;
typedef TConfig<CONFIG_GENERIC_EVENT, 1, 4, appEventStorageFailure> CConfigStorageFailure;
typedef TConfig<CONFIG_STORAGE_SPACE_EVENT, 1, 4, appEventStorageLowSpace> CConfigStorageLowSpace;
typedef TConfig<CONFIG_GENERIC_EVENT, 1, 4, appEventNetAbort> CConfigNetAbort;
typedef TConfig<CONFIG_GENERIC_EVENT, 1, 4, appEventEncoderError> CConfigEncoderError;
typedef TConfig<CONFIG_GENERIC_EVENT, 1, 4, appEventCDNoSpace> CConfigCDNoSpace;
typedef TConfig<CONFIG_GENERIC_EVENT, 1, 4, appEventNetArp> CConfigNetArp;
typedef TConfig<CONFIG_GENERIC_EVENT, 1, 4, appEventDecConnect> CConfigDecConnect;

#ifdef _SUVA
typedef TConfig<CONFIG_SUVA_DETECT, N_SYS_CH, 4, appEventSuvaDetect> CConfigSuvaDetect;
void ConfigSuvaChange2Net(CONFIG_SUVA *localCfg, NET_CONFIG_SUVA *netCfg);
void ConfigSuvaChange2Local(NET_CONFIG_SUVA *netCfg, CONFIG_SUVA *localCfg);
#endif
#ifdef FUNCTION_SAVIA_INTELLIGENT  //add langzi 2009-12-17 savia
typedef TConfig<CONFIG_INTELLIGENTDETECT, N_SYS_CH, 4, appEventVideoIntelligent> CConfigIntelligentDetect; //add langzi 2009-12-9
#endif
#ifdef FUNCTION_INTELLIGENT
typedef TConfig<CONFIG_INTELLIGENTRED, N_SYS_CH, 4, appEventAlarmReddetect> CConfigRedDetect; 
#endif 

void exchangeEventHandler(CConfigExchange& configExchange, CConfigTable& table, EVENT_HANDLER& hEvent, int index, int app);

#endif //__CONFIG_DEVICEEXCEPTION__

