/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: sysConfig.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __SYS_CONFIG_H
#define __SYS_CONFIG_H

char * get_support_sensor_type(void);
char * get_support_board_vendor(void);
char * get_support_product_name(void);
char * get_support_product_module(void);
char * get_support_support_ai(void);
char * get_support_support_FWVerSion(void);
char * get_support_defualt_chn_name(void);
char * get_support_versionCP(void);
int get_support_cpu_id(void);
int get_support_sensor_id (void);
int get_support_board_id (void);
int get_support_product_id(void);
int get_support_product_code_id(void);
int get_support_custom_id(void);
int get_support_supply_light(void);
int get_support_coolview(void);
int get_support_mould_type(void);
int get_support_res_transfer(void);
int get_support_IRCUT(void);
int get_support_WIFI(void);
int get_support_4G(void);//1 
int get_support_4G_signal(void);
int get_support_tf(void);
int get_support_web(void);
int get_support_qrcode(void);
int get_support_mp4(void);
int get_default_lamp_source_mode(void);
int get_support_speaker(void);
int get_support_speaker_mode(void);
int get_support_mic(void);
int get_support_mic_mode(void);
int get_support_dhcp(void);
int get_support_white_led(void);
int get_support_AF_type(void);
int get_support_AF_control(void);
int get_support_PTZ_type(void);
int get_support_PTZ_control(void);
int get_support_Focus_control(void);
int get_support_Zoom_control(void);
int get_support_Aperture_control(void);
int get_support_Speed_control(void);
int get_support_Preset_control(void);
int get_support_Cruise_control(void);
int get_support_password_type(void);
int get_reset_gpio(void);
int get_reset_gpio_flip(void);

// 
void reset_sys_config(void);


#endif //  __SYS_CONFIG_H
