/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: UDPTelNetProcess.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

// UDPManager.h: interface for the CUDPManager class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(_UDPTELNETPROCESS_H__B9346834_12B3_4BF9_BC4C_4966EAD7E53B__INCLUDED_)
#define _UDPTELNETPROCESS_H__B9346834_12B3_4BF9_BC4C_4966EAD7E53B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#if defined(POCO_OS_FAMILY_WINDOWS)
#pragma warning(disable:4786)
#endif 

#include "ez_libs/ez_Poco/Sockets/DatagramSocket.h"
#include "MultiTask/Thread.h"
using namespace ez_Poco::Sockets;

class CUDPTelNetProcess :public DatagramSocket,public CThread
{
public:
	enum
	{
		CLOSED,
		BIND,
		ACTIVY		
	};
	CUDPTelNetProcess();
	virtual ~CUDPTelNetProcess();
	static CUDPTelNetProcess* Instance();
	static CUDPTelNetProcess* m_instance;
	int OnInput(const char* data, int dataLen);
	int OnOutPut(const char* data, int dataLen);
	int SessionBind(unsigned short port, bool reuseAddress  = false );

	
	//CThread 
	virtual void ThreadProc();

protected:
private:
	
	int m_state;

	int m_timeId;

	SocketAddress m_telnetAddr;
};


#endif // !defined(_UDPTELNETPROCESS_H__B9346834_12B3_4BF9_BC4C_4966EAD7E53B__INCLUDED_)
