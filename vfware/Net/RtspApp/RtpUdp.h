/*!*******************************************************************
**                  Debug Module for General Network
*********************************************************************
**
**		(c)Copyright 2010,Visiondigi Technology Stock Co.Ltd.
**						  All Rights Reserved
**
**File Name:              RtspThread.h
**Version:	              Version 0.01
**Author:	              
**Created:                
**Modified:               ,2010-4-27   9:40
**Modify Reason:          rtsprtsprtspClient
**Description:            CRtspSrvrtsp server/client 
*********************************************************************/

#ifndef __VD_RTP_UDP_SVR_H__
#define __VD_RTP_UDP_SVR_H__

#include "MultiTask/Thread.h"
#include "MultiTask/Mutex.h"
#include "System/Object.h"
#include "System/ABuffer.h"
#include "OprPdu/RtspPdu.h"
#include "BaseFunc/VDDebug.h"
#include "TPAckManager.h"
#include "Tplayer/ITPListener.h"
#include "Tplayer/TPTCPServer.h"



class CRtpUdpSrv : public CommonLib::ITPListener 
{
public:
	
public:
	CRtpUdpSrv();
	~CRtpUdpSrv();
	int onClose(int engineId, int connId); 
	int onConnect(int engineId, int connId, const char* ip, int port);
	int onSendDataAck(int engineId, int connId, int id);
	int onSendDataFail(int engineId, int connId, int id);
	int onData(int engineId, int connId, const char* data, size_t len);
private:
	CABuffer	m_ptkBufAudio;
    

};

#endif


