/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: InfoReporting.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __INFO_REPORTING_H__
#define __INFO_REPORTING_H__

#include "MultiTask/Thread.h"
#include "System/BaseTypedef.h"
#include "System/Object.h"
#include "System/Packet.h"
#include "Main.h"

#include "Functions/base64.h"
#include <curl/curl.h>
#include <sys/time.h>
#include <pthread.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include "System/AppEvent.h"
#include "Configs/ConfigGeneral.h"

class InfoReporting : public CThread
{
public:
	PATTERN_SINGLETON_DECLARE(InfoReporting);
	InfoReporting();
	~InfoReporting();

	VD_BOOL Start();
	VD_BOOL Stop();
private:
	void onAppEvent(appEventCode code, int index, appEventAction action, EVENT_HANDLER *param, const CConfigTable* pData);

	int CreateCurlEasy(void *handle);
	int DeleteCurlEasy(void *handle);
	int SendCurlEasy(void *handle);

	int InfoReportingTiming(void* data);
	
	int RssiConversionTodBm(int rssi);

	int GetNetworkConnectMode(void);

	void ThreadProc();
public:

		
private:

	static CMutex m_mutex;
	
	typedef struct {
		CURL *curl;
		curl_mime *mime;
		struct curl_slist *headers;
		int initialized;
		int json_len;
		char json_body[1024];
		long response_code;
	} CurlContext;

	bool m_VideoBlind;
};

#define g_InfoReporting (*InfoReporting::instance())

#endif

