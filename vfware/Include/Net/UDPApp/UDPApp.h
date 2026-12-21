/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: UDPApp.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __UDPAPP_H_
#define __UDPAPP_H_ 

#include "System/Object.h"
#include "System/DVRDEF.H"
#include "ez_libs/ez_socket/ez_socket.h"
#include "System/Packet.h"
#include "MultiTask/Thread.h"
#include "MultiTask/Timer.h"

#ifdef __USE_UDP_MODULE_
//#define calc_bit_rate

#ifdef calc_bit_rate
#include <sys/time.h>
#endif

#define UDP_SUCCESS 0
#define UDP_FAIL -1

#ifndef INVALID_SOCKET
#define INVALID_SOCKET -1
#endif

enum UDP_ENCODER_TYPE
{
	//
	NOT_CONFIRMED,
	//
	MAJOR_ENCODER,
	//
	MINOR_ENCODER,
	//
	ERROR_MAJOR_ENCODER,
};

enum UDP_CLI_STATUS
{
	//I 
	WAITING_I_FRAME,
	//
	RECEIVING_ALL_DATA,
	//
	NR_UDP_CLI_STATUS,
};

class CUDPServer :public CThread
{
public:
	PATTERN_SINGLETON_DECLARE(CUDPServer);
	CUDPServer();
	~CUDPServer();
	void Start();
	void Stop();
	
private:
	int OpenUdpSevPort(int port);
	int StartUdpSevCapture(int iChannel, uint iStreamType);
	int OnUdpCapture(int iChannel,uint iStreamType, CPacket *pPkt);
	int StopUdpCapture(int iChannel, uint iStreamType);
	int OpenUdpChkPort(int port);
	void ThreadProc(void);
	void onTimer(void);
	
private:
	ez_socket_t m_udpSevSocket;
	struct sockaddr_in m_SevSockaddr;
	ez_socket_t m_udpChkSocket ;
	int m_TotalRecvLen ;
	int m_TotalSentLen;
	int m_errorSleepTime;
	int m_encoderType;
	CTimer m_UDPTimer;
	char m_cHostIP[16];
	char m_cSubNetMask[16];
	unsigned long m_ulHostIP;
#ifdef calc_bit_rate
	struct timeval m_starttime;
#endif
};

#define g_UDPServer (*CUDPServer::instance())


class CUDPClient : public CThread
{
public:
	PATTERN_SINGLETON_DECLARE(CUDPClient);
	CUDPClient();
	~CUDPClient();
	void Start();
	void Stop();
	
private:
	int OpenUdpCliPort(int port);

	//!
	void ThreadProc(void);
	
private:
	ez_socket_t m_udpCliSocket;
	
};

#define g_UDPClient (*CUDPClient::instance())
#endif
#ifdef __USE_UDP_SETTING_
class CUDPServerSetting :public CThread
{
public:
	PATTERN_SINGLETON_DECLARE(CUDPServerSetting);
	CUDPServerSetting();
	~CUDPServerSetting();
	void Start();
	void Stop();
private:
	void ThreadProc(void);
private:
	ez_socket_t m_udpChkSocket ;
};

#define g_UDPServerSetting (*CUDPServerSetting::instance())
#endif
#endif //__UDPAPP_H_

