/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: hicap_isp.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __HICAP_ISP_H__
#define __HICAP_ISP_H__
#include <stdio.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/*****************************************************************/

typedef enum 
{
	CAM_STATE_Night = 0,
	CAM_STATE_Day = 1,
} CAMERA_DAY_NIGHT_STATE_E;

typedef enum 
{
    CAM_EXP_TYPE_AUTO    = 0,
    CAM_EXP_TYPE_MANUAL  = 1,
} CAMERA_EXP_TYPE_E;

typedef enum 
{
    CAM_AE_EXP_HIGHLIGHT_PRIOR = 0,
    CAM_AE_EXP_LOWLIGHT_PRIOR   = 1,
} CAMERA_AE_STRATEGY_E;


typedef struct 
{
	/*  */
	CAMERA_EXP_TYPE_E enExpType;
	unsigned int u32ExpTime;

	/* / */
	CAMERA_AE_STRATEGY_E enAEStrategyMode;
	unsigned short u16HistRatioSlope;
	unsigned char  u8MaxHistOffset;

	/*  */
	unsigned char  u8Compensation;

	/* AE */
	unsigned char  u8AESpeed;

	/*  */
	unsigned char  bAntiflickerEn;

	/* DRC */
	unsigned char  bDRCEn;
}CAMERA_DEFAULT_ISP_PARAMS_T;
#ifndef MAX
#define MAX(a,b)				(((a) > (b)) ? (a) : (b))
#endif

#ifndef MIN
#define MIN(a,b)				(((a) < (b)) ? (a) : (b))
#endif


/*****************************************************************/


/******************************************************************************
* funciton : CaptureIspRun hicap.
******************************************************************************/
int CaptureIspRun(void);

/******************************************************************************
* funciton : CaptureISPGetDefaultParams ISP.
* param  : [in] enState 
*         [in] pstParams 
******************************************************************************/
int CaptureISPGetDefaultParams(CAMERA_DAY_NIGHT_STATE_E enState, CAMERA_DEFAULT_ISP_PARAMS_T * pstParams);

/******************************************************************************
* funciton : CaptureIspDayNightCtrl libfvideo.
* param    : [in] mode : 0-Night, 1-Day
******************************************************************************/
int CaptureIspDayNightCtrl(unsigned int mode);

/******************************************************************************
* funciton : CaptureIspAntiFlicker
* param    : [in] enable : 0-Close, 1-Open
******************************************************************************/
int CaptureIspAntiFlicker(unsigned int enable);

/******************************************************************************
* funciton : SET.
* param    : [in] value 0-16
******************************************************************************/
int CaptureIspAntiFlickerLevel(unsigned int value);

/******************************************************************************
* funciton : GetIspVersion libdvrISP.
******************************************************************************/
const char * GetIspVersion(void);

/**/
int set_less_light_ctrl(int enable);
int set_less_light_mode(int mode);
int set_less_light_value(int value);
int set_less_light_sense(int value);
int set_less_light_brightness(int mode);
int set_less_light_timer(int value);
#ifdef ENC_SUPPORT_CUSTOMTOMSNAP
int CaptureGetEnvLum(unsigned char *lumi_state);
#endif

/*gpio*/
int fh_gpio_export(unsigned int gpio);
int fh_gpio_unexport(unsigned int gpio);
int fh_gpio_set_direction(unsigned int gpio, const char* direction);
int fh_gpio_set_value(unsigned int gpio, unsigned int value);
int fh_gpio_get_value(unsigned int gpio, unsigned int *value);

#ifdef __cplusplus
}
#endif

#endif //__HICAP_ISP_H__

