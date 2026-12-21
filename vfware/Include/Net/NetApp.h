/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: NetApp.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef _NETAPP_H
#define _NETAPP_H

#include <string>
#include <vector>

#include "System/Object.h"
#include "System/File.h"
#include "System/BaseTypedef.h"

#include "Configs/ConfigNet.h"
#include "MultiTask/Timer.h"

#include "Configs/ConfigOnvif.h"

#define PATH_PROCNET_TCP "/proc/net/tcp" // netstat 
#define CACHED "Cached:"
#define SYN_FLOOD 50
#define TOO_MANY_CONNECTIONS_IN_TIME_WAIT_STATE 200
#define TOO_MANY_CONNECTIONS_NOT_CLOSED 20

#if 0
typedef enum {
    TCP_ESTABLISHED = 1,
    TCP_SYN_SENT,
    TCP_SYN_RECV,
    TCP_FIN_WAIT1,
    TCP_FIN_WAIT2,
    TCP_TIME_WAIT,
    TCP_CLOSE,
    TCP_CLOSE_WAIT,
    TCP_LAST_ACK,
    TCP_LISTEN,
    TCP_CLOSING
}TCP_STATE;
#endif

typedef struct
{
int establisheds;
int syn_sents;
int syn_recvs;
int fin_wait1s;
int fin_wait2s;
int time_waits;
int closes;
int close_waits;
int last_acks;
int listens;
int closings;
}TCP_STATE_STAT;

//
typedef struct _IPInfo{
	IPADDR HostIP; 
	IPADDR SubMask;
	IPADDR GateWay;
	VD_BOOL iDHCP;                 //dhcp
}IPInfo; 

class CNetApp : public CObject
{
public:
	PATTERN_SINGLETON_DECLARE(CNetApp);

	CNetApp();
	~CNetApp();
public:
	//!
	VD_BOOL Start();
	//!
	VD_BOOL Stop();
	//IP
	int GetNetIPInfo(const char *pEthName, IPInfo *pInfo, VD_BOOL update = FALSE);
	//0: IPDHCP, 1: 
	int SetNetIPInfo(const char *pEthName, const IPInfo *pInfo, VD_BOOL update = TRUE);
	//!
	void OnNetCommApp(CConfigNetCommon* pConfigNetCommon, int &ret);
	void OnNetIPFilter(CConfigNetIPFilter* pConfigNetIPFilter, int &ret);
	
	#if defined(LIBRTMP) || defined(LIBRTMPS)
	void OnNetConfigLibrtmp(CConfigLIBRTMP* pConfigLibrtmp, int &ret);
#endif
	
	#if defined(ONVIFNEW)
	void OnNetConfigOnvif(CConfigOnvifServer* pConfigOnvif, int &ret);
	#endif
#ifdef SUPPORT_SSH
	void OnSshDebug(CConfigDeveloperDebug* pConfigSshDebug, int &ret);
#endif
#ifdef _NET_USE_DHCPCLIENT
	//!DHCP
	//void OnSetDHCP(VD_BOOL iUseDHCP, const IPInfo *pIpInfo = NULL, const char *pEthName = NULL); //delect langzi 2010-3-24 
	void OnSetDHCP(VD_BOOL iUseDHCP, const IPInfo *pIpInfo = NULL, const char *pEthName = NULL, const unsigned long *pDNS = NULL); //add langzi 2010-3-24
#endif
#if defined(HIFOCUS) && defined(HDMPCLOUD)
	void OnNetConfigPush(CConfigNetPush* pConfigNetPush, int &ret);
#endif
	bool IsTrustIP(char *ip);
	void SaveOldConfigNet();
	void UpdateIP();
    int onNet(int argc, char **argv);//

#ifndef WIN32
    void checkNetStat();
    int parseTcp(char *line, TCP_STATE_STAT *stat);
    int getTcpConnections(const char *file, TCP_STATE_STAT *stat);
#endif

    //! IP
    int ArpCheck();

    /* Arp  */
    int arpping(u_int32_t desIp, u_int32_t srcIp, unsigned char *mac, char *interface, uint arpMode = 0);

private:
	IPInfo m_IPInfo;
	//IP,
	CConfigNetCommon m_ConfigNetCommon;
	CConfigFTPServer m_ConfigFTPServer;
	CConfigFTPApplication m_ConfigFTPApplication;
	CConfigNetIPFilter m_ConfigNetIPFilter;
	CConfigNetMultiCast m_ConfigNetMultiCast;
	CConfigNetDDNS m_ConfigNetDDNS;
	CConfigNetAlarmServer m_ConfigNetAlarmServer;
	CConfigNetNTP m_ConfigNetNTP;
	CConfigNetEmail m_ConfigNetEmail;
#ifdef LIBRTMP
	CConfigLIBRTMP m_ConfigNetLibrtmp;
#endif
#ifdef ONVIFNEW
	CConfigOnvifServer m_ConfigNetOnvif;
#endif
	CConfigTable	m_configAccessFilter;//added by wyf on 091221

    CTimer          m_TimerCheckNet;     

    SYSTEM_TIME     m_tArpCheckLastTime[2];
    int            m_iArpCheckStatus;//-10-1-IP

#ifdef HIFOCUS
	CConfigNetPush m_ConfigNetPush;
#endif
#ifdef SUPPORT_SSH
	VD_BOOL SshDebugState;
	CConfigDeveloperDebug m_ConfigDeveloperDebug;
#endif

};
#if defined(__cplusplus)||defined(c_plusplus)
extern "C"
{
int isValidIp(unsigned ip);
}
#endif
/*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/

#define g_NetApp (*CNetApp::instance())

/*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/

#endif // _NETCONFIG_H
