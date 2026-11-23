#ifndef __HDMPMANAGER_H__
#define __HDMPMANAGER_H__

#include "hdmpDefine.h"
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

#define CERT_SVR_ADDR "caapi.hfaiot.com"                  // hifocus 
#define CERT_FILE_PATH "/mnt/custom/hifocus_ca.crt"     // 


/* Only report, wr */
#define EDMPSDK_MQTT_STAT_DEVICEINFO_DEVSOFTVER            20023      /** Device_software_version, wr, valueType:String **/
#define EDMPSDK_MQTT_STAT_DEVICEINFO_DEVNAME               20026      /** Device.Name__Machine.model, wr, valueType:String **/
#define EDMPSDK_MQTT_STAT_DEVICEINFO_DEVMODEL              20027      /** Module_model, wr, valueType:String **/
#define EDMPSDK_MQTT_STAT_DEVICEINFO_DEVUID                20028      /** Device_UID, wr, valueType:String **/
#define EDMPSDK_MQTT_STAT_DEVICEINFO_DEVHARDVER            20029      /** Device_hardware_unique_code, wr, valueType:String **/
#define EDMPSDK_MQTT_STAT_DEVICEINFO_DEVMAGIC              20030      /** Device_Magic, wr, valueType:String **/
#define EDMPSDK_MQTT_STAT_DEVICEINFO_DEVSERIALID           20031      /** Device_ID, wr, valueType:String **/
#define EDMPSDK_MQTT_STAT_DEVICEINFO_AUTHKEY               20032      /** Device_Authkey, wr, valueType:String **/
#define EDMPSDK_MQTT_STAT_DEVICEINFO_QRCODEURL             20033      /** Device_QrcodeURL, wr, valueType:String **/
#define EDMPSDK_MQTT_STAT_DEVICEINFO_DEVMCUVER             20034      /** Manufacturer, wr, valueType:String **/

/* Can be reported or issued */
#define EDMPSDK_MQTT_SYSTEM_PROMPTSOUNDTYPE                20035      /** Language_type_of_prompt_sound, rw, valueType:Enum **/
#define EDMPSDK_MQTT_SYSTEM_BOUND                          20036      /** Device_binding, rw, valueType:Bool **/
#define EDMPSDK_MQTT_AUDIO_INPUT_0_ENABLED                 20037      /** Audio_input_switch, rw, valueType:Bool **/
#define EDMPSDK_MQTT_ALARM_ALARMSOUND_ENABLED              20038      /** audible_alarm, rw, valueType:Bool **/
#define EDMPSDK_MQTT_ALARM_ALARMWHITELIGHT_ENABLED         20039      /** Light_alarm, rw, valueType:Bool **/
#define EDMPSDK_MQTT_ALARM_MSGTOSERVER                     20040      /** Alarmpush_APP_Message_History_List, rw, valueType:Bool **/
#define EDMPSDK_MQTT_ALARM_MSGTOAPP                        20041      /** Alarmpush_APP_message_reminder, rw, valueType:String **/
#define EDMPSDK_MQTT_AUDIO_INPUT_0_GAIN                    20042      /** Audio_input_gain, rw, valueType:Value **/
#define EDMPSDK_MQTT_AUDIO_INPUT_0_VOLUME                  20043      /** Audio_input_volume, rw, valueType:Value **/
#define EDMPSDK_MQTT_AUDIO_OUTPUT_GAIN                     20044      /** Audio_output_gain, rw, valueType:Value **/
#define EDMPSDK_MQTT_AUDIO_OUTPUT_VOLUME                   20045      /** Audio_output_volume, rw, valueType:Value **/
#define EDMPSDK_MQTT_SYSTEM_POWERFREQUENCY                 20052      /** Anti_flash_frequency, rw, valueType:Value **/
#define EDMPSDK_MQTT_SYSTEM_NETWORKMODE                    20053      /** Network_working_mode, rw, valueType:Enum **/
#define EDMPSDK_MQTT_SYSTEM_DATALIMIT                      20054      /** 4G_current_limiting, rw, valueType:Bool **/
#define EDMPSDK_MQTT_SYSTEM_PROMPTSOUNDEN                  20055      /** Prompt_sound_switch, rw, valueType:Bool **/
#define EDMPSDK_MQTT_SYSTEM_PROMPTSOUNDENCFMT              20056      /** Prompt_audio_format, rw, valueType:Enum **/
#define EDMPSDK_MQTT_SYSTEM_TIME_TIMEZONE                  20057      /** time_zone, rw, valueType:Value **/
#define EDMPSDK_MQTT_SYSTEM_TIME_DST_ENABLEDST             20058      /** Daylight_saving_time_switch, rw, valueType:Bool **/
#define EDMPSDK_MQTT_SYSTEM_TIME_DST_COUNTRY               20059      /** Summer_Time_Country, rw, valueType:String **/
#define EDMPSDK_MQTT_SYSTEM_TIME_DST_OFFSET                20060      /** Daylight_time_offset_in_minutes, rw, valueType:Value **/
#define EDMPSDK_MQTT_SYSTEM_SOFTPROBE_UPLOADHEALTH_ENABLED            20061      /** Soft_probe_health_reporting_switch, rw, valueType:Bool **/
#define EDMPSDK_MQTT_SYSTEM_SOFTPROBE_UPLOADHEALTH_UPLOADPERIOD       20062      /** Soft_probe_health_reporting_interval, rw, valueType:Value **/
#define EDMPSDK_MQTT_SYSTEM_SOFTPROBE_UPLOADEVENT_ENABLED             20063      /** Soft_probe_event_reporting_switch, rw, valueType:Bool **/
#define EDMPSDK_MQTT_SYSTEM_SOFTPROBE_UPLOADEVENT_UPLOADPERIOD        20064      /** Soft_probe_event_reporting_interval, rw, valueType:Value **/
#define EDMPSDK_MQTT_SYSTEM_WORKMODE_DESCRIBE              20065      /** APP_settings_and_acquisition_options, rw, valueType:String **/
#define EDMPSDK_MQTT_SYSTEM_WORKMODE_INDOORMODE            20066      /** Indoor_or_Outdoor_Mode, rw, valueType:Bool **/
#define EDMPSDK_MQTT_SYSTEM_WORKMODE_ALIVEDURATION         20067      /** Longest_working_time_to_wake_up_once, rw, valueType:Value **/
#define EDMPSDK_MQTT_SYSTEM_WORKMODE_SLEEPDURATION         20068      /** Sleep_duration, rw, valueType:Value **/
#define EDMPSDK_MQTT_SYSTEM_WORKMODE_DELAYEDWAKEUP         20069      /** Delay_wake_up_duration, rw, valueType:Value **/
#define EDMPSDK_MQTT_SYSTEM_WORKMODE_REALTIMEVIEW          20070      /** Does_it_support_real_time_preview, rw, valueType:Bool **/
#define EDMPSDK_MQTT_LIGHTCTL_NIGHTMODE                    20073      /** Lamp_control_mode, rw, valueType:Enum **/
#define EDMPSDK_MQTT_LIGHTCTL_IRCUTTYPE                    20074      /** Soft_and_hard_cutting_modes, rw, valueType:Enum **/
#define EDMPSDK_MQTT_LIGHTCTL_IRCUT_DAYTONIGHTLEVEL        20075      /** Soft_cut_white_cut_black_level, rw, valueType:Enum **/
#define EDMPSDK_MQTT_LIGHTCTL_IRCUT_NIGHTTODAYLEVEL        20076      /** Soft_cut_black_cut_white_level, rw, valueType:Enum **/
#define EDMPSDK_MQTT_SMARTDETECT_ENABLED                   20080      /** Detect_the_main_switch, rw, valueType:Bool **/
#define EDMPSDK_MQTT_SMARTDETECT_DETECTLEVEL               20081      /** Detection_level, rw, valueType:Enum **/
#define EDMPSDK_MQTT_SMARTDETECT_HUMAN_ENABLED             20082      /** Humanoid_detection_switch, rw, valueType:Bool **/
#define EDMPSDK_MQTT_SMARTDETECT_MOTION_ENABLED            20083      /** Mobile_detection_switch, rw, valueType:Bool **/
#define EDMPSDK_MQTT_SMARTDETECT_DETECTSCH                 20084      /** schedule, rw, valueType:String **/

/* Only report, wr */
#define EDMPSDK_MQTT_NETWORK_PORT                          20086      /** http_port, wr, valueType:Value **/

/* Can be reported or issued */
#define EDMPSDK_MQTT_RECORD_STREAM                         20089      /** Video_stream, rw, valueType:Enum **/
#define EDMPSDK_MQTT_SYSTEM_TIME_TIMEUTC                   20095      /** Time_recorded_beforesoft_restart, rw, valueType:Value **/
#define EDMPSDK_MQTT_SYSTEM_TIME_DST_WEEK_0_TYPE           20096      /** Daylight_time_period_type_start, rw, valueType:String **/
#define EDMPSDK_MQTT_SYSTEM_TIME_DST_WEEK_0_MONTH          20097      /** Start_month_of_daylight_saving_time, rw, valueType:Value **/
#define EDMPSDK_MQTT_SYSTEM_TIME_DST_WEEK_0_WEEK           20098      /** Start_week_of_daylight_saving_time, rw, valueType:Value **/
#define EDMPSDK_MQTT_SYSTEM_TIME_DST_WEEK_0_WEEKDAY        20099      /** Startweekday_of_daylight_saving_time, rw, valueType:Value **/
#define EDMPSDK_MQTT_SYSTEM_TIME_DST_WEEK_0_HOUR           20100      /** Start_hour_of_daylight_saving_time, rw, valueType:Value **/
#define EDMPSDK_MQTT_SYSTEM_TIME_DST_WEEK_0_MINUTE         20101      /** Start_minute_of_daylight_saving_time, rw, valueType:Value **/
#define EDMPSDK_MQTT_SYSTEM_TIME_DST_WEEK_1_TYPE           20102      /** Daylight_time_period_type_end, rw, valueType:String **/
#define EDMPSDK_MQTT_SYSTEM_TIME_DST_WEEK_1_MONTH          20103      /** End_month_of_daylight_saving_time, rw, valueType:Value **/
#define EDMPSDK_MQTT_SYSTEM_TIME_DST_WEEK_1_WEEK           20104      /** End_week_of_daylight_saving_time, rw, valueType:Value **/
#define EDMPSDK_MQTT_SYSTEM_TIME_DST_WEEK_1_WEEKDAY        20105      /** Endweekday_of_daylight_saving_time, rw, valueType:Value **/
#define EDMPSDK_MQTT_SYSTEM_TIME_DST_WEEK_1_HOUR           20106      /** End_hour_of_daylight_saving_time, rw, valueType:Value **/
#define EDMPSDK_MQTT_SYSTEM_TIME_DST_WEEK_1_MINUTE         20107      /** End_minute_of_daylight_saving_time, rw, valueType:Value **/
#define EDMPSDK_MQTT_SYSTEM_WORKMODE_MODE                  20108      /** Working_power_low-power_energysaving, rw, valueType:String **/
#define EDMPSDK_MQTT_VIDEO_INPUT_0_OSD_CHNNAME_SHOWNAMEOSD 20109      /** Channel_OSD_switch, rw, valueType:Bool **/
#define EDMPSDK_MQTT_VIDEO_INPUT_0_OSD_CHNNAME_TEXT        20110      /** Channel_OSD_content, rw, valueType:String **/
#define EDMPSDK_MQTT_VIDEO_INPUT_0_OSD_CHNNAME_OSDATTR_PERCENTX        20111      /** Channel_OSD_horizontal_axis_percent, rw, valueType:Float **/
#define EDMPSDK_MQTT_VIDEO_INPUT_0_OSD_CHNNAME_OSDATTR_PERCENTY        20112      /** Channel_OSD_vertical_axis_percentage, rw, valueType:Float **/
#define EDMPSDK_MQTT_VIDEO_INPUT_0_OSD_TIME_DISPDATE        20113      /** Time_OSD_switch, rw, valueType:Bool **/
#define EDMPSDK_MQTT_VIDEO_INPUT_0_OSD_TIME_DATEOSDTYPE     20114      /** Time_OSD_format, rw, valueType:Value **/
#define EDMPSDK_MQTT_VIDEO_INPUT_0_OSD_TIME_OSDATTR_PERCENTX           20115      /** Time_OSD_horizontal_axis_percentage, rw, valueType:Float **/
#define EDMPSDK_MQTT_VIDEO_INPUT_0_OSD_TIME_OSDATTR_PERCENTY           20116      /** Time_OSD_vertical_axis_percentage, rw, valueType:Float **/
#define EDMPSDK_MQTT_VIDEO_INPUT_0_OSD_POWER_SHOWPOWEROSD   20117      /** Power_display_switch, rw, valueType:Bool **/
#define EDMPSDK_MQTT_VIDEO_INPUT_0_FLIPHORIZONTAL           20118      /** Horizontal_flipping_of_the_screen, rw, valueType:Bool **/
#define EDMPSDK_MQTT_VIDEO_INPUT_0_FLIPVERTICAL             20119      /** Vertical_flipping_of_the_screen, rw, valueType:Bool **/
#define EDMPSDK_MQTT_PTZ_PRESETLIST                         20120      /** Pan_tilt_preset_position_acquisition, rw, valueType:String **/
#define EDMPSDK_MQTT_USER_LIST_0_ENABLED                    20121      /** Enable_device_users, rw, valueType:Bool **/
#define EDMPSDK_MQTT_USER_LIST_0_PASSWORD                   20122      /** Device_password, rw, valueType:String **/
#define EDMPSDK_MQTT_USER_LIST_0_USER                       20123      /** Device_username, rw, valueType:String **/
#define EDMPSDK_MQTT_USER_LIST_0_AUTH_LIVE                  20124      /** Preview_permissions, rw, valueType:Bool **/
#define EDMPSDK_MQTT_USER_LIST_0_AUTH_SETTING               20125      /** Set_permissions, rw, valueType:Bool **/
#define EDMPSDK_MQTT_USER_LIST_0_AUTH_PLAYBACK              20126      /** Playback_permission, rw, valueType:Bool **/
#define EDMPSDK_MQTT_USER_LIST_0_AUTH_BACKUP                20127      /** Backup_privilege, rw, valueType:Bool **/
#define EDMPSDK_MQTT_USER_LIST_0_AUTH_PTZ                   20128      /** Pan_tilt_control_permissions, rw, valueType:Bool **/

/* Only report, wr */
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_REMOTESET_COVERSETTING         20133      /** Privacy_Zone_old, wr, valueType:Bool **/
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_REMOTESET_REGIONS   20134      /** Small_items_within_the_privacy_zone, wr, valueType:Bool **/
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_REMOTESET_PTZMANAGER           20135      /** Timed_cruise_control, wr, valueType:Bool **/
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_REMOTESET_CTRLSPEED            20136      /** cruising_speed, wr, valueType:Bool **/
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_REMOTESET_CRUISEMODE           20137      /** Cruise_type, wr, valueType:Bool **/

/* Can be reported or issued */ 
#define EDMPSDK_MQTT_PTZ_ENABLEMT                           20138      /** Mobile_tracking, rw, valueType:Bool **/

/* Only report, wr */
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_REMOTESET_CLOSEUPLENS          20139      /** close_up_shot, wr, valueType:Bool **/
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_IR                  20140      /** Supports_infrared_lights, wr, valueType:Bool **/
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_LIGHT               20141      /** Supports_white_light, wr, valueType:Bool **/
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_ANTIFLICKER         20142      /** Supports_anti_flashing, wr, valueType:Bool **/
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_AUDIOINPUT          20143      /** Support_audio_input, wr, valueType:Bool **/
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_AUDIOOUTPUT         20144      /** Support_audio_output, wr, valueType:Bool **/
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_TWOWAYTALK          20145      /** Supports_two_way_intercom, wr, valueType:Bool **/
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_SOUNDPOST           20146      /** Supporting_sound_columns, wr, valueType:Bool **/
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_LTE                 20147      /** Supports_4G, wr, valueType:Bool **/
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_WIFI                20148      /** Supports_WiFi, wr, valueType:Bool **/
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_BLE                 20149      /** Supports_Bluetooth, wr, valueType:Bool **/
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_WIFI5               20150      /** Supports_5.8GWiFi, wr, valueType:Bool **/
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_WIFI6               20151      /** Supports_WiFi6_protocol, wr, valueType:Bool **/
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_MULTINETMODE        20152      /** Supports_multiple_network_modes, wr, valueType:Bool **/
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_RJ45                20153      /** Supporting_network_ports, wr, valueType:Bool **/
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_PTZ                 20154      /** Support_pan_tilt, wr, valueType:Bool **/
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_PAN                 20155      /** Support_horizontal_pan_tilt, wr, valueType:Bool **/
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_TILT                20156      /** Support_vertical_pan_tilt, wr, valueType:Bool **/
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_ZOOM                20157      /** Support_zoom_and_zoom, wr, valueType:Bool **/
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_DIGITALZOOM         20158      /** Supports_electronic_doubling, wr, valueType:Bool **/
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_LENSLINKAGE         20159      /** Support_gun_ball_linkage, wr, valueType:Bool **/
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_SDCARD              20160      /** Support_TF_cards, wr, valueType:Bool **/
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_RTC                 20161      /** Supports_RTC, wr, valueType:Bool **/
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_FISHEYE             20162      /** Fish_eye_type, wr, valueType:Value **/
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_PIR                 20163      /** Support_PIR, wr, valueType:Bool **/
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_KEYCALL             20164      /** Supportcallbuttons, wr, valueType:Bool **/
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_ALARM_SOUND         20165      /** Supports_audible_alarms, wr, valueType:Bool **/
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_ALARM_WHITELIGHT    20166      /** Support_white_light_alarm, wr, valueType:Bool **/
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_ALARM_REDBLUELIGHT  20167      /** Support_red_and_blue_light_alarms, wr, valueType:Bool **/

/* Can be reported or issued */
#define EDMPSDK_MQTT_ALARM_ENABLED                          20168      /** Alarm_main_switch, rw, valueType:Bool **/
#define EDMPSDK_MQTT_PTZ_SPEED                              20169      /** Pan_tilt_rotation_speed, rw, valueType:Value **/
#define EDMPSDK_MQTT_PTZ_CRUISE                             20172      /** Pan_tilt_cruise_type, rw, valueType:Enum **/
#define EDMPSDK_MQTT_VIDEO_INPUT_0_DETECTAREA_MULTIAREA     20176      /** Detection_area_settings, rw, valueType:String **/
#define EDMPSDK_MQTT_VIDEO_INPUT_0_DETECTAREA_AREATYPE      20177      /** Detection_area_type, rw, valueType:String **/
#define EDMPSDK_MQTT_VIDEO_INPUT_0_DETECTAREA_FIXEDGRID     20178      /** Detection_area_settings_lattice, rw, valueType:String **/

/* Only report, wr */
#define EDMPSDK_MQTT_NETWORK_WIFI_0_STA_SSID                20180      /** Connect_WIFI_name, wr, valueType:String **/
#define EDMPSDK_MQTT_CLOUD_STORAGE_SUPPORT                  20183      /** Support_cloud_storage, wr, valueType:Bool **/

/* Can be reported or issued */
#define EDMPSDK_MQTT_SMARTDETECT_HUMAN_DRWBOX               20184      /** Humanoid_frame_switch, rw, valueType:Bool **/
#define EDMPSDK_MQTT_SYSTEM_LEDENABLE                       20185      /** Indicator_light_switch, rw, valueType:Bool **/
#define EDMPSDK_MQTT_RECORD_RECORDTRIGGERS_CONTINUOUS       20186      /** Time_recording_switch, rw, valueType:Bool **/
#define EDMPSDK_MQTT_RECORD_SCH                             20187      /** Recording_schedule, rw, valueType:String **/
#define EDMPSDK_MQTT_SYSTEM_PRIVATEMODE_ENABLED             20188      /** Privacy_mode_switch, rw, valueType:Bool **/
#define EDMPSDK_MQTT_ALARM_MSGTOAPP_ENABLED                 20189      /** Alarm_push_switch, rw, valueType:Bool **/
#define EDMPSDK_MQTT_ALARM_MSGTOAPP_INTERVAL                20190      /** Alarm_push_interval, rw, valueType:Value **/
#define EDMPSDK_MQTT_ALARM_MSGTOAPP_EVENT                   20191      /** Alarm_push_events, rw, valueType:Enum **/
#define EDMPSDK_MQTT_ALARM_MSGTOAPP_SCH                     20192      /** Alarm_push_schedule, rw, valueType:String **/
#define EDMPSDK_MQTT_VIDEO_INPUT_0_MASKAREA                 20193      /** Privacy_Zone, rw, valueType:String **/
#define EDMPSDK_MQTT_VIDEO_INPUT_0_BRIGHTNESS               20194      /** Camera_brightness, rw, valueType:Value **/
#define EDMPSDK_MQTT_VIDEO_INPUT_0_CONTRAST                 20195      /** Camera_contrast, rw, valueType:Value **/
#define EDMPSDK_MQTT_VIDEO_INPUT_0_SATURATION               20196      /** Camera_saturation, rw, valueType:Value **/
#define EDMPSDK_MQTT_VIDEO_INPUT_0_TONALITY                 20197      /** Camera_color_tone, rw, valueType:Value **/
#define EDMPSDK_MQTT_VIDEO_INPUT_0_SHARPNESS                20198      /** Camera_sharpness, rw, valueType:Value **/
#define EDMPSDK_MQTT_SYSTEM_TIME_DST                        20200      /** Daylight_saving_time, rw, valueType:String **/
#define EDMPSDK_MQTT_SYSTEM_TALKMODE                        20201      /** Intercom_mode, rw, valueType:Enum **/
#define EDMPSDK_MQTT_PTZ_HIDE_ENABLED                       20204      /** Physical_masking, rw, valueType:Bool **/
#define EDMPSDK_MQTT_SYSTEM_ALEXA                           20206      /** Support_Alexa, rw, valueType:Bool **/
#define EDMPSDK_MQTT_AUDIO_OUTPUT_ALARMVOLUME               20207      /** Alarm_volume, rw, valueType:Value **/
#define EDMPSDK_MQTT_ALARM_ALARMSOUND_MODE                  20208      /** Alarm_sound_type, rw, valueType:Enum **/

/* Only report, wr */
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_MAX_SMARTDETECT_DETECTSCH      20209      /** Detect_the_number_of_schedules, wr, valueType:Value **/
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_MAX_RECORD_SCH      20210      /** Number_of_recording_schedules, wr, valueType:Value **/
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_MAX_USER_LIST       20211      /** Maximum_number_of_users, wr, valueType:Value **/
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_MAX_SYSTEM_PRIVATEMODESCH      20212      /** Number_of_privacy_mode_schedules, wr, valueType:Value **/
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_MAX_VIDEO_INPUT_0_MASKAREA     20213      /** Number_of_privacy_zones, wr, valueType:Value **/
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_MAX_ALARM_MSGTOAPP_SCH         20214      /** Number_of_alarm_push_schedules, wr, valueType:Value **/
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_MAX_PTZ_PRESETLIST             20215      /** Number_of_pre-set_pan_tilt_positions, wr, valueType:Value **/

/* Can be reported or issued */
#define EDMPSDK_MQTT_SYSTEM_PRIVATEMODE_SCH                 20219      /** Privacy_Mode_Schedule, rw, valueType:String **/
#define EDMPSDK_MQTT_SYSTEM_AUTOUPGRADE_ENABLED             20227      /** Automatic_upgrade_switch, rw, valueType:Bool **/
#define EDMPSDK_MQTT_SYSTEM_AUTOUPGRADE_AUTOUPGRADETYPE                20228      /** Automatic_upgrade_type, rw, valueType:Value **/
#define EDMPSDK_MQTT_SYSTEM_AUTOUPGRADE_SCH                 20229      /** Automatic_upgrade_schedule, rw, valueType:String **/
#define EDMPSDK_MQTT_SYSTEM_FLICKERENABLED                  20220      /** Anti_flash_switch, rw, valueType:Bool **/

/* Only report, wr */
#define EDMPSDK_MQTT_PRODUCT_CAPABILITY_MAX_SYSTEM_AUTOUPGRADE_SCH     20231      /** Automatically_upgrade_numof_schedule, wr, valueType:Value **/

/* Can be reported or issued */
#define EDMPSDK_MQTT_VIDEO_INPUT_0_VENC_0_RESOLUTION        20232      /** High_resolution_of_the_main_stream, rw, valueType:String **/
#define EDMPSDK_MQTT_VIDEO_INPUT_0_VENC_1_RESOLUTION        20233      /** High_sub_stream_resolution, rw, valueType:String **/


typedef struct EDMPSDKStatDeviceInfo_in {
    char devSoftVer[32];     /** Device_software_version **/
    char devName[32];        /** Device.Name__Machine.model **/
    char devModel[32];       /** Module_model **/
    char devUid[32];         /** Device_UID **/
    char devHardVer[32];     /** Device_hardware_unique_code **/
    char devMagic[32];       /** Device_Magic **/
    char devSerialId[32];    /** Device_ID **/
    char devSecret[64];    /** Device_Secret **/
    char authkey[32];        /** Device_Authkey **/
    char qrcodeurl[128];     /** Device_QrcodeURL **/
    char devMcuVer[32];      /** Manufacturer **/
    char domain[64];           /** domain **/
    char devCode[32];           /** devCode **/
    char devSN[32];          /** SN **/
    char devIMEI[32];        /** IMEI **/
};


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
    char BuildDate[64]; //YYYY.MM.DD.HH.MM.SS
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

class HdmpCloud:public CObject
{
public:
	PATTERN_SINGLETON_DECLARE(HdmpCloud);
    HdmpCloud();
    ~HdmpCloud();
    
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
      
    static   int         OnFindRecFile(void *ctx, uint32_t channel, uint32_t type, uint32_t quality, time_t beginTime, time_t endTime, EDMPSDKRecList_st *recList);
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

    static   int        OnSubExecuteAction(void *ctx, const char *subId, const unsigned int actionId, const char *actionName, const int paramCount, EDMPSDKParamItem_st *params);
    static   int        OnSubSetProperty(void *ctx, const char *subId, const unsigned int propertyId, const char *propertyName, const char *value, const EDMPSDKDataType_en valueType, const int valueSize);
    static   void       OnSubDeviceList(void *ctx, const int index, const char *subId, const char *subPid, const char *subSecret, const char *subAuth, const char *subName, const int subNameLen, const int channel, const int count);
    static   void*      OnSubOTABegin(void *ctx, const char *subId, const char *http_url, const char *https_url, const char *md5, const unsigned int fwSize, const int upgradeType);
    static   void       OnSubOTADownload(void *OTACtx, const char *data, const unsigned int dataSize);
    static   void       OnSubOTADownloadComplet(void *OTACtx, int errCode);


	bool Start();
	bool Stop();
    void OnAlarmTime(uint arg);
    void OnLightLed(uint arg);
    void OnLightLedManCtrl(uint arg);// 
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

    // 
    int MqttReport(const unsigned int key, 
                    const char *keyName, 
                    const EDMPSDKDataType_en valueType, 
                    void *value, 
                    int valueSize);   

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
    struct EDMPSDKStatDeviceInfo_in m_device_info = {0};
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
    CTimer m_lightLedManCtrl;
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
    int                 m_lightTime; // 
    int                 m_baudioAlarmStat;
    int                 m_audioAlarmTime; // 
    int                 m_qrStat;
    int                 m_privateMode;//, mode 0-(), 1- 
    int                 m_ptzspeed;

    MD5_CTX             m_Md5Ctx;
    T_TarHeader         m_pakHead;
    char                m_bleName[64];

    void*               m_conenectStat; //app

    void*               m_mqttHandle; // mqtt
};



#define g_HdmpCloud (*HdmpCloud::instance())



#endif //__HDMPMANAGER_H__
