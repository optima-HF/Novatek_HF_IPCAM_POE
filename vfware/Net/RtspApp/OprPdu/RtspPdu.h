/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: RtspPdu.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#pragma once

#include <iostream>
#include <sstream>
#include <map>
#include <list>
#include <string>

using namespace std;

#include "RtspHttp.h"

#define VAP_INVALID_VALUE   -2

enum RTSP_METHOD
{
	RTSP_OPTIONS = 0,
	RTSP_DESCRIBE,
	RTSP_SETUP,
	RTSP_PLAY,
	RTSP_RECORD,
	RTSP_PAUSE = 5,
	RTSP_GET_PARAMETER,
	RTSP_SET_PARAMETER,
	RTSP_TEARDOWN,
	RTSP_ANNOUNCE,
	RTSP_REDIRECT,
	RTSP_METHOD_NUM
};
extern const char rtspStrFlag[RTSP_METHOD_NUM][16];

typedef struct _tagLineNode
{
	std::string szNodeName;
	std::string szContent;
} LINE_NODE;

class CRtspPdu
{
public:
	CRtspPdu();
	~CRtspPdu();
	static CRtspPdu* createPduWith(std::string strMethod);
	static CRtspPdu* createAck(CRtspPdu* pReqPdu);
	static CRtspPdu* createAckWithPdu(CRtspPdu* pReqPdu, std::string strMethod);

	/*--->*/
	bool parseBody(const std::string &strData);

	/*--->*/
	std::string& packetBody();

	//A=xx&B=xx...,A=xx\r\nB=xx...
	std::string getLineData(char * pTagName);
	int getLineData(char* pTagName,int& iValue);
	//A=xx
	bool addLineData(const char* tagName, const char* tagValue, int iLen);
	bool addLineData(const char* tagName,  int iValue);

	/* Rtsp*/
	std::string GetMethod(){return m_strMethod;}
	void SetMethod(const std::string &strMethod){m_strMethod = strMethod;}

	RtspHTTPCommon* GetHdr(){return m_pHttpHdr;}
	void SetHdr(RtspHTTPCommon* pHdr){m_pHttpHdr = pHdr;}

private:
	void ParseLine(const char* tagSplit="\r\n");

	std::string m_strMethod;	/* *//*RTSP“Method”*/
	RtspHTTPCommon* m_pHttpHdr;

	/* tagA=xx&tagB=xx,tagA=xx\r\ntagB=xx*/
	std::list<LINE_NODE> m_nodelist; /* A=xx&B=xx */
	std::string m_lineStr;
	std::string m_lineValue;
};

