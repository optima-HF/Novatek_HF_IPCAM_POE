/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Object.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __OBJECT_H__
#define __OBJECT_H__
//LE0 S2L
#include <string.h>
#include "MultiTask/Mutex.h"

class CObject {
public:
	CObject(){};
	virtual ~CObject(){};
};

#if 1
/////////////////////////////////////////////////
///////////////// ()
#define PATTERN_SINGLETON_DECLARE(classname)	\
static CMutex singMutex;                        \
static classname * instance();

#define PATTERN_SINGLETON_IMPLEMENT(classname)	\
CMutex classname::singMutex;					\
classname * classname::instance()				\
{												\
	static classname * _instance = NULL;		\
	if( NULL == _instance)						\
	{											\
		singMutex.Enter();						\
		if(NULL == _instance)					\
		{										\
			_instance = new classname;			\
		}										\
		singMutex.Leave();						\
	}											\
	return _instance;							\
}
/////////////////////////////////////////////////
#else
/////////////////////////////////////////////////
///////////////// 
#define PATTERN_SINGLETON_DECLARE(classname)	\
static classname * instance();

#define PATTERN_SINGLETON_IMPLEMENT(classname)	\
classname * classname::instance()		\
{												\
	static classname * _instance = NULL;		\
	if( NULL == _instance)						\
	{											\
		_instance = new classname;				\
	}											\
	return _instance;							\
}
/////////////////////////////////////////////////
#endif

/////////////////////////////////////////////////////
///////////////// 
#define USE_POOL_ALLOCATOR(classname)				\
static void * operator new(size_t size)				\
{													\
	static	pool_allocator<classname> a;			\
	if (size != sizeof(classname))					\
		return ::operator new(size);				\
	return a.allocate(1);							\
}													\
static void operator delete(void *p, size_t size)	\
{													\
	static	pool_allocator<classname> a;			\
	if (p == 0) return;								\
	if (size != sizeof(classname)) {				\
		::operator delete(p);						\
		return;                        				\
	}												\
	a.deallocate((classname *) p, size);			\
}													\
static void setAllocatorChunk(size_t n)				\
{													\
	static	pool_allocator<classname> a;			\
	a.setchunksize(n);								\
}													\
/////////////////////////////////////////////////////

// Join two variables
#define MACRO_JOIN( X, Y ) MACRO_DO_JOIN( X, Y )
#define MACRO_DO_JOIN( X, Y ) MACRO_DO_JOIN2(X,Y)
#define MACRO_DO_JOIN2( X, Y ) X##Y

// Useful objects & functions
template<class T>
struct strless{
	inline bool operator()(const T& x, const T& y) const
	{
		return (strcmp(x ,y) < 0);
	}
};

#endif// __OBJECT_H__

