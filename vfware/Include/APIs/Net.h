/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Net.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __PAL_NETWORK_H__
#define __PAL_NETWORK_H__

#ifdef __cplusplus
extern "C" {
#endif

/// \defgroup NetAPI API Net
/// DDNSPPPoE
/// @{

/// IP
/// 
/// \param [in] pEthName NULL
/// \param [in] pHostIp IPpHostIp
/// \param [in] pNetMask 
/// \retval 0  
/// \retval <0  
int NetSetHostIP(const char *pEthName,
				 const char *pHostIp,
                 const char *pNetMask);


/// 
/// 
/// \param [in] pEthName NULL
/// \param [in] pGateway 
/// \retval 0  
/// \retval <0  
int NetSetGateway(const char *pEthName,
				  const char *pGateway);


/// IP
/// 
/// \param [in] pEthName NULL
/// \param [out] pHostIp IP
/// \param [in] iHLen IP
/// \param [out] pNetMask 
/// \param [in] iNLen 
/// \retval 0  
/// \retval <0  
int NetGetHostIP(const char *pEthName,
				 char *pHostIp,
                 const int iHLen,
                 char *pNetMask,
                 const int iNLen);
//\param [in] iScope 0x0:Global IP  0x20:Link IP
int NetGetHostIP6(const char *pEthName, int *pPrefixLen, char *pHostIP6, const int iBufLen, const int iScope);

/// Set the IPv6 address and prefix length.
///
/// \param [in] pEthName Interface name; NULL selects the default interface.
/// \param [in] pHostIP6 IPv6 address.
/// \param [in] iPrefixLen IPv6 prefix length.
/// \retval 0 Success.
/// \retval <0 Failure.
int NetSetHostIP6(const char *pEthName, const char *pHostIP6, int iPrefixLen);




/// 
/// 
/// \param [in] pEthName NULL
/// \param [out] pGateway 
/// \param [in] iGLen 
/// \retval 0  
/// \retval <0  
int NetGetGateway(const char *pEthName,
				  char *pGateway,
                  const int iGLen);
int NetGetGateway6(const char *pEthName,
				  char *pGateway,
                  const int iGLen, char type);

/// Set the IPv6 default gateway.
///
/// \param [in] pEthName Interface name; NULL selects the default interface.
/// \param [in] pGateway IPv6 gateway address.
/// \retval 0 Success.
/// \retval <0 Failure.
int NetSetGateway6(const char *pEthName, const char *pGateway);


/// ARP
/// 
/// \param [in] pEthName NULL
/// \retval 0  
/// \retval <0  
int NetSendarp(const char *pEthName);

/// Mac
/// 
/// \param [in] pEthName eth0,eth1NULL
/// \param [out] pEthMac Mac1600:05:0e:11:12:15
/// \param [in] iEthMacLen MAC
/// \retval 0  
/// \retval <0  
int NetGetMAC(const char *pEthName, char *pEthMac, const int iEthMacLen);
int NetGetMAC2(const char *pEthName, char *pEthMac, const int iEthMacLen);


/// Mac
/// 
/// \param [in] pEthName eth0,eth1NULL
/// \param [in] pEthMac Mac1600:05:0e:11:12:15
/// \retval 0  
/// \retval <0  
int NetSetMAC(const char *pEthName, const char *pEthMac);
int NetSetMAC2(const char *pEthName, const char *pEthMac);


/// MTU
/// 
/// \param [out] mtu 1500
/// \retval 0  
/// \retval <0  
int NetGetMTUConfig(int *mtu);
/// MTU
/// 
/// \param [int] mtu mtu
/// \retval 0  
/// \retval <0  
int NetSetMTUConfig(int mtu);

/// DNS
/// 
/// \param [out] pPrimary DNS
/// \param [in] iPlen ,16
/// \param [out] pSecondary DNS
/// \param [in] iSlen ,16
/// \retval 0  
/// \retval <0  
int NetGetDNSAddress(char *pprimary, int iPlen ,char *psecondary, int iSlen);
/// DNS
/// 
/// \param [in] pPrimary DNS
/// \param [in] pSecondary DNS
/// \retval 0  
/// \retval <0  
int NetSetDNSAddress(const char * pPrimary, const char * pSecondary);

/// DNS
/// 
/// \param [in] pDomain DNS
/// \retval 0  
/// \retval <0  
int NetSetDNSDomain(const char * pDomain);


/// 
/// 
/// \param [in] pHostName 
/// \retval 0  
/// \retval <0  
int NetSetDNSHostName(const char * pHostName);

//int NetSetMac(const char * pMac);

/// DVR web
/// 
/// \param [in] iWebPort web
/// \param [in] iAppPort 
/// \param [in] iLanguage web
/// \retval 0  
/// \retval <0  

//int	WebInitialize(int iWebPort, int iAppPort, int iLanguage);
int WebStart(int iWebPort, int iAppPort, int iLanguage, const char* strWebRoot, const char* webFile);
int WebStop(void);
int WebRestart(void);
int WebStatus(void);

/////////////////////////////////////////////////////
/// IP//
///pEthName"eth0","eth2"
///
int NetSetHostIP2(const char *pEthName,  
		   const char *pHostIp,
                 const char *pNetMask);


/// 
int NetSetGateway2(const char *pEthName,
				const char *pGateway);


/// IP
int NetGetHostIP2(const char *pEthName,
		   char *pHostIp,
                 const int iHLen,
                 char *pNetMask,
                 const int iNLen);


/// 
int NetGetGateway2(const char *pEthName,
		    char *pGateway,
                  const int iGLen);
                  
// 
/// 
/// \param [in] pEthName 
/// \param [in] addr IP
/// \param [in] mask 
/// \param [in] gw 
/// \param [in] nFlag 0: host route 1: default route
/// \retval 0  
/// \retval <0  
int NetAddRoute(const char *pEthName, struct in_addr addr, struct in_addr mask, struct in_addr gw, int nFlag);

// 
/// 
/// \param [in] pEthName 
/// \param [in] nFlag 0: host route 1: default route
/// \retval 0  
/// \retval <0  
int NetDelRoute(const char *pEthName, int nFlag);

//////////////////////////////////////////////


/// DDNS
typedef struct NET_DDNS_CONFIG
{
	int		enable;			///< DDNS0-1-
	char	hostname[32];	///< 0
	char	username[32];	///< DDNS0
	char	password[32];	///< DDNS0
	char	serverip[32];	///< DDNSIP0192.168.0.6
	int		serverport;		///< DDNS
} NET_DDNS_CONFIG;


/// DDNS
/// 
/// \param [in] pConfig NET_DDNS_CONFIG
/// \retval 0  
/// \retval <0  
int NetSetDDNSConfig(NET_DDNS_CONFIG *pConfig);


/// DDNS 
/// 
/// \param [out] pConfig NET_DDNS_CONFIG
/// \retval 0  
/// \retval <0  
int NetGetDDNSConfig(NET_DDNS_CONFIG *pConfig);

/// PPPoE
typedef struct NET_PPPOE_CONFIG
{
	int		enable;			///< PPPoE0-1-
	char	username[64];	///< 0
	char	password[64];	///< 0, CMOS8
} NET_PPPOE_CONFIG;


/// PPPoE
/// 
/// \param [in] pConfig NET_PPPOE_CONFIG
/// \retval 0  
/// \retval <0  
int NetSetPPPoEConfig(NET_PPPOE_CONFIG *pConfig);


/// PPPoE
/// 
/// \param [out] pConfig NET_PPPOE_CONFIG
/// \retval 0  
/// \retval <0  
int NetGetPPPoEConfig(NET_PPPOE_CONFIG *pConfig);


/// PPPoEIP
int NetGetDialIpAddress(char *pDailIp);


/// DHCP
/// 
/// \param [in] enable Bit0~bit31DHCP 0  1 
/// \retval 0  
/// \retval <0  
int NetSetDhcpEnable(int enable);

/// DHCP
/// 
/// \param [out] pEnable Bit0~bit31DHCP 0  1 
/// \retval 0  
/// \retval <0  
int NetGetDhcpEnable(int *pEnable);

/// 
/// 
/// \param [out] ethname , "eth0"
/// \retval 0 
/// \retval other ,-1-down,-2
int mii_diag(char *ethname);

/// 
/// \param [out] if_name , "eth0"
/// \retval 0-,1-down,2-up,3-linked
/// \retval other 
int c_ifaddrs_netlink_status(const char *if_name);

//:1,:-1,-2
int GetWiredStat(char *ethName);

/// IP
/// 
/// \retval 0 
/// \retval other 
int ArpCheck(void);


/// @} end of group


#define IW_ENCODING_TOKEN_MAX 128 //64

#define ENCRYPTION_OFF	0
#define ENCRYPTION_ON	1
#define ENCRYPTION_WEB64 2
#define ENCRYPTION_WEB128 3

typedef struct
{
	char isWirelessEnable;
	char reserved[3];
}ENABLE_T_WLAN;

typedef struct 
{
       int    Enable;
	char	 SSID[36];
	int	LinkMode;	//0:auto 1:adhoc 2:Infrastructure
	int   Encryption;	//0: off  1:on 2:WEP64bit 3: WEP128bit
	int   KeyType;  //0:Hex 1:ASCII
       int   KeyID;
	char   Keys[IW_ENCODING_TOKEN_MAX]; 
	int KeyFlag;
	int Reserved[3];
}CONFIG_WLAN;

typedef struct 
{
	char	SSID[36];
	int	LinkMode;	//0:adhoc 1:Infrastructure
	int 	Encryption;	//0: off 1:on  2:WEP64bit 3: WEP128bit
}WLAN_DEVICE;


int WLanOpen(void);
int WLanClose(void);
//
int WLanSetConfig(CONFIG_WLAN* pconfig);
int WLanGetConfig(CONFIG_WLAN* pconfig);
//int WLanScanDevices(WLanDeviceEnumProc proc);
WLAN_DEVICE* WLanScanDevices(char * num);

//
int NetSetHostIPEx(const char *pEthName,  
		   			const char *pHostIp,
                 			const char *pNetmask);
/// 
int NetSetGatewayEx(const char *pEthName,
					     const char *pGateway);


/// IP
int NetGetHostIPEx(const char *pEthName,
		   			 char *pHostIp,
                 			 const int iHLen,
                 			 char *pNetmask,
                 			 const int iNLen);
/// 
int NetGetGatewayEx(const char *pEthName,
		    			     char *pGateway,
                  			     const int iGLen);
//EthName
//int NetGetEthName(int EthNo, char *pEthName, int len_EthName);

//*pEthName :	,::,eth0::eth2::
//len_EthName:	BUF,,
//*Ethnum:		

int NetGetEthName( char *pEthName, int len_EthName, int *iEthnum);

int NetGetDefaultEth(char *pEthName, int EthNameLen);
int NetSetDefaultEth(const char *pEthName);

enum network_media {
 NM_WIRED = 0,  //
 NM_WIRELESS,  //
 NM_NR,    //
};

typedef struct tagNetDevice
{
	unsigned char valid;			//
	unsigned char trans_media;	//
	unsigned char reserved[6];	//
	char name[32];		//
	
}NetDevice;
/********************************************************************
**
**		:	NetGetEthDevice
**		:	
**				1.	pNetDev:NetDevice
**				2.	iMax   :(10,3)
**		:	> 0 
**				= 0 0,
**	:	,
**
*********************************************************************/
int NetGetEthDevice(NetDevice *pNetDev, int iMax);


#ifdef __cplusplus
}
#endif

#endif 
