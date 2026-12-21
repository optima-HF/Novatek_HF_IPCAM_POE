/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: LogConsoleChannel.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

//
// LogConsoleChannel.h
//


#ifndef LogConsoleChannel_H
#define LogConsoleChannel_H


#ifdef DBG_PROXY
#include "LogChannel.h"



class  LogConsoleChannel:public LogChannel
{
public:
	LogConsoleChannel();
	virtual ~LogConsoleChannel();
public:
	virtual const char* name() const;
	virtual void log(const Message& msg) ;

	virtual int SetTelnetOut(CSearialTelNetOut* serial);
private:
	CSearialTelNetOut* m_telnetOut;

};


#endif

#endif

