/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: NetWorkService.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifdef WIN32
  #pragma warning( disable : 4786)
#endif

#ifndef _GENIESERVERPROC_H
#define _GENIESERVERPROC_H

#include <map>

#ifdef WIN32
typedef void * threadfunc_t;
#elif defined(LINUX)
#include <pthread.h>
typedef void * threadfunc_t;

#endif //WIN32

#include <vector>

#include "Net/AMessage.h"
#include "System/Object.h"
#include "MultiTask/Thread.h"
#include "MultiTask/Mutex.h"

#include "MultiTask/Timer.h"
#include "Net/NetCore.h"

#include "System/User.h"
#include "System/ZxCCInterface.h"

#define MODULE_NAME_NETWOEK "NetworkModule"	//
#define MODULE_VER_NETWOEK "_V001.001_001"	//

typedef enum {
    NET_TRANS_RATE= 1,
    NET_TRANS_QUALITY  = 2
} NetTransferState_t;


#define DEFAULT_BIT_RATE 1600 

typedef struct  _net_global_cfg
{
    int bNetTransPolicy; //!
    int emNetTransState;//!<, NetTransferState_t
    int bHaveDisk;//!<
    int bExtStream;//!1--
    int bHighDownload;//!1--

    unsigned short usDspRate[N_SYS_CH*2];//!<
    unsigned short usFps[N_SYS_CH*2];    //!<,
    unsigned short usResolution[N_SYS_CH*2];        //!

}NET_TRANS_POLICY_CFG;

typedef struct SesionInfo 
{
    CUser *user;
} 
SesionInfo_t;

/*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/

class CNetWorkService : public CThread
#ifdef DBG_PROXY
, public CICCInterface
#endif
{
public:
    
    //PATTERN_SINGLETON_DECLARE(CNetWorkService);

    CNetWorkService();
    virtual ~CNetWorkService();

    int Run(const int argc, char *argv[]);
    int Stop(const int argc=0, char *argv[]=NULL);

    virtual void ThreadProc();

    /*!<*/
    struct sockaddr_in *GetRemoteAddr(int iDlgNo);
    struct conn *GetConn(int iDlgNo);
    CUser * GetUser(int iDlgNo);
    int KickOffUser(int iDlgNo);
    int SetBlockPeer(IPDEF ipPeer, uint iPeriod, time_t LastValid = 0);


    static int  NetCoreIoInit(struct conn *c);
    static void NetCoreIoFini(struct conn *c);
    static void NetCoreIoProcess(struct conn *c);

    int onTrans(int argc, char **argv);

    virtual void svc();
    int OnConsoleNetUser(int argc, char **argv);
    void OnHelp(const char* opr, const char* value1, const char* value2);
    
#ifdef DBG_PROXY
    //CICCInterface
    int OnCommand(CCmd &command);
#endif
    //
    int m_iPrtfperiad;
    bool m_bTransPrint;
	volatile bool m_bExitNetThread;/*!<*/
	volatile bool m_bIsNetRunning; /*!<*/
private:
#ifdef DBG_PROXY
    int ShowModuleVersion();
#endif
    //int m_bExitNetThread;/*!<*/
    //bool m_bIsNetRunning; /*!<*/
};

class CNetWorkServiceFactory
{
public:
	static CNetWorkService * instance();
};

#define g_Net ( *CNetWorkServiceFactory::instance() )

/*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/

#endif // _GENIESERVERPROC_H

