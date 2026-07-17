//
// Message.h
//

#ifndef Message_H
#define Message_H

#if defined(POCO_OS_FAMILY_WINDOWS)
#pragma warning(disable:4786)
#endif 

#include "ez_libs/ez_Poco/Timestamp.h"
#include "ez_libs/ez_Poco/Data.h"
#include <map>


namespace ez_Poco {


class Message
{
public:
	enum Priority
	{
		PRIO_NOLOG = 1,   /// no log
		PRIO_FATAL ,   /// A fatal error. The application will most likely terminate. This is the highest priority.
		PRIO_CRITICAL,    /// A critical error. The application might not be able to continue running successfully.
		PRIO_ERROR,       /// An error. An operation did not complete successfully, but the application as a whole is not affected.
		PRIO_WARNING,     /// A warning. An operation completed with an unexpected result.
		PRIO_NOTICE,      /// A notice, which is an information with just a higher priority.
		PRIO_INFORMATION, /// An informational message, usually denoting the successful completion of an operation.
		PRIO_DEBUG,       /// A debugging message.
		PRIO_TRACE        /// A tracing message. This is the lowest priority.
	};
	
	Message();
		
	Message(const CData& source, const CData& text, Priority prio);
		
	Message(const Message& msg);
		
	Message(const Message& msg, const CData& text);
		
	~Message();
	
	Message& operator = (const Message& msg);
		
	void swap(Message& msg);
		
	void setSource(const CData& src);
		
	const CData& getSource() const;
		
	void setText(const CData& text);
		
	const CData& getText() const;
		
	void setPriority(Priority prio);
		
	Priority getPriority() const;

	const char* getPriority(Priority p) const;
	
	void setTime(const Timestamp& time);
		
	const Timestamp& getTime() const;
		
	void setThread(const CData& thread);
		
	const CData& getThread() const;

	void setTid(Int32 pid);
		
	Int32 getTid() const;
	
	const CData& operator [] (const CData& param) const;
		
	CData& operator [] (const CData& param);

protected:
	void init();
	typedef std::map<CData, CData> StringMap;

private:	
	CData _source;
	CData _text;
	Priority    _prio;
	Timestamp   _time;
	Int32         _tid;
	CData _thread;
	StringMap*  _pMap;
};


//
// inlines
//
inline const CData& Message::getSource() const
{
	return _source;
}


inline const CData& Message::getText() const
{
	return _text;
}


inline Message::Priority Message::getPriority() const
{
	return _prio;
}

inline const CData& Message::getThread() const
{
	return _thread;
}


inline Int32 Message::getTid() const
{
	return _tid;
}


inline void swap(Message& m1, Message& m2)
{
	m1.swap(m2);
}


}


#endif 

