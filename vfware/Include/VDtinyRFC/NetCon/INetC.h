/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: INetC.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

/********************************************************************
	created:	2008/01/21
	created:	21:1:2008   11:01
	filename: 	evolution\Net\Include\NetCommunicate\INetC.h
	file path:	volution\Net\Include\NetCommunicate
	file base:	INetC
	file ext:	h
	author:		

	purpose:	
*********************************************************************/

#ifndef _INETC_H
#define _INETC_H

#include "DHTypedef.h"

namespace GNetWorkLib
{

/************************************************************************/
/*   INetC -- Interface Network Communicate*/
/************************************************************************/
#define NET_OK					0
#define NET_ERROR				-1
#define NET_DEFAULT_TIME_OUT	5000	//!

/*!
  \breif tcp/ip, tcp, udp
*/
class INetCon
{
public:
    virtual ~INetCon() {}

    //!
    virtual int Create ( const char * ip_in = NULL, const int port_in = 0 ) = 0;
    virtual int Close() = 0;

    //!tcp, udp , 
    /*!
    \breif 
    \param[in] time_in , 
    */
    virtual int Connect( const char * ip_in, const int port_in, const int time_in = 0 ) = 0;

    /*!
    \breif 
    \param[in] time_in , 
    \param[in] buf_len_in_out buf_in 
    \param[out] buf_len_in_out	
    */
    virtual int Send ( const char * buf_in, int& buf_len_in_out, const int time_in = 0 ) = 0;
    /*!
      \breif 
      \param[in] buf_len_in_out (buf_out)
      \param[out] buf_len_in_out 
      \param[in] time_in , 
    */
    virtual int Recv ( char * buf_out, int& buf_len_in_out, const int time_in = 0 ) = 0;

    //!for tcp server specially
    //!
    virtual int SetListenQueue	( const int queue_len_in )									= 0;
    /*!
    \breif 
    \param[in] time_in , ()
    */
    virtual	INetCon * GetNewCon ( const int time_in = 0 ) = 0;

    //virtual int SetLocalAddr	( const char * ip_in, const int port_in )					= 0;
    virtual int GetLocaAddr		( char * ip_out, const int ip_len_in, int& port_out )		= 0;

    /*!
      \breif 
    */
    //virtual int SetRemoteAddr	( const char * ip_in, const int port_in )					= 0;
    virtual int GetRemoteAddr	( char * ip_out, const int ip_len_in, int& port_out )		= 0;
protected:
    INetCon() {}
};

class CINetConFactory
{
public:
    CINetConFactory ( void ) {}
    ~CINetConFactory ( void ) {}
    PATTERN_SINGLETON_DECLARE_EXT ( CINetConFactory );

    //!ip,
    INetCon * CreateTcpClient ( );

protected:
private:
};
}

#define g_INETCONFactory (*GNetWorkLib::CINetConFactory::instance())

#endif
