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

