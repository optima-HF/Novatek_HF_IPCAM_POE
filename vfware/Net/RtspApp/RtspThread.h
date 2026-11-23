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

#ifndef __VD_RTSP_SVR_H__
#define __VD_RTSP_SVR_H__

#include "MultiTask/Thread.h"
#include "MultiTask/Mutex.h"
#include "System/Object.h"
#include "System/ABuffer.h"
#include "RtspMediaService.h"
#include "OprPdu/RtspPdu.h"
#include "RtspSession.h"
#include "BaseFunc/VDDebug.h"
#include "TPAckManager.h"
#include "Tplayer/ITPListener.h"
#include "Tplayer/TPTCPServer.h"

#include <sys/prctl.h>

#define RTSP_LISTEN_PORT 554    //rtsplister

#ifdef FUNCTION_SUPPORT_RTSP_MULTICAST
#define RTSP_CONN_NUM    160     //rtsp1
#else
#define RTSP_CONN_NUM    10     //rtspserverclient
#endif

/* /socket  session */
#define RTSP_TCP_PEER_CLOSED (-2)

//socket
int VDSocketTcpSend(int connId,const char* pData,int len);
int VDSocketUdpSend(int connId,const char* pData,int len,char *ip,unsigned short port);
int VDCreateUdpSocket(char * ip,unsigned short port);
unsigned long long RtspSocketGetGeneration(int connId);

class CRtspSrv : public CThread, public CommonLib::ITPListener 
{
public:
	PATTERN_SINGLETON_DECLARE(CRtspSrv);
	
public:
	virtual void ThreadProc();

	/*  */
	VD_BOOL Start(void *sslv23,unsigned short port);

	/*  */
	VD_BOOL Stop();

    // 
    int TPSendPdu(int connId, CRtspPdu *rtspPdu,
        unsigned long long generation = 0);
	
	//
    int SendPdu(int connId,CRtspPdu *rtspPdu);
	int SendMsg(int connId, const char *data, int len,
        unsigned long long generation = 0);
	
	CRtspSrv();
	~CRtspSrv();
	int CloseClient(int connId);
	int CloseClientChecked(int connId, unsigned long long generation);
	/* close every client of this server (used when ONVIF is switched off), returns the number of closed clients */
	int CloseAllClients();
	int onClose(int engineId, int connId); 
	int onConnect(int engineId, int connId, const char* ip, int port);
	int onSendDataAck(int engineId, int connId, int id);
	int onSendDataFail(int engineId, int connId, int id);
	int onData(int engineId, int connId, const char* data, size_t len);
    
public:
	//SSL/TLS
	void *m_Sslv23Handle;
	
private:	
	VD_BOOL BeginPduSend();
	void EndPduSend();

	CMutex m_ServiceLifecycleMutex;
    //RTSP
	CTPAckManager<CRtspPdu> m_RtspSvrAck;
	pthread_mutex_t m_SendLifecycleMutex;
	pthread_cond_t m_SendLifecycleCond;
	unsigned int m_ActivePduSends;
	VD_BOOL m_SendStopping;
	
	CRtspMediaService *m_RtspMediaService;	
    CommonLib::TPTCPServer *m_TPServer;

	int				m_bInit;
};

#define g_RtspSvr (*CRtspSrv::instance())
#ifdef RTSPSSL
extern CRtspSrv *g_RtspsSvr;
#endif

#endif


