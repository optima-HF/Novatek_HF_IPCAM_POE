/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: LogFileChannel.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

//
// LogFileChannel.h
//


#ifndef LogFileChannel_H
#define LogFileChannel_H


#ifdef DBG_PROXY
#include "LogChannel.h"



class  LogFileChannel:public LogChannel
{
public:
	LogFileChannel();
	virtual ~LogFileChannel();
public:
	virtual void open();
		
	virtual void close();
	
	virtual const char* name() const;
	virtual void log(const Message& msg) ;

private:
	FILE *m_pFile;
};

#endif


#endif

