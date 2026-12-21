/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: SignaLinksWifiModules.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __SIGNALINKS_WIFI_MODULES_H__
#define __SIGNALINKS_WIFI_MODULES_H__

#ifdef SIGNALINKS_WIFI

#include "MultiTask/Thread.h"
#include "System/Object.h"
#include <netinet/in.h>
#include <arpa/inet.h>
#include <vector>
#include "Functions/WifiManageTool.h"
#include "System/BaseTypedef.h"

typedef struct msghead
{
	uchar		HeadFlag;		/* head flag : */
	uchar		Version;			/* version  default 1*/
	ushort		MsgId;			/* mesage id */
	uint		DataLen;			/* data len */	
	uchar 		Reserve[8];
}SignaLink_MSG_HEAD_T;

typedef struct signalink_msg
{
	SignaLink_MSG_HEAD_T MsgHead;
	uchar pData[0];		//pData
}SignaLink_MSG_T;

typedef struct _config_net_info
{
    uchar     Version[8];                // 8 mac
    char   HostName[16];           // 
    IPDEF  HostIP;                 // IP 
    IPDEF  Submask;                // 
    IPDEF  GateWayIP;              //  IP
    IPDEF  DNSIP;                  // DNS IP
}CONFIG_NET_INFO;

typedef struct _ipc_wifi_rssi_info
{
    uchar     Version[8];                // 8 mac
   	int 	rssi;
}IPC_WIFI_RSSI_INFO;


typedef struct 
{
	char Ssid[64];
	char Passphrase[32];
}WIRELESS_LINK_INFO_T;

class CSignaLinksWifiModule: public CThread
{
public:
	PATTERN_SINGLETON_DECLARE(CSignaLinksWifiModule);
	CSignaLinksWifiModule();
	~CSignaLinksWifiModule();

    bool Start();

	bool Stop();

	bool GetConnectStatus();
private:
	void ThreadProc();

	bool InitSocket();

	bool InitRawSocket();

	static void *ProcessSocketReciveDataThread(void *param); //
	static void *ProcessRawSocketReciveDataThread(void *param); //

	bool DealMsg(char *buffer, CSignaLinksWifiModule *signalinkInstance);

	int OnSend(const char *dstIp, int port, const uchar *pBuf, int iLen);

	bool ModifyIp(CONFIG_NET_INFO *pBody);

	bool WirePairQuicklyConnect(WIRELESS_LINK_INFO_T *pBody);

	bool SaveNetworkInfo(int dhcp);

	bool UDPReportDeviceStatus(int rssi);

	bool AdaptionBitRateWithApRSSIEx(int rssi);

	bool CreateRandomStaticIP();
	
	void ChangeDefaultRoute();
	
public:
	int m_udpsocket;
	int m_rawsocket;
	string m_strWifiSsid;
	string m_strWifiPassword;

	bool m_reConnectFlag;
private:
	WIFI_CONNECT_STATUS m_status; //networkid
};

#define g_SignaLinksWifiModule (*CSignaLinksWifiModule::instance())

#endif

#endif
