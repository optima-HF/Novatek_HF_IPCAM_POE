/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: UpnpClient.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef _UPNPCLIENT_H_
/**
 * \ingroup Challenge
 *
 *
 * \par requirements
 *
 * \version 1.0
 * first version
 *
 * \date 2008-03-11
 *
 * \author 
 *
 * \par license
 * This code is absolutely free to use and modify. The code is provided "as is" with
 * no expressed or implied warranty. The author accepts no liability if it causes
 * any damage to your computer, causes your pet to fall ill, increases baldness
 * or makes your car start emitting strange noises when you start it up.
 * This code has no bugs, just undocumented features!
 * 
 * \todo 
 *
 * \bug 
 *
 */
#define _UPNPCLIENT_H_

#if defined(_FUNC_UPNP_MOUDLE)

#include "UpnpForPortMapping.h"
#include "System/Object.h"
#include "MultiTask/Thread.h"
#include "Configs/ConfigNet.h"

typedef enum 
{
	UM_START = 1,	//!<upnp search
	UM_STOP,	//!<upnp search
	UM_CHANGE_IP,
}UPNP_MESSAGE;

class CUpnpCli : public CThread
{
public:
	PATTERN_SINGLETON_DECLARE(CUpnpCli);
	CUpnpCli();
	~CUpnpCli();
	VD_BOOL Start();
	VD_BOOL SetEnable(VD_BOOL bEnable);  //add by nike.xie 20091114
	void ThreadProc(void);
	void dump();

	//Web	
	int GetWebExternalPort();
	int GetDataExternalPort();

	//Web
	void OnConfigChanged();
	
protected:
private:

	//!upnp
	int StartUpnpService();
	//!upnp
	int StopUpnpService();
	//
	void InitWebPortMapParam(PORTMAPPARAM *l_PortMapParam);
	void InitDataPortMapParam(PORTMAPPARAM *l_PortMapParam);
#ifdef HSDP2P
	void InitMobPortMapParam(PORTMAPPARAM *l_PortMapParam);
	int AddMobPortMapping();
	void GetUnusedMobExternalPort();
	void CleanMobMapping_byIndex();
#endif


	void InitRtspPortMapParam(PORTMAPPARAM *l_PortMapParam);
	int AddRtspPortMapping();
	void GetUnusedRtspExternalPort();
	void CleanRtspMapping_byIndex();	


	//web/
	int AddWebPortMapping();
	int AddDataPortMapping();

	//web/
	void CheckMappingStatus_byIndex();

	//
	void PutMappingStatusOK();

	//
	void CleanMapping_byIndex();
	void CleanWebMapping_byIndex();
	void CleanDataMapping_byIndex();

	//
	void GetUnusedWebExternalPort();
	void GetUnusedDataExternalPort();

	//	
	void GetPortMappingInfoInHub();

private: 
	UPNPHANDLE upnpDevice;
	PORTMAPPARAM  *WebPortMapParam, *DataPortMapParam, *tmpPortMapParam,*MobPortMapParam,*RtspPortMapParam;
	int nIndex;
	int  UPNP_Web_Status, UPNP_Data_Status,UPNP_Mob_Status,UPNP_Rtsp_Status;
	char MacAddr[20];
	char MacWeb[24];
	char MacData[24];
	char MacMob[24];
	char MacRtsp[24];
	char IPaddress[16];
	//char NetMask[16];
	VD_BOOL UPNP_Enabled;
	CConfigNetUPNP cConfigUPNP; //add by nike.xie 20091114

};


#define g_NetUpnp (*CUpnpCli::instance())

#endif

#endif
