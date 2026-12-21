/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: DlgDhcpCli.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifdef WIN32
  #pragma warning( disable : 4786)
#endif

#ifdef _NET_USE_DHCPCLIENT/*dhcp*/

#ifndef _CLIDHCP_H
#define _CLIDHCP_H

#if defined(_WIN32)
#include <winsock.h>
#include <io.h>
#include "getopt.h"
#endif

#if defined(VAX)
#include "getopt.h"
#endif

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

#include "System/DVRDEF.H"
#include "dhcp/dhcp.h"
#include "DlgDDNSCli.h"

#include "MultiTask/Thread.h"

#include "Net/NetConfig.h"/**/
#include "dhcp/dhcp.h"
#include "dhcp/DhcpProtocol.h"

#define DHCP_MAX_NUM	2

/*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/
class CDlgDhcpCli : public CThread
{
public:
    PATTERN_SINGLETON_DECLARE(CDlgDhcpCli);
	
	VD_BOOL Start();
	void ThreadProc();

	/**
	*@description dhcp,eth0
	*/
	int SaveDHCPConfig(DHCP_PROTO_CONFIG *pDhcpProtoSet, const char *pEthName);	
	int LoadDHCPConfig(DHCP_PROTO_CONFIG *pDhcpProtoSet, const char *pEthName);

	/**
	*@description dhcp
	*/
	int SaveDhcp(const char *eth_name, bool enable );
	int LoadDhcp(const char *eth_name, DHCP_PROTO_CONFIG *pDhcpProtoSet);

/**
*@description 
*/
	int SaveDhcpStrNet(const char * dhcp_str_in );
	int LoadDhcpStrNet(char * dhcp_str_out , const unsigned int len);
	/**
	*@description IP
	*/
	int GetDhcpValid(const char *eth_name); //add by jwd on 20160830

private:
	CDlgDhcpCli();
	virtual ~CDlgDhcpCli();
	
	int m_iEnable;
	//CDhcpConfig * m_dhcpConfig;
	CDhcpProtocol * m_dhcp_protocol[2];

	//!dhcp, dhcp
	CConfigNetCommon m_netConfig;

	int OpenDhcp(CDhcpProtocol * const pdhcp_in);
 };


/*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/
//extern CDlgDhcpCli g_DhcpClient;
#define g_DhcpClient (*CDlgDhcpCli::instance())

/*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/
#endif  

#endif

