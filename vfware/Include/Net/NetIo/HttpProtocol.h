/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: HttpProtocol.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef _HTTPPROTOCOL_H__
#define _HTTPPROTOCOL_H__

typedef enum
{
	eHttpMethod = 0,
	eHttpGet,
	eHttpPost,
	eHttpOptions,
	eHttpDescribe,
	eHttpAnnounce,
	eHttpSetup,
	eHttpPlay,
	eHttpPause,
	eHttpGetParameter,
	eHttpTeardown,
	eHttpRspHttp,
	eHttpRspHttp11,
	eHttpRspRtsp,
	eHttpRspSip,
	eHttpRegister,
	eHttpInvite,
	eHttpCancel,
	eHttpAck,
	eHttpBye,
	eHttpInfo,
	eHttpMessage,
	eHttpSubscribe,
	eHttpNotify,
	eHttpHeartbeat,

	eHttpFrom,
	eHttpTo,
	eHttpCseq,
	eHttpCallID,
	eHttpContact,
	eHttpContentType,
	eHttpContentLength,
	eHttpUrl,
	eHttpVia,
	eHttpVontentTypeString,
	eHttpAccept,
	eHttpUserAgent,
	eHttpHost,
	eHttpXClientAddress,
	eHttpXTransactionID,
	eHttpSetCookie,
	eHttpDate,
	eHttpServer,
	eHttpPublic,
	eHttpCookie,
	eHttpAcceptEncoding,
	eHttpAcceptLanguage,
	eHttpAllow,
	eHttpBandwidth,
	eHttpBlockSize,
	eHttpScale,
	eHttpSpeed,
	eHttpConference,
	eHttpConnection,
	eHttpContentBase,
	eHttpContentEncoding,
	eHttpContentLanguage,
	eHttpRange,
	eHttpRtpInfo,
	eHttpSession,
	eHttpTimestamp,
	eHttpTransport,
	eHttpWwwAuthenticate,
	eHttpAuthorization,
	eHttpUnsupport,
	eHttpVary,
	eHttpExpires,
	eHttpLastModified,
	eHttp_x_Cache_Control,
	eHttp_x_Accept_Retransmit,
	eHttp_x_Accept_Dynamic_Rate,
	eHttp_x_Dynamic_Rate,
	eHttpXSequence,
	eHttpx_sessioncookie,
	eHttpSoapAction,
	eHttpSupported,
    eHttpMin_SE,
    eHttpEvent,
    eHttpMax_Forwards,
    eHttpSession_Expire,
	eHttpNr,
}eFieldType;

typedef struct
{
	int fieldNum;
	int fieldLen;
	int bodyLen;
}sHttpCfg;

#endif /*_HTTPPROTOCOL_H_*/

