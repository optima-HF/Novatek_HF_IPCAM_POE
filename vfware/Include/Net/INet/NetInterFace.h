/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: NetInterFace.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

/*****

******/
#include "INet.h"

#ifndef _NETTERFACE_H
#define _NETTERFACE_H

//
class CConfigCenterNet : public CNetConfigInterFace
{
public:
	CConfigCenterNet();
	virtual ~CConfigCenterNet();
	/*NULL*/
	char * 					GetHostName( char * host_name, size_t buf_size, int& name_len ) ;

	/*NULL, NULL, ,  , NULL
	*/
	CONFIG_NET * 			GetConfigNet( CONFIG_NET * pConfigNet_out =NULL, bool update = false) ;

	int						SaveConfigNet( CONFIG_NET * pConfigNet_in ) ;

	virtual int				GetEthName(  char ** pNameArray_out, int& num_in_out, int row_size ){return NI_FAIL;}
	virtual int				GetIpByName( const char * eth_name, char * ip_out, int ip_buf_size, char * mask_out, int mask_buf_size );
	virtual int				GetGateByName( const char * eth_name,      size_t buf_size, char * gate_out, int &gate_len ) ;
	virtual int				GetMacByName(const char *pEthName, char *pEthMac, const int iEthMacLen);

	virtual int				SetIpByName (const char * eth_name, const char * ip_in, const char * mask_in );
	virtual int				SetGateByName( const char * eth_name,  const char * gate_in, const int gate_len );
	virtual int				SetMacByName(const char *pEthName, const char *pEthMac)	{return NI_FAIL;}
	virtual int				Dump() ;
	
	virtual bool			GetNetCurrentHostIP(IPDEF *pCurHostIp, int *pError);
private:
	CONFIG_NET 				m_ConfigNet;
};

#ifdef _USE_NET_EX
class CConfigNetWlan : public CConfigCenterNet
{
public:
	CConfigNetWlan(){};
	virtual ~CConfigNetWlan(){};

	virtual int				GetEthName( char ** pNameArray_out, int& num_in_out, int row_size );
	virtual int				GetIpByName( const char * eth_name, char * ip_out, int ip_buf_size, char * mask_out , int mask_buf_size) ;
	virtual int				GetGateByName( const char * eth_name,       size_t buf_size, char * gate_out, int &gate_len ) ;
	virtual int				GetMacByName(const char *pEthName, char *pEthMac, const int iEthMacLen);

	virtual int				SetIpByName (const char * eth_name, const char * ip_in, const char * mask_in ) ;
	virtual int				SetGateByName( const char * eth_name,  const char * gate_in, const int gate_len ) ;
	virtual int				SetMacByName(const char *pEthName, const char *pEthMac);
	
	virtual bool			GetNetCurrentHostIP(IPDEF *pCurHostIp, int *pError);
private:
};
#endif


#endif
