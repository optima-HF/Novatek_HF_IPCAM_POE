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

