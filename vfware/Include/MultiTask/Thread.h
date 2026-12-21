/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Thread.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef _THREAD_H_
#define _THREAD_H_

#include "APIs/Thread.h"
#include "System/Object.h"
#include "Guard.h"
#include "MsgQue.h"
#include <string>
#include "MultiTask/Mutex.h"

typedef void (CObject:: * ASYNPROC)(uint wParam);

class CThread : public CObject
{
	friend void ThreadBody(void *pdat);
	friend class CThreadManager;

public:
	CThread(const char*pName, int nPriority, int nMsgQueSize = 0, uint dwStackSize = 0);
	virtual ~CThread();
	VD_BOOL CreateThread();
	VD_BOOL DestroyThread(VD_BOOL bWaited = FALSE);
	VD_BOOL IsThreadOver();
	VD_BOOL WaitThreadGone(int timeoutMs, const char *who);
	int	GetThreadID();
	VD_BOOL VD_SendMessage (uint msg, uint wpa = 0, uint lpa = 0, uint priority = 0);
	VD_BOOL VD_RecvMessage (VD_MSG *pMsg, VD_BOOL wait = TRUE);
	void QuitMessage ();
	void ClearMessage();
	uint GetMessageCount();
	virtual void ThreadProc() = 0;
	int SetThreadName(const char*pName);
	void actionThreadName();
	int ShareSocket(int nSocket);
	void SetTimeout(uint milliSeconds);
	VD_BOOL IsTimeout();

protected:
	volatile VD_BOOL	m_bLoop;
	volatile VD_BOOL	m_bWaitThreadExit;
private:
	int		m_nPriority;
	uint	m_dwStackSize;
	VD_HANDLE	m_hThread;
	int		m_ID;
	char	m_Name[32];
	CMsgQue* m_pMsgQue;
	CThread* m_pPrev;		//
	CThread* m_pNext;		//
	CSemaphore m_cSemaphore;	// 
	uint64_t	m_expectedTime;	//0
	CSemaphore m_desSemaphore;
	CMutex m_Mutex;
	volatile bool m_bDesSemForbidPend; //!m_desSemaphorepend
	volatile int m_nBodyActive; //B229: number of ThreadBody instances still touching this object (last access clears it)
};

class Threadlet;

class PooledThread : public CThread
{
	friend class CThreadManager;
	friend class Threadlet;

public:
	PooledThread();
	~PooledThread();
	void ThreadProc();

private:
	CObject *m_obj;
	ASYNPROC m_asynFunc;
	uint m_param;
	CSemaphore m_semaphore;
	PooledThread* m_nextPooled;
	Threadlet* m_caller;
};

class Threadlet
{
	friend class PooledThread;

public:
	Threadlet();
	~Threadlet();
	VD_BOOL run(VD_PCSTR name, CObject * obj, ASYNPROC asynProc, uint param, uint timeout);
	VD_BOOL isRunning();
	void CancelAndWait();

private:
	PooledThread* m_thread;
	VD_BOOL m_cancelRequested;
	VD_BOOL m_destroying;
	VD_BOOL m_waiting;
	CSemaphore m_done;
	static CMutex m_mutex;	///< ThreadletPooledThread
	//CMutex m_mutex;
};

class CThreadManager : public CObject
{
	friend class CThread;
	friend class PooledThread;
	friend class Threadlet;
	friend void ThreadBody(void *pdat);

public:
	PATTERN_SINGLETON_DECLARE(CThreadManager);
	CThreadManager();
	~CThreadManager();

	void RegisterMainThread(int id);
	VD_BOOL HasThread(CThread *pThread);
	std::string DumpThreads();
	VD_BOOL GetTimeOutThread(std::string  &threadName);

private:
	VD_BOOL AddThread(CThread *pThread);
	VD_BOOL RemoveThread(CThread *pThread);
	PooledThread * GetPooledThread();
	void ReleasePooledThread(PooledThread* pThread);

private:
	CThread* m_pHead;
	PooledThread* m_headPooled;
	CMutex m_Mutex;
	int m_mainThreadID;
};

#define g_ThreadManager (*CThreadManager::instance())

#endif //_THREAD_H_


