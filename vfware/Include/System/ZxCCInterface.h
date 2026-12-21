/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: ZxCCInterface.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

// ZxCCInterface.h: interface for the CZxCCInterface class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(_ZXCCINTERFACE_H_0FDB9174_9DF3_45ED_897F_12954628446F__INCLUDED_)
#define _ZXCCINTERFACE_H_0FDB9174_9DF3_45ED_897F_12954628446F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifdef DBG_PROXY
#include "ez_libs/ez_Poco/Data.h"
#include "ez_libs/ez_Poco/Types.h"
#include <list>
#include "MultiTask/Mutex.h"

namespace ez_Poco{

const char* const OPT_BEGIN = " -";
const int MAX_IMPLEMENT = 50;

class CCmdStream
{
	friend class CZxCCInterface;
public:
	CCmdStream();
	~CCmdStream();

	static CCmdStream & Instance();
    static void CloseSingleton();

	const char *GetContent()
	{
		return m_Content.c_str();
	}

	CCmdStream& operator<<(short _X)
	{
		m_Content+=CData(_X);
		return (*this);
	};
	
	CCmdStream& operator<<(unsigned short _X)
	{
		m_Content+=CData(_X);
		return (*this);
	};
		
	CCmdStream& operator<<(int _X)
	{
		m_Content+=CData(_X);
		return (*this);
	};
	
	CCmdStream& operator<<(unsigned int _X)
	{
		m_Content+=CData((unsigned long)_X);
		return (*this);
	};
	
	CCmdStream& operator<<(long _X)
	{
		m_Content+=CData((int)_X);
		return (*this);
	};
	
	CCmdStream& operator<<(unsigned long _X)
	{
		m_Content+=CData(_X);
		return (*this);
	};

	CCmdStream& operator<<(double _X)
	{
		m_Content+=CData(_X);
		return (*this);
	};
	
	CCmdStream& operator<<(const char * _X)
	{
		m_Content+=_X;
		return (*this);
	};

	CCmdStream& operator<<(const char _X)
	{
		m_Content+=_X;
		return (*this);
	};

protected:
	void Clear()
	{
		m_Content.erase();
	}

private:
	CData m_Content;
	static CCmdStream* s_Instance;
};


class CCmd
{
public:
	CCmd(const char* pcmd);
	virtual ~CCmd();
	CData Cmdname();
	CData GetValue();
	CData GetOpt(const char* opt);
	bool  HasOpt(const char* opt);

private:
	CData m_cmd;
	int  GetOptPos(const char* opt);
};

/**
 * @class ZxCCInterface
 * @brief 
 *
 *
 */
class CICCInterface
{
public:
	// -1
	virtual int OnCommand(CCmd &command) = 0;
	virtual ~CICCInterface(){};
};

class CSearialTelNetOut;
class CZxCCInterface  
{
public:
	CZxCCInterface();
	virtual ~CZxCCInterface();

	static CZxCCInterface* Instance();
    static void CloseSingleton();

	void SetImplement(CICCInterface* pImp);
	void ExecuteCommand(const char* pcmd);

	int InsertOutList(CSearialTelNetOut* out);
	int SendOut(const char* out, int len);
//	int SetLogLevel(const char* level);
private:
	static CZxCCInterface* s_Instance;
	CICCInterface* m_pImp[MAX_IMPLEMENT];
	void ShowHelp();
	

	std::list<CSearialTelNetOut*> m_outList;
	CMutex m_mutex;

};

class CSearialTelNetOut
{
public:
	virtual ~CSearialTelNetOut() {}
	virtual int SendOut(const char* content, int len) = 0;
protected:
private:
};

};
#endif

#endif // !defined(_ZXCCINTERFACE_H_0FDB9174_9DF3_45ED_897F_12954628446F__INCLUDED_)
