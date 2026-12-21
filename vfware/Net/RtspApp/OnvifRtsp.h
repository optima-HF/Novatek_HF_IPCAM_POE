/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: OnvifRtsp.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef ONVIF_RTSP_H__
#define ONVIF_RTSP_H__

#include <APIs/Types.h>
#include "Net/NetIo/NetIo.h"
#include <Net/NetIo/HttpPdu.h>
#include <MultiTask/Mutex.h>
#include <MultiTask/Guard.h>
#include <MultiTask/Thread.h>
#include "OnvifStreamMedia.h"
#include "System/DigestAuthenticator.h"

class COnvifRtsp;

typedef enum
{
    RTSP_OVER_TCP = 0,
	RTSP_OVER_UDP,
	RTSP_OVER_HTTP,
}RTSP_OVER_TYPE;

typedef enum
{
	HTTP_METHOD_GET = 0,
	HTTP_METHOD_POST,
	HTTP_METHOD_OPTIONS,
	HTTP_METHOD_DESCRIBE,
	HTTP_METHOD_SETUP,
	HTTP_METHOD_PLAY = 5,
	HTTP_METHOD_PAUSE,
	HTTP_METHOD_GET_PARAMETER,
	HTTP_METHOD_TEARDOWN,
	HTTP_METHOD_SET_PARAMETER,
	HTTP_METHOD_NR
}HTTP_METHOD;

class COnvifIoEventHandler : public CIoEventHandler
{
public:
	typedef int (COnvifIoEventHandler::*MethodFunc)(CNIHttpPdu * pReqPdu);

public:
	COnvifIoEventHandler(CIOReactor *reactor, unsigned short port = 0);
	virtual ~COnvifIoEventHandler();
	int OnvifIoEventHandlerProc(void *para);
	void SetMediaFlag(bool flag);
	int Process();
	void SetStreamMedia(COnvifRtspMedia* media);
	COnvifRtspMedia * GetStreamMedia();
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
	int HttpError(CNIHttpPdu * pReqPdu);
	int CheckRtspUri(const char *strUrl);
	int ValidateAuthority(CNIHttpPdu* pReqPdu);
	
public:
	static const char HttpMethodStr[HTTP_METHOD_NR][16]; 
	COnvifIoEventHandler *m_BrotherHander;
	int m_RtspOveral;
	int m_XSessionCookie;
	int m_StateCount;
	uint64_t m_KeepAliveNo;
	uint m_StateMask;
	
private:
	MethodFunc m_MethoFunc[HTTP_METHOD_NR+1];
	uint64_t m_SessionId;
	bool m_MediaFlag;
	COnvifRtspMedia * m_OnvifRtspMedia;
	CAuthenticator m_Authenticator;
};

class COnvifEventHandlerAccept : public CEventHandlerAccept
{	
public:
	COnvifEventHandlerAccept(CIOReactor *reactor, unsigned short port = 8080, unsigned int maxListenNum = 128);
	virtual ~COnvifEventHandlerAccept();
	int OnvifEventHandlerAcceptProc(void *para);
	
private:
};

class CHandlerState : public CObject
{
public:
	CHandlerState(COnvifRtsp *onvifRtsp);
	virtual ~CHandlerState();

	void CheckState(unsigned int arg);

private:
	COnvifRtsp *m_OnvifRtsp;
};

class COnvifRtsp
{
public:
	COnvifRtsp();
	~COnvifRtsp();

	PATTERN_SINGLETON_DECLARE(COnvifRtsp);

	VD_BOOL Start(unsigned short port = 555);
	VD_BOOL Stop();
	
	VD_BOOL PreListAddHandler(COnvifIoEventHandler *pHandler);
    VD_BOOL PreListDelHandlet(COnvifIoEventHandler *pHandler);
    COnvifIoEventHandler *PreListGetHandler(int xSessionCookie);
	
public:
	CNIHttpPdu *m_RtspPdu;
	CNIHttpPdu *m_RtspPduRsp;
	CHandlerState *m_HandlerState;
	CIOReactor *m_NetReactor;
    int m_TearDownNo;

private:
	COnvifIoEventHandler **m_PreEnventHandlerList;
	CMutex m_Mutex;
};

class COnvifUdpEventHandler : public CUdpEventHandler
{
public:
	COnvifUdpEventHandler(CIOReactor *reactor, unsigned short port = 0);
	virtual ~COnvifUdpEventHandler();
	
	int OnvifUdpEventHandlerProc(void *para);
	void Notify(int msg, int flag);

public:
	COnvifRtspMedia * m_OnvifRtspMedia;
	
private:
	CMutex m_Mutex;
};

extern int GetKeyValue(const char *src, const char *key, int *value);
extern int OnvifGetSessionId();


#define g_OnvifRtsp (*COnvifRtsp::instance())

#endif
