/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: WifiQuickConnect.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __WIFIQUICKCONNECT_H__
#define __WIFIQUICKCONNECT_H__


#include "MultiTask/Thread.h"
#include "System/Object.h"
#include <netinet/in.h>
#include <arpa/inet.h>
#include <vector>
#include "ez_libs/ezutil/str_opr.h"
#include "Configs/ConfigManager.h"

#ifdef WIFI_QUICKCONNECT
#include "Functions/WifiManageTool.h"

//#define WIFI_SET_IPC_ENC_DEBUG	//NVRIPC,

#define USB_PRAVITE_SCAN
//#define USB_WPS_PAIR

//#define WSM_MAX_NUM_LINK_STA 14//Lmac support station number is 8;

#define MAC_FILTER_NUM 8  //

#define MAC2STR(a) (a)[0],(a)[1],(a)[2],(a)[3],(a)[4],(a)[5]
#define MAC2STR2HEX(a) strtol((a)[0],NULL,10),strtol((a)[1],NULL,10),strtol((a)[2],NULL,10),strtol((a)[3],NULL,10),strtol((a)[4],NULL,10),strtol((a)[5],NULL,10)
#define MACSTR "%02x:%02x:%02x:%02x:%02x:%02x"

#define WSM_MAX_NUM_LINK_STA 8//Lmac support station number is 8;


//ipc nvr wifi UDP
enum
{
	WIFIPAIR_CMD_NONE = 0,
	WIFIPAIR_CMD_IPC_REQ_IP			= 0x2000,			//IPCNVRIP
	WIFIPAIR_CMD_NVR_RSP_IP 		= 0x2001,			//NVRIPCIP
	WIFIPAIR_CMD_IPC_REQ_JOIN 		= 0x2002,			//IPCNVR
	WIFIPAIR_CMD_NVR_RSP_JOIN 		= 0x2003,			//NVRIPC
	WIFIPAIR_CMD_IPC_REPORT_STATUS 	= 0x2004,			//IPC
	WIFIPAIR_CMD_IPC_WIRE_PAIR 		= 0x2005,			//NVRIPC
	WIFIPAIR_CMD_NVR_BROADCAST_RSSI	= 0x2006,			//NVRIPC
	WIFIPAIR_CMD_NVR_GET_DEVICE_INFO = 0x2007,			//NVRNVR
	WIFIPAIR_CMD_NVR_REQ_DEVICE_REPAIR = 0x2008,		//NVR
	WIFIPAIR_CMD_NVR_REQ_IPC_BBRIDGES = 0x2009,			//NVR
	WIFIPAIR_CMD_NVR_GET_IPC_BBRIDGES = 0x2010,			//NVR
	WIFIPAIR_CMD_NVR_REQ_IPC_BBRIDGEC = 0x2011,			//NVR
	WIFIPAIR_CMD_NVR_GET_IPC_BBRIDGEC = 0x2012,			//NVR
	WIFIPAIR_CMD_NVR_GET_SUPPORT_BRI = 0x2013,			//NVR
	WIFIPAIR_CMD_NVR_REQ_IPC_DISCONNECT = 0x2014,		//NVR
};


//--------------------------------------ioctrl cmd---------------------------------------------------
enum atbm_msg_type{
	ATBM_DEV_IO_GET_STA_STATUS   = 0,
	ATBM_DEV_IO_GET_STA_RSSI     = 1, //STA connected AP's RSSI
	ATBM_DEV_IO_GET_AP_INFO      = 2,  //STA or AP
	ATBM_DEV_IO_GET_STA_INFO     = 3,
	ATBM_DEV_IO_SET_STA_SCAN     = 4,	//
	ATBM_DEV_IO_SET_FREQ         = 5,
	ATBM_DEV_IO_SET_SPECIAL_OUI  = 6, //use for Beacon and Probe package ap
	ATBM_DEV_IO_SET_STA_DIS      = 7,
	ATBM_DEV_IO_SET_IFTYPE      = 8,
	ATBM_DEV_IO_SET_ADAPTIVE     = 9,
	ATBM_DEV_IO_SET_TXPWR_DCXO   = 10,
	ATBM_DEV_IO_SET_TXPWR        = 11,
	ATBM_DEV_IO_GET_WORK_CHANNEL   = 12,
	ATBM_DEV_IO_SET_BEST_CHANNEL_SCAN   = 13,
	ATBM_DEV_IO_GET_AP_LIST   = 14,
	ATBM_DEV_IO_GET_TP_RATE   = 15,
	ATBM_DEV_IO_ETF_START_TX	= 18,
    ATBM_DEV_IO_ETF_STOP_TX		= 19,
    ATBM_DEV_IO_ETF_START_RX	= 20,
    ATBM_DEV_IO_ETF_STOP_RX		= 21,
	ATBM_DEV_IO_FIX_TX_RATE		 = 22,
    ATBM_DEV_IO_MAX_TX_RATE		 = 23,
    ATBM_DEV_IO_TX_RATE_FREE	 = 24,
	ATBM_DEV_IO_SET_EFUSE_MAC    = 25,
	ATBM_DEV_IO_SET_EFUSE_DCXO   = 26,
	ATBM_DEV_IO_SET_EFUSE_DELTAGAIN = 27,
	ATBM_DEV_IO_MIN_TX_RATE          = 28,
    ATBM_DEV_IO_SET_RATE_POWER       = 29,
	ATBM_DEV_IO_SET_SPECIAL_FILTER = 30,
	ATBM_DEV_IO_SET_COUNTRY_CODE	= 31,
	ATBM_DEV_IO_GET_DRIVER_VERSION = 32,
	ATBM_DEV_IO_GET_EFUSE			= 33,
	ATBM_DEV_IO_GET_ETF_START_RX_RESULTS = 34,
};

enum link_ap_type{
	LINK_AP_NONE = 0,    //
	LINK_AP_NVR = 1,	//nvr Ap
	LINK_AP_IPC = 2,	//ipc Ap
};

typedef struct _atbm_wifi_ap_info_{
	int wext_rssi;              //
	unsigned long rx_packets;    //
	unsigned long tx_packets;    //
	unsigned long tx_retry_count; //
	int last_rx_rate_idx;         //
	unsigned char  wext_mac[6]; //Station MAC 
	unsigned char  sta_cnt;     //AP 
}atbm_wifi_ap_info;

//ap
typedef struct _Wifi_Recv_Info
{
	unsigned char Ssid[32];
	unsigned char channel;
	unsigned int   Rssi;
	unsigned int Quality;
	unsigned char phy_noise;
	unsigned char Bssid[6];	
	unsigned char User_data[256]; 
}Wifi_Recv_Info_t;

typedef struct _atbm_wifi_sta_info_{
	int rssi;                   //
	unsigned long rx_packets;    //
	unsigned long tx_packets;    //
	unsigned long tx_retry_count; //
	unsigned char  bssid[6];     //APMAC
	unsigned char  ssid[32];     //APSSID
	unsigned long  ssid_len;     //APSSID 
}Atbm_Wifi_Sta_Info;

typedef struct _udp_broadcast_info{
	int udpsocket;                   
	struct sockaddr_in locaddr;
	struct sockaddr_in servaddr;
}UdpBroadcastInfo;

/// 
struct IPC_ProductInfo
{
	char username[32]; 		//
	char password[32];		//
	char sSerialNo[64];			///< 
	char productName[32];	///<
	int deviceType;///< s_deviceTypeMap
	int reserve;///<
};

typedef struct 
{
	char strMac0[32];
	char strMac2[32];
	char strIP[32];
	int  nPort;
	IPC_ProductInfo proInfo;
}Linked_WIFI_INFO;

typedef struct IP_MSG_HEAD_T
{
	uchar		HeadFlag;		/* head flag : 0xCC IPC->NVR  0xDD : NVR->IPC */
	uchar		Version;			/* version  default 1*/
	unsigned short		MsgId;			/* mesage id */
	uchar 		RspIP[32];			/*ipc listen ip*/
	int 		RspPort;			/*ipc listen port*/
	uchar		mac[32];
	uchar 		reserve;
	uint		DataLen;			/* data len */
}IP_MSG_HEAD_T;

typedef struct netipmsg
{
	IP_MSG_HEAD_T MsgHead;
	uchar pData[0];		//pData
}IPPAIR_MSG_T;

//NVR->IPC ip
typedef struct 
{
	int dhcp;
	char ip[32];
	char gateway[32];
	char netmask[32];
	char dns[32];
	char dstmac[32]; //ipmac
}WIFI_STATIC_IP_INFO_T;

//
typedef struct
{
	int Rssi;
	uchar Ssid[32];
	uchar Passphrase[32];
	uchar ConnectedSsid[32];
	uchar ConnectedPassphrase[32];
	char extendFlag;//
	char reserve[31];
	char bssid[32];
	char ip_address[32];
	char address[32];
}WIFI_DEVICE_STATUS_INFO_T;

typedef struct{
	char source_ip[32]; //nvr wifi ip
	char wifiname[32];	//wifi
	char wifipwd[32];	//wifi
}StWirePairBroadcastData;

#ifdef WIFI_SET_IPC_ENC_DEBUG
typedef struct{
	char mac[32];
	int rssi;
	int fps;
	int bitrate;
}StIPCDevRssi;
#else
//NVRipc
typedef struct{
	char mac[32];
	int rssi;
}StIPCDevRssi;
#endif

typedef struct{
	StIPCDevRssi stIPCDevRssi[8];
}StWifiDevicesRSSIList;

typedef union {	//IP addr
	uchar	c[4];
	ushort	s[2];
	uint	l;
} IPAddress;

//Probe Response beacon bss
typedef struct _Wifi_Bss_Info
{
	char			bssid[6];	
	unsigned short	freq;
	unsigned int	quality;
	unsigned int	noise;
	unsigned int	level;
	char 			ssid[32];
	char			vendorData[256]; 
}Wifi_Bss_Info_t;

typedef struct 
{
	char  brigdeStat; //0:12 3
	char ssid[64];
	char pwd[64];
	char bAutoLink;  //
	char reserve[64];///<
}BridgeInfo;
typedef struct 
{
	int bSupport;
	int signal;
	char nvrMac[32];
	char linkMac[32];
	char apMac[32];
	char reserve[128];///<
}BridgeStaInfo;

typedef struct 
{
	unsigned int msg;
	BridgeInfo cfg;
}DelayConfig;

/*
wifi
*/
class CAtbmWifiModule: public CThread
{
public:
	PATTERN_SINGLETON_DECLARE(CAtbmWifiModule);
	CAtbmWifiModule();
	~CAtbmWifiModule();

	///< 
    bool Start();

	bool Stop();

	void SetScanStart(bool keypress);

	void SetWpsPair(bool keypress);

	void SetWirePairConnectInfo(bool flag, std::string wifiname, std::string wifipwd);

	bool AltmCheckWifiConnectStatus();
	
	bool AdaptionBitRateWithApRSSIBridge(int rssi);

	bool AdaptionBitRateWithApRSSIEx(int rssi, int noise = 0);

	void RefreshStartScanTimeTick();

	void SetStartScanFlag(bool flag);

private:
	void ThreadProc();
	//[1:14]ap         0:
	int AltmCmdSetStaScan(unsigned short channel);
	// tx power (0,3,15,63)
	int AltmCmdSetRateTXPwerMode(int txpwr_indx);
	// 
	int AltmCmdSetMaxRate(int rate);
	// 
	int AltmCmdSetFixRate(int rate);
	// Map  Map 
	int AltmCmdSetTXPwerDcxo(int txpwr_L, int txpwr_M, int txpwr_H, int dcxo);
	//STA
	int AltmCmdSetSTADisconnected();
	//
	//int AltmCmdSetFrequence(int channel, int freq);
	//AP
	int AltmCmdSetSpecialOui(const char *private_data);
	//AP
	int AltmCmdGetApInfo();
	//
	int GetConnectedRSSI();

	//
	int AltmCmdGetTpRate();

	//
	int AltmCmdGetDriverVersion();

	void SetUseWirelessDefaultBitRate();

//UDP
private:	
	bool 	StartUdpBroadcastServer(); //udp

	bool 	StopUdpBroadcastServer(); //udp

	bool	UDPRequestStaticIP();	//IP
	
	bool 	UDPRequestConnectToNVR(); //
	
	bool 	UDPReportDeviceStatus();

	bool	UDPResponseDeviceInfo();	//NVR

	bool	UDPResponseMsg(int msgId,char* buf,int bufLen,char* addr,int port);	//NVR

	bool 	AdaptionBitRateWithApRSSI(uchar *data);
	
	//bool 	AdaptionBitRateWithApRSSIEx(int rssi);
	
	static void *BroadcastReciveThread(void *param); //
	
	bool 	DealMsg(char *buffer, CAtbmWifiModule *atbmwifi); //msg

	bool 	SendData(char *data, int len); //udp

	bool 	SetStaticIPAddress(uchar *data); //ip

	bool 	SetDefualtIPToPair();
	bool 	SetWirePairQuicklyConnect(uchar *data); //

	void	ReportDeviceStaus(uint param);

	void 	delayConfig(int sec);
	void 	checkStaList();
public:
	static UdpBroadcastInfo m_udpBroadcastInfo;
	bool m_recvMsgFlag; //
	int m_requestMsgId; //msgid

	//ipc wifi
	char m_wifiIP[32];
	char m_wifiMac[32];
	char m_wifiMask[32];
	
private:
	bool m_keyPress;
	bool m_wpsPress;
	bool m_isFirstUp; //
	bool m_bClickTip;
	int  m_networkID; //networkid
	int  m_connectType; // 0 , 1 wps
	std::string m_wifiname = "";
	std::string m_wifipassword = "";

	std::string m_connectWifiSsid = "";
	std::string m_connectWifiPassphrase = "";
	std::string m_dstNvrIP = "";
	
	unsigned long long m_scanTimeTick = 0;
	unsigned long long m_pressTimeTick = 0;

	Wifi_Recv_Info_t m_privateApInfo[MAC_FILTER_NUM];  //ap
	Wifi_Recv_Info_t m_currentApInfo;

	bool	m_startConnectFlag;
	bool	m_connectOkFlag;
	bool	m_ReportDeviceStatus;//IPC
	
	CMutex			m_Mutex; // 
	bool m_recvRunFlag;

	std::vector<Wifi_Recv_Info_t> m_apList;

	std::vector<Wifi_Bss_Info_t> m_apBssList;
	CTimer 						m_devStatusTimer;
	CConfigEncode				m_pCfgEncode;
	int							m_productCode;
	int 						m_customCode;

	unsigned long long m_wpsConnectTimeTick = 0; 
	CTimer		m_timeDelay;
	CTimer		m_apCheckSta;
	std::vector<DelayConfig> m_cfgDelay;

};

#define g_AtbmWifiModules (*CAtbmWifiModule::instance())

#endif //WIFI_QUICKCONNECT

#endif //__WIFIQUICKCONNECT_H__
