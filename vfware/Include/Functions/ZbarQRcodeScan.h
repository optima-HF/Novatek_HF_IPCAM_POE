/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: ZbarQRcodeScan.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __ZBARQRCODESCAN_H__
#define __ZBARQRCODESCAN_H__

#ifdef ZBAR_QR_CODE_WIFI

#include "Devices/DevCapture.h"
#include "System/AppEvent.h"			/**/

#include "Net/INet/GMsgQueue.h"



enum ZBAR_CONFIG_RET
{
	Z_CONFIG_OK = 0,				// 
	Z_CONFIG_ERROR = 1,				//
	Z_CONFIG_NULL = 2,
	Z_CONFIG_FORMAT_ERROR = 3,		//jpeg,
	Z_CONFIG_NO_QRCODE = 4, 		//
	Z_CONFIG_DATA_LEN_ERROR = 5,	//
};


//wpa_cli 
/*
select_network <network id> = select a network (disable others)
enable_network <network id> = enable a network
disable_network <network id> = disable a network
add_network = add a network
remove_network <network id> = remove a network
set_network <network id> <variable> <value> = set network variables 
(shows list of variables when run without arguments)
*/
// wpa_cli -i eth2 -p /var/run/wpa_supplicant -s  /var/run/wpa_supplicant scan

#define WPA_CLI "wpa_cli -i eth2 -p /var/run/wpa_supplicant -s  /var/run/wpa_supplicant"		//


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


#define WPA_SSID				"ssid"														//SSID
#define WPA_PSK					"psk"														//psk
#define WPA_KEY_MGMT 			"key_mgmt"													//

#define DHCP_KILLALL			"killall udhcpc"

#define DHCP_GET_IP_ADDRESS_ETH0	"udhcpc -b -i eth0 -s /mnt/custom/default_eth0.script"	//IP
//#define DHCP_GET_IP_ADDRESS		"udhcpc -i eth2 -s /usr/share/udhcpc/dhcp_default.script"	//IP

#define DHCP_GET_IP_ADDRESS			"udhcpc -b -i eth2 -s /mnt/custom/default.script"	//IP


#define WIFI_DEV_AP_CONFIG			"/mnt/mtd/Config/ap.conf"


//
#define BASE_PATH  										"/mnt/custom/voice/"	// "/mnt/custom/voice/"

//
#define V_DI											BASE_PATH"v_di.pcm"
//
#define V_RESET_START_WAIT								BASE_PATH"v_reset_start_wait.pcm"
//
#define V_WAIT_CONNECT									BASE_PATH"v_wait_connect.pcm"
//
#define V_WAIT_CONNECT_NEXT								BASE_PATH"v_wait_connect_next.pcm"
//WIFI
#define V_QRCODE_CONNECT_WIFI							BASE_PATH"v_QRcode_connect_wifi.pcm"
//
#define V_CONFIG_FINISH									BASE_PATH"v_config.pcm"
//
#define V_CONFIG_NEXT									BASE_PATH"v_config_next.pcm"
//
#define V_QRCODE_FRONT_CAMERA							BASE_PATH"v_QRcode_front_camera.pcm"
//APPWIFI
#define V_SSID_PWD_NEXT									BASE_PATH"v_ssid_pwd_next.pcm"
//
#define V_CONNET_WAIT									BASE_PATH"v_connet_wait.pcm"
//
#define V_SSID_PWD_ERROR_BACK							BASE_PATH"v_ssid_pwd_error_back.pcm"


//CPPLUS
//,
#define CP_V_CAMERA_BOOTING								BASE_PATH"v_camera_booting.pcm"
//WIFI
#define CP_V_READY_TO_CONNECT_TO_WIFI					BASE_PATH"v_ready_to_connect_to_wifi.pcm"
//WIFI,
#define CP_V_WIFI_CONNECTING							BASE_PATH"v_wifi_connecting.pcm"
//WIFI
#define CP_V_WIFI_CONNECTED								BASE_PATH"v_wifi_connected.pcm"
//WIFI
#define CP_V_WIFI_CONNECT_FAILED						BASE_PATH"v_wifi_connection_failed.pcm"
//,
#define CP_V_RESET_REBOOTING							BASE_PATH"v_reset_rebooting.pcm"
//SD
#define CP_V_SD_CARD_DETECTED							BASE_PATH"v_sd_card_detected.pcm"
//SD
#define CP_V_SD_CARD_REMOVED							BASE_PATH"v_sd_card_removed.pcm"
//
#define CP_V_DEVICE_ADD									BASE_PATH"v_device_add.pcm"
//,
#define CP_V_UPGRADE_PLEASE_WAIT						BASE_PATH"v_upgrade_camera_please_wait.pcm"
//
#define CP_V_UPGRADE_SUCCESS							BASE_PATH"v_upgrade_success.pcm"
//
#define CP_V_WIRED_NETWORK_CONNECTED					BASE_PATH"v_wired_network_connected.pcm"



#define ZBAR_P2P_STATE_PATHFILE  "/var/npc_nts_conn_state.ini"

#define Z_G711_FRAME_SIZE 		320

#define BASE_LENGTH				16
#define	BASE_BUFF_LENGTH		32
#define SSID_MAX_LENGTH  		32  	// ()
#define PWD_MAX_LENGTH			64		//
#define ZBAR_RESULT_MAX_LENGTH  256  	//ssidpwdbase64
#define READ_BUFF_LENGTH		512		//


typedef enum zbar_wifi_mode {
    ZBAR_WIFI_MODE_NULL = -1,
    ZBAR_WIFI_MODE_OPEN,//0
    ZBAR_WIFI_MODE_WPA,
    ZBAR_WIFI_MODE_WPA2,
    ZBAR_WIFI_MODE_WEP,
    ZBAR_WIFI_MODE_WPA_WPA2,
    ZBAR_WIFI_MODE_MAX,
}ZBAR_WIFI_MODE;

typedef struct Zbar_wifi_info {
    char             bssid[128];     /**< BSSID */
    char             ssid[128];      /**< SSID */
    char             passwd[128];    /**<  */
    int              signal;         /**< (0 - 5) */
    ZBAR_WIFI_MODE   mode;           /**<  */
    int         	 connected;      /**<  */
    bool             hidden;         /**<  */
    int         	 signal_level;   /**< dBm*/
    int         	 noise_level;    /**< dBm*/
}ZBAR_WIFI_INFO;

#ifdef TUTK
#define ZBAR_WIFI_INFO_MAX 40
#else
#define ZBAR_WIFI_INFO_MAX 10
#endif

typedef struct Zbar_wifi_s{
    int   count;                     /**< wifi */
    ZBAR_WIFI_INFO  *wifi_list_buf;            /**< wificc_wifi */
} ZBAR_WIFI_S;


enum TipsVoice_Type
{
	//
	TIPS_DI = 0,
	//
	TIPS_RESET_START_WAIT ,

	//
	TIPS_WAIT_CONNECT ,

	//
	TIPS_WAIT_CONNECT_NEXT ,

	//WIFI
	TIPS_QRCODE_CONNECT_WIFI ,

	//
	TIPS_CONFIG_FINISH ,

	//
	TIPS_CONFIG_NEXT ,

	//
	TIPS_QRCODE_FRONT_CAMERA , 

	//APPWIFI
	TIPS_SSID_PWD_NEXT ,

	//
	TIPS_CONNET_WAIT ,
	//
	TIPS_SSID_PWD_ERROR_BACK ,
};

enum TipsVoice_Type_CPPLUS
{
	//Cameara is starting now. Please wait
	CP_TIPS_CAMERA_BOOTING = 0,
	
	//Waiting for WIFI Connection
	CP_TIPS_READY_TO_CONNECT_TO_WIFI,

	//Wi-fi connecting please wait
	CP_TIPS_WIFI_CONNECTING,

	//WIFI Connection Success
	CP_TIPS_WIFI_CONNECTED,
	
	//WIFI Connection Failed
	CP_TIPS_WIFI_CONNECT_FAILED,

	//Reset Success, Camera is rebooting now
	CP_TIPS_RESET_REBOOTING,

	//SD Card detected
	CP_TIPS_SD_CARD_DETECTED,

	//SD Card removed
	CP_TIPS_SD_CARD_REMOVED,

	//Device added successfully
	CP_TIPS_DEVICE_ADD,

	//Camera is upgrading, please wait
	CP_TIPS_UPGRADE_PLEASE_WAIT,

	//Camera is upgraded successfully
	CP_TIPS_UPGRADE_SUCCESS,

	//wired network connected
	CP_TIPS_WIRED_NETWORK_CONNECTED,
};


typedef struct _ZBAR_VOICE_MSG
{
    int         iType;
}sZbarVoicePromptsMsg;

typedef CGMsgQueue<sZbarVoicePromptsMsg > CZbarVoiceMsgQueue;


typedef struct ZbarData
{
	int zbarType;      //64 QRcode
	unsigned int zbarDataLength;   //
	unsigned int zbarWidth;    //
	unsigned int zbarHeight;   //
	char zbarResult[ZBAR_RESULT_MAX_LENGTH]; //
}ZBAR_DATA;


typedef struct WifiRssiInfo
{
	int rssi;		//
	int avg_rssi; 	//
}WIFI_RSSI_INFO;


typedef struct WifiIfName
{
	char ifName[8];
}WIFI_IF_NAME;


typedef struct WifiConnetStatusInfo
{
	int freq;	// 2.4G  
	int id;		//ID
	WIFI_RSSI_INFO wifiRssi; // 
	WIFI_IF_NAME   WifiNetName;
	char wpa_state[BASE_BUFF_LENGTH];	//
	char bssid[BASE_BUFF_LENGTH]; //ssidbssid
	char ssid[SSID_MAX_LENGTH];	//WIFI
	char ip_address[BASE_BUFF_LENGTH];//IP
	char address[BASE_BUFF_LENGTH];//mac
	char key_mgmt[BASE_BUFF_LENGTH];//()
	char mode[BASE_BUFF_LENGTH];			// station / AP 
	char pCipher[BASE_BUFF_LENGTH];		//
	char gCipher[BASE_BUFF_LENGTH];		//
}WIFII_STATUS_INFO;

typedef enum {
    ZBAR_IDLE = 0,                       ///< not connected
    ZBAR_CONNECTING,                     ///< connecting wifi
    ZBAR_PASSWD_WRONG,                   ///< passwd not match
    ZBAR_NO_AP_FOUND,                    ///< ap is not found
    ZBAR_CONN_FAIL,                      ///< connect fail
    ZBAR_CONN_SUCCESS,                   ///< connect wifi success
    ZBAR_GOT_IP,                         ///< get ip success
}ZBAR_WIFI_STATION_STAT_E;


/*
Zbar
wifi
*/
class CZbarScan: public CThread
{

public:
	PATTERN_SINGLETON_DECLARE(CZbarScan);
	CZbarScan();
	~CZbarScan();


	///< 
    bool Start();
	
	///< 
	bool Stop();

	bool GetBleWifiConnectStatus();

	int SetBleWifiConnet(char *ssid, char *pwd);
public:
	//
	int GetZbarScanWifiResultAndSetWifi(unsigned char *Rbuffer ,unsigned long bsize);

	//
	int GetBlueToothScanWifiResultAndSetWifi();

	//! 
	int GetZbarScanJpegResult(unsigned char *Jbuffer , unsigned long size);

	//! 
	bool CheckJpegFromat(unsigned char *Cbuffer,unsigned long length);

	// JPEG
	int Get_jpeg_data(unsigned char *jBuffer, size_t length, void **raw);
	
	//! json
	int analyzeJson(unsigned  char *jsonStr, char *ssid, char *pwd, int len);

public:
	//
	//! IP
	bool DHCPgetIPAddress();
	//! IP
	bool DHCPgetIPAddressEth0();
	//! 
	bool ClearAllNetWorkConfig();
	//! 
	bool CheckNetWorkConnectStatus();
	//! wifi
	int CheckWifiConnectStatus();
	//! ifi,
	bool GetWifiConnectStatus();
	
	int GetWiFiRssi(WIFI_RSSI_INFO *wRssi);
	int GetWiFiIfname(WIFI_IF_NAME *wIfname);
	//! 
	int GetNetWorkConnetStatusInfo(WIFII_STATUS_INFO *wifiInfo);

	//! / wifi
	bool ConnectWiFiWithSsidAndPassword(char *wifiSSID , char *wifiPwd);
	bool ConnectWiFiWithSsidAndPasswordNoSave(char *wifiSSID , char *wifiPwd);
	bool ConnectWiFiWithSsidNoPassword(char *wifiSSID);

	//! wifi
	bool ScanWifi();
	//! wifi
	int GetScanWifiInfo(ZBAR_WIFI_S **pwifiList);

	bool RefreshRoute(bool check = false);

	bool VoicePromptsProc();

	//! 
	int VoicePrompts(int type);

	int set_led_status(uint red, uint blue);

	int get_wifi_status();//

	bool get_network_connect_status();//

	//! 
	int TipsVoicePlay(int tipsType);

	bool StartAPWithSsid(char *apSSID);

	bool StopAP();

	bool wifi_station_connect(char *ssid , char *passwd);

	//WIFI,WIFI
	bool SetWifiChannelFrequencyStatus(bool status);
	
	int ZbarConfigQrDataCallBack(char* ssid,char* pwd);

	bool SetWifiMac(const char* mac);	
	
	bool CleanAllWiFi();
	bool SaveConfigWiFi();
private:
	//! 
	bool CheckCommandWithOk(char *cmd);
	
	int AddWiFi();
	bool SetSSID(char *ssid , int id = 0);
	bool SetPassword(char *psk , int id = 0);
	bool SetProtocol(int id, int en_crypt);
	
	bool DisableWiFi(int id = 0);
	bool EnableWiFi(int id = 0);
	bool SetAutoConnetctWifi();
	bool SetReConnetctWifi();
	bool SetScanSSID(int id);

	bool detectWifiConfig();

private:

	
	//! 
	void JpegOnSnap(int iChannel, uint dwStreamType, CPacket *pPacket);	
	
	void ThreadProc();

	bool StartSnapShot();
	bool StopSnapShot();

	/**/
	void onAppEvent(appEventCode code, int index, appEventAction action, EVENT_HANDLER *param, const CConfigTable* data = NULL);

	bool IsJsonData(char* data);

private:

	ZBAR_DATA 		m_zbarSourceData;   //zbar

	ZBAR_WIFI_S 	m_wifi_Info;


	int				m_network_id ; //ID 0
	int				m_wifiSetState;  //wifi 01
	int				m_jpegWidth;
	int				m_jpegHeight;
	int				m_iChannel;//

	SYSTEM_TIME		m_lastNotifyTime;//
		
	CPacket* 		m_pPicPkt;//
	int 			m_PicWriteLength;
	int             m_pPictureFlag;//0-,1-
	CMutex			m_SnapMutex;//! m_pPkt

	bool			m_wifiStatus;//WIFI,false-,true-
	bool			m_networkConnect;//,0-,1-

	CZbarVoiceMsgQueue* 	m_pZbarVoiceMsgQueue;
	int 					m_bReset;//,,

	int						m_productCode;
	int						m_customCode;

	bool					m_bOnSnapStart;//
	
	CMutex					m_RefreshRouteMutex;

	bool					bNeedQRConnect;//wifi
	bool					bWifiConnectStatus;//WIFI
	bool					bWifiInit;//WIFI

	bool					m_bApConnect;//APWIFI
	CMutex					m_ApMutex;//AP

	char 					m_APssid[64];
	char 					m_APOldssid[64];

	bool					m_WifiFrequencyPointStatus;//true-
	
	CMutex			m_Mutex; // 
};


#define g_ZbarScan (*CZbarScan::instance())


#endif //ZBAR_QR_CODE

#endif
