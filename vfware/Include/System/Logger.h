/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Logger.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

//
// Logger.h
//


#ifndef Logger_H
#define Logger_H


#ifdef DBG_PROXY
#include "LogChannel.h"
#include "ez_libs/ez_Poco/Message.h"
#include "ez_libs/ez_Poco/singletonholder.h"
#include "ez_libs/ez_Poco/exception.h"
#include "ez_libs/ez_Poco/AutoPtr.h"
#include <map>
#include <list>
#include <cstddef>
#include <stdio.h>
#include <stdarg.h>
#include <sstream>
using std::string;



#define  DefaultLogger \
	Logger::defaultLogger


/// 
/// Class Logger
/// It is used for log
class Logger
{
public:
	Logger();
	
	~Logger();

	void addChannel(LogChannel *channel);

	
		/// Valid values are:
		///   - fatal
		///   - critical
		///   - error
		///   - warning
		///   - notice
		///   - information
		///   - debug
		///   - trace
	void setLevel(const string& level);

		/// Get the level
	Int32 getLevel() const;

	void nolog(const string& msg);

	void fatal(const string& msg);

	void critical(const string& msg);

	void error(const string& msg);

	void warning(const string& msg);

	void notice(const string& msg);

	void information(const string& msg);

	void debug(const string& msg);

	void Trace(const string& msg);

	void log(const string& text, Message::Priority prio);

	//telnet
	 int SetTelnetOut(CSearialTelNetOut* serial);

	static Logger& defaultLogger();
private:
	
		/// Set the level
	void setLevel(Int32 level);
		
protected:
	LogChannel*    m_pChannelConsole;
	LogChannel*    m_pChannelFile;
	
	Int32         m_level;

	mutable CMutex      m_mapMtx;
private:
	public:
	typedef AutoPtr<LogChannel> ChannelPtr;
	typedef std::list<ChannelPtr>  ChannelList;

	ChannelList m_channelList;
	string m_name;
};


///
///
/// eg.
/// _LogFatal<<10<<_LogFatalEnd;
/// _LogFatal<<"name:"<<12345<<" "<<"value:"<<12.123<<" "<<_LogFatalEnd;
///

#define LogStart\
		do{\
			std::ostringstream str("logger");\
			str
			

#define LogEnd(x) \
			 " [file:" << (strrchr(__FILE__, '/') + 1) << " line:" << __LINE__<<"]\n"; \
			 Logger::defaultLogger().x(str.str());\
			 str.str("");\
			}while(0);

#define 	_LogNolog  			LogStart 
#define 	_LogNologEnd 			LogEnd(nolog)

#define 	_LogFatal  			LogStart 
#define 	_LogFatalEnd 			LogEnd(fatal)

#define 	_LogCritical  			LogStart 
#define 	_LogCriticalEnd 		LogEnd(critical)

#define 	_LogError  			LogStart 
#define 	_LogErrorEnd 			LogEnd(error)

#define 	_LogWarning  		LogStart 
#define 	_LogWarningEnd 		LogEnd(warning)

#define 	_LogNotice  			LogStart 
#define 	_LogNoticeEnd 		LogEnd(notice)

#define 	_LogInformation  		LogStart 
#define 	_LogInformationEnd 	LogEnd(information)

#define 	_LogDebug  			LogStart 
#define 	_LogDebugEnd 		LogEnd(debug )

#define 	_LogTrace  			LogStart 
#define 	_LogTraceEnd 		LogEnd(Trace)


/// Throw log macro
#define core_throw(e)\
		_LogFatal<<" Exception:"<<#e<<" "<<_LogFatalEnd \
		throw e

#define core_throw_null()\
		_LogFatal<<" Exception"<<_LogFatalEnd \
		throw 

#define core_assert(cond) \
	if (0==cond) \
	{\
		core_throw(AssertionViolationException(#cond));\
	}


#define core_check_ptr(ptr) \
	if (0==ptr) \
	{\
		core_throw(NullPointerException(#ptr)); \
	}
		

#endif 


#endif 

