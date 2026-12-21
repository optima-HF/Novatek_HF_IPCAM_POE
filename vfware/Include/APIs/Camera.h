/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Camera.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __CAMERA_H__
#define __CAMERA_H__ 


#ifdef __cplusplus
extern "C" {
#endif

/*****************************************************************/

#define GET_REJECT_SHAKE_TIME(cfgTime)  ((cfgTime)*20)

////////////////////////////////////////

/// 
typedef struct 
{
	char AFSupport;			//< AF[0-1-]
	char WDRSupport;		//< WDR[0-1-]
	char PTZSupport;		//< PTZ[0-1-]
	char AISupport;			//< AI[0-1-]
	char FocusSupport;		//< [0-1-]
	char ZoomSupport;		//< [0-1-]
	char ApertureSupport;	//< [0-1-]
	char SpeedSupport;		//< [0-1-]
	char PresetSupport;		//< [0-1-]
	char CruiseSupport;		//< [0-1-]
}CAMERA_ABILITY_T;

typedef enum IRCUT_SWITCH_MODE
{
	IRCUT_SYN_INFRARED,
	IRCUT_SWITCH_AUTO
}IRCUT_SWITCH_MODE;

/*****************************************************************/

// 
int camera_set_wb_mode(uint mode);

// rgb
int  camera_set_wb_rgb(unsigned int r, unsigned int g, unsigned int b);

//  0-100
int camera_get_wb_ui(unsigned int *r, unsigned int *g, unsigned int *b);

// 
int camera_set_dnc_mode(uint mode);

// 
// <0>=0speeds
// speeds16
int camera_get_exposure_speeds(int vstd, uint *speeds);

// 
// 0     
// 1~n-1 
// n     
// n+1   
// (ncamera_get_exposure_speeds
// value1:100us~80000us
// value2:100us~80000usexposureValue1
int camera_set_exposure_level(int level, uint value1, uint value2);

// 
// gain:0-100
// auto_gain:0-1-gain
int camera_set_gain(int gain, int auto_gain);

//  -3000-3000
int camera_set_exposure_bias(unsigned int value);

// AE 0-3 	METER_AVERAGE = 0, METER_CENTER, METER_SPOT, METER_MATRIX
int camera_set_exposure_metering(unsigned int mode);

int camera_set_exposure_time(unsigned int value);// ()
int camera_set_slow_shutter(unsigned int enable, unsigned int value); // 
// 
// level:0-100
int camera_set_refrence_level(int level, int bManual);

// 
int camera_get_refrence_level(void);

// 
int camera_get_luminance(void);

//,>=0,<0
int camera_get_status(int *status);

//
int camera_debug(char *cmd);

int camera_aew_get_version(char *str);

//WB
void  camera_get_wb_params(void *param);

//
int camera_set_aperture(uint mode);

//
int camera_set_blc(uint mode);
int camera_set_blc_level(uint level);

//
int camera_set_mirror_flip(uint mirror, uint flip);

int camera_set_scene(int scene);
///
///en_shutter0>02,4,8,CMS,CMS//
int camera_set_es_shutter(int es_shutter);
///
//en = 0  en= 1
int camera_set_reject_flicker(int en);
/// 0-16
int camera_set_reject_flicker_level(unsigned int value);

int camera_set_dnc_thr(int dnc_thr); // 10-5020
int camera_set_dnc_sen(int dnc_sen); // 0-10025
int camera_set_ae_sensitivity(int ae_sensitivity); ///ae 1-105
//int camera_set_RGBGain(int channel, int gainval);//RGB1 RED  2 GREEN  3BLUE
int camera_get_Infrared();// 1 0 2
int camera_set_Infrared(int mode);//,mode 0-,,1-,

//ircut:0:night 1:day
int camera_set_Ircut(int mode);
int camera_set_ircut_mode(IRCUT_SWITCH_MODE enMode);
int camera_save_debug_cmd(char *cmd);

///< 
///< daynight: [0-Day; 1-Night]
///< nf_level: noise filter[0-1-5]
int camera_set_nf_level(int daynight, int nf_level);

///< IRCUTdir [0-1-]
int camera_set_ircut_direction(int dir);

///< . return [0-Night; 1-Day]
int camera_get_day_night_state(void);

///< IRCUT
int camera_ircut_start(void);

///< . mode [0-1-2-]
int camera_set_focus_mode(uint mode);

///< WDR. mode [0-1-]
int camera_set_wdr_mode(uint mode);
///< WDR 0-100 disable,
int camera_set_wdr_level(uint value);

///< 
int camera_get_ability(CAMERA_ABILITY_T * pAbility);

///< . mode [-1-, ,0-,1-,2-,3-,4-(,)]
int camera_set_lamp_source_mode(int mode);

///< LED, 0-, 1-
int camera_set_indicator_enable(int enable);

typedef enum {
	CAMERA_LED_MODE_OFF = 0,        ///< 
	CAMERA_LED_MODE_BLINK = 1,      ///< 
	CAMERA_LED_MODE_ON = 2,         ///< 
	CAMERA_LED_MODE_FAST_BLINK = 3, ///< 
	CAMERA_LED_MODE_SLOW_BLINK = 4, ///< (2)
	CAMERA_LED_MODE_ALTERNATE = 5   ///< 
} CAMERA_LED_MODE_E;

///< LED, 0-, 1-, 2-, 3-, 4-(2), 5-
///<  CAMERA_LED_MODE_E 
int camera_set_led_status(uint red, uint blue);

///< . mode [0-1-]
int camera_set_private_mode(uint mode);

///< . enable [0-1-]
int camera_set_cruise_enable(int enable);

///< . enable [0-1-]
int camera_motor_set_test_enable(int enable);

///< . state [0-1-]
int camera_set_white_light_state(int state);

///< sensor
int camera_get_sensor_name(char* name);

#ifdef __cplusplus
}
#endif

#endif

