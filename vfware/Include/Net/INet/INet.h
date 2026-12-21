/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: INet.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef _INET_H
#define _INET_H

#include "System/Object.h"
#include "Configs/ConfigConversion.h"

/***

**/
#define NI_FAIL	-1
#define NI_SUCCESS	0

#define NI_FAIL_PPPOE_ENABLE	-2
class CNetConfigInterFace : public CObject
{
public:
	CNetConfigInterFace(){}
	virtual ~CNetConfigInterFace(){}
	/*NULL*/
	virtual char * 			GetHostName( char * host_name, size_t buf_size, int& name_len ) = 0;

	/*NULL, NULL, ,  , NULL
	*/
	virtual CONFIG_NET * 	GetConfigNet( CONFIG_NET * pConfigNet_out =NULL, bool update = false ) = 0;

	virtual int				SaveConfigNet( CONFIG_NET * pConfigNet_in ) = 0;

	/**
	
	num_in_out: in--- out --
	row_size: 
	pNameArray_out --- 
	0-1
	****/
	virtual int				GetEthName( char ** pNameArray_out, int& num_in_out, int row_size ) = 0;
	virtual int				GetIpByName( const char * eth_name, char * ip_out, int ip_buf_size, char * mask_out, int mask_buf_size )=0;
	virtual int				GetGateByName( const char * eth_name,      size_t buf_size, char * gate_out, int &gate_len )=0;
	virtual int				GetMacByName(const char *pEthName, char *pEthMac, const int iEthMacLen) = 0;

	virtual int				SetIpByName (const char * eth_name, const char * ip_in, const char * mask_in )= 0;

	//!NI_FAIL_PPPOE_ENABLE --pppoe,
	virtual int				SetGateByName( const char * eth_name,  const char * gate_in, const int gate_len )=0;
	virtual int				SetMacByName(const char *pEthName, const char *pEthMac)	=	0;
	virtual int				Dump() = 0;
	
	/// IP
	/// 
	/// \param [out] pCurHostIp IP
	/// \param [out] pError 
	/// \retval true  
	/// \retval false 
	virtual bool 			GetNetCurrentHostIP(IPDEF *pCurHostIp, int *pError) = 0;
};


class CNetFactory : public CObject
{
public:
	PATTERN_SINGLETON_DECLARE(CNetFactory);
	CNetConfigInterFace * CreateNet();
};

#define g_NetFactory (*CNetFactory::instance())

#endif

