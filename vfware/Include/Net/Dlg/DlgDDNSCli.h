/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: DlgDDNSCli.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

/*
 * FileName:       DdnsCli.h
 * Author:           Version: v2.4  Date: 2007-7-16
 * Description:    
 * Version:        
 * Function List:  
 *                 1.
 * History:        
 *     <author>   <time>    <version >   <desc>
 */


#ifndef _DDNS_CLI_H
#define _DDNS_CLI_H

#include "Configs/ConfigNet.h"
#include "VDtinyRFC/ddns/DHDdnsApi.h"
#include "MultiTask/Timer.h"

using namespace GNetWorkLib;

#define DDNS_FREE(x)	\
do{	\
if(x) delete x; x = NULL;	\
}while(0)

//ddns *********************************
class IDdnsCli : public CObject
{
public:
	PATTERN_SINGLETON_DECLARE(IDdnsCli);
	IDdnsCli();
	virtual ~IDdnsCli(){};

	virtual VD_BOOL Start(void) = 0;
	virtual int GetStatus(int index)=0;
};

class CDdnsCliNew : public CObject
{
public:
	CDdnsCliNew();
	~CDdnsCliNew();
	int attach(const CONFIG_NET_DDNS * ndcn_in, char * self_ip_in);
	int deattach();
	bool IsAttached();
	void Register(uint arg);

	//ip
	int SetRegisterIP(const char * ip_in);
	int m_Status;
private:
	CONFIG_NET_DDNS ndcn;
	IDdns* m_pDdns;
	CTimer m_register_timer;
	bool m_attached;
	char m_SelfIP[15+1];
	CMutex m_DNSMutex;
	bool m_NeedDetachFlag ;
	
};

class CDdnsCli : public IDdnsCli
{
public:
    PATTERN_SINGLETON_DECLARE(CDdnsCli);
	CDdnsCli();
	virtual ~CDdnsCli();

	VD_BOOL Start(void);

	void Register(uint arg);
	int GetStatus(int index);
private:
	
	int UpdateConfig();
	void OnConfigDDNS(CConfigNetDDNS& config, int& iRet);

	char SelfIP[15+1];

	CDdnsCliNew m_ddns_new[DDNS_MAX_NUM];
	const int sleep_time;//

	bool GetActiveIP();

	/************************************************************************/
	/*                   */
	/************************************************************************/
	CConfigNetDDNS* m_ddns_config_c_tmp;

	CTimer m_Timer;
	int m_bConfigChanged; //!0, 
	CMutex m_bConfigMutex;

};

#define g_DdnsClient (*IDdnsCli::instance())

#endif

