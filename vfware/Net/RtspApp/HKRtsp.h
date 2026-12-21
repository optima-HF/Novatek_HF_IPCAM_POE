/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: HKRtsp.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef HK_RTSP_H__
#define HK_RTSP_H__

#ifdef HK_PARIVATE

#include <APIs/Types.h>
#include "Net/NetIo/NetIo.h"
#include <Net/NetIo/HttpPdu.h>
#include <MultiTask/Mutex.h>
#include <MultiTask/Guard.h>
#include <MultiTask/Thread.h>
#include "HKStreamMedia.h"
#include "System/DigestAuthenticator.h"

class CHKRtsp;

typedef enum
{
    HK_OVER_TCP = 0,
	HK_OVER_UDP,
	HK_OVER_HTTP,
}HK_OVER_TYPE;

typedef enum
{
	HK_HTTP_METHOD_GET = 0,
	HK_HTTP_METHOD_POST,
	HK_HTTP_METHOD_OPTIONS,
	HK_HTTP_METHOD_DESCRIBE,
	HK_HTTP_METHOD_SETUP,
	HK_HTTP_METHOD_PLAY = 5,
	HK_HTTP_METHOD_PAUSE,
	HK_HTTP_METHOD_GET_PARAMETER,
	HK_HTTP_METHOD_TEARDOWN,
	HK_HTTP_METHOD_SET_PARAMETER,
	HK_HTTP_METHOD_HEARTBEAT,
	HK_HTTP_METHOD_NR
}HK_HTTP_METHOD;

class CHKIoEventHandler : public CIoEventHandler
{
public:
	typedef int (CHKIoEventHandler::*MethodFunc)(CNIHttpPdu * pReqPdu);

public:
	CHKIoEventHandler(CIOReactor *reactor, unsigned short port = 0);
	virtual ~CHKIoEventHandler();
	int HKIoEventHandlerProc(void *para);
	void SetMediaFlag(bool flag);
	int Process();
	void SetStreamMedia(CHKRtspMedia* media);
	CHKRtspMedia * GetStreamMedia();
	void Notify(int msg, int flag);

private:
	int GetIndexOfMethod(char* method);
	int MsgProc(CABuffer *buffer);
	int HttpGet(CNIHttpPdu * pReqPdu);
	int HttpPost(CNIHttpPdu * pReqPdu);
	int HttpOptions(CNIHttpPdu * pReqPdu);
	int HttpDescribe(CNIHttpPdu * pReqPdu);
	int HttpSetup(CNIHttpPdu * pReqPdu);
	int HttpPlay(CNIHttpPdu * pReqPdu);
	int HttpPause(CNIHttpPdu * pReqPdu);
	int HttpGetParameter(CNIHttpPdu * pReqPdu);
	int HttpTeardown(CNIHttpPdu * pReqPdu);
	int HttpSetParameter(CNIHttpPdu * pReqPdu);
	int HttpHeartheat(CNIHttpPdu * pReqPdu);
	int HttpError(CNIHttpPdu * pReqPdu);
	int CheckRtspUri(const char *strUrl);
	int ValidateAuthority(CNIHttpPdu* pReqPdu);
	
public:
	static const char HttpMethodStr[HK_HTTP_METHOD_NR][16]; 
	CHKIoEventHandler *m_BrotherHander;
	int m_RtspOveral;
	int m_XSessionCookie;
	int m_StateCount;
	uint64_t m_KeepAliveNo;
	uint m_StateMask;
	
private:
	MethodFunc m_MethoFunc[HK_HTTP_METHOD_NR+1];
	uint64_t m_SessionId;
	bool m_MediaFlag;
	CHKRtspMedia * m_HKRtspMedia;
	CAuthenticator m_Authenticator;
};

class CHKEventHandlerAccept : public CEventHandlerAccept
{	
public:
	CHKEventHandlerAccept(CIOReactor *reactor, unsigned short port = 8080, unsigned int maxListenNum = 128);
	virtual ~CHKEventHandlerAccept();
	int HKEventHandlerAcceptProc(void *para);
	
private:
};

class CHKHandlerState : public CObject
{
public:
	CHKHandlerState(CHKRtsp *HKRtsp);
	virtual ~CHKHandlerState();

	void CheckState(unsigned int arg);

private:
	CHKRtsp *m_HKRtsp;
};

class CHKRtsp
{
public:
	CHKRtsp();
	~CHKRtsp();

	PATTERN_SINGLETON_DECLARE(CHKRtsp);

	VD_BOOL Start(unsigned short port = 555);
	VD_BOOL Stop();
	
	VD_BOOL PreListAddHandler(CHKIoEventHandler *pHandler);
    VD_BOOL PreListDelHandlet(CHKIoEventHandler *pHandler);
    CHKIoEventHandler *PreListGetHandler(int xSessionCookie);
	
public:
	CNIHttpPdu *m_RtspPdu;
	CNIHttpPdu *m_RtspPduRsp;
	CHKHandlerState *m_HandlerState;
	CIOReactor *m_NetReactor;
    int m_TearDownNo;

private:
	CHKIoEventHandler **m_PreEnventHandlerList;
	CMutex m_Mutex;
};

class CHKUdpEventHandler : public CUdpEventHandler
{
public:
	CHKUdpEventHandler(CIOReactor *reactor, unsigned short port = 0);
	virtual ~CHKUdpEventHandler();
	
	int HKUdpEventHandlerProc(void *para);
	void Notify(int msg, int flag);

public:
	CHKRtspMedia * m_HKRtspMedia;
	
private:
	CMutex m_Mutex;
};

extern int GetKeyValue(const char *src, const char *key, int *value);
extern int HKGetSessionId();

#define g_HKRtsp (*CHKRtsp::instance())

#endif
#endif
