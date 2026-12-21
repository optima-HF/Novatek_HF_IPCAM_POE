/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: ConfigNet.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __CONFIG_CONFIGNET__
#define __CONFIG_CONFIGNET__

#include "System/Object.h"
#include "System/File.h"
#include "System/Parse.h"
#include "ConfigBase.h"

#include "System/BaseTypedef.h"

// file name of net config
const char * const DEFAULT_HOST_IP             =  "192.168.1.2";
const char * const DEFAULT_SUBMASK             =  "255.255.255.0";
const char * const DEFAULT_GATEWAY             =  "192.168.1.1";
const int DEFAULT_MAXCONN               =  50;
/** DVRIP( DEFAULT_TCP_PORT)  TLS TRUE  ENABLETLS  USEOPENSSL  USEMBDETLSNetCore/FilterHelper FALSE= */
#define TCP_USE_TLS_ENABLE              TRUE
//#define TCP_USE_TLS_ENABLE              FALSE
const int DEFAULT_HTTP_PORT             =  80;
const int DEFAULT_SSL_PORT              =  8443;
const int DEFAULT_TCP_PORT              =  9008;
#define DEFAULT_NET_DVRIP_TCP_PORT      DEFAULT_TCP_PORT

/** TLS / PEM /var  */
#define NET_DVRIP_TLS_SERVER_CERT         "/var/web.crt"
#define NET_DVRIP_TLS_SERVER_KEY          "/var/web.key"
/**  CA  */
#define NET_DVRIP_TLS_CA_BUNDLE           "/var/ca.crt"
/**  TRUE DVRIP  TLSOpenSSL  TLS1.3 AEAD/ECDHE X25519  SSL  RAMFALSE  min TLS1.2 + / */
#define NET_DVRIP_TLS_SERVER_PERFORMANCE_OPT  TRUE

const int DEFAULT_UDP_PORT              =  37778;
const int DEFAULT_RTSP_PORT             =  554;
const int DEFAULT_RTSPS_PORT			=  322;
const int DEFAULT_RTMP_PORT				=  1935;
const int DEFAULT_RTMPS_PORT			=  19350;
#ifdef HSDP2P
const int DEFAULT_MOB_PORT				=  5800;
#else
//SDK,1883
const int DEFAULT_MOB_PORT				=  0;
#endif
const char * const DEFAULT_WJA_HOST_IP		=  "116.77.34.136";
const int DEFAULT_WJA_TCP_PORT              =  15555;

//
#define  NAME_PASSWORD_LEN  64
#define  EMAIL_ADDR_LEN  128
#define  N_MIN_TSECT 2
#define  N_ALARMSERVERKEY 5

#define NEW_DDNS_TYPE_3322        "CN99 DDNS" 
#define NEW_DDNS_TYPE_DAHUA        "Videon DDNS"
#define NEW_DDNS_TYPE_NOIP        "NO-IP DDNS" 
#define NEW_DDNS_DYNDNS            "DynDNS DDNS" 
#define NEW_DDNS_ORAYDNS        "Oray DDNS"
#ifdef CLIENT_TYPE05
#define NEW_DDNS_VISIONDIGI        "CP Plus DDNS - Free"

#else
#define NEW_DDNS_VISIONDIGI        "OWN DDNS"
#endif
#define NEW_DDNS_QingDaoMeiBu       "COOL DDNS"
#define NEW_DDNS_ZK        			"ZK DDNS"           //gong:

#if defined(CLIENT_TYPE10) //
#define NEW_DDNS_BOLIDE        			"BOLIDE DDNS"           //add by linliangqin
#endif

static ENUM_MAP em_net_protocol[] = 
{
    {"TCP", 0},
    {"UDP", 1},
    {"MCAST", 2},
    {NULL,    }
};
//rtsp
static ENUM_MAP em_RtspAuth[]=
{
	{"NONE",0},
	{"Digest",2},
};

//http
static ENUM_MAP em_HttpAuth[]=
{
	{"NONE",0},
	{"Digest",2},
};

enum
{
	DDNS_TYPE_ZK_ID,   //gong:  zkddns
    DDNS_TYPE_ORAY_ID,    
    DDNS_TYPE_3322_ID,
    DDNS_TYPE_DYNDNS_ID ,
	DDNS_TYPE_NOIP_ID,
    DDNS_TYPE_DAHUA_ID ,
	DDNS_TYPE_VISIONDIGI_ID,
	#if defined(CLIENT_TYPE10)
	DDNS_TYPE_Bolide_ID,		//add by linliangqin
	#endif
	DDNS_TYPE_QingDaoMeiBu_ID,
	VALID_DDNS_TYPE_NUM
};

#if defined(_FUN_DDNS_NEW_QingDaoMeiBu)
#define  DDNS_MAX_NUM    VALID_DDNS_TYPE_NUM        //ddns
#else
#define  DDNS_MAX_NUM    VALID_DDNS_TYPE_NUM//(DDNS_TYPE_DYNDNS_ID+1)        //ddns
#endif

enum E_TIMEZONE
{
	TIMEZONE_0, 	//0 (GMT+00:00) Dublin, Edinburgh, London
	TIMEZONE_P1H, 	//1	(GMT+01:00) Amsterdam, Berlin, Rome, Paris
	TIMEZONE_P2H, 	//2	(GMT+02:00) Athens, Jerusalem, Istanbul
	TIMEZONE_P3H, 	//3	(GMT+03:00) Baghdad, Kuwait, Moscow
	TIMEZONE_P3H30M,//4	(GMT+03:30) Tehran
	TIMEZONE_P4H, 	//5	(GMT+04:00) Caucasus standard time
	TIMEZONE_P4H30M,//6	(GMT+04:30) Kabul
	TIMEZONE_P5H, 	//7	(GMT+05:00) Islamabad, Karachi, Tashkent
	TIMEZONE_P5H30M,//8	(GMT+05:30) Madras, Mumbai, New Delhi
	TIMEZONE_P5H45M,//9	(GMT+05:45) Kathmandu
	TIMEZONE_P6H, 	//10	(GMT+06:00) Almaty, Novosibirsk, Dhaka
	TIMEZONE_P6H30M,//11	(GMT+06:30) Yangon
	TIMEZONE_P7H, 	//12	(GMT+07:00) Bangkok, Hanoi, Jakarta
	TIMEZONE_P8H, 	//13	(GMT+08:00) Beijing, Urumqi, Singapore
	TIMEZONE_P9H,	//14	(GMT+09:00) Seoul, Tokyo, Osaka, Sapporo
	TIMEZONE_P9H30M,//15	(GMT+09:30) Adelaide, Darwin
	TIMEZONE_P10H,	//16	(GMT+10:00) Melbourne, Sydney, Canberra
	TIMEZONE_P11H,	//17	(GMT+11:00) Magadan, Solomon Islands
	TIMEZONE_P12H,	//18	(GMT+12:00) Auckland, Wellington
	TIMEZONE_P13H,	//19	(GMT+13:00) Nuku'alofa
	TIMEZONE_N1H,	//20	(GMT-01:00) Cape Verde Islands, Azores
	TIMEZONE_N2H,	//21	(GMT-02:00) Central Atlantic
	TIMEZONE_N3H,	//22	(GMT-03:00) Georgetown, Brasilia
	TIMEZONE_N3H30M,//23	(GMT-03:30) Newfoundland
	TIMEZONE_N4H,	//24	(GMT-04:00) Atlantic Time (Canada)
	TIMEZONE_N5H,	//25	(GMT-05:00) Eastern Time (U.S. and Canada)
	TIMEZONE_N6H,	//26	(GMT-06:00) Central Time (US and Canada)
	TIMEZONE_N7H,	//27	(GMT-07:00) Mountain time (U.S. and Canada)
	TIMEZONE_N8H,	//28	(GMT-08:00) Pacific Time (U.S. and Canada)
	TIMEZONE_N9H,	//29	(GMT-09:00) Alaska
	TIMEZONE_N10H,	//30	(GMT-10:00) Hawaii
	TIMEZONE_N11H,	//31	(GMT-11:00) Midway, Samoa
	TIMEZONE_N12H,	//32	(GMT-12:00) Day line west
	TIMEZONE_NUM
};

static ENUM_MAP emTimezone[] = 
{
	{"CST-00:00", TIMEZONE_0},
	{"CST-01:00", TIMEZONE_P1H},
	{"CST-02:00", TIMEZONE_P2H},
	{"CST-03:00", TIMEZONE_P3H},
	{"CST-03:30", TIMEZONE_P3H30M},
	{"CST-04:00", TIMEZONE_P4H},
	{"CST-04:30", TIMEZONE_P4H30M},
	{"CST-05:00", TIMEZONE_P5H},
	{"CST-05:30", TIMEZONE_P5H30M},
	{"CST-05:45", TIMEZONE_P5H45M},
	{"CST-06:00", TIMEZONE_P6H},
	{"CST-06:30", TIMEZONE_P6H30M},
	{"CST-07:00", TIMEZONE_P7H},
	{"CST-08:00", TIMEZONE_P8H},
	{"CST-09:00", TIMEZONE_P9H},
	{"CST-09:30", TIMEZONE_P9H30M},
	{"CST-10:00", TIMEZONE_P10H},
	{"CST-11:00", TIMEZONE_P11H},
	{"CST-12:00", TIMEZONE_P12H},
	{"CST-13:00", TIMEZONE_P13H},
	{"CST+01:00", TIMEZONE_N1H},
	{"CST+02:00", TIMEZONE_N2H},
	{"CST+03:00", TIMEZONE_N3H},
	{"CST+03:30", TIMEZONE_N3H30M},
	{"CST+04:00", TIMEZONE_N4H},
	{"CST+05:00", TIMEZONE_N5H},
	{"CST+06:00", TIMEZONE_N6H},
	{"CST+07:00", TIMEZONE_N7H},
	{"CST+08:00", TIMEZONE_N8H},
	{"CST+09:00", TIMEZONE_N9H},
	{"CST+10:00", TIMEZONE_N10H},
	{"CST+11:00", TIMEZONE_N11H},
	{"CST+12:00", TIMEZONE_N12H},
	{NULL, }
};

const char * GetDdnsstrByID( int ddns_id );
int GetIDbyDdnss(const char * key);

#if defined(_FUN_DDNS_NEW_QingDaoMeiBu)
//!
int MakeQingDaoMeiBu(char* ServerName);
#endif
//!
typedef struct tagREMOTE_SERVER
{
    //!
    char ServerName[NAME_PASSWORD_LEN];
    //!IP
    IPADDR ip;
    //!
    int Port;
    //!
    char UserName[NAME_PASSWORD_LEN];
    //!
    char Password[NAME_PASSWORD_LEN];    
    //!
    VD_BOOL Anonymity;
}REMOTE_SERVER;

typedef struct tagCONFIG_NET_APP
{
    char HostName[NAME_PASSWORD_LEN]; //!    
    int HttpPort; //!HTTP    
    int TCPPort; //!TCP        
    int SSLPort; //!SSL    
    int UDPPort; //!UDP    
    int MaxConn; //!    

    unsigned char ucMonMode; //! {"TCP","UDP","MCAST",…}  0|1|2    
    unsigned char ucUseTransPlan; //!
    unsigned char ucTransPlan; //! 2 1 01
    unsigned char ucHighSpeedDownload; //!

    int iRes[3];
}CONFIG_NET_APP;

typedef struct tagWJA_SERVER_INFO
{
    char ServerIp[32]; //xxx. xxx. xxx. xxx ()
    int ServerPort;
    unsigned char  ucRes[16]; //
}WJA_SERVER_INFO;

typedef struct tagCONFIG_NET_ETH
{
    char strEthName[16]; 
    //”eth0”; 
    char strMacAddr[32];//xx.xx.xx.xx.xx.xx()
    
    IPADDR HostIP; //!IP    
    IPADDR Submask; //!
    IPADDR Gateway; //!IP
    
    unsigned char  ucTranMedia;   // 01
    unsigned char  ucDefaultEth; //, 1 0
    unsigned char  ucValid;
    // 1 0
    //0DHCP 1DHCP
    //0DHCP 1DHCP
    unsigned char  ucReserve;
    
    unsigned char  ucRes[16]; //

} CONFIG_NET_ETH;

typedef struct tagDNS_IP_LIST
{
    char strPrimaryIp[16]; //xxx. xxx. xxx. xxx ()
    char strSecondIp[16];
    
}DNS_IP_LIST;

typedef struct tagPPPOE_IP_SRV
{
    int iEnable; //0 1 
    char strip[32];
    char strUser[64];
    char strPwd[64];
}PPPOE_IP_SRV;

typedef struct tagIPADDR_SERVER
{
    //! 0 1
    int Enable;

    //!ddnsddnskey;
    int iKey;

    //! 
    REMOTE_SERVER Server;    
}IPADDR_SERVER;

enum image_transfer_policy
{
    IMAGE_TRANSFER_QUAILITY_PRIOR = 0, //
    IMAGE_FLUENCY_PRIOR,               //    
    IMAGE_AUTOADAPT,                   //
};

//
enum recd_download_policy
{
    //
    DOWNLOADING_AT_NORMALSPEED = 0,

    //
    DOWNLOADING_AT_HIGHSPEED,
};

//!
typedef struct tagCONFIG_NET_COMMON
{
    //!
    char HostName[NAME_PASSWORD_LEN];
    //!IP
    IPADDR HostIP;
    //!
    IPADDR Submask;
    //!IP
    IPADDR Gateway;
    //!HTTP
    int HttpPort;
    //!TCP
    int TCPPort;
	//!
	int MobPort;
    //!SSL
    int SSLPort;
    //!UDP
    int UDPPort;
    //!
    int MaxConn;
    //! {"TCP","UDP","MCAST",…}
    int MonMode;
    //!
    int MaxBps;
    //!
    //char TransferPlan[NAME_PASSWORD_LEN];
    int TransferPlan;
    //!
    VD_BOOL bUseTransferPlan;

    //!
    VD_BOOL bUseHSDownLoad;

	VD_BOOL bHttpEnable;
} CONFIG_NET_COMMON;

typedef struct tagCONFIG_NET_IPV6
{
	VD_BOOL NetDHCP;
	int IPNum;
	char LinkAddr[IP6_STR_LEN];
	char GateWay[IP6_STR_LEN];
}CONFIG_NET_IPV6;

//!server
typedef struct tagCONFIG_WJA_SERVER_INFO
{
    //!IP
    IPADDR HostIP;
    //!TCP
    int TCPPort;    
} CONFIG_WJA_SERVER_INFO;

//typedef struct tagNET_DDNS_CONFIG_NEW
//{
//    int     id;
//    BOOL     enable;
//    char     servertype[32];
//    char    serverip[32];
//    int     serverport;
//    char    domainname[260];
//    char    username[32];
//    char    password[32];
//    char    aliasname[32];
//    int     keep_alive;
//}NET_DDNS_CONFIG_NEW;

//!IP
#define MAX_FILTERIP_NUM 64
typedef struct tagCONFIG_NET_IPFILTER
{
     //!
    VD_BOOL Enable;
     //!: /
    int     FilterType;
          //!
    IPADDR BannedList[MAX_FILTERIP_NUM];    
    //!
    IPADDR TrustList[MAX_FILTERIP_NUM];    
}CONFIG_NET_IPFILTER;
//!
typedef struct tagCONFIG_NET_MULTICAST
{
    //!
    VD_BOOL Enable;
    //!
    REMOTE_SERVER Server;    
}CONFIG_NET_MULTICAST;
//!pppoe
typedef struct tagCONFIG_NET_PPPOE
{
    //!
    VD_BOOL Enable;
    //!PPPOE
    REMOTE_SERVER Server;    
}CONFIG_NET_PPPOE;

//!Vserver
typedef struct tagCONFIG_NET_VSERVER
{
	//
	VD_BOOL Enable;
	//
	REMOTE_SERVER Server;
}CONFIG_NET_VSERVER;

//!DDNS
typedef struct tagCONFIG_NET_DDNS
{
    //!
    VD_BOOL Enable;
    //!DDNS
    int DDNSKey;
    //!DDNS
    REMOTE_SERVER Server;
}CONFIG_NET_DDNS;

//add by ilena
typedef struct tagCONFIG_NET_UPNP
{    
    VD_BOOL Enable; //    
    int WebPort;  // web    
    int TCPPort;  // tcp
    int RTSPPort; // rtsp
    int MobPort;  // 
}CONFIG_NET_UPNP;

typedef struct tagCONFIG_NET_HTTPS
{
	VD_BOOL enable; // 
	int port;
	
}CONFIG_NET_HTTPS;

typedef struct tagCONFIG_UPNP
{    
    int Enable; //    
    int WebPort;// web    
    int TCPPort; // tcp    
   int iRervered;
}CONFIG_UPNP;
//end

//!
typedef struct tagCONFIG_NET_ALARMSERVER
{
    //!
    VD_BOOL Enable;
    //!
    int AlarmServerKey;
    //!
    REMOTE_SERVER Server;    
}CONFIG_NET_ALARMSERVER;
//!ftp
typedef struct tagCONFIG_FTP_SERVER {
    //!
    VD_BOOL Enable;             
    //!FTP
    REMOTE_SERVER Server;
    //!IP
    IPADDR SpareIP;
    //!
    char            RemotePathName[VD_MAX_PATH];            
    //!
    int         FileMaxLen; 
    //!
    TIMESECTION  UpLoadPeriod[N_MIN_TSECT];
    VD_BOOL Emergency;//
}CONFIG_FTP_SERVER;
// 00;01;02;03
enum EnFTP{
    EnGeneral = 0,
    EnAlarm,
    EnMotion,
    EnEnCard,
};
typedef union{
    uint l;
    uchar En[4]; 
}FTPMask;
typedef struct tagTSECT_MULTISTATE {
    TIMESECTION Tsect;
   //
    FTPMask StateMask; 
}TSECT_MULTISTATE;
typedef struct tagCONFIG_FTP_APPLICATION {
    //! TSECTState
    TSECT_MULTISTATE  RecordPeriodSet[N_WEEKS][N_MIN_TSECT];
}CONFIG_FTP_APPLICATION;
//!NTP
typedef struct tagCONFIG_NET_NTP
{
    //!
    VD_BOOL Enable;
    //!PPPOE
    REMOTE_SERVER Server;
    //!
    int UpdatePeriod;
    //!
    int TimeZone;
}CONFIG_NET_NTP;

#define  MAX_EMAIL_TITLE_LEN 64
#define  MAX_EMAIL_RECIEVERS  5
//!EMAIL
typedef struct tagCONFIG_NET_EMAIL
{
    //!
    VD_BOOL Enable;
    //!smtp 
    //!ip,
    REMOTE_SERVER Server;
    VD_BOOL bUseSSL;
    //!
    char SendAddr[EMAIL_ADDR_LEN];
    //!
    char Recievers[MAX_EMAIL_RECIEVERS][EMAIL_ADDR_LEN];
    //!
    char Title[MAX_EMAIL_TITLE_LEN];
    //!email
    TIMESECTION Schedule[N_MIN_TSECT];
    uint	dwAccePic;	 	 //
    uint    HealthEnable; //
    uint    Interval;   //
}CONFIG_NET_EMAIL;

//!EMAIL
typedef struct tagCONFIG_EMAIL
{
    //!ip,
    IPADDR_SERVER Server;
    int bUseSSL;

    //!
    char SendAddr[EMAIL_ADDR_LEN];

    //!
    char Recievers[MAX_EMAIL_RECIEVERS][EMAIL_ADDR_LEN];

    //!
    char Title[MAX_EMAIL_TITLE_LEN];

    //!email
    TIMESECTION Schedule;
     uint uiPicturesChs;  //email
     uint uiRes[6];
}CONFIG_EMAIL;

typedef struct tagCONFIG_NTP
{
//!
    IPADDR_SERVER szNtpServer;
//!
    int UpdatePeriod;
//!
    int TimeZone;
}CONFIG_NTP;

//
typedef struct tagCONFIG_NET_SNIFFER
{
    IPADDR        SrcIP;            //
    int    SrcPort;            //
    IPADDR        DestIP;            //
    int    DestPort;        //
} CONFIG_NET_SNIFFER;
//
typedef struct tagServerInfo
{
    char    strUsr[64];    //
    char    strPwd[64];   //
    char    ServerIp[128];
    int     ServerPort;
    int     enable;    //IP0-1
}ServerInfo;

#define SERVER_NUM 1
//
typedef struct tagCONFIG_REG_SERVER
{
    int         enable;
    char         deviceID[32];
    int      iConnectType; //0
    ServerInfo     serverInfo[SERVER_NUM];
}CONFIG_REG_SERVER;

typedef struct
{
   int channel;//!, 0
   ushort device_type;//!, 0—  4 VS300 3 RTSP
   ushort device_port;//
   uint device_ip;//, ip
   uint device_channel;//!
   uint enable;//!
   uint stream_type; //!,0-
   char username[128]; //!
   char password[128]; //!
}CFG_DECODE_T;


typedef struct
{
   uchar ucChannel;        //!, 0
   uchar ucAVEnable;       //0, 1 2  
   uchar ucRemotePtzPreset;//
   uchar ucRemotePtzPresetEnable;//   
   uchar ucUrl[256];       //rtsp,rtsp://ip:port/user=xxx&password=xxx&id=xx&type=xx
   int   iDecodePolicy;    // 	(-2,  -1  0  1  2,	 ) 
   uchar ucConType;/*1 TCP 2 UDP*/
   uchar ucLocalPtz;/**/
   uchar ucRes1[122];/**/
}CFG_DECODE_EX;


typedef struct _RTSP_SET
{
    ushort    usEnable;           // 
    ushort    usListernPort;     //RTSP
    ushort    usUdpStartPort;  //UDP
    ushort    usUdpPortNum;   //UDP

    IPADDR   stMulticastIp;//4 
    ushort    usPort; //2

    ushort usRtspsEnable;
    ushort usRTSPSPort;		// RTSPS

    ushort    usReserve[33];   //
} RTSP_SET;

//zmyadd
#ifdef GB28181

typedef struct _GB_REG_SET
{
	char    serverAddr[32];       // IP
	char    serverID[32];         // ID
	char    port[12];             //
	char    deviceID[32];         //ID
	char    usrname[32];          //
	char    password[32];         //
	int     RegisterKeepTime;     //:
	int     KeepAliveTime;        //:
	int		KeepAliveMax;		  //
	int     SignalModel;         //0:TCP 1:UDP
} GB_REG_SET;

typedef struct _GB_CATALOG_SET	
{
   double Longitude;   //
   double Latitude;    //  
} GB_CATALOG_SET;

typedef struct
{
	int iEnableType;		// 0-1-GB281812-
	char acChannelID[32];	// ID
	char reserve[128];
} GB_CONFIG_PARAM;


typedef struct _GB_28181_ALARM
{
	int		AlarmChannel;		//
	char 	ChannelNos[32];		//24
	int		AlarmLevel;			//1-6
}GB_28181_ALARM;

typedef struct _GB_28181
{
	int 	Enable;				//0-, 1-
	char	SIPServerNo[32];	//SIP24
	char	SIPDomain[128];		//SIP128
	IPADDR	SIPServerIP;		//SIPIP
	int		SIPServerPort;		//SIP0-65535
	char	DeviceNo[32];		//24
	char	RegistPassword[32];	//24
	int		LocalSIPServerPort;	//SIP0-65535
	int		RegisterKeepTime;	//30-3600
	int		HeartWeek;			//10-3600
	int		MaximumOutConnect;	//0-65535
	char	CivilCode[32];		//24
	char	IntervideoID[32];	//24
	GB_28181_ALARM	ChannelInfo[N_SYS_CH];//
	GB_28181_ALARM	AlarmInfo[N_ALM_IN];	//
	GB_28181_ALARM	AudioOutInfo[N_AUDIO_IN];//
} GB_28181;


#endif

//DHCP
typedef struct tagCONFIG_DHCP_CFG
{
    int enable;
    char ifName[32];
}CONFIG_DHCP_CFG;

//onvif rtsp http
typedef struct tagCONFIG_Auth
{
    int     onvifAuth;
    int     rtspAuth;
    int     httpAuth;
    int     reserve[13];  //
}CONFIG_AUTH;

//local, ftp, nas():0x1:schedule, 0x2:motion, 0x4:alarm
typedef struct tagSTORAGE_PATH_CFG
{
    int localPath;
    int ftpPath;
    int nasPath;
}STORAGE_PATH_CFG;

enum p2p_access {
	P2P_NULL = 0,	// 
	P2P_HSD,		// 
	P2P_WORTHCLOUD, // 
	P2P_TUYA,		// 
	P2P_QIPC,		// 360
	P2P_CLOSELI,	// 
	P2P_PPCS,		// 
	P2P_NEWWAY,		// 
	P2P_YSCLOUD,		// 
	P2P_EDMPCLOUD,		// 
	P2P_TUTKCLOUD,		// TUTK
    P2P_HDMPCLOUD,      //  hifocus
};

typedef struct _cloud 
{
	int enable;
	int state;
}CLOUD;

#ifdef DAHUA_PRIVATE
typedef struct _NetDahuaTCPConfig 
{
	int TCPPort;
}NetDahuaTCPConfig;
#endif

#ifdef TUYAP2P
//
typedef struct _CONFIG_TUYA_CLOUD
{
	int		Enable;
	char	UUID[32];
	char	AuthKey[64];
	char	DevPID[32];
	char	ShortURL[32];
	int		RecordingLength;//
	int		AlarmEnable;//
	int		AlarmZoneSwitch;//
	int		OnvifSwitch;//onvif
	int		OnvifPwdInitFlag;//onvif
	int		OnvifIpType;//IP,0-IP,1-IP
}CONFIG_TUYA_CLOUD;
#endif
#ifdef QIPCP2P
//360
typedef struct _CONFIG_QIPC_CLOUD
{
	int		Enable;
	char	ProductKey[32];//PID
	char	DeviceName[32];//UUID
	char	DeviceSecrect[64];//Authkey
	char	DeviceOwner[72];//id
}CONFIG_QIPC_CLOUD;
#endif

#ifdef NEWWAYP2P
typedef struct _CONFIG_NEWWAY_CLOUD
{
	int		Enable;
	int 	EnablePreview;
	char 	DeviceName[32];
	char 	UUID[32];	
	char 	SeverAddr[64];
	char 	SeverInitString[256];
	char 	TimeZoneAbbr[16]; //
	char 	TimeZoneName[64]; //
	char 	TimeZoneText[128]; //
}CONFIG_NEWWAY_CLOUD;
#endif


#ifdef ENC_SUPPORT_CUSTOMTOMSNAP
typedef struct _customsnaptel 
{
	IPADDR	HostIP;		//
	int		TCPPort;	//
}Customsnaptel;
typedef TConfig<Customsnaptel, 1, 4>CConifgCustomSnaptel;
#endif

#if defined(WIFI_QUICKCONNECT) || defined(SIGNALINKS_WIFI)
typedef struct _CONFIG_WIFI_PAIR
{
    int curMode;    // 0:ssid  1brissid
	char ssid[64];
	char passphrase[64];
	char briSsid[64];
	char briPassphrase[64];
    int  enableBridge;//bridge
	char briAPSsid[64];
	char briAPPassphrase[64];
    
}CONFIG_WIFI_PAIR;
#endif

#ifdef SHARPI
typedef struct _CONFIG_SharpI_OTA
{
	int enableUpgrade;	//,		
	int videoTimeout;	//,2 [1,60]
	int reportStatus; // 0  1 
	int	checkLTETimeout; //4g 60s
	int registerCntReboot;	//x
	int downloadUpgradeTimeout;	//,
	int isWriteGBDevSo; //,imei
	int isWriteOSDTitle; //OSD, 
	char recordid[32];
	char lastUpgradeVersion[64]; //	
	char lastUpgradeTime[64]; //
	char resultMsgTisp[128]; //
	char upgradeOTAServer[256];//OTA
}CONFIG_SharpI_OTA;
#endif

#ifdef TIANYING
typedef struct _CONFIG_TianYing
{
	int checkOTAFlag;	//
	int lastVersion; //
	int isSDError;		//SD
}CONFIG_TianYing;
#endif

#ifdef RTMP_CLIENT
typedef struct _CONFIG_RTMP_CLIENT
{
	int enable; //0:   1:
	char rtmpServerUrl[512]; //
}CONFIG_RTMP_CLIENT;
#endif

#if defined(LIBRTMP) || defined(LIBRTMPS)
typedef struct _CONFIG_LIBRTMP
{
	VD_BOOL rtmpEnable; //0:   1:
	VD_BOOL rtmpsEnable; //0:   1:
	VD_INT8 rtmpServerUrl[512]; //
	VD_INT8 rtmpsServerUrl[512]; //
	VD_BOOL rtmpMainStream; //0: 1:
	VD_BOOL rtmpsMainStream; //0: 1:
	VD_BOOL CustomRtmpUrl; // url, urlurl
	VD_BOOL CustomRtmpsUrl; // url, urlurl
}CONFIG_LIBRTMP;
#endif

#ifdef ACCUMSMART
typedef struct _CONFIG_ACCUMSMART_POST_ADDR
{
	int enable; //0:   1:
	char postUrl[512]; //post
}CONFIG_ACCUMSMART_POST_ADDR;
#endif

#ifdef PPCSP2P
typedef struct _CONFIG_PPCS_PASSWORD
{
	char password[32];
}CONFIG_PPCS_PASSWORD;
#endif

#ifdef TUTK
typedef struct _CONFIG_TUTK_PASSWORD
{
	char password[32];
	int isFollowingSystem;
	int language;
	char region[128];
}CONFIG_TUTK_PASSWORD;
#endif


#if defined(JIUANYS) || defined(EDMPCLOUD)
typedef struct _CONFIG_JIUANYS_CONF
{
	char password[128];
    int alarmStat;
	int mainttainFlag; //0:     1:
    int pushApp;//app
    int pushAppType;// bit1motion bit2human 
    char dstCoutry[32];
    int pushDelayTime;//
                    //?
    int lightSensLevel ;//?
    int enableSpotLightalarm;//
    int spotLightalarmTime;//
    int enablePowerLed;//
    int enableAudioAlarm;//
    int audioAlarmDelay;//
    int audoAlarmType;// 0 1
    int audioAlarmVol;//
    int audioTalkVol;//
    int bPromptSounds;//
    int ptzSpeed;//
    int apConnect;//ap
    int humanDetect;//
    int mdAlarmSch[7];
    int pusAlarmSch[7];
    char wifiName[64];
    char pwdName[64];
    TIMESECTION	mdAlarmSchedule[N_WEEKS][N_TSECT];//
    TIMESECTION	pusAlarmSchedule[N_WEEKS][N_TSECT];//
    // // ONVIF 4
    int  onvifNum;  //
    int  onvifEn; // 
    char onvifUser[4][64]; // 
    char onvifPwd[4][64]; // 

    int rtmpEn; // rtmp
    char rtmpUrl[256]; // rtmp
}CONFIG_JIUANYS_CONF;
#endif

#if defined(HDMPCLOUD)
typedef struct _CONFIG_HDMP_CONF
{
	char password[128];
    int alarmStat; // 
	int mainttainFlag; //0:     1:
    int pushApp;//app
    int pushAppType;// bit1motion bit2human 
    char dstCoutry[32];
    int pushDelayTime;//
                    //?
    int lightSensLevel ;//?
    int enableSpotLightalarm;//
    int spotLightalarmTime;//
    int enablePowerLed;//
    int enableAudioAlarm;//
    int audioAlarmDelay;//
    int audoAlarmType;// 0 1
    int audioAlarmVol;//
    int audioTalkVol;//
    int bPromptSounds;//
    int ptzSpeed;//
    int apConnect;//ap
    int humanDetect;//
    int mdAlarmSch[7];
    int pusAlarmSch[7];
    char wifiName[64];
    char pwdName[64];
    TIMESECTION	mdAlarmSchedule[N_WEEKS][N_TSECT];//
    TIMESECTION	pusAlarmSchedule[N_WEEKS][N_TSECT];//

    int res[64];
}CONFIG_HDMP_CONF;
#endif

#ifdef HIFOCUS
typedef struct tagCONFIG_WEB_SOCKET
{
	VD_BOOL bEnable;
}CONFIG_WEB_SOCKET;

typedef struct tagCONFIG_NET_PSUH
{
	VD_BOOL Enable;
	uint Interval;
	char PushUrl[512];
	char reserved[64];
}CONFIG_NET_PUSH;
#endif

#ifdef SUPPORT_SSH
typedef struct tagCONFIG_DEVELOPER_DEBUG
{
	VD_BOOL bSshDebug;

}CONFIG_DEVELOPER_DEBUG;
#endif

#ifdef SUPPORT_SNMP
typedef struct tagCONFIG_NET_SNMP
{
	VD_BOOL bEnable;
	uint SnmpType;
	char ReadCommunity[64];
	char WriteCommunity[64];
	char UserName[64];
	uint SecurityLevel;
	uint AuthenMode;
	char AuthenPwd[64];
	uint EncryptMode;
	char EncryptPwd[64];
	char TrapCmtyName[64];
	char TrapSvrAddress[64];
	uint TrapPort;
	uint SNMPPort;
}CONFIG_NET_SNMP;
#endif

#define  N_FTP_SERVICE   2          //ftp  
typedef TConfig<CONFIG_WJA_SERVER_INFO, 1, 4> CConfigWjaServerInfo;
typedef TConfig<CONFIG_NET_IPV6, 1, 4> CConfigNetIpv6;
typedef TConfig<CONFIG_NET_COMMON, 1, 4> CConfigNetCommon;
typedef TConfig<CONFIG_NET_IPFILTER, 1, 4> CConfigNetIPFilter;
typedef TConfig<CONFIG_NET_MULTICAST, 1, 4> CConfigNetMultiCast;
typedef TConfig<CONFIG_NET_DDNS, DDNS_MAX_NUM, DDNS_MAX_NUM> CConfigNetDDNS;
typedef TConfig<CONFIG_NET_ALARMSERVER, MAX_ALARMSERVER_TYPE, 4> CConfigNetAlarmServer;
typedef TConfig<CONFIG_FTP_SERVER, N_FTP_SERVICE, 4> CConfigFTPServer;
typedef TConfig<CONFIG_FTP_APPLICATION, N_SYS_CH*2, 4> CConfigFTPApplication;
typedef TConfig<CONFIG_NET_NTP, 1, 4> CConfigNetNTP;
typedef TConfig<CONFIG_NET_EMAIL, 1, 4> CConfigNetEmail;
typedef TConfig<CONFIG_NET_SNIFFER, 1, 4> CConfigNetSniffer;
typedef TConfig<CONFIG_REG_SERVER,1,4> CConifgRegServer;
typedef TConfig<CONFIG_DHCP_CFG,2,4> CConfigDHCP;
typedef TConfig<CONFIG_NET_PPPOE,1,4> CConfigPPPoE;//added by wyf on 090929 
//typedef TConfig<NET_DDNS_CONFIG_NEW, DDNS_MAX_NUM, 4> CConfigNetDDNS;
typedef TConfig<CONFIG_AUTH,1,4> CConfigAUTH;//
typedef TConfig<STORAGE_PATH_CFG,2,4> CConfigStoragePath;


typedef TConfig<CONFIG_NET_UPNP, 1, 4> CConfigNetUPNP; //add by nike.xie 2001116
typedef TConfig<RTSP_SET, 1, 4> CConfigNetRtspSet;
typedef TConfig<CLOUD, 1, 4> CConfigNetCloudSet;
typedef TConfig<CONFIG_NET_HTTPS, 1, 4> CConfigNetHttps;

#ifdef SUPPORT_SSH
typedef TConfig<CONFIG_DEVELOPER_DEBUG, 1, 4> CConfigDeveloperDebug;
#endif

#ifdef HIFOCUS
typedef TConfig<CONFIG_WEB_SOCKET, 1, 4> CConfigWebSocket;
typedef TConfig<CONFIG_NET_PUSH, 1, 4> CConfigNetPush;
#endif

#ifdef SUPPORT_SNMP
typedef TConfig<CONFIG_NET_SNMP, 1, 4> CConfigNetSnmp;
#endif

//zmyadd
#ifdef GB28181
typedef TConfig<GB_REG_SET, 1, 4> CConfigGBRegSet;
typedef TConfig<GB_CATALOG_SET, 1, 4> CConifgGBCatalogSet;
typedef TConfig<GB_CONFIG_PARAM, 1, 4> CConifgGBParam;
typedef TConfig<GB_28181, 1, 4> CConifgGB28181;
#endif

#ifdef DAHUA_PRIVATE
typedef TConfig<NetDahuaTCPConfig, 1, 4> CConfigNetDahuaTCP;
#endif

#ifdef TUYAP2P
typedef TConfig<CONFIG_TUYA_CLOUD, 1, 4> CConfigTUYACloud;
#endif
#ifdef QIPCP2P
typedef TConfig<CONFIG_QIPC_CLOUD, 1, 4> CConfigQIPCCloud;
#endif

#ifdef NEWWAYP2P
typedef TConfig<CONFIG_NEWWAY_CLOUD, 1, 4> CConfigNEWWAYCloud;
#endif

#if defined(WIFI_QUICKCONNECT) || defined(SIGNALINKS_WIFI)
typedef TConfig<CONFIG_WIFI_PAIR, 1, 4> CConfigWifiPair;
#endif

#ifdef SHARPI
typedef TConfig<CONFIG_SharpI_OTA, 1, 4> CConfigSharpIOTA;
#endif

#ifdef TIANYING
typedef TConfig<CONFIG_TianYing, 1, 4> CConfigTianYingOTA;
#endif

#ifdef RTMP_CLIENT
typedef TConfig<CONFIG_RTMP_CLIENT, 1, 4> CConfigRTMPClient;
#endif

#if defined(LIBRTMP) || defined(LIBRTMPS)
typedef TConfig<CONFIG_LIBRTMP, 1, 4> CConfigLIBRTMP;
#endif

#ifdef ACCUMSMART
typedef TConfig<CONFIG_ACCUMSMART_POST_ADDR, 1, 4> CConfigAccumSmartPost;
#endif

#ifdef PPCSP2P
typedef TConfig<CONFIG_PPCS_PASSWORD, 1, 4> CConfigPPCSPwd;
#endif

#ifdef TUTK
typedef TConfig<CONFIG_TUTK_PASSWORD, 1, 4> CConfigTUTKPwd;
#endif


#if defined(JIUANYS) || defined(EDMPCLOUD)
typedef TConfig<CONFIG_JIUANYS_CONF, 1, 4> CConfigJiuanYsCfg;
#endif

#if defined(HDMPCLOUD)
typedef TConfig<CONFIG_HDMP_CONF, 1, 4> CConfigHdmpCfg;
#endif


typedef struct XinhuoPidCid
{
    int Cid0;     //CID-1
    int Pid0;     //PID-1
    int iRes1[2]; //1

    int Cid1;     //CID
    int Pid1;     //PID-1
    int iRes2[2]; //2
}TXHPidCid;

#endif //__CONFIG_CONFIGNET__

