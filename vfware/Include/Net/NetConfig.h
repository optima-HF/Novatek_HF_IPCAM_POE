/*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/
/*
 * NetConfig.h - _explain_
 *
 * Copyright (C) 2005 Technologies, All Rights Reserved.
 *
 *
 * _detail_explain_.
 * 
 */
/*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/
#ifndef _NETCONFIG_H
#define _NETCONFIG_H

#include <string>
#include <vector>
#include "Configs/ConfigNet.h"
#include "System/Packet.h"
#include "System/Object.h"
#include "System/File.h"
#include "System/Log.h"
#include "System/BaseTypedef.h"
#include "Configs/ConfigEvents.h"
#include "Configs/ConfigLocation.h"
#include "Configs/ConfigWorksheet.h"

//
// for CONFIG_DIR
//
#ifdef WIN32
#ifndef CONFIG_DIR
#define CONFIG_DIR "Win32/Config"
#endif
#else
#include "config-x.h"
#endif

#ifndef CONFIG_DIR
#define CONFIG_DIR "."
#endif



extern std::string g_strDefaultHostIp;
extern std::string g_strDefaultNetMask;
extern std::string g_strDefaultGateway;
// IP
extern int g_iFirstUseDefaultIp;


#define __MAX_LINE_SIZE 512
/*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/
typedef struct __config_net
{
    uchar     Version[8];                // 8
    char   HostName[16];           // 
    IPDEF  HostIP;                 // IP 
    IPDEF  Submask;                // 
    IPDEF  GateWayIP;              //  IP
    IPDEF  DNSIP;                  // DNS IP

    // 
    IPDEF      AlarmServerIP;          // IP
    ushort AlarmServerPort;        // 
    IPDEF      SMTPServerIP;           // SMTP server IP
    ushort SMTPServerPort;         // SMTP server port
    IPDEF      LogServerIP;            // Log server IP
    ushort LogServerPort;          // Log server port

    // 
    ushort HttpPort;               // HTTP
    ushort HttpsPort;              // HTTPS
    ushort TCPPort;                // TCP 
    ushort        TCPMaxConn;             // TCP 
    ushort SSLPort;                // SSL 
    ushort UDPPort;                // UDP 
    IPDEF      McastIP;                // IP
    ushort McastPort;              // 

    // 
    uchar    MonMode;                //  TCP|UDP|MCAST <--> 0|1|2
    uchar    PlayMode;               //  TCP|UDP|MCAST <--> 0|1|2
    uchar    AlmSvrStat;             //  </>
    

}CONFIG_NET;

typedef struct _config_net_vsp//
{
    ushort Enable;
    ushort CompanyId;
    IPDEF ServerIp;
    ushort ServerPort;
    ushort reserved;
    char UserName[24];
    char PassWords[32];
    char DeviceId[32];
    ushort reserved2[36];
}CONFIG_NET_VSP;


typedef struct _config_dsp_bitrate
{
    uint DspBitRateUp;
    uint Reserved[7];
}CONFIG_DSP_BITRATE;

typedef struct __sniffer_config_net
{
    IPDEF        SnifferSrcIP;            //
    ushort    SnifferSrcPort;            //
    IPDEF        SnifferDestIP;            //
    ushort    SnifferDestPort;        //
} CONFIG_SNIFFER;

#if defined(FUNC_FTP_UPLOAD)
#define    MAX_FTP_USERNAME_LEN    64
#define    MAX_FTP_PASSWORD_LEN    64

typedef struct __MD_ALARM_FTP_Set
{
    struct
    {
        TSECT    m_tSect;
        int        m_MdEn;// 
        int        m_AlarmEn;//
        int        m_GeneralEn;//
        int        m_Rev[4];
    } m_Period[N_MIN_TSECT];
} CONFIG_MD_ALRAM_FTP_SET;

typedef struct __General_Protocol_FTP_set
{
    int             m_isEnable;       //
    IPDEF           m_unHostIP;       //IP
    ushort          m_nHostPort;      //
	char			___rev[2];		//
    char            m_cDirName[VD_MAX_PATH];            //FTP
    char            m_cUserName[MAX_FTP_USERNAME_LEN];    //
    char            m_cPassword[MAX_FTP_PASSWORD_LEN];    //
    int             m_iFileLen;                    //
    int             m_iInterval;                    //
    CONFIG_MD_ALRAM_FTP_SET    m_stMdAlarmSet[N_SYS_CH][N_WEEKS];
    char             m_Rev[128];
} CONFIG_FTP_PROTO_SET;

typedef struct _FTP_SERVER_SET
{
    IPADDR_SERVER   stServer;
    char            cDirName[VD_MAX_PATH];            //FTP 240
    int             iType;                      //0 ftp 1 ftp
    int             iFileLen;                    //               M
    int             iInterval;                    //      //
    char            cRev[128];
}FTP_SERVER_SET;

typedef struct _FTP_APP_TIME_SET
{
    TSECT     stSect[N_WEEKS][N_MIN_TSECT];
    ushort    usCh;           // 
    ushort    usType;        //0 ftp 1 ftp
    ushort    usReserve[24];
} FTP_APP_TIME_SET;

#endif

#if defined(FUNC_WEB_UPLOAD)
#define MAX_URL_LEN                     32
typedef struct __General_Protocol_WEB_set
{
    int     m_iEnable;    // 
    int     m_iPeriod;// 
    IPDEF m_unHostIP; //IP
    ushort m_nHostPort; //
    int     m_iSecs;
    char    m_URLSta[MAX_URL_LEN];
    char    m_URLImg[MAX_URL_LEN];
    char    userName[16];//
    char    password[16];
    char    devId[32];// 
    char    reserved[64];//;
}CONFIG_WEB_PROTO_SET;
#endif

#if defined(USING_PROTOCOL_NTP)
typedef struct __General_Protocol_NTP_set
{
    uchar        isEnable;                    //NTP
    uchar            Reserved;
    unsigned short unHostPort;    //NTP123pc
    char            HostIP[256];                //NTPIP, 
    uint        nUpdateInterval;        //
    int        iTimeZone;                //-12~13,0-25
}CONFIG_NTP_PROTO_SET;
#endif

#define MAX_TRUST_IP     20
typedef struct __trust_ip
{
    int           enable;                    // 1, 0
    IPDEF         ip[MAX_TRUST_IP];
} CONFIG_TRUSTIP;

#define MAX_REMOTE_SERVER     16
//
typedef struct __remote_server 
{
    IPDEF       ip;
    ushort      port;
    uchar       reserved[26];
} REMOTE_SERVER_S;

typedef struct __config_decoder //
{
    REMOTE_SERVER_S server[MAX_REMOTE_SERVER];
}CONFIG_DECODER;


enum EnMonMode
{
    EnMonMode_Tcp=0,
    EnMonMode_Udp,   
    EnMonMode_MultiCast,
    EnMonMode_digital
};

#define IP4_STR_LEN 15

// 
enum EnMonitorModeSet
{
    // 
    EnMonitorModeSet_HighPerformance = 1,
    // 
    EnMonitorModeSet_RealTime,
    // 
    EnMonitorModeSet_Fluency,
    // 
    EnMonitorModeSet_Auto,
};

 // 
typedef struct __config_monitor_t
{
    uint m_iMonitorModeSet; // EnMonitorModeSet
    uint m_iMonPara[15];
}CONFIG_MONITOR_T;


// 4 24:24(version) 02:02
const char * const NET_CFG_VERSION = "2302";

const char * const NET_CFG_HOSTNAME = "WJA-IPC";

const char * const NET_CFG_FNAME                 = CONFIG_DIR"/network";

const char * const NET_CFG_ITEM_VERSION          = "VERSION"; // 2005-7-21 11:04

const char * const NET_CFG_ITEM_HOSTNAME         = "HOSTNAME";
const char * const NET_CFG_ITEM_HOSTIP           = "HOSTIP";
const char * const NET_CFG_ITEM_SUBMASK          = "SUBMASK";
const char * const NET_CFG_ITEM_GATEWAYIP        = "GATEWAYIP";
const char * const NET_CFG_ITEM_DNSIP            = "DNSIP";

const char * const NET_CFG_ITEM_ALARMSERVERIP    = "ALARMSERVERIP";
const char * const NET_CFG_ITEM_ALARMSERVERPORT  = "ALARMSERVERPORT";
const char * const NET_CFG_ITEM_SMTPSERVERIP     = "SMTPSERVERIP";
const char * const NET_CFG_ITEM_SMTPSERVERPORT   = "SMTPSERVERPORT";
const char * const NET_CFG_ITEM_LOGSERVERIP      = "LOGSERVERIP";
const char * const NET_CFG_ITEM_LOGSERVERPORT    = "LOGSERVERPORT";

const char * const NET_CFG_ITEM_HTTPPORT         = "HTTPPORT";
const char * const NET_CFG_ITEM_HTTPSPORT        = "HTTPSPORT";
const char * const NET_CFG_ITEM_TCPPORT          = "TCPPORT";
const char * const NET_CFG_ITEM_TCPMAXCONN       = "TCPMAXCONN";
const char * const NET_CFG_ITEM_SSLPORT          = "SSLPORT";
const char * const NET_CFG_ITEM_UDPPORT          = "UDPPORT";
const char * const NET_CFG_ITEM_MCASTIP          = "MCASTIP";
const char * const NET_CFG_ITEM_MCASTPORT        = "MCASTPORT";

const char * const NET_CFG_ITEM_MONMODE          = "MONMODE";
const char * const NET_CFG_ITEM_PLAYMODE         = "PLAYMODE";
const char * const NET_CFG_ITEM_ALMSVRSTAT       = "ALMSVRSTAT";
const char * const NET_CFG_ITEM_USEDHCP          = "USEDHCP";

typedef struct __sysattr_ex_t
{
     unsigned char iVideoInCaps;     // 
     unsigned char iVideoOutCaps;     //
     unsigned char iAudioInCaps;     // 
     unsigned char iAudioOutCaps;     // 

     unsigned char iAlarmInCaps;     // 
     unsigned char iAlarmOutCaps;    // 
     unsigned char iDiskNum;          //  sdkbyDiskNum
     unsigned char iAetherNetPortNum;// sdkiIsMutiEthIf

     unsigned char iUsbPortNum;          // USB
     unsigned char iDecodeChanNum;     // ()
     unsigned char iComPortNum;      // 
      unsigned char iParallelPortNum;   // 

     unsigned char iSpeechInCaps;     // 
     unsigned char iSpeechOutCaps;     // 
     //unsigned char bRes[2];   // 
     unsigned char ucSupportEx;   // 
                                       //0 1  0 9897
                                       //11 0 9798
     unsigned char ucReslution;   //0 1920*1080 1 1280*1024 2 1280x720 3 1024*768   4 800*600    ucSupportEx  
}SYSATTR_EX_T;

typedef struct _AUTH_USER_
{
  char strUsr[64];
  char strPwd[64];
}AUTH_USER;


void GetSysAttrEx(SYSATTR_EX_T* psys_attr);

typedef  struct _decode_ability_    //
{
    ushort usDecoderNums ;  //

    //  01
    // 0 vs100vs200 1
    // 1 rtsp Client
    //  2 vs300
    // 3 sony rtsp
    // 4rtsp
    // 5 BELL
    // 6 VIVOTECK    
    // 7     
    // 8     
    // 9     
    ushort  usNetMode;

    // 16322
    // 00 CIF01 D110720p, 11 
    int iAbilityMask;

    //  vs100
    // 0dvr1
    uchar ucDecoderType;
    
    uchar   ucModeAblity;//// 0 
    ushort  usMaxChNum;//,
    unsigned int  uiNetMode2;//
    int iRes [2]; //
}DECODE_ABILITY;

typedef  struct _auto_register_ability_    //
{
       ushort usRegServerNums ;  // 1
       ushort  usNetMode;          //
//   01
// 0 
// 1 
    uchar ucSupportDNSIP;//ip0ipxxx.xxx.xxx.xxx1ip
    uchar ucRes[15];//
    //int iRes [4]; //
} AUTO_REGISTER_ABILITY;

//added by wyf on 20100415
typedef  struct _blackwhiteip_ability_    //
{
	unsigned short usMaxBlackNums ;  //
    unsigned short usMaxWhiteNums ;  //
	unsigned long Res[12] ;//
}BLACKWHITEIP_ABILITY;
//end added by wyf on 20100415


//rtsp 
typedef  struct _rtsp_ability_    //
{
	unsigned char ucAbilty;//1rtsp2rtsp
	                                    //3
	unsigned char Res[31] ;//
}RTSP_ABILITY;

//
typedef struct
{
    unsigned long dwFlag;//0“”    1 
    unsigned char ucSupportCardRecord;//01
    unsigned char ucRes1[1];
    unsigned short usPreRecordTime;;//
    unsigned char ucRes2[12];
}RECORD_ABILITY;

typedef struct
{
    unsigned char ucChannelCount;//
    unsigned char ucRes[3];
    unsigned char ucState[128];//012711280: ;1: ;2: 
}RV_RECCTL;  

//end added by wyf on 20100415

//#ifdef FUNCTION_SAVIA_INTELLIGENT
typedef struct _savia_ability_    //
{
    unsigned char ucSaviaNums ;  //savia
    unsigned char ucSurportAl;  //
    unsigned char ucRes[22];   //
} SAVIA_ABILITY;
//#endif


//+
typedef  struct _talk_ability_
{
       uchar ucSurportTalkIn ;
// 1:0
       uchar ucTalkInMask;
//  
//0 g711a 1 pcm8k16b 2 g711u
       uchar ucSurportTalkOut;  //   1:0
       uchar ucTalkOutMask;
//  
 //0 g711a 1 pcm8k16b  2 g711u
} TALK_ABILITY;

//(g711a)
typedef  struct _audio_ability_
{
    uint uiAudio ;  //0~311~32 10
    uint uiAudioMask ;
//  
//0 g711a 1 pcm8k16b  2 g711u
 } AUDIO_IN_ABILITY;

//
typedef  struct _newnetopr_ability_     
{
	unsigned int uiNetOprAbilty;//  0  1  0  1  10
	unsigned int ucRes[3] ;//
}NEW_NET_OPR_ABILITY;

typedef  struct _alarm_support_ability_     
{
//  0  1 
// 0  alarmin  1  2  3  4  5  6
	unsigned int uiAlarmAbilty;
	unsigned int ucRes[3] ;//
}ALARM_SUPPORT_ABILITY;


// add by ilena zhou 2010-07-01
//   
typedef struct _rv_audio_ability_
{
    //0~31~,""AUDIO_IN_ABILITY
    unsigned long uiAudioVolumn ;    
    
    //0,""TALK_ABILITY
    //1,""TALK_ABILITY
    //2MIC
    //3Liner
    unsigned char ucTalk;          

    //12
    unsigned char ucAudioChannel;    
    unsigned char ucRes;

    //()12
    unsigned char ucAudioOutChannel; 
    ulong uAudioCaps; //!, , 0 1
    unsigned long uiRes[13];
}AUDIO_ABILITY;

typedef struct _ABILITY_AlarmLink
{
    /* ,,
    * 0x00000001 - :
    * 0x00000002 - :
    * 0x00000004 - 
    * 0x00000008 - 
    * 0x00000010 - 
    * 0x00000020 - 
    * 0x00000040 - 
    * 0x00000080 - Ftp
    * 0x00000100 - 
    * 0x00000200 - 
    * 0x00000400 - */

    /**/
    uint        dwActionMask;
    uint        reserve[31];
} ABILITY_AlarmLink;

 typedef struct _IVIDEO_ABILITY
{
      int iIVideoMask;
      // 0 BELL2.10 1 HXHT 2 VS300 3 .7 HTTP_VS 8 BELL3.0 
      int iRes[3];
}IVIDEO_ABILITY;

typedef struct _NET_WRIELESS{
      int iWrielessMask;
      //13G0
      int iRes[3];
}NET_WRIELESS;


//
enum SNAP_TYPE
{
    SNAP_TYPE_TRIGGER = 0,
    SNAP_TYPE_TIMER= 1,
    SNAP_TYPE_ALAEM= 2,
};
typedef struct _ABILITY_SNAP
{
    //! 0-, 1-, 2-
    uint type_mask;

    uint uiSnapMaxCount;/**/

    uint uiCountsPerSecond;

    /*!<1s

    0 1s1

    1 1s2

    2 1s3

    3 1s4

    4 1s5

     */

    uint uiMaxSeconds;/*1,120*/
    uint uiMinSeconds; /*1,2*/
    uint uiRes[27];
}ABILITY_SNAP_T;

//
typedef struct  _ENCODE_CAPS_NET
 {
    uint uiMaxEncodePower;  
    //

    ushort usSupportChannel;  
    //-  DSP  
    ushort usChannelSetSync; 
    //- DSP  0-, 1-

    //
    uchar ucVideoStandardMask;
    // 0 PAL 1 NTSC
    uchar ucEncodeModeMask; 
    // 0 VBR1 CBR

    ushort usStreamCap;  
    //
    //
    //1
    //jpg

    uint uiImageSizeMask;   

    // capture_size_t 

    uint uiImageSizeMask_Assi[32];     

    //, 

    //uiImageSizeMask_Assi0CAPTURE_SIZE_D1

    //uiImageSizeMask_Assi1CAPTURE_SIZE_HD1

    uchar ucSupportPolicy;  
    // 0  1 

    uchar ucCompression;//02641svac265,3-264+,4-265+
	unsigned char   ucRebootType; //1HD1CIF
    uchar  ucEncoderDetect;  //
    uchar ucRes[8];   //

 } ENCODE_CAPS_NET;

 //!1024
 typedef struct  _ENCODE_CAPS_NET2
 {
	 //!enum capture_size_t(),
	 //!bit:0 -CHL_2END_T
	 //!bit:1 -CHL_3IRD_T
	 //!bit:2 -CHL_4RTH_T
	 //!bit:3 -CHL_5FTH_T
	 uint ImageSizeMask_Stream[64];
	 uchar rev[768]; //!1008
 }ENCODE_CAPS_NET2;

///
typedef struct tagCAPTURE_STREAM_IMAGE
{
	uint StreamCaps;						 ///< channel_t
	uint CaptureSizeMask[CAPTURE_SIZE_EXT_NR];  ///< 
}CAPTURE_STREAM_IMAGE;


typedef struct  tagALARM_GUARD
{
    int iChannel;

    int iEnable;  // 01

    //
    // or 01
    //0~66
    //, 
    int iGeneral;
}ALARM_GUARD;


enum
{
    MAX_PARTITIONS = 4,
};

typedef struct _NET_DISK_PARTION_INFO_
{
    unsigned char ucUse;         //
    unsigned char ucPartion;    //
    unsigned char ucFSType;

    //

    // 0 WFS  2

    // WFS212

    //  WFS 1ucPartType

    //  ucPartType==0ucPartType==1

    //  

    //  WFS2

    // 1 FAT32

    // 2 EXT3

    unsigned char ucPartType;

    //WFS 0   1

    uint uiTotalSpace; ///< ucSpaceType

    uint uiRemainSpace; ///< ucSpaceType

     unsigned char ucSpaceType;   

    //

    //  47  6 5 4    0 KB1MB2GB3TB

    //  43 2 1 0   0 KB1MB2GB3TB

    unsigned char ucRes[3];//

}NET_DISK_PARTION_INFO;

typedef struct _NET_DISK_INFO_
{
    unsigned char ucDiskNo;          //, 255

    unsigned char ucCurrentUse;     //

    unsigned char ucLocalStorage;  // 0 1

    unsigned char ucDiskType;       

    // 0 sata 1U3 sd45dvd

    unsigned char ucErrorFlag;      //

    unsigned char ucPartMethod;      

    // 

    // 0 0  1

    //    

    //  1  0  1

    //   2  MB  0  1

    //   3  GB  0  1

    //   4  TB 0  1

    unsigned char ucSupportPartionMax;         //

    unsigned char ucSupportFileSystem;      

    //0 WFS 1 FAT32 2 EXT3 

    uint uiTotalSpace; ///< ucSpaceType

    uint uiRemainSpace; ///< ucSpaceType

     unsigned char ucSpaceType;   

    //

    //  47  6 5 4    0 KB1MB2GB3TB

    //  43 2 1 0   0 KB1MB2GB3TB

    unsigned char ucAttr;       //0  1 2 
    unsigned char ucRes[2];

    NET_DISK_PARTION_INFO szPartion[4];

    unsigned char ucRes2[64];

}NET_DISK_INFO;
 

//

typedef struct _NET_CTRL_DISK_INFO_
{
    unsigned char ucDiskNo;         //, 255

    unsigned char ucCtrlType;       

    //0  1 2  3  

    ///4 

    // 5

    unsigned char ucRes[2];  

    /////----------------------

    unsigned char ucFSType;

    // 0 WFS  2

    // WFS212

    //  WFS 1ucPartType

    //  

    //  WFS2

    // 1 FAT32

    // 2 EXT3

    unsigned char ucPartType;         

    //WFS  0   1

    //WFS  12

    unsigned char ucPartNum; //

    unsigned char ucPartMethod;

    // 0 1 KB 2MB 3 GB 4 TB

    unsigned int uiPartSpace[4];  

    // 

    // 50%-50% 2 

    //5050, 0, 0ucPartCtrlType== 2 ucPartNo ==2

    //MB1G200MB-300MB-100MB-400MB

    // 200300100400ucPartCtrlType== 2 ucPartNo ==4

    uint uiRes[6];  

} NET_CTRL_DISK_INFO;


//

typedef struct _NET_CTRL_DISK_PARTION
{
    unsigned char ucDiskNo;          //, 255

    unsigned char ucPartCtrlType;   

    //0 1

    unsigned char ucPartNo;       

    //ucPartCtrlType==01ucPartNo

    unsigned char ucRes;

    unsigned int uiRes[7];       //

} NET_CTRL_DISK_PARTION;



/**
 * \brief 
 */
typedef struct  tagDEV_CHANNEL
{
    unsigned short usTotal;  //
    unsigned short usIndex;  //
}DEV_CHANNEL;
typedef struct  tagDEV_PTZ_CHANNEL
{
	unsigned short usChannel;  // 0  
	unsigned short usIndex;  //1
}DEV_PTZ_CHANNEL;


typedef struct tagQueryLog
{
	uchar ucQueryType;/*0 dh1*/
	uchar ucLogType;/**/
	/* dh
	0 1 2 3 
	4 5 6 7 8 
	*/
	uchar ucRes[2];
	SYSTEM_TIME stStartTime;
	SYSTEM_TIME stEndTime;
	uchar ucRes1[16];
}NET_QUERY_SYSYTEM_LOG;


typedef struct tagNetLogInfo
{
	ushort    usType;                      /**/
	uchar    ucFlag;        //, 0x00 0x01 0x02 
	uchar    ucData;        //
	//uchar    ucRes;
	SYSTEM_TIME stTime;			/*  */
	uchar    ucContext[8]; 		//
	uchar 	 ucRes1[16];
}NET_LOG_INFO;

typedef struct tagNetOprLog
{
	uchar ucOprType;/*0   1  2 */
	uchar ucFullPolicy; // 0 1
	uchar ucRes[2];
	uint uiIfRegLog[LOG_TYPE_NR];/*log*/
	uint uiRes[3];
}NET_OPR_SYSYTEM_LOG;


//! 
typedef struct tagEVENT_HANDLER_NET
{
    uint    dwRecord;                /*!<  */
    int        iRecordLatch;            /*!< 10300 sec */
    uint    dwTour;                    /*!<  */
    uint    dwSnapShot;                /*!<  */
    uint    dwAlarmOut;                /*!<  */
    int        iAOLatch;                /*!< 10300 sec */
    PTZ_LINK PtzLink[16];        /*!<  */

    VD_BOOL    bRecordEn;                /*!<  */
    VD_BOOL    bTourEn;                /*!<  */
    VD_BOOL    bSnapEn;                /*!<  */
    VD_BOOL    bAlarmOutEn;            /*!<  */
    VD_BOOL    bPtzEn;                    /*!<  */
    VD_BOOL    bTip;                    /*!<  */
    VD_BOOL    bMail;                    /*!<  */
    VD_BOOL    bMessage;                /*!<  */
    VD_BOOL    bBeep;                    /*!<  */
    VD_BOOL    bVoice;                    /*!<  */
    VD_BOOL    bFTP;                    /*!< FTP */

    int        iWsName;                /*!<  */
    uint    dwMatrix;                /*!<  */
    VD_BOOL    bMatrixEn;                /*!<  */
    VD_BOOL    bLog;                    /*!< WTN */
    int        iEventLatch;            /*!< s */
    VD_BOOL    bMessagetoNet;            /*!<  */
    uint    dwReserved[7];             /*!<  */
} EVENT_HANDLER_NET;

typedef struct tag_NET_EVENT_HANDLER
{
    int iChannel;
    EVENT_HANDLER_NET stEventHandler;
} NET_EVENT_HANDLER;

#ifdef _SUVA
typedef struct tag_NET_SUVA_EREA
{
    int iChannel;
    NET_CONFIG_SUVA suvaErea;
} NET_SUVA_EREA;
#endif

/////////////////////////////////////////////
typedef struct _ChannelName_
{
    int iChannel;
    char strChannelName[CHANNEL_NAME_SIZE]; 
}CHANNEL_NAME;

typedef struct _MutlineTitle_
{
    int iChannel;
    char strMutlineTitle[MUTLINT_TITLE_SIZE]; 
}MUTILE_TITLE;

//! 

enum ENCODE_TYPE_BY_SUBSTREAM
{
    SUBENCODE_TYPE_NUM0 = 0,
    SUBENCODE_TYPE_NUM1 = 1,
    SUBENCODE_TYPE_NUM2 = 2,
    SUBENCODE_TYPE_NUM3 = 3,
    SUBENCODE_TYPE_NUM = 4,
};


void EVENT_HANDLER_NET_2_EVENT_HANDLER(EVENT_HANDLER_NET& ehn, EVENT_HANDLER& eh);
void EVENT_HANDLER_2_EVENT_HANDLER_NET(EVENT_HANDLER& eh, EVENT_HANDLER_NET& ehn);

#define NET_N_UI_TSECT 6
#define NET_N_WEEKS 7

typedef struct tagNETSECTION
{
    int     enable;             //!
    uchar     startHour;             //!:
    uchar    startMinute;        //!:
    uchar    startSecond;         //!:
    uchar    endHour;             //!:
    uchar    endMinute;         //!:
    uchar    endSecond;         //!:
    uchar   ucReserved[2];    //
}NETSECTION;

typedef struct tagNET_WORKSHEET
{
    int  iChannel;
    int            iName;
    NETSECTION    tsSchedule[NET_N_WEEKS][NET_N_UI_TSECT];    /*!<  */
} NET_WORKSHEET;

typedef struct
{    
    int  iChannel;
    unsigned int uiRowColNum;//1616
    int        iRegion[MD_REGION_ROW];    //
}NET_REGION;

#define RED_ON_REGION_NUM 8 

typedef struct  tagNET_REDON_RECT
{
	unsigned short usChannel;
	unsigned short  usRectNum;  /*!<  */
	// VD_RECT      szRect[RED_ON_REGION_NUM];
	ANALYSE_REGION szRect[RED_ON_REGION_NUM];
	unsigned int uiRes[4];

} NET_REDON_RECT;

typedef struct tagCONFIG_SNAP_NET
{   
    int iChannel;
    /**/
    int Enable;
    
    /*6 1  2  3 4 5 6*/
    int SnapQuality;

    /*!<

    usSnapMode  0 1

                       1 1

                       2 1

    usCounts   

    */

    unsigned short usSnapMode;

    unsigned short usCounts;

    /**/
    int SnapCount;
} CONFIG_SNAP_NET;

//
typedef struct  _TIME_ABILITY
{
   //
   //
   //0 Dst 
   // SNTPudp 123 ntp
   // NTPudp37tcp37
   uchar ucSupTimeAdjust;

   uchar ucRes[11];   //
} TIME_ABILITY;

//
typedef struct _NET_DST_CFG
{
    DST_POINT iDST [2];
    uchar ucEnable;//0,1
    uchar ucRes[3];// 
}NET_DST_CFG;

typedef struct _NET_VIDEO_OUT_OSD_CFG
{
	//0 (
    // 1  (
    //2 
    // 3 
    //4 
    // 5  	 
    //6 	  
    // 7 
    uchar ucOSDShow;
    uchar ucRes[15];//
}NET_VIDEO_OUT_OSD_CFG;


//ftp
typedef struct  _FTP_ABILITY
{
    //
    //0 ftp
    //1 ftp
    uchar ucSupFtp;

    // 
    uchar ucRes[15];
} FTP_ABILITY;

typedef struct _PTZ_RAW_DATA_S
{
    int  iLen;//
    int  iCh;//
    char acData[32];//
}PTZ_RAW_DATA_S;

//! 
typedef struct tagNET_GENERAL
{ 
    /*!< 
    0  1"OverWrite", 0"StopRecord" 
    1 
    2 LCD
    3 TV
    4 VGA
    5 HDMI
    */
    int  iCtrlMask;
     
    /*!<?:[0,?998]?*/ 
    int iLocalNo;
     
    //!() [0, 120]
    unsigned short usScreenSaveTime;
     
    //!() [0, 120]
    unsigned short usAutoLogout;
     
    uchar              ucDateFormat;///*!< :“YYMMDD”, “MMDDYY”, “DDMMYY” */

     uchar              ucDateSprtr;///*!< :“.”, “-”, “/” */

    uchar               ucTimeFmt;///*!< :1:"12";    0: "24" */

    uchar ucRes;
    
    /*  0 PAL 1 NTSC 2 SECAM*/
    uchar ucSupportVideoFmt;
    
    /* 0 PAL 1 NTSC 2 SECAM*/
    uchar ucCurVideoFmt;

    //uchar ucRes1[2];
    uchar ucMenuLayer;// 0 HDMI1 VGA2 TV9897
    uchar ucResolution;//0:1920*1080 , 1:1280*1024 , 2:1024*768 , 3:800*600
 
    /*  

    0English 1 SimpChinese 2 TradChinese 3 “Italian”,
    4 “Spanish”, 5“Japanese”, 6“Russian”, 7“French”, 8“German”
     9 "PORTUGUê"*/

    uint uiSupportLanguage;

     /* 

    0 English1 SimpChinese2 TradChinese3“Italian”,4 “Spanish”, 

    5“Japanese”, 6“Russian”, 7“French”, 8“German”,9"PORTUGUê"
    */
    uint uiCurLanguage;

    uint uiRes[3];//

} NET_GENERAL;
void CONFIG_WORKSHEET_2_NET_WORKSHEET(int channel, CONFIG_WORKSHEET&cw, NET_WORKSHEET& ncw);
void NET_WORKSHEET_2_CONFIG_WORKSHEET(int channel, NET_WORKSHEET& ncw, CONFIG_WORKSHEET&cw);


typedef struct tagCONFIG_AUDIO_FORMAT_NET
{
  uint uiTalkAudioSourceType;    //!< 01mic
  uint uiOutSilence;        ///<  1-- 0--

  uint uiOutLAudioVolumn;   //
  uint uiOutRAudioVolumn;   //
  uint uiLongtimeBeepEnable;    ///

  uint uiReserverd[31];//

}CONFIG_AUDIO_FORMAT_NET;

//
typedef  struct _KBD_ability_    
{
    unsigned char ucAbilty;//
    unsigned char ucSupport;//:0,1,KBDFunc
    unsigned char ucRes[14] ;//
}KBD_ABILITY;

//added by wyf on 20100902
typedef struct 
{
    unsigned int uiMatrixInNum;//1280 
    unsigned int reserve[3];
}TAbbiMatrixXingHuo;

typedef struct _OSD_ZOOM_ability_
{
	//    1122720P21
	uchar ucZoomAbility; 
	uchar ucRes[3];
}OSD_ZOOM_ABILITY;

typedef struct _ABILITY_WATERMARK
{
    //! 
    uint uiChMask;
    uint uiRes[3];/**/
    uchar ucMaxCounts[16];/*!<*/
     
    uchar ucRes[16];/*!<*/ 
}ABILITY_WATERMARK_T;

typedef struct _ABILITY_MUTILETITLE
{
    //osd1
    uint uiMutlineAbility;
    uint uiRes[3];/**/
}ABILITY_MUTILETITLE_T;

typedef struct _ABILITY_OEM_FUN_
{
    //! Oem
    uint uiOemMask; // 1 bitmsk(0)
    uint uiProduct;  // 
    // 	1 	5 TC26   	8 TC35
    
    uint uiRes[3];/**/

}ABILITY_OEM_FUN_T;

typedef struct _MANUAL_SNAP
{
	int Channel; /**/
	int  Count;
	char acTransferNet; /*1 0*/
	char acRes[15];/**/
}MANUAL_SNAP;

typedef struct tagNetFileInfo
{
	uchar ucFileType; /* 0   1  */
	uchar ucSubType; /* 0 1 2 3 124  5 6*/
	uchar ucChannel; /*  */
	uchar ucRes;
	SYSTEM_TIME stStartTime;
	SYSTEM_TIME stEndTime;
	uchar ucFileName[80];/* :_(yyyy-MM-dd-HH-mm-ss)_(yyyy-MM-dd-HH-mm-ss)_____(00 01)_*/  
	uchar ucRes1[16];
}NET_FILEINFO;

//SUVA
#ifdef _SUVA
typedef  struct _suva_ability_   
{
	unsigned char ucAbilty;//1SUVA
	unsigned char Res[31] ;//
}SUVA_ABILITY;
#endif

#ifdef FUN_SUPPORT_COLOR_TYPE
typedef  struct _COLOR_ABILITY_
{
	unsigned short usSupportColorType;//,_ENUM_COLOR_TYPE_
	unsigned char ucSupportSharpness;//
	unsigned char ucSupportLightMode;//
	unsigned char ucSupportFunctionBit;//,0-,,bit01-,bit11-ptz
	unsigned char Res[27] ;//
}COLOR_ABILITY;


typedef  struct _COLOR_TYPE_SHOW_VALUE_
{
    unsigned short usType;
    unsigned char ucBrightness;
    unsigned char ucContrast;
    unsigned char ucSaturation;
    unsigned char ucHue;
    unsigned char ucsharpness;
    unsigned char ucRes[5];
}COLOR_TYPE_SHOW_VALUE;
    
typedef  struct COLOR_TYPE_EX_TABLE_
{
    int  SupportNum;
    COLOR_TYPE_SHOW_VALUE       stShowValue[16];
}COLOR_TYPE_EX_TABLE;

#endif


typedef  struct _sensor_ability_   
{
	unsigned int iMskList;//0 1080P@30fps1:1080P@25fps720P@30fps720P@25fps   
	unsigned int iMskFun; // bit 0    bit1    
	unsigned int Res[2] ;//

}SENSOR_ABILITY;

#endif // _NETCONFIG_H
