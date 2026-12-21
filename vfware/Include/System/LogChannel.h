/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: LogChannel.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

//
// LogChannel.h
//


#ifndef LogChannel_H
#define LogChannel_H


#ifdef DBG_PROXY
#include "ez_libs/ez_Poco/Message.h"
#include "ez_libs/ez_Poco/RefCountedObject.h"
#include "ZxCCInterface.h"
using ez_Poco::RefCountedObject;


class LogChannel: public RefCountedObject
{
public:
	LogChannel();
	
	virtual const char* name() const;
	
	virtual void open();
		
	virtual void close();
		
	virtual void log(const Message& msg) ;
		
	virtual void setProperty(const CData name, const CData value);

	virtual CData getProperty(const CData& name) const;


	//telnet
	virtual int SetTelnetOut(CSearialTelNetOut* serial)
	{
		return 0;
	};
		
protected:
	virtual ~LogChannel();
	
private:
	LogChannel(const LogChannel&);
	LogChannel& operator = (const LogChannel&);
};


#endif 


#endif 

