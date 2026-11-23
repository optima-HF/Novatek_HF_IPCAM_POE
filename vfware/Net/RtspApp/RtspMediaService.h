/*!*******************************************************************
**                  Debug Module for General Network
*********************************************************************
**
**        (c)Copyright 2010,Visiondigi Technology Stock Co.Ltd.
**                          All Rights Reserved
**
**File Name:              CRtspMediaService.h
**Version:                  Version 0.01
**Author:                  
**Created:                2010-4-27   9:40
**Modified:               
**Modify Reason: 
**Description:            rtsp server/client 
*********************************************************************/
#ifndef __RTSP_MEDIA_SERVICE_H__
#define __RTSP_MEDIA_SERVICE_H__

#include <vector>
#include "MultiTask/Thread.h"
#include "MultiTask/Mutex.h"
#include "MultiTask/Guard.h"
#include "System/Object.h"
#include "RtspSession.h"
#include "Configs/ConfigNet.h"

using namespace std;

class CRtspMediaService : public CThread
{
public:
#ifdef FUNCTION_SUPPORT_RTSP_MULTICAST
	#define MAX_CONN_NUM 20
#else
    #define MAX_CONN_NUM 4
#endif
    PATTERN_SINGLETON_DECLARE(CRtspMediaService);

    typedef struct
    {
        int connId;
        int sendErrCnt;
        unsigned int sendErrStartMs;
        int mediaBusy; /* 1ThreadProc  DoMediaTask delete */
        CRtspSession *rtspSession;
    }sRtspConn;
    
public:
    CRtspMediaService();
    ~CRtspMediaService();
    
    VD_BOOL Start(void);
    VD_BOOL Stop(VD_BOOL bClear = VD_TRUE);
    
    virtual void ThreadProc();
    VD_BOOL AddRtspSession(CRtspSession *rtspSession);
    VD_BOOL InnerDelRtspSession(int connId,CRtspSession::eRtspState flag);
    VD_BOOL DelRtspSession(int connId,CRtspSession::eRtspState flag);
    void MarkControlSocketClosed(int connId);
    VD_BOOL DoMsg(int engineId, int connId, const char* data, size_t len);
    int SetMaxConn(int connIdNum);
    /* close every connected RTSP client (used when ONVIF is switched off), returns the number of closed clients */
    int CloseAllClients();
    int OnRtspConfig(int argc, char **argv);
    void OnRtspConfigChange(CConfigNetRtspSet *cRtspConfig,int &ret);
    
private:
    //VRtspSessionRtspSession;
    CRtspSession *GetRtspSession(int connId);

    void Clear();
    VD_BOOL TransPreRtspSession(int index);
    int GetValidIndex();
    VD_BOOL m_VRtspSessionInit;
    CMutex m_RtspMutex;

    sRtspConn *m_RtspSvrClt;
    CMutex m_RtspSvrCltMutex;
    int m_ConnIdNum;//

    CConfigNetRtspSet m_RtspConfig;
};

#endif

