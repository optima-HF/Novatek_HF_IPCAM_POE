/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: WifiManageTool.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __WIFI_MANAGE_TOOL_H__
#define __WIFI_MANAGE_TOOL_H__


#include "MultiTask/Thread.h"
#include "System/Object.h"
#include <netinet/in.h>
#include <arpa/inet.h>
#include <vector>
#include "Configs/ConfigManager.h"

using std::string;



#define WPA_CLI "wpa_cli -i eth2 -p /var/run/wpa_supplicant -s  /var/run/wpa_supplicant"		//

#define WPA_CONFIG	"/mnt/mtd/Config/wpa_supplicant.conf"

#define WPA_IFNAME 				"ifname"													//
#define WPA_STATUS 				"status"													//
#define WPA_SCAN 				"scan"  												 	//
#define WPA_SCAN_RESULTS 		"scan_results"												//
#define WPA_SELECT_NETWORK 		"select_network"											//
#define WPA_ENABLE_NETWORK 		"enable_network"											//
#define WPA_DISABLE_NETWORK 	"disable_network"											//
#define WPA_DISABLE_NETWORK_ALL "disable_network all"										//

#define WPA_ADD_NETWORK 		"add_network"												//
#define WPA_REMOVE_NETWORK 		"remove_network"											//
#define WPA_REMOVE_NETWORK_ALL 	"remove_network all"											// 
#define WPA_STA_AUTOCONNECT		"sta_autoconnect"											//
#define WPA_SET_NETWORK 		"set_network"												//
#define WPA_SAVE_CONFIG 		"save_config"												//
#define WPA_SIGNALL_POLL 		"signal_poll"												//
#define WPA_RECONNECT 			"reconnect"													//

#define WPA_GET_BSS 			"bss"														//get detailed scan result info
#define WPA_GET_SIGNAL_POLL 	"signal_poll"												//get signal parameters



#define WPA_SSID				"ssid"														//SSID
#define WPA_PSK					"psk"														//psk
#define WPA_KEY_MGMT 			"key_mgmt"													//

#define DHCP_KILLALL			"killall udhcpc"
//#define DHCP_GET_IP_ADDRESS		"udhcpc -i eth2 -s /usr/share/udhcpc/dhcp_default.script"	//IP

#define DHCP_GET_IP_ADDRESS			"udhcpc -i eth2 -s /mnt/custom/default.script"	//IP

#define DHCP_GET_IP_BRIADDRESS		"udhcpc -i eth3 -s /mnt/custom/bridge_default.script"	//IP


#define  HOST_AP_CONFIG "/mnt/mtd/Config/hostapd.conf"
#define  HOST_RUN_CMD "hostapd -B "HOST_AP_CONFIG

#define BASE_LENGTH				16
#define	BASE_BUFF_LENGTH		32
#define SSID_MAX_LENGTH  		32  	// ()
#define PWD_MAX_LENGTH			64		//
#define ZBAR_RESULT_MAX_LENGTH  256  	//ssidpwdbase64
#define READ_BUFF_LENGTH		512		//

//wps
#define WPS_PIN_VALUE "0624700"
#define WPA_WPS_PCB "wps_pbc"
#define WPA_WPS_CANCEL "wps_cancel"
#define WPA_WPS_PIN "wps_pin any "

#if defined(WIFI_QUICKCONNECT) || defined(SIGNALINKS_WIFI)

struct nl80211_global{
	int ioctl_sock;
	char *ifname;
};

struct altm_wext_msg{
	int type;
	int value;
	char externData[256];
};

typedef struct stWifiRssiInfo
{
	int rssi;		//
	int avg_rssi; 	//
}StWIFI_RSSI_INFO;

typedef struct 
{
	int wpa_state; //0:disconnected 1:completed  2:scanning  3:inactive  -1:error
	int freq;
	string bssid;
	string ssid;
	int network_id;
	int mode; //0:ap  1:sta	
}WIFI_CONNECT_STATUS;

typedef struct 
{
	char staMac[32];
}STA_INFO;

enum 
{
	CONNECT_NONE = 0,
	CONNECT_NVR,
	CONNECT_SIGNALINKS,
	CONNECT_BRIDGELINKS,
	CONNECT_OTHER,
};

class CWifiTool
{
public:
	static  int AtbmIoctrlDinit(struct nl80211_global *global);
	
	static int AtbmIoctrlInit(struct nl80211_global *global, char * ifname);
	
	static int IoctrlWextSendAck(struct nl80211_global *global, void *data, int *out);
	
	static int IoctrlWextSendNoAck(struct nl80211_global *global, void *data);
	
	static int AltmCmdSetFrequence(int channel, int freq);

	//! wifi
	static bool CheckWifiConnectStatus(WIFI_CONNECT_STATUS &status);

	//! ifi,
	static bool GetWifiConnectStatus();

	//! / wifi
	static bool ConnectWiFiWithSsidAndPassword(char *wifiSSID , char *wifiPwd);
	static bool ConnectWiFiWithSsidAndPasswordNoSave(char *wifiSSID , char *wifiPwd);
	//! IP
	static bool DHCPgetIPAddress();

	//! kill dhcp
	static bool KillDHCProcess();
	
		//! 
	static bool CheckCommandWithOk(char *cmd);
	//network id
	static bool CleanAllWiFi();
	
	static int AddWiFi();
	
	static bool SetSSID(char *ssid , int id = 0);
	
	static bool SetPassword(char *psk , int id);
	
	static bool SetProtocol(int id , int en_crypt);
	
	static bool SetAutoConnetctWifi();

	static bool SetReConnetctWifi();
	
	static bool SetScanSSID(int id);
	
	static bool EnableWiFi(int id);
	
	static bool SaveConfigWiFi();
	
	static int wpa_cli_cmd_to_system(char *cmd);

	static int GetPid(const char *name);

	static bool StartHostapdService();

	static bool CheckHostapdRunStatus();
	
	static bool ClearAllNetWorkConfig();

	static bool RemoveConnectNetworkID(int id);

	static bool GetWiFiRssi(StWIFI_RSSI_INFO *wRssi);

	static bool GetWifiConnectedConfig(int &type, std::string &ssid, std::string &passphrase); //type 0:  1:Nvr  2: 

	static bool SetWifiChannelFrequencyPoint(int type); // 1:Nvr  :

	static bool SaveConnectWifiInfo(std::string &ssid, std::string &passphrase,int stat = 0);//0:norm ssid  1:pair ssid 2:link   bridge ssid

	static int GetConnectedWifiType();

	static bool GetStaList(std::vector<STA_INFO> &staList);

#if 1
	static bool SetWifiWpsPBCConnect();
	static bool SetWifiWpsPINConnect();
	static bool CancelWifiWpsConnect();
#endif

	//! wifi
	static bool ScanWifi();
	
	static void StartBridgeAP(char* ssid,char* pwd);
	static void StoptBridgeAP();
	

public:
	//struct nl80211_global m_nl80211_global_s;
	//struct nl80211_global m_nl80211_global_s_ap;

private:	
	static int				m_network_id; //ID 0

	static bool				m_wifiStatus;//WIFI,false-,true-

	static CMutex			m_Mutex; // 

	static CConfigWifiPair m_configWifiPair;
};

#endif

#endif
