/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Video.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __SYS_VIDEO_H__
#define __SYS_VIDEO_H__

#include "Types.h"
#include "APIs/Video.h"

#ifdef __cplusplus
extern "C" {
#endif

enum _ENUM_COLOR_TYPE_{
    ENUM_COLOR_RUILI,
    ENUM_COLOR_YANLI,    
    ENUM_COLOR_BIAOZHUN,
    ENUM_COLOR_ROUHE,
    ENUM_COLOR_ZHENGCHANG,
    ENUM_COLOR_ZIDINGYI
};

typedef struct _VIDEOIN_CAPS{
 unsigned int uiCamAbility;  //32 
                  //0 HorReverse10
                  //1 VerReverse10
                  //2 Exposure10
                  //3 AESensitivity10
                  //4 Backlight10
                  //5 WhiteBalance10
                  //6 ShadeCorr10
                  //7 BadCorr10
                  //8 Anti-Flicker10
                  //9 10
                  //10YUV10
                  //11IR-CUT10
                  //1210
                  //13//10
                   //14
                   //15 DRC 
                   //16                   
 
 unsigned int uiRes;//
 unsigned int uiSenSpan; // 2550~255
 unsigned int uiBLightSpan;//Backlight,150~15
 unsigned int uiShutterL;// 60001/6000
 unsigned int uiShutterH; //501/50
 unsigned int uiAntiFlicker;//
   //0 50Hz indoor
   //1 50Hz outdoor
   //2 50Hz auto
   //3 60Hz indoor
   //4 60Hz outdoor
   //5 60Hz auto
 unsigned int uiWhiteBlance; //
   //WHITE_BALANCE_MODE0xc04650k6500k
 unsigned int uiRes2[2];//
}VIDEOIN_CAPS;

//CONFIG_CAMERACAMERA_FORMAT
typedef struct _CAMERA_FORMAT_
{
	 unsigned char HorReverse; //IMAGE_MODE_MIRROE
	 unsigned char VerReverse; //IMAGE_MODE_MIRROE
	 unsigned char ExposureType; //EXPOSURE_MODE1: 2:
	 unsigned char AESensitivity; //0ABILITY_CAMERA_T.uiSenSpan
	 unsigned char Backlight; //0ABILITY_CAMERA_T.uiBLightSpan
	 unsigned char WhiteBalanceMode; //ABILITY_CAMERA_T.uiWhiteBlance
	 unsigned char ShadeCorr; //
	 unsigned char BadCorr;  //
	 unsigned int shutter;  //uiShutterLuiShutterH
	 unsigned char AntiFlicker; //ABILITY_CAMERA_T.uiAntiFlicker
	 unsigned char ColorTemp; //COLOR_TEMP_MODE 
	 unsigned char YUVCut; //yuvYUV_RANGE_MODE 
	 unsigned char IRCut; //IR-CUTIR_CUT_MODE
	 unsigned char PAA; //PAA_MODE
	 unsigned char Color2WhiteBlack; ////COLOR_2_WHITEBLACK_MODE
	 unsigned char SensorType;   //  1  0  
	 unsigned char res[6];	 
}CAMERA_FORMAT;

typedef struct _CAMERA_WHITEBALANCE_  //RGB
{
	 unsigned char WhiteBalanceMode; //ABILITY_CAMERA_T.uiWhiteBlance
	 unsigned char wbr; //R
	 unsigned char wbg; //R
	 unsigned char wbb; //R
	 unsigned char res[4];
}CAMERA_WHITEBALANCE;

typedef struct _CAMERA_FORMAT_EXT_  //RGB
{
	 unsigned int ispWDRenable; //
	 unsigned int ispWDRStrength; //0 - 255
	 unsigned char SlowFrameRate;  // 0 -15 	 
	 unsigned char snrWDREnable;//sensor
	 unsigned char snrWDRRatio; // 1~100  
	 unsigned char res[13];
}CAMERA_FORMAT_EXT;



/*
	set or get video mode
	SystemSetVideoMode() return 0 success
*/
enum video_standard_t SystemGetVideoMode(void);
int SystemSetVideoMode(enum video_standard_t videostand);

/*
	: 		
	in: 	iChannel 
				pFormat
	out: 	
		=0  	  
		<0  

*/
int VideoInSetCamera(unsigned int iChannel, CAMERA_FORMAT *pFormat);

int VideoInSetWhiteBalance(unsigned int iChannel, CAMERA_WHITEBALANCE *pWhiteBalance);
int VideoInSetCameraExt(unsigned int iChannel,CAMERA_FORMAT_EXT *pFormatExt);
/*
	: 		
	in: 	ich 
	out: 	pCaps
		=0  	  
		<0  

*/
int VideoInGetChCaps(int ich , VIDEOIN_CAPS* pCaps);

int VideoBadPixelDetect(void);

//!ipc sensor type
typedef enum tagVd_sensor_type_e
{
    APTINA_9P031_DC_1080P_CONTINUES = 0,
    APTINA_9P031_DC_1080P_DEFAULT =1,
    ALTASENS_DC_1080P = 2,
    OV_2715_DC_1080P = 3,
    OV_10630_DC_800P = 4,
    PANASONIC_34041_1080P = 5,
    SONY_IMX036_DC_1080P = 6,
    APTINA_9M034_DC_720P_CONTINUES = 7,

    OV_2715_BT601_1080P = 8,
    BT656_D1P = 9,
    BT1120_720P = 10,
    VISIONDIGI_HITACHI_110_720P25 = 11,
    VISIONDIGI_HITACHI_110_720P30 = 12,
    VISIONDIGI_HITACHI_110_960P20 = 13,
    VISIONDIGI_SONY_EH4300_1080P = 14,
    VISIONDIGI_SONY_EH4300_720P = 15,
    VISIONDIGI_SONY_EH4300_1080I = 16,
    VISIONDIGI_SAMSUNG_5190_SXGA = 17,
    PANASONIC_34041_1080P_60FPS =18,
    SONY_IMX122_DC_1080P =19,
    APTINA_AR0331_DC_1080P_30FPS = 20,
    APTINA_AR0331_DC_3M_20FPS = 21,
    APTINA_AR0331_DC_1080P_60FPS =22, 
    VISIONDIGI_CS_110_720P30 =23,
    BT1120_1080P=24,   
    VISIONDIGI_SAMSUNG_6200 = 25,    
    PANASONIC_34041_720P = 26, 
    VISIONDIGI_SAMSUNG_5190_720P = 27,
    SENSOR_S532_720P = 28,   
    VISIONDIGI_LG_2810=29,
    APTINA_9M034 =30,
    VISIONDIGI_HITACHI_220_1080P = 31,
    VISIONDIGI_LG_1220=32,
    YOKO_RYK_H231=33,        
    VISIONDIGI_NUM,
}VD_SENSOR_TYPE_E;

typedef enum tagVd_sensor_mode
{
       // 1080P    1080P , 720P      720P  
	VD_SENSOR_NORM =0,
	VD_SENSOR_1080P_720P,   // 1080P  720P 
}VD_SENSOR_MOED;

//!VD_SENSOR_TYPE_E 256
typedef struct tagVD_SENSOR_CAP_T
{
	unsigned int sensor_cap;
	unsigned int res[7];
}VD_SENSOR_CAP_T;

//!Sensor type, ipc
int VideoInSetSensorType(int ich, VD_SENSOR_TYPE_E type);
VD_SENSOR_TYPE_E VideoInGetSensorType(int ich);

//!Sensor  1080P  720P , ipc
int VideoInSetSensorMode(int ich, VD_SENSOR_MOED type);
VD_SENSOR_MOED VideoInGetSensorMode(int ich);

int VideoInGetSensorCap(VD_SENSOR_CAP_T* pCaps);

/*
	: 		
	in: 	ich 
	in: 	iType     //ENUM_COLOR_RUILI,    
	                                                        ENUM_COLOR_YANLI,        
	                                                        ENUM_COLOR_BIAOZHUN,    
	                                                        ENUM_COLOR_ROUHE,

	out: 	pCaps
		=0  	  
		<0  
*/
int VideoGetColorByType(int channel, int iType,VIDEO_COLOR * pColor);

int GetProfileType();
int SetProfileType(int type);

#ifdef SDK_3516
int SetCameraVal(int id,int id2,int value);
#endif

#ifdef __cplusplus
}
#endif

#endif 
