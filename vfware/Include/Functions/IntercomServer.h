/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: IntercomServer.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __INTERCOM_SERVER_H__
#define __INTERCOM_SERVER_H__


#ifdef _INTERCOM_SERVER

#include "Functions/Snap.h"
#include "MultiTask/Thread.h"
#include "System/ABuffer.h"
#include <netinet/in.h>


typedef struct _INTERCOM_SERVER_MSG_HEAD_T
{
	uchar			HeadFlag;		/* head flag : 0xCC IPC->NVR  0xDD : NVR->IPC */
	uchar			Version;			/* version  default 1*/
	unsigned short	MsgId;			/* mesage id */
	uchar 			RspIP[32];			/*ipc listen ip*/
	int 			RspPort;			/*ipc listen port*/
	uchar			mac[32];
	uint			DataLen;			/* data len */
}INTERCOM_SERVER_MSG_HEAD_T;

typedef struct netIntercomServermsg
{
	INTERCOM_SERVER_MSG_HEAD_T MsgHead;
	uchar pData[0];		//pData
}INTERCOM_SERVER_MSG_T;


//ipc nvr UDP
enum
{
	INTERCOM_CMD_NONE = 0,
	INTERCOM_CMD_IPC_REQ_TALK_BEGIN		= 0x2000,			//IPCNVR
	INTERCOM_CMD_IPC_REQ_TALK_FINISH	= 0x2001,			//IPCNVR
	INTERCOM_CMD_NVR_REQ_TALK			= 0x2002,			//NVRIPC
	INTERCOM_CMD_NVR_REQ_SCRAM			= 0x2004,			//NVRIPC
	INTERCOM_CMD_NVR_REQ_SCRAM_STOP		= 0x2005,			//NVRIPC
};


class CIntercomServer: public CThread
{
public:
	PATTERN_SINGLETON_DECLARE(CIntercomServer);
	CIntercomServer();
	~CIntercomServer();

	bool Start();
	bool Stop(bool bWaited = false);

	int SetTalkStatus(int bStatus);

	int SetRelay();

	int SetScram(int enable = 0);

private:

	void ThreadProc();

	int IntercomSocketCreate();

	bool DealMsg(char *buffer);
	
	bool SendData(char *data, int len);

	bool UDPReportDeviceTalk(bool status);

	static void *BroadcastReciveThread(void *param); //
	
private:

	char			m_wifiIP[32];
	char			m_wifiMac[32];
	char			m_wifiMask[32];

	int				m_bTalkStatus;


	int				m_udpSocket;
	struct sockaddr_in m_localAddr;
	struct sockaddr_in m_serverAddr;

	bool			m_recvRunFlag;
	
};

#define g_IntercomServer (*CIntercomServer::instance())

#endif
#endif

