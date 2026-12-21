/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: BaseTypedef.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef BASETYPEDEF_H
#define BASETYPEDEF_H

#include "Types.h"

/*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/
extern int g_nAlarmIn;
extern int g_nAlarmOut;
extern int g_nCapture;
extern int g_nPlay;
extern int g_nLogicNum;
// not valid int
const int DEFAULT_NOT_VALID_INT        = -1;
#define  fist_commit 990

typedef union 
{
    uchar    c[4];
    ushort    s[2];
    uint    l;
}IPDEF;

#define IP4_STR_LEN 15
#define IP6_STR_LEN 46

#ifdef WIN32
#else
    #include "DVRDEF.H"
    #ifndef trace
        #define trace printf
    #endif//trace
#endif

#include <time.h>

#ifndef __trip
    #define __trip trace("-W-%d::%s(%d)\n", (int)time(NULL), __FILE__, __LINE__);
#endif
#ifndef __fline
    #define __fline trace("%s(%d)--", __FILE__, __LINE__);
#endif


/*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/

const int INT_NOTVALID = -1;

#define SUCCESS_RET             0
#define FAILURE_RET             -1

/*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/

#if defined(WIN32)
    #ifndef LITTLE_ENDIAN
        #define LITTLE_ENDIAN 1234
        #define BIG_ENDIAN 4321
        #define BYTE_ORDER LITTLE_ENDIAN 
    #endif
#endif

#ifdef LINUX
    #include <endian.h>
#endif

/*  */

#define    DVRIP_VERSION    5

typedef struct dvrip
{
    unsigned char    dvrip_cmd;        /* command   */
    unsigned char    dvrip_r0;        /* reserved */
    unsigned char    dvrip_r1;        /* reserved */
#if BYTE_ORDER == LITTLE_ENDIAN 
    unsigned char    dvrip_hl:4,        /* header length */
                    dvrip_v :4;        /* version */
#endif
#if BYTE_ORDER == BIG_ENDIAN 
    unsigned char    dvrip_v :4,        /* version */
                    dvrip_hl:4;        /* header length */
#endif
    unsigned int    dvrip_extlen;    /* ext data length   */
    unsigned char    dvrip_p[24];    /* inter dvrip.dvrip_p  */
}DVRIP;

#define DVRIP_HEAD_T_SIZE sizeof(DVRIP)

#define ZERO_DVRIP_HEAD_T(X) memset((X), 0, DVRIP_HEAD_T_SIZE);            \
                            (X)->dvrip_hl = DVRIP_HEAD_T_SIZE/4;    \
                            (X)->dvrip_v = DVRIP_VERSION;

//
// 
// 
//
typedef enum __cfg_index_t {
    CFG_GENERAL =  0,    // 
    CFG_COMM           ,    // 
    CFG_NET            ,    // 
    CFG_RECORD         ,    //         /*!< 2.42CFG_NEWRECORD */
    CFG_CAPTURE        ,    //     /*!< 2.42CFG_CURRENTCAPTURE */
    CFG_PTZ            ,    // 
    CFG_DETECT         ,    //     /*!< 2.42CFG_EVENT */ 
    CFG_ALARM          ,    //         /*!< 2.42CFG_EVENT */ 
    CFG_DISPLAY        ,    // 
    CFG_TITLE        = 10,       // 
    CFG_MAIL         = 11,       // 
    CFG_EXCAPTURE    = 12,       // 
    CFG_PPPOE        = 13,       // pppoe
    CFG_DDNS         = 14,       // DDNS
    CFG_SNIFFER      = 15,       // 
    CFG_DSPINFO      = 16,      // 
	
    CFG_NET_NTP 	= 19, 		/*ntp*/
    CFG_NET_UPNP    = 21,
    
	CFG_NET_RTSP 	= 22, 		/*rtsp*/
	CFG_NET_RTMP 	= 23, 		/*rtmp*/

    CFG_FTP          = 37,//17,       //FTP
    CFG_AUTOMAINTAIN = 18,      //
    CFG_DSPBITRATE   = 24,    // DSP
    CFG_MATRIX       = 30,
    CFG_VIDEOCOVER   = 34,    //
    CFG_DHCP         = 35,
    CFG_WEB          = 36,
    CFG_WLANIP       = 39,    //IP
    CFG_DNS          = 40,
    CFG_RECDDOWNLOAD = 42,
    CFG_AUDIOFORMAT  = 43,        //
	CFG_SYSTEMLOG  = 44,		  //

#ifdef FUNC_MUTILINE_TITLE
    CFG_MUTITLE        = 45,   //OSD
#endif 
	CFG_REGION_DETECT  = 46,	//
	CFG_TRIPWIRE_DETECT = 47,	//

	CFG_ONEKEY_DISARM	= 50,	/**/
	CFG_CUSTOM_TITLE = 51,		/*OSD*/

    CFG_DIGI_CHANNEL = 61,
    CFG_IPCONFICT =62,
    CFG_NEWRECORD    = 123,        /*!<  */
    CFG_EVENT        = 124,       //
    CFG_WORKSHEET    = 125,     //
    CFG_COLOR        = 126,     // 
    CFG_CURRENTCAPTURE = 127,  // ,
    CFG_NEWCAPTURE     = 128,  // 
    CFG_CAMERA = 129,
     CFG_WHITEBALANCE = 130,
    CFG_WLAN           = 131,    //wifi config
    CFG_TRANSFER_POLICY  = 133,// 
    CFG_WLANSCAN         = 135, //wifi scanning
    CFG_NEWDDNS        = 140,        //ddns
    CFG_DECODE         = 0x8d, //141, 
    CFG_VSP            = 190,   //
    CFG_CAMIPC         = 200,   //CAMIPC
    CFG_LOCATION       = 201,    /*!<  */
    CFG_GUISET         = 202,    /*!< GUI */
    CFG_RECWORKSHEET   = 203,     /*!<  */
    CFG_PTZALARM       = 204,    /*!<  */
    CFG_NETALARM       = 205,    /*!<  */
    CFG_ALMWORKSHEET   = 206,    /*!<  */
    CFG_MTDWORKSHEET   = 207,    /*!<  */
    CFG_BLDWORKSHEET   = 208,    /*!<  */
    CFG_VLTWORKSHEET   = 209,    /*!<  */
    CFG_PRESETNAME     = 210,    /*!<  */
    CFG_PTZTOUR        = 211,    /*!<  */
    CFG_LOSS           = 212,    /*!<  */
    CFG_BLIND          = 213,   /*!<  */
    CFG_PLAY           = 214,    /*!<  */
    CFG_USER           = 215,    /*!<  */
    CFG_GROUP          = 216,    /*!<  */
    CFG_MONITORTOUR    = 217,    /*!<  */
    CFG_TVADJUST       = 218,    /*!< TV */
    CFG_ATM            = 219,    /*!< ATM */
    CFG_STNOTEXIST     = 220,    /*!<  */
    CFG_STFAILURE      = 221,    /*!<  */
    CFG_STLOWSPACE     = 222,    /*!<  */
    CFG_NETABORT       = 223,    /*!<  */
    CFG_VIDEOWIDGET    = 224,    /*!<  */
    CFG_VIDEOMATRIX    = 225,    /*!<  */
#ifdef FUNCTION_SAVIA_INTELLIGENT  //add langzi 2009-12-17 savia
    CFG_INTELLIGENT    = 226,    /*!<  add langzi 2009-12-10*/ 
    CFG_INTWORKSHEET   = 227,    /*!<  add langzi 2009-12-10*/ 
#endif //end langzi
    CFG_SNAPWORKSHEET = 228,
    CFG_NETALMWORKSHEET =229,
    CFG_NET_COMMON = 230, /**/
    CFG_NET_FTPSERVER =231, /*FTP*/
    CFG_NET_FTPAPPLICATION =232, /*ftp*/
    CFG_NET_IPFILTER =233, /*IP*/
    CFG_NET_MULTICAST =234, /**/
    CFG_NET_PPPOE =235, /*pppoe*/
    CFG_NET_DDNS =236, /*ddns*/
    CFG_NET_ALARMSERVER =237, /**/
    CFG_NET_EMAIL =238, /*email*/
    CFG_NET_SNIFFER =239, /**/
    
    CFG_REG_SERVER = 241,/**/
    CFG_GOOLINK = 242, /*GOOLINK */
    CFG_RECState = 245, /**/

    //
    CFG_NET_PRESET=246,/*  */
    CFG_NET_TOUR=247,/*  */
    CFG_CONFIG_PTZREGRESS=248, /*  */
    CFG_OSD_PARAM = 249, /*OSD*/	

	CFG_RI_WORKSHEET,	/*!<  */
	CFG_TW_WORKSHEET,	/*!<  */

    CFG_AUTO_REGSERVER=300,


#ifdef FUNCTION_SAVIA_INTELLIGENT 
    CFG_INTEL_REDALARM   = 301,    
    CFG_INTEL_REDWORKSHEET   = 302,    
#endif //end langzi
    CFG_DECALM = 303,
    CFG_DecAlmWORKSHEET = 304,


	CFG_PRESET_TITLE = 307,  //


	CFG_MJ_CAMERA,
	CFG_MJ_ADV_CAMERA,
	CFG_MJ_AUTOHOME,
	CFG_MJ_BLIND,
	CFG_MJ_PTZ,
	CFG_SUVA_DETECT,
	CFG_SUVA_WORKSHEET,
	CFG_RRCORD_MULTI_STREAM,

    CFG_COLOR_EX        = 320, /*  */
    CFG_SENSOR = 321,
    CFG_DRC = 322, 

#ifdef ONVIFNEW  
    CFG_ONVIF_SERVER = 324,
#endif

#ifdef _2761_EXCEPTION_CHK_
	CFG_ENCODER_DETECT = 325,
#endif
	CFG_OUT_COlOR_SET = 327,    /*!< TV */
	CFG_WJA_SERVER_INFO = 329,
/*BEGIN:add by longyuanbin 2019-9-24*/
#ifdef ONVIFNEW
		CFG_ONVIF_ANALYTICS = 330,
		CFG_ONVIF_OSDS = 331,
		CFG_ONVIF_AUDIO_DECODE =332,
		CFG_ONVIF_AUDIO_SOURCE = 333,
#endif
/*END:add by longyuanbin */
//and by longyuanbin 20200527
#ifdef FACE_CAPTURE
	CFG_FACE_SET_INFO = 334,
#endif //end longyuanbin
	CFG_CLOUD_SET,
	CFG_FACE_SNAP = 336,    /*!<  */
	CFG_HUMAN_WORKSHEET = 337,
}CFG_INDEX;

//! 
enum product_t {
    /*  */
    DH_DVR_H    =        0,
    /*  */
    DH_DVR_G    =        1,
    /*  */
    DH_DVR_L    =        2,
    /*  */
    DH_DVR_N    =        3,
    /* ATM */
    DH_DVR_ATM    =        4,
    /*  */
    DH_NVS        =        5,
    /* 0404e */
    DH_NVS_E    =        6,
    /*BNVS*/
    DH_NVS_B    =        10,
    /*HNVS*/
    DH_NVS_C    =        11,

    DH_CAM_SDIP    =        50,
    DH_CAM_IPC    =        51,
    DH_HISI_IPC    =        55,

    /*A6*/
    DH_DVR_A6   =       60,

	// 
	VD_DVR      =       100,
	VD_IPC      =       101,
	VD_DVS      =       102,
	VD_DECODER  =       103,
	VD_DOME    =    104,
	
    // 
    WJA_IPC_AI      =       120,

};

#define MAX_FILE_NUM_ONCE        16        //16

typedef enum audio_forat_t
{
    AUDIO_FORMAT_PCM8 = 1,
    AUDIO_FORMAT_G711a = 2,
    AUDIO_FORMAT_AMR = 3,
    AUDIO_FORMAT_G711u = 4,
    AUDIO_FORMAT_G726 = 5,
    AUDIO_FORMAT_IMAADPCM = 6,
    AUDIO_FORMAT_PCM8K = 7,
    AUDIO_FORMAT_PCM16K = 8,
    AUDIO_FORMAT_AACLC16K = 9,
    AUDIO_FORMAT_AACLC44K = 10
}Em_AUDIO_FORMAT;

enum EnDVRCommand
{
    //
    REQ_SYSTEM_CONFIG     = 0x00,
    ACK_REQ_SYSTEM_CONFIG = 0x00,
    SET_SYSTEM_CONFIG     = 0x01,
    ACK_SET_SYSTEM_CONFIG = 0x01,
    REQ_REMOTE_SYSTEM_CONFIG     = 0x02,
    SET_REMOTE_SYSTEM_CONFIG     = 0x03,
    REQ_PROTOL_VERSION     = 0x06, //   p[0]p[1][2][3] =  extlen  
    /*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/
    /*-+-+-+-+-+-+-+-+         AI         -+-+-+-+-+-+-+-+-+-+-+-+-*/
    /*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/
    REQ_SNAP_CONN 	= 0x40,            //
    REQ_SNAP_SWITCH = 0x41,            //
    TRANS_PHOTO     = 0x42,            //
	
    REQ_USER_LOGIN    = 0x0a,
    REQ_UPDATE_LOGIN  = 0x10,            //
    REQ_CHAN_SWTCH    = 0x11,            //
    REQ_CTRL_PANTZ    = 0x12,            //, , 
    REQ_MODE_FOCUS    = 0x13,
    REQ_CTRL_FOCUS    = 0x14,
    REQ_CTRL_ZOOM     = 0x15,
    REQ_CTRL_IMAGE    = 0x16,
    REQ_CTRL_MONSW    = 0x17,            //()
    REQ_CTRL_IRIS     = 0x18,
    REQ_CTRL_PRESET   = 0x19,
    REQ_CTRL_ALARM    = 0x1a,
    REQ_CTRL_LAMP     = 0x1b,
    REQ_CTRL_MENU     = 0x1c,
    REQ_SEND_AUDIO    = 0x1d,            //
    ACK_REQ_AUDIO_DATA= 0x1d,        //
    REQ_MODE_XCHGE    = 0x1e,            //
    REQ_SEND_TXMOD    = 0x1f,            //
    
    REQ_COMM_SEND     = 0x20,            //
    REQ_CTRL_RESET    = 0x21,
    REQ_DISK_PARAM    = 0x22,            //
    REQ_ALARM_INFO    = 0x23,            //
    REQ_SET_DTIME     = 0x24,            //DVR
    REQ_EXT_FUNCTION  = 0x25,

	REQ_CTRL_FACTORY = 0x30,

    REQ_DEVICE_CTRL		= 0x60,              //,
    ACK_DEVICE_CTRL		= 0x60,              //,
    REQ_INFO_PROC		= 0x61,            //, POS
    ACK_INFO_PROC		= 0x61,            //, POS
	REQ_TEST_DEVICE		= 0x62,			  //, 9, 0,1smtp
    ACK_INFO_NORMAL		= 0x64,    //	
	ACK_SEND_MESSAGE	= 0x66,              //,
    REQ_ALARM_STAT		= 0x68,         //
    ACK_ALARM_STAT		= 0x69,         //
    REQ_UPLOAD_PIC_STAT  = 0x6a,         //
    ACK_UPLOAD_PIC_STAT  = 0x6b,         //	

    REQ_USER_FORCEIFRAME = 0x80,    //I-FRAME
    ACK_USER_FORCEIFRAME = 0x80,    
    REQ_USER_SETNETRATE  = 0x81,    //
    ACK_USER_SETNETRATE  = 0x81,   
	REQ_DEVICE_QUERY	= 0x82, 		//
	ACK_DEVICE_QUERY	= 0x82, 		//
    REQ_SYSTEM_OPTQUERY  = 0x83,    //
    ACK_SYSTEM_OPTQUERY  = 0x83,    //
	
    REQ_NET_KEYBOARD_CTRL = 0x98,   /*!<  */
    REQ_BOARD_CTRL        = 0x99,            //

    REQ_STAT_QUERY    = 0xa1,            //a1 
    REQ_LOGS_PARAM    = 0xa2,            //
    REQ_CONF_PARAM    = 0xa3,            //
    REQ_INFO_SYSTM    = 0xa4,            //
    REQ_RECD_QUERY    = 0xa5,            //
    REQ_USER_PARAM    = 0xa6,            //
    REQ_FILE_ALARM    = 0xa7,            //
    REQ_CHAN_TITLE    = 0xa8,            //
    REQ_CTRL_SWTCH    = 0xa9,            //

    //
    ACK_USER_LOGIN    = 0xb0,            //
    ACK_STAT_QUERY    = 0xb1,            //
    ACK_LOGS_PARAM    = 0xb2,
    ACK_CONF_PARAM    = 0xb3,            //
    ACK_INFO_SYSTM    = 0xb4,            //
    ACK_USER_PARAM    = 0xb5,            //
    ACK_FILE_RECRD    = 0xb6,
    ACK_FILE_ALARM    = 0xb7,            //
    ACK_CHAN_TITLE    = 0xb8,            //
    ACK_FONT_UPDAT    = 0xb9,            //
    ACK_BIOS_UPDAT    = 0xba,
    ACK_RECD_PLAY     = 0xbb,            //
    ACK_CHAN_MONIT    = 0xbc,            //
    ACK_SOCK_TEST     = 0xbd,            //
    ACK_CTRL_SWTCH    = 0xbe,            //
    ACK_CTRL_ROBED    = 0xbf,            //

    REQ_AUDIO_DATA    = 0xc0,            //
	ACK_SEND_AUDIO	  = 0xc0,			 //

    REQ_CONF_UPDAT    = 0xc1,            //
    REQ_RECD_PLAY     = 0xc2,            //
    REQ_PLAY_ALERT    = 0xc3,            //
    REQ_USER_UPDAT    = 0xc4,            //
    REQ_CTRL_RECRD    = 0xc5,            //
    REQ_CHAN_UPDAT    = 0xc6,            //
    REQ_BIOS_UPDAT    = 0xc7,            //BIOS
    REQ_FONT_UPDAT    = 0xc8,            //
    REQ_PLAY_STOP     = 0xc9,            //
    REQ_CTRL_PLAY     = 0xca,            //
    REQ_RECD_DOWN     = 0xcb,            //
    REQ_PLAY_PAUSE    = 0xcc,            //
    REQ_PROT_TITLE    = 0xcd,            //
    REQ_CHAN_COLOR    = 0xcf,            //
	ACK_CHAN_COLOR	  = 0xcf,			 //

    REQ_MODIFY_MAC	= 0xd0,            //Mac
    ACK_MODIFY_MAC	= 0xd0,            //Mac
    REQ_AUTO_REGISTER = 0xd1,
    ACK_AUTO_REGISTER = 0xd1,    

    ACK_SEND_TXMOD    = 0xe0,            //
    ACK_DISK_PARAM    = 0xe1,            //
    ACK_FILE_PARAM    = 0xe2,            //
    ACK_STAT_ALARM    = 0xe3,            //
    ACK_PROT_TITLE    = 0xe4,            //
    ACK_USER_UPDAT    = 0xe5,
    ACK_MANUL_SNAP    = 0xe6,    
    ACK_ERROR_RET     = 0xee,            // 
    
    ACK_USER_STATE    = 0xf0,            //
    REQ_SUB_CONN      = 0Xf1,                //
    ACK_CHAN_MONIT_EX = 0xf2,//    
    //added by wyf on 091123
    REQ_CONF_EXPORT = 0xf8,            // 
    ACK_CONF_EXPORT = 0xf6,            //
    REQ_CONF_IMPORT = 0xf5,            //
    ACK_CONF_IMPORT = 0xfb,            //
    //end added by wyf on 091123
    REQ_TEST_ONLY    = 0xfe,            //
    /*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/
    /*-+-+-+-+-+-+-+-+         DVR         +-+-+-+-+-+-+-+-+-+-+-+-*/
    /*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/
    SIMULATE_FILE_DOWNLOAD,            // DVR

    /*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/
    /*-+-+-+-+-+-+-+-+                  -+-+-+-+-+-+-+-+-+-+-+-+-*/
    /*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/
    INTERNAL_DEFAULT_OPERATION    = 0xff01,    // 
    INTERNAL_RECORD_DOWNLOAD            ,    // &
    INTERNAL_CONNECTION_BROKEN            ,    // 
    INTERNAL_SYSTEM_END_TASK            ,    //
    /*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/
};
#define TxStEnd -100
#define C_MAX_TCP_CONN_NUM 51
/* */
enum    EnOpStatus
{
    OpStBegin =  101,
    OpStBeginDataSafe,
    /*  */
    OpStEndDataSafe,
    /*  */
    OpStCheckValid,
    /*  */
    OpStEnd = -1,
};

enum TLV_CMD
{
    REQ_NET_COMMON_CONFIG = 0x02,
    SET_NET_COMMON_CONFIG = 0x03,
    REQ_NET_APP_CONFIG =  0x04,
    SET_NET_APP_CONFIG  = 0x05,
    REQ_DEVALARM_CONFIG  = 0x06,
    SET_DEVALARM_CONFIG  = 0x07,
    REQ_DEVCHANNEL_CONFIG  = 0x08,
    SET_DEVCHANNEL_CONFIG  = 0x09,
    REQ_PTZCHANNEL_CONFIG  = 0x70,
    SET_PTZCHANNEL_CONFIG  = 0x71,
};

typedef enum _enm_error_type_t
{
    ENM_SUCESS=0,//
    Error_PasswdNotValid = 1, // 
    Error_AccountNotValid=2,// 
    Error_AccountLogined = 3,//
    Error_AccountLocked,//
    Error_AccountInBlackList,//
    Error_IDInValid,//ID 
}ENM_ERROR_TYPE;

typedef enum _tlv_msg_type_t
{
    // 
    DEV_CHANNAL_TYPE = 0, /**/
	DEV_SYSTEM_INFO_DEV_TYPE = 1, /* 2010-05-20 ,web201
											web*/
    // 
    DEV_SYSTEM_INFO_GENERAL = 10,        /*  */
    DEV_SYSTEM_INFO_DEV_ATTR,            /*  */
    DEV_SYSTEM_INFO_DISK_DRIVER,        /*  */
    DEV_SYSTEM_INFO_FILE_SYSTEM,        /*  */
    DEV_SYSTEM_INFO_VIDEO_ATTR,            /*  */
    DEV_SYSTEM_INFO_CHARACTER_SET,        /*  */
    DEV_SYSTEM_INFO_OPTICS_STORAGE,        /*  */
    DEV_SYSTEM_INFO_DEV_ID,                /* (ID) */
    DEV_SYSTEM_INFO_DEV_VER,            /*  */
    DEV_SYSTEM_INFO_TALK_ATTR,    /*  */

    //DEV_SYSTEM_INFO_DEV_TYPE= 20,        /*  */
    DEV_SYSTEM_INFO_PLATFORM=21,        /* () */
    DEV_SYSTEM_INFO_SD_CARD,        /* SD */
    DEV_SYSTEM_INFO_MOTIONDETECT,    /*  */
    DEV_SYSTEM_INFO_VIDEOBLIND,    /*  */
    DEV_SYSTEM_INFO_CAMERA,        /*  */
    DEV_SYSTEM_INFO_WATERMARK ,        /*  */
    DEV_SYSTEM_INFO_WIRELESS,        /* Wireless */
    DEV_SYSTEM_INFO_Language,        /*  */
    DEV_SYSTEM_INFO_PICTURE,    /*  */

    DEV_SYSTEM_INFO_DEV_ALL = 30,        /*  */
    DEV_SYSTEM_INFO_INFRARED,        /*  */
    DEV_SYSTEM_INFO_NEWLOGTYPE,    /*  */
    DEV_SYSTEM_INFO_OEM_INFO,        /* OEM */
    DEV_SYSTEM_INFO_NET_STATE,        /*  */
    DEV_SYSTEM_INFO_DEV_SNAP,        /*  */
    DEV_SYSTEM_INFO_VIDEO_CAPTURE,    /*  */
    DEV_SYSTEM_INFO_SAVIA_COUNT,        /* SAVIA*/
    DEV_SYSTEM_INFO_USER_AUTH = 39, /**/

    DEV_SYSTEM_INFO_DSPCAP=40,            /**/
    DEV_SYSTEM_INFO_VIDEO_MATRIX,    /**/
    DEV_SYSTEM_INFO_DSP_MASK = 42,

    DEV_SYSTEM_INFO_DISPLAY_SPLIT = 43,/**/
    DEV_SYSTEM_INFO_DISPLAY_TOUR = 44,/**/

    DEV_SYSTEM_INFO_SPLIT_MODE = 45,
    DEV_SYSTEM_INFO_SPLIT_COMBINE = 46,
    DEV_SYSTEM_INFO_TOUR_CFG = 47,

    DEV_SYSTEM_INFO_VIDEOUT_CFG = 48,    //!
    DEV_SYSTEM_CUR_TIME=49,//

    DEV_SYSTEM_INFO_DISKINFO =50,    //

    DEV_SYSTEM_CTRL_DISKINFO =51,    //

    DEV_SYSTEM_CTRL_DISKPARTION=52,   //
    DEV_SYSTEM_DST_TIME = 53,         //
    DEV_SYSTEM_VIDEO_OUT_OSD_CFG =54, //OSD
    DEV_SYSTEM_RECCTL_CFG =55,    //
    DEV_SYSTEM_CHANNAME_CFG =56,  //
    DEV_SYSTEM_AUDIO_CFG =57,//
    DEV_SYSTEM_QUERYLOG =59,/**/
    DEV_SYSTEM_OPRLOG=60,/**/
    DEV_SYSTEM_QUERY_REC_PIC=61,/* */
    // 
    DEV_ABILITY_DECODER = 100,//
    DEV_ABILITY_SAVIA,//
    DEV_ABILITY_AUDIO_IN,//()
    DEV_ABILITY_TALK,//+
    DEV_ABILITY_WIRELESS,//WFI
    DEV_ABILITY_3G,//3G
    DEV_ABILITY_INFRARED,//
    DEV_ABILITY_AUTO_REGISTER=107,//
    DEV_ABILITY_PTZ_TOUR=108,//
    DEV_ABILITY_SPLIT_TYPE = 109, //4
    //DEV_ ABILITY_SPLIT_TYPEDEV_ SYSTEM_INFO_SPLIT_COMBINE1
    DEV_ABILITY_SPLIT_COMBINE = 110,
    //

    //
    DEV_ABILITY_SNAP=111,

    //!
    DEV_ABILITY_AlarmLink=112,
    //
    DEV_ABILITY_IVIDEO = 113,
    DEV_ABILITY_ENCODE = 114,//
    DEV_ABILITY_DEV_TIME = 115,//ntp
    DEV_ABILITY_NET_FTP =116,//ftp
    //added by wyf on 20100415
    DEV_ABILITY_DEV_BLACKWHITEIP = 117,
    //end added by wyf on 20100415
    DEV_ABILITY_DEV_RTSP = 118,//rtsp 
    DEV_ABILITY_DEV_AUDIO = 119,//
    DEV_ABILITY_DEV_RECORD = 120,//
    DEV_ABILITY_KBD = 121,//
    DEV_ABILITY_DEV_MATRIX = 123, //
	DEV_ABILITY_OSD_ZOOM = 124,//OSD
	DEV_ABILITY_OSD_WATERMARK = 125,//
    DEV_ABILITY_CAMERA = 129, //
    DEV_ABILITY_NEW_NET_OPR = 130,//
    DEV_ABILITY_ENCODE2 = 131,//2
    DEV_ABILITY_OEM_FUN = 132, //OEM	
    DEV_ABILITY_OSD_MULINE = 135,//OSD
    DEV_ABILITY_SUPPORT_ALARM = 136,//
  
    DEV_SYSTEM_INFO_SUPERUSER_AUTH = 150, 	

    // 
    DEV_CONFIG_TYPE_NET       = 200,            /**/
    DEV_CONFIG_TYPE_MAIL      = 201,            /**/
    DEV_CONFIG_TYPE_PPPOE     = 202,            /*PPPoE*/
    DEV_CONFIG_TYPE_DDNS      = 203,            /*DDNS*/
    DEV_CONFIG_TYPE_SNIFFER   = 204,        /**/
    DEV_CONFIG_TYPE_FTP       = 205,            /*FTP*/
    DEV_CONFIG_TYPE_NTP       = 206,            /*NTP*/
    DEV_CONFIG_TYPE_LIMIT_BR  = 207,        /**/
    DEV_CONFIG_TYPE_UPNP      = 208,
    DEV_CONFIG_TYPE_BLACKWHITE = 209,

    DEV_CONFIG_TYPE_DHCP = 210,      /*DHCP*/
    DEV_CONFIG_TYPE_WEB_URL ,        /*web*/
    DEV_CONFIG_TYPE_FTP_PRO,         /*FTP*/

    DEV_CONFIG_TYPE_ETHERNET,        /**/
    DEV_CONFIG_TYPE_DNS,            /*DNS*/
    DEV_CONFIG_TYPE_WIRELESS_ADDR,    //,
    DEV_CONFIG_TYPE_WLAN_DEVICE,        //
    DEV_CONFIG_TYPE_MULTI_DDNS,        //DDNS
    DEV_CFG_TYPE_DECODE,
    DEV_CONFIG_TYPE_INTERVIDEO,        //

    DEV_CONFIG_TYPE_WLAN = 220,                //
    DEV_CONFIG_TYPE_AUTO_REGISTER,    // 
    DEV_CONFIG_TYPE_MAC= 222,   //MAC
    DEV_CFG_TYPE_DECODE_EX=224,   //
    DEV_CFG_TYPE_NET_FTP_SERVER = 225, //ftp
    DEV_CFG_TYPE_NET_FTP_APP_TIME =226, // ftp
    DEV_CFG_TYPE_NET_RTSP = 227, //rtsp
    DEV_CFG_TYPE_NET_LOCAL_CH_CFG =228, // 
    DEV_CFG_TYPE_NET_REMOTE_CH_CFG =229,// 
    DEV_CONFIG_TYPE_AUTOREG_EX=230, 
    DEV_CONFIG_CAMERA=231, //2762
    DEV_CONFIG_CAMERA_EXT=232, //2762
    DEV_CONFIG_PTZ = 233,
    DEV_CONFIG_PTZ_PROT = 234, //    
    DEV_CONFIG_LT_MOBILE = 235, //
//zmyadd
#ifdef GB28181
	DEV_CFG_TYPE_NET_GB_REGISTER = 236,	//GB28181 
	DEV_CFG_TYPE_NET_GB_CATALOG =237,	//GB28181 ()
	DEV_CFG_TYPE_NET_GB_PARAM =239,		//GB28181 
#endif
	DEV_CFG_TYPE_NET_RTMP = 240, //librtmp
	
    DEV_CONFIG_RECOVERY = 290, //

    // 
    DEV_ALARM_ALARMIN_TYPE = 300, //
    DEV_ALARM_NETIN_TYP = 301,//
    DEV_ALARM_MOTION_TYPE = 302,
    DEV_ALARM_LOSS_TYPE = 303,
    DEV_ALARM_BLIND_TYPE = 304,

    DEV_ALARM_NODISK_TYPE = 305,
    DEV_ALARM_DISKERROR_TYPE = 306,
    DEV_ALARM_DISKFULL_TYPE = 307,

    DEV_ALARM_NETBROKEN_TYPE = 308,
    DEV_ALARM_DECODE_TYPE    = 309,
    DEV_ALARM_WIRELESS_TYPE  = 310,
    DEV_ALARM_SAVIA_TYPE     = 311,
    DEV_ALARM_IPCONFICT_TYPE = 312,//ip
    DEV_ALARM_INT_REDON_TYPE = 313,//
    DEV_ALARM_NET_ALARMIN    = 314,
    
    ALARM_ENABLE_TYPE        = 350,     //
    ALARM_WORKSTREET_TYPE    = 351, //
    ALARM_EVENT_TYPE         = 352,         //
    ALARM_MOTION_REGION_TYPE = 353, //
    ALARM_REDON_REGION_TYPE = 354, //
	
    // 
    DEV_CHANNEL_ENCODE_TYPE = 400, //
    DEV_CONFIG_TYPE_RECORD,            /**/
    DEV_CONFIG_TYPE_SNAP = 402,//    
    DEV_CHANNEL_SVAC_TYPE = 403,//SVAC

    ENCODE_CHANNEL_NAME_TYPE = 410, //
    ENCODE_MAIN_STREAM_TYPE, //
    ENCODE_SUB_STREAM_TYPE,  //
    ENCODE_SNAP_STREAM_TYPE, //
    ENCODE_COVER_TYPE,     //
    ENCODE_COLOR_TYPE,    //
    ENCODE_TIMEOSD_TYPE,   //OSD
    ENCODE_TITLEOSD_TYPE = 418,   //OSD
    ENCODE_OSD_SIZE = 419,//by ilena OSD
	ENCODE_SVAC_FOCUS_AREA_TYPE = 420,//SVAC
	ENCODE_OSD_WATERMARK = 421,

    DEV_MANUAL_SNAP = 422,//
    ENCODE_COLOR_TYPE_EX = 423,    //
    ENCODE_COLOR_TYPE_EX_TABLE = 424,    // 
    ENCODE_CHANNEL_MUTILE_TITLE = 425, //OSD
    
    // 
    DEV_PTZ_PRESET_TYPE = 500, //
    DEV_PTZ_TOUR_TYPE =501,//
    DEV_CONFIG_TYPE_SERIAL_COMM,    /**/

    PTZ_QUERY_PRESET_TYPE =510, //
	PTZ_QUERY_TOUR_TYPE,//
    PTZ_ADD_PRESET_TYPE, //
    PTZ_CLEAR_PRESET_TYPE, //
    PTZ_ADD_TOUR_PRESET_TYPE, //

    PTZ_CLEAR_TOUR_PRESET_TYPE, //
    PTZ_CLEAR_TOUR_TYPE = 516, //


    VIDEOUT_CFG_TV = 517, //!tv
    PTZ_RAW_DATA  = 518,//
    DEV_CONFIG_TYPE_KBD_TYPE  = 519,//

    
    //
    INTERVIDEO_TYPE_ZXBELL =550 ,  // BELL  
    INTERVIDEO_TYPE_MEGA =551 ,  //
    INTERVIDEO_TYPE_VS300 = 552,//VS300
    INTERVIDEO_TYPE_SHENYAN = 553,//
    INTERVIDEO_TYPE_KOTI = 554,//KOTI
    INTERVIDEO_TYPE_BJUN =555 ,  // 
	INTERVIDEO_TYPE_GAYS =556 ,  //
	INTERVIDEO_TYPE_HTTP =557 ,  //http
	INTERVIDEO_TYPE_VISS30 =558 , 

	INTERVIDEO_TYPE_BLUESTAR =559 ,  //bluestar
	INTERVIDEO_TYPE_HAOWEI = 560,   // 
	INTERVIDEO_TYPE_SHSS = 562,   //
	//
	CAMERA_WHITEBALANCE_TYPE = 600,
	
	//
	MJ_CAMERA_TYPE = 601,
	MJ_CAMERA_ADVANCE_TYPE = 602,  //
	MJ_CAMERA_AUTOHOME_TYPE = 603,
	MJ_CAMERA_BLIND_TYPE = 604,
	MJ_CAMERA_POSTION_TYPE = 605,
	MJ_CAMERA_PTZ_TYPE = 606,
	CAMERA_RESOLUTION_TYPE = 607,
	CAMERA_DRC_TYPE = 608,	
	CAMERA_SUPPER_CONFIG_TYPE =609,
	CAMERA_BADPIXEL_DETECT = 610 ,
	
	KOTI_FLOOR_TYPE =650,/*  */
	KOTI_ROOM_TYPE =651,/*  */
	KOTI_IP_CAM_NAME_TYPE =652,/*  */
	KOTI_APARTMENT_CFG_TYPE =653,/*  */
	KOTI_ALARM_AREA_TYPE =654,/*  */
	KOTI_MOBILE_NUM_TYPE =655,/*  */
	KOTI_SYSINFO_TYPE =656,/*  */
	KOTI_ALARM_TIME_TYPE =657,/*  */
	KOTI_PASSWORD_TYPE = 658,/*  */
	KOTI_RTSP_CONG_TYPE = 659,/*  */
  
	DEV_CONIFG_CARD_RECORD =660,	/**/

	ENCODE_3IRD_STREAM_TYPE = 680,  //-CHL_3IRD_T
	ENCODE_4RTH_STREAM_TYPE = 618, //-CHL_4RTH_T
	ENCODE_5FTH_STREAM_TYPE = 682,
	
    MINGJING_CONFIG_TYPE = 690, //
    DEV_CONFIG_TYPE_WRIELESS = 691,  //
    SUVA_CONFIG_TYPE = 700,         //
	SUVA_AREA_CONFIG_TYPE = 701,    //
    DEV_ABILITY_SUVA = 702 ,         //   
    DEV_ABILITY_SUPPORT_COLOR_TYPE = 703,          //
    DEV_ABILITY_SUPPORT_SENSOR_TYPE = 704,   //sensor   
    DEV_ABILITY_SUPPORT_EXSTREAM_TYPE = 705, //
    DEV_EXSTREAM_CFG = 706,                  //
    DEV_ENCODER_DETECT_CFG = 707,       

	DEV_GOOLINK_TYPE = 716,
	DEV_WJA_SERVER_INFO = 717,  //p2pip & port
//  750  NVR   
    NVR_IPC_LOGIN_TYPE = 750,  //     
    
}ENM_MSG_TYPE;

#endif // BASETYPEDEF_H

