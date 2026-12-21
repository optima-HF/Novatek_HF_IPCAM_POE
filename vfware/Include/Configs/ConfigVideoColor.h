/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: ConfigVideoColor.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __CONFIG_VIDEOCOLOR__
#define __CONFIG_VIDEOCOLOR__

#include "ConfigBase.h"
#include "APIs/Video.h"

#define N_COLOR_SECTION 2

//! 
typedef struct tagVIDEOCOLOR_PARAM
{
	int	nBrightness;		/*!< 	0-100 */
	int	nContrast;			/*!< 	0-100 */
	int	nSaturation;		/*!< 	0-100 */
	int	nHue;				/*!< 	0-100 */
	int	mGain;				/*!< 	0-100 1*/		
	int	mWhitebalance;		/**/
	int nNrTfStrength;		//
	int	nNrSfStrength;		//
	int n3DNR;				/*!< 3D	0- 1- */
/*
	int	nAcutance;       ///< 0-15, 88
	int	nNrStyle;			//
	int nNrTfStrength;		//
	int	nNrSfStrength;		//
	int reserved;
*/
}VIDEOCOLOR_PARAM; 

//!
typedef struct tagVIDEOCOLOR
{
	TIMESECTION			TimeSection;		/*!<  */
	VIDEOCOLOR_PARAM	dstColor;			/*!<  */
	int					iEnable;
}VIDEOCOLOR;
typedef enum
{
 full_time=1,
 switching=2,	
}MODE;

typedef struct tagCONFIG_VIDEOCOLOR
{
	VIDEOCOLOR dstVideoColor[N_COLOR_SECTION];
	
}CONFIG_VIDEOCOLOR;

typedef struct tagcameraprofile
{
   int Always;//01
   TIMESECTION DayTime;//
   int Mode; //1full-time 2,  time switchingTODOdingcan
}cameraprofile;
typedef struct tagNET_VIDEOCOLOR
{
    int iChannel;
	CONFIG_VIDEOCOLOR stVideoColor;
}NET_VIDEOCOLOR;

typedef TConfig<CONFIG_VIDEOCOLOR, N_SYS_CH, 4> CConfigVideoColor;
typedef TConfig<cameraprofile, N_SYS_CH, 4> CConfigCameraprofile;

#ifdef FUN_SUPPORT_COLOR_TYPE

//! 
typedef struct tagVIDEOCOLOR_PARAM_EX
{
    int iSharpness;
    int iType;
	int iLightMode;//0-,1-,2-,3-,4-,5-,6-
	int iColorBitSet;//bit0-mirror(0-,1-), bit1-bit2-flip(0-0,1-90,2-180,3-270), bit3-(0-,1-)
    int iRes[3];
}VIDEOCOLOR_PARAM_EX;

typedef struct tagCONFIG_VIDEOCOLOR_EX
{
    VIDEOCOLOR_PARAM_EX dstColorParam[N_COLOR_SECTION];
}CONFIG_VIDEOCOLOR_EX;

typedef struct tagNET_VIDEOCOLOR_EX
{
    int iChannel;
    VIDEOCOLOR_PARAM_EX dstColorParam[N_COLOR_SECTION];
}NET_VIDEOCOLOR_EX;

typedef TConfig<CONFIG_VIDEOCOLOR_EX, N_SYS_CH, 4> CConfigVideoColor_EX;

#endif

/*----------------------*/
typedef struct tagCONFIG_VIDEOCONTRO
{
 int  nExposure; ///<  1-6:; 0:
 VD_BOOL bBacklight; ///<  1:; 0:
 VD_BOOL bAutoColor2BW; ///<  1:; 0:
 VD_BOOL bMirror;//<  1  0>
}CONFIG_VIDEOCONTROL;

typedef TConfig<CONFIG_VIDEOCONTROL, 1, 4> CConfigVideoControl;

typedef TConfig<VIDEOCOLOR_PARAM, 1, 4> cConfigTvOutColorSet;
template<> void exchangeTable<VIDEOCOLOR_PARAM>(CConfigExchange& xchg, CConfigTable& table, VIDEOCOLOR_PARAM& config, int index, int app);

#endif //__CONFIG_VIDEOCOLOR__

