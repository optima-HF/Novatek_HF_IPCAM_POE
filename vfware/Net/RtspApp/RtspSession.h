/*!*******************************************************************
**                  Rtsp Module for General Network
*********************************************************************
**
**        (c)Copyright 2010,Visiondigi Technology Stock Co.Ltd.
**                          All Rights Reserved
**
**File Name:              RtspSession.h
**Version:                  Version 0.01
**Author:                  
**Created:                2010-4-26   13:40
**Modified:               
**Modify Reason: 
**Description:
*********************************************************************/
#ifndef __RTSP_SESSION_H__
#define __RTSP_SESSION_H__

#include <time.h>
#include <string>
#include <pthread.h>
#include "MultiTask/Mutex.h"
#include "MultiTask/Guard.h"
#include "MultiTask/Timer.h"
#include "System/Packet.h"
#include "System/ABuffer.h"
#include "OprPdu/RtspPdu.h"
#include "Tplayer/TPTypedef.h"
#include "ez_libs/ez_socket/ez_socket.h"
#include "RtspMedia.h"
#include "System/DigestAuthenticator.h"
#include "RtpUdp.h"
#include "Tplayer/TPUDPServer.h"


#define USE_TIMER_CHECK_OPTION  

class CRtspSession : public CObject
{
public:
    typedef int (CRtspSession::*MethodFunc)(int engineId, int connId, CRtspPdu* pReqPdu);
    typedef int (CRtspSession::*RtspTrans)(int connId,const char* pData,int len,char *ip,unsigned short port);
    
    #define MAX_RTSP_RECV_LEN           (16 * 1024)
    #define OPTION_TIMER_INTERVAL       5
    typedef enum
    {
        RELEASE_NO_NEED = 1,
        RELEASE_MEDIA_MSG,
        RELEASE_MSG_MEDIA,
        RELEASE_NEED,
        RELEASE_STOP_MEDIA,
        RELEASE_MAX,
    }eRtspState;
    
public:
    CRtspSession();
    virtual ~CRtspSession();

    VD_BOOL DoMsgTask(int engineId, int connId, const char * pData, size_t len);
    VD_BOOL DoMediaTask();
    void ClearMedia();
    VD_BOOL StopMedia();
    eRtspState GetReleaseFlag();
    eRtspState SetReleaseFlag(eRtspState flag);
    int GetRtspSocket(void);
    int GetRtspSocket(int mediaType);
    int SetRtspSocket(int socket);
    void SetPeerIp(const char *ip);
    unsigned int GetPeerIp(void);
    int DoRtpPacket(CPacket *packet, int mediaType);
    void CheckOptionsState(unsigned int arg);
    // return -1-error, 0-normal, 1-with passwd
    int CheckRtspUri(std::string strUrl);
    
    virtual int TransRtpOverTcp(int connId,const char* pData,int len,char *ip,unsigned short port) = 0;
    virtual int TransRtpOverUdp(int connId,const char* pData,int len,char *ip,unsigned short port) = 0;

    void OnConfig(const char *cmd, char *para);
#ifndef USE_TIMER_CHECK_OPTION
public:
	static void *CheckOptionsStateEx(void *param); 
	bool StartTimerThread();
	bool StopCheckOptionsStateThread();
	
public:
	pthread_t m_pid;
	volatile bool m_runflag;
#endif

	//SSL/TLS
	void *m_Sslv23Handle;
protected:    
    int SendToPeerMsg(CRtspPdu*& pReqPdu);
    int GetUrlLineData(std::string strUrl,std::string strKey,std::string &strValue);
	virtual VD_BOOL HttpGet(const char *data, int &len);
	virtual VD_BOOL HttpPost(const char *data, int &len);
	
protected:     
    eRtspState  m_NeedRelease;          //RtspSession
    char m_szPeerIp[16];                //IP
    int m_RtspSocket[HanderRtspNr];		//socketnewSock
    unsigned short m_RtspRemotePort[HanderRtspNr];
    unsigned short m_RtspLocalPort[HanderRtspNr];
    CRtspMedia *m_Media;
    CTimer* m_pCheckOption;
    time_t m_tmLastOption;
    int m_iOptionCounts;
    CABuffer m_RecvBuf;
    MethodFunc m_MethoFunc[RTSP_METHOD_NUM+1];
    RtspTrans m_RtspTrans[HanderRtspNr];
	VD_BOOL m_OverHttp;
	CAuthenticator m_Authenticator;
	std::string m_SessionId;
    CRtpUdpSrv* m_udpsrv;
    CommonLib::TPUDPServer *m_backAudio;
    int         m_benableBackAudio;
    int         m_backAudiChn;
    CABuffer	m_ptkBufAudio;
    pthread_t   m_msgTaskPid;
    volatile bool m_msgTaskRun;
    pthread_mutex_t m_recvBufMutex;
    pthread_cond_t  m_recvBufCond;
    int         m_msgEngineId;
    int         m_msgConnId;
    void DrainUdpMediaSockets();
    
private:
    static void *MsgTaskThreadEx(void *param);
    void ProcessRecvLoop(int engineId, int connId);
    int dealBackAudio(unsigned char* data,int len, int audioFormat);
    int GetIndexOfMethod(const std::string &method);
    void MethodFuncInit();

    //engineIdconnId
    virtual int OptionsReq(int engineId, int connId, CRtspPdu* pReqPdu) = 0;
    virtual int DescribeReq(int engineId, int connId, CRtspPdu* pReqPdu) = 0;
    virtual int DescribeReqYY(int engineId, int connId, CRtspPdu* pReqPdu) = 0;
    virtual int SetupReq(int engineId, int connId, CRtspPdu* pReqPdu) = 0;
    virtual int RecordReq(int engineId, int connId, CRtspPdu* pReqPdu) = 0;
    virtual int PlayReq(int engineId, int connId, CRtspPdu* pReqPdu) = 0;
    virtual int PauseReq(int engineId, int connId, CRtspPdu* pReqPdu) = 0;
    virtual int GetparameterReq(int engineId, int connId, CRtspPdu* pReqPdu) = 0;
    virtual int SetparameterReq(int engineId,int connId, CRtspPdu * pReqPdu) = 0;
    virtual int TeardownReq(int engineId, int connId, CRtspPdu* pReqPdu) = 0;
    virtual int AnnounceReq(int engineId, int connId, CRtspPdu* pReqPdu) = 0;
    virtual int RedirectReq(int engineId, int connId, CRtspPdu* pReqPdu) = 0;
    virtual int ErrorReq(int engineId, int connId, CRtspPdu* pReqPdu) = 0; 
    virtual int ValidateUri(int engineId, int connId, CRtspPdu* pReqPdu){return -1;};
    virtual int ValidateAuthority(int engineId, int connId, CRtspPdu* pReqPdu){return -1;};
};

class CRtspSessionSvr : public CRtspSession
{
public:
    CRtspSessionSvr();
    ~CRtspSessionSvr();
    
private:
    //engineIdconnId
    int OptionsReq(int engineId, int connId, CRtspPdu* pReqPdu);
    int DescribeReq(int engineId, int connId, CRtspPdu* pReqPdu);
    int DescribeReqYY(int engineId, int connId, CRtspPdu* pReqPdu);
    int SetupReq(int engineId, int connId, CRtspPdu* pReqPdu);
    int RecordReq(int engineId, int connId, CRtspPdu* pReqPdu);
    int PlayReq(int engineId, int connId, CRtspPdu* pReqPdu);
    int PauseReq(int engineId, int connId, CRtspPdu* pReqPdu);
    int GetparameterReq(int engineId, int connId, CRtspPdu* pReqPdu);
    int SetparameterReq(int engineId,int connId, CRtspPdu * pReqPdu);
    int TeardownReq(int engineId, int connId, CRtspPdu* pReqPdu);
    int AnnounceReq(int engineId, int connId, CRtspPdu* pReqPdu);
    int RedirectReq(int engineId, int connId, CRtspPdu* pReqPdu);
    int ErrorReq(int engineId, int connId, CRtspPdu* pReqPdu);

    int ValidateUri(int engineId, int connId, CRtspPdu* pReqPdu);
    int ValidateAuthority(int engineId, int connId, CRtspPdu* pReqPdu);
    
    int TransRtpOverTcp(int connId,const char* pData,int len,char *ip,unsigned short port);
    int TransRtpOverUdp(int connId,const char* pData,int len,char *ip,unsigned short port);
};

class CRtspSessionClt : public CRtspSession
{
public:
    CRtspSessionClt() : CRtspSession()
    {}
    ~CRtspSessionClt(){}
    
private:
    //engineIdconnId
    int OptionsReq(int engineId, int connId, CRtspPdu* pReqPdu);
    int DescribeReq(int engineId, int connId, CRtspPdu* pReqPdu);
    int SetupReq(int engineId, int connId, CRtspPdu* pReqPdu);
    int RecordReq(int engineId, int connId, CRtspPdu* pReqPdu);
    int PlayReq(int engineId, int connId, CRtspPdu* pReqPdu);
    int PauseReq(int engineId, int connId, CRtspPdu* pReqPdu);
    int GetparameterReq(int engineId, int connId, CRtspPdu* pReqPdu);
    int SetparameterReq(int engineId,int connId, CRtspPdu * pReqPdu);
    int TeardownReq(int engineId, int connId, CRtspPdu* pReqPdu);
    int AnnounceReq(int engineId, int connId, CRtspPdu* pReqPdu);
    int RedirectReq(int engineId, int connId, CRtspPdu* pReqPdu);
    int ErrorReq(int engineId, int connId, CRtspPdu* pReqPdu);

    int TransRtpOverTcp(int connId,const char* pData,int len,char *ip,unsigned short port);
    int TransRtpOverUdp(int connId,const char* pData,int len,char *ip,unsigned short port);

};

#endif

