/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: DhcpProtocol.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

/*
*
*bug:
*1. DHCP_Release DHCP_AddLease 
*/


#ifndef _DHCPPROTOCOL_H_
#define _DHCPPROTOCOL_H_

#ifdef _NET_USE_DHCPCLIENT

#include "dhcp.h"

#define DHCP_OK	0
#define DHCP_ERROR	-1
#define DHCP_ETH_INVALID	-2
#define DHCP_OUT_LEASE	-3	//dhcp

class CDhcpProtocol
{
public:
	CDhcpProtocol(const char * eth_name, const char * host_name);
	~CDhcpProtocol();
	/**
	*@description ip
	*@param get_ip: dhcpip
	*@param buf_len: get_in 
	*@return DHCP_OK: DHCP_ERROR-
	*DHCP_ETH_INVALID --
	*/
	//int DhcpGetIP( unsigned long &ip_out, unsigned long& mask_out, unsigned long& gate_way_out );//delete langzi 2010-3-24
	int DhcpGetIP( unsigned long &ip_out, unsigned long& mask_out, unsigned long& gate_way_out, unsigned long &server_DNS); //add langzi 2010-3-24 DNS

	/**
	*@description dhcp ip
	*,,
	*, ip
	**@return DHCP_OK: DHCP_ERROR-
	*/
	int DhcpTestValid();

	int DhcpRelease();

	/**
	*@description : dhcpip
	*/
	bool DhcpGetValid();
	int GetLease();
protected:
private:
	DHCP_CLIENT_T m_dhcp_client;
	char m_eth_name[256];
	bool eth_name_valid;//!true--false--
#define TEST_ETH_NAME_VALID() if(!eth_name_valid) return DHCP_ETH_INVALID;

	int m_iRawsocket;
	time_t m_starttime;
	bool ip_valid;//true--ip, false--ip
};

#endif

#endif

