/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: ConfigCamera.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __CONFIG_CAMERA_H_
#define __CONFIG_CAMERA_H_

#include "System/Types.h"
#include "ConfigBase.h"
#include "APIs/hicap_isp.h"
#include "APIs/Camera.h"
#include "System/Inifile.h"
#include "config-x.h"
#include "Configs/ConfigEvents.h"



enum IMAGE_MODE_MIRROE
{
	 MIRROE_OFF,	//
	 MIRROE_ON,		//
};
 
enum EXPOSURE_MODE
{
	 EXPOSURE_AUTO = 1,  //
	 EXPOSURE_MANUAL = 2, //
	 EXPOSURE_TRAFFIC = 3, //
};
 
enum WHITE_BALANCE_MODE
{
	 WHITE_BALANCE_OFF, //white balance
	 WHITE_BALANCE_AUTO,  //white balance
	 WHITE_BALANCE_DAYTIME, //
	 WHITE_BALANCE_EVENING, //
	 WHITE_BALANCE_CLOUDY, //
	 WHITE_BALANCE_OFFICE, //
	 WHITE_BALANCE_FLUORESCENT,//
	 WHITE_BALANCE_INCANDESCENT,// 
	 WHITE_BALANCE_HAND,  //
	 WHITE_BALANCE_NR,
};

enum ANTI_FLCKER_MODE
{
	INDOOR_50HZ,
	OUTDOOR_50HZ,
	AUTO_50HZ,
	INDOOR_60HZ,
	OUTDOOR_60HZ,
	AUTO_60HZ,
	THEATER_50HZ,
	FAST_50HZ,
	THEATER_60HZ,
	FAST_60HZ,
	ANTI_FLICKER_CLOSED,
	ANTI_FLCKER_NR,
};

enum COLOR_TEMP_MODE
{
	COLD_COLOR_TEMP,		//
	NEUTRUAL_COLOR_TEMP,	//
	WARM_COLOR_TEMP,		//
};

enum IR_CUT_MODE
{
	IR_CUT_AUTO,		//IR-CUT
	IR_CUT_OPEN,		//IR-CUT
	IR_CUT_CLOSE,		//IR-CUT
};

enum YUV_RANGE_MODE
{
	YUV_RANGE_0_255,	//0255
	YUV_RANGE_16_235,	//16235
};

enum PAA_MODE
{
	PAA_MODE_LOW,			//
	PAA_MODE_HIGH, 		//
};

enum CIRCLE_OUTPUT_MODE
{
	CIRCLE_OUTPUT_MODE_OFF,	//CVBS
	CIRCLE_OUTPUT_MODE_ON,	//CVBS
};

enum COLOR_2_WHITEBLACK_MODE
{
	COLOR_2_WHITEBLACK_AUTO,			//
	COLOR_2_WHITEBLACK_COLOR,		//
	COLOR_2_WHITEBLACK_WHITEBLACK,	//
};

enum IMAGE_FLIP_ANGLE
{
	FLIP_ANGLE_0,
	FLIP_ANGLE_90,
	FLIP_ANGLE_180,
	FLIP_ANGLE_270,
};

enum lamp_source_mode
{
	HARD_LIGHT=0,		//0-
	DUAL_LIGHT,			//1-
	IR_LIGHT,			//2-
	WARM_LIGHT,			//3-
	FULL_COLOR,			//4-
	LAMP_SOURCE_MAX
};

static ENUM_MAP em_lamp_source[] = 
{
	{"Infrared Hard Light", HARD_LIGHT},
#ifndef HIFOCUS
	{"Dual Light",  DUAL_LIGHT},
#else
	{"Smart White Light",  DUAL_LIGHT},
#endif
	{"Ir Light",	IR_LIGHT},
	{"Warm Light",  WARM_LIGHT},
	{"Full color",	FULL_COLOR},
	{NULL, },
};

//CONFIG_CAMERACAMERA_FORMAT
typedef struct _CONFIG_CAMERA_
{
	 uchar HorReverse; //IMAGE_MODE_MIRROE
	 uchar VerReverse; //IMAGE_MODE_MIRROE
	 uchar ExposureType; //EXPOSURE_MODE1: 2:
	 uchar AESensitivity; //0ABILITY_CAMERA_T.uiSenSpan
	 uchar Backlight; //0ABILITY_CAMERA_T.uiBLightSpan
	 uchar WhiteBalanceMode; //ABILITY_CAMERA_T.uiWhiteBlance
	 uchar ShadeCorr; //
	 uchar BadCorr;  //
	 uint shutter;  //uiShutterLuiShutterH
	 uchar AntiFlicker; //ABILITY_CAMERA_T.uiAntiFlicker
	 uchar ColorTemp; //COLOR_TEMP_MODE 
	 uchar YUVCut; //yuvYUV_RANGE_MODE 
	 uchar IRCut; //IR-CUTIR_CUT_MODE
	 uchar PAA; //PAA_MODE
	 uchar Color2WhiteBlack; ////COLOR_2_WHITEBLACK_MODE
	 uchar SensorType;   //  1  0
	 // modify by lsq@2020.05.14
	 uchar WDRenable;			 //WDRWDR_SET_ENABLE
	 uchar BackLightCompensate;  //BACKLIGHT_COMPENSATION
	 uchar D1_loopback_output;	 //
	 uchar LightInhibition; 	 //
	 uchar cFlip; //IMAGE_FLIP_ANGLE,0-,1-
	 uchar LampSourceMode;  //, mode 0-,1-,2-,3-,4-(,)
	 char reserve[3];
	 // end modify
}CONFIG_CAMERA;


typedef TConfig<CONFIG_CAMERA, 1, 1> CConfigCamera;
template<> void exchangeTable<CONFIG_CAMERA>(CConfigExchange& xchg, CConfigTable& table, CONFIG_CAMERA& config, int index, int app);

typedef struct _CONFIG_WHITEBALANCE_  //RGB
{
	 uchar WhiteBalanceMode; //ABILITY_CAMERA_T.uiWhiteBlance
	 uint wbr; //R
	 uint wbg; //G
	 uint wbb; //B
	 uint res[4];
}CONFIG_WHITEBALANCE;


typedef TConfig<CONFIG_WHITEBALANCE, 1, 1> CConfigWhiteBalance;
template<> void exchangeTable<CONFIG_WHITEBALANCE>(CConfigExchange& xchg, CConfigTable& table, CONFIG_WHITEBALANCE& config, int index, int app);

typedef struct _CONFIG_CAMERA_EXT_  //RGB
{
	 uint ispWDRenable; //
	 uint ispWDRStrength; //0 - 255
	 uchar SlowFrameRate;  // 0 -15 	 
	 uchar snrWDREnable; //sensor 
	 uchar snrWDRRatio; // 1~100  
	 uchar res[13];
}CONFIG_CAMERA_EXT;
typedef TConfig<CONFIG_CAMERA_EXT, 1, 1> CConfigCameraExt;
//todo dingcan
typedef struct _CONFIG_CAMERA_ADD_
{
	int ApertureAuto;//Automatic aperture, 0-close; 1-open
	int DNCThreshold;//Day and night switching threshold
	int DayNightMode;//Day & Night mode  0-auto/infrared starlight 1-colorful/day;2-wite or black/night
	int DNSensitivity;//Day and night switching sensitivity, 0-Medium 1-High
	int ElecShutter; //Electronic shutter 0-none, 1-weak; 2-medium; 3-strong
	int FocusMode;//Focus mode, 0-auto; 1-manual; 2-half-auto
	SYSTEM_TIME IREndTime;//The end of the day.
	SYSTEM_TIME IRStartTime;//Daytime start time
	int IRSwitchMode;//IRCUT switching mode 0- infrared light synchronous switching;1-auto switching
	int ImageFlip;//Image flip, 0-0°; 2-90°; 1-180°; 3-270°;
	int ImageMirror;//Image mirror, 0-normal; 1-mirror
	int WDRMode;//WDR. mode [0-1-, 2-auto]
	int WDRLevel;//. value : 0-100 , def: 50, WDRModemanual,
	int IRCutSwap;//IR. mode [0-1-]
	int LampSourceMode;//, mode 0-,1-,2-,3-,4-(,)
	int PrivateMode;//lamp_source_mode, mode 0-(), 1-()
	int Indicator;//,0-,1-
	int AutoCruise;//,0-,1-
}CONFIG_CAMERA_ADD;
typedef TConfig<CONFIG_CAMERA_ADD, N_SYS_CH, 1> CConfigCameraADD;
template<> void exchangeTable<CONFIG_CAMERA_ADD>(CConfigExchange& xchg, CConfigTable& table, CONFIG_CAMERA_ADD& config, int index, int app);

typedef struct 
{
	int Level;//exposure level, 0-auto;0-8
	int LeastTime;
	int MostTime;
	int bias; //exposure bias , -3000-3000
	int metering; //metering mode, 0-avera;1-center;2-spot;3-matrix
	int ShutterSpeed; //shutter speed, 12 - 1000
	int SlowShutterEn; //slow shutter enable, 0-close; 1-open
	int SlowShutterSpeed; //slow shutter time, 1-25
}ExposureParam;

typedef struct 
{
	int AutoGain;//enable auto gain, 0-close, 1-open
	int Gain;//Gain:int 0-100
}GainParam;

typedef struct _CONFIG_ISP_
{
	int AESensitive;
	int AntiFlicker;
	int AntiFlickerlevel;
	int BLCEnable;
	int BLCLevel;
	int DefogEnable;
	int DefogLevel;
	int ExpRefLevel;
	ExposureParam Exposure;
	GainParam Gain;
	int NFLevel;
	int UserModify;
	int WBMode;
	int HLCEnable;
	int HLCLevel;
	int Reserve;

}CONFIG_ISP;
#define AllDNState 4
typedef struct _CONFIG_CAMERA_ISP_
{	
	int DNState;
	CONFIG_ISP CAMERAISP[AllDNState];

}CONFIG_CAMERA_ISP;
typedef TConfig<CONFIG_CAMERA_ISP, N_SYS_CH, 1> CConfigCamerISP;
template<> void exchangeTable<CONFIG_CAMERA_ISP>(CConfigExchange& xchg, CConfigTable& table, CONFIG_CAMERA_ISP& config, int index, int app);

//end
template<> void exchangeTable<CONFIG_CAMERA_EXT>(CConfigExchange& xchg, CConfigTable& table, CONFIG_CAMERA_EXT& config, int index, int app);


typedef struct tagCONFIG_SENSOR
{
	int iResolution;			//0 1080P@30fps1:1080P@25fps720P@30fps720P@25fps  720P@60fps720P@50fps   
	int Res[3];
} CONFIG_SENSOR;

typedef TConfig<CONFIG_SENSOR, 1, 1> CConfigSenSor;
template<> void exchangeTable<CONFIG_SENSOR>(CConfigExchange& xchg, CConfigTable& table, CONFIG_SENSOR& config, int index, int app);

typedef struct tagCONFIG_SUPPER   
{
	uchar bProfile; // 	
	uchar  bSensortype;
	char res[32];
}CONFIG_SUPPER;

typedef struct tagCONFIG_FACE_SNAP   
{
	int isFaceSnap;///< 
	int isFaceFram;///< 
	int showTemperature;///< 
	int faceGuideFrame;///< 
	int  snaptype;///< : [0-Face; 1-HeadShoulder; 2-Humanoid]
	int isSavePanorama;///< 
	int  minrotationAngle;///< ()
	int  maxrotationAngle;///< ()
	int  mininclinedAngle;///< () 
	int  maxinclinedAngle;///< () 
	int  minpitchAngle;///< ()
	int  maxpitchAngle;///< ()
	int  minsize;///<
	double outsideCoefficient;///< 
	int optimalFrame;///< 
	int humanTrack;//
	int humanoidFilter;//
	int humanoidFrame;//
	int cryDetect;//
	int soundDetect;//
	int soundDetectSensitivity;//,0-3-
	smartev_pt_t pt[4];			/*!< (0~8192)0 */

	EVENT_HANDLER hEvent;		/*!<  */

	/* Human detection: rule / linkage / schedule kept apart from face (hEvent is shared by face + vehicle) */
	int humanLevel;				/*!< sensitivity 1~6 */
	uint humanRegion[MD_REGION_ROW];	/*!< 22-column grid rows, MSB of the low 22 bits = left column */
	EVENT_HANDLER hHumanEvent;
}CONFIG_FACE_SNAP;
/* observers≥3Alarm / FaceCapture / Camera  attach 1 
 * Web  FaceAlarm  Alarm FaceMetaData::Start/Stop  */
typedef TConfig<CONFIG_FACE_SNAP, N_SYS_CH, 4> CConfigFaceSnap;
template<> void exchangeTable<CONFIG_FACE_SNAP>(CConfigExchange& xchg, CConfigTable& table, CONFIG_FACE_SNAP& config, int index, int app);
void GetdefaultIspAE(int *AESensitive_night,int *ExpRefLevel_night,int *AESensitive_day,int *ExpRefLevel_day);

#ifdef FACE_CAPTURE
//
typedef struct tagCONFIG_FACE_ALARM
{
	int  Enable;        //
	double NormalTemp;   //,37.3℃
	int  AlarmType;     //0: 1: 2: 3:
	char N_url[256];    //
	char E_url[256];    //
}CONFIG_FACE_ALARM;
typedef TConfig<CONFIG_FACE_ALARM, N_SYS_CH, 1> CConfigFaceAlarmInfo;
template<> void exchangeTable<CONFIG_FACE_ALARM>(CConfigExchange& xchg, CConfigTable& table, CONFIG_FACE_ALARM& config, int index, int app);
#endif

#ifdef FUN_SUPPORT_SUPPLY_LIGHT
//()
typedef struct tagCONFIG_SUPPLY_LIGHT
{
	int		Enable;			//, 0-, 1-
	int 	AdjustMode;     //, 0-1-
	int  	Brightness;     //0-100
	int  	Mode;     		//0-1-
	int  	FilterTime;     ///()0-120 ()
	int  	Sensitivity;	//0-7 ()
	SYSTEM_TIME BeginTime;	//()
	SYSTEM_TIME EndTime;	//()
}CONFIG_SUPPLY_LIGHT;
typedef TConfig<CONFIG_SUPPLY_LIGHT, N_SYS_CH, 1> CConfigSupplyLight;
template<> void exchangeTable<CONFIG_SUPPLY_LIGHT>(CConfigExchange& xchg, CConfigTable& table, CONFIG_SUPPLY_LIGHT& config, int index, int app);
#endif


#endif

