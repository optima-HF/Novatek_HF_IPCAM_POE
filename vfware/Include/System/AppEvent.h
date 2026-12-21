/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: AppEvent.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef APP_EVENT
#define APP_EVENT

#include "MultiTask/Guard.h"
#include "MultiTask/Timer.h"
#include "System/pool_allocator.h"
#include "Object.h"
#include "Signals.h"
#include "Configs/ConfigWorksheet.h"
#include "Configs/ConfigEvents.h"

#define MAX_EVENT_LATCH_NUMBER 4

typedef enum app_event_action
{
	appEventStart = 0,		// 
	appEventStop,			// 
	appEventConfig,			// 
	appEventLatch,			// 
	appEventPulse			// 
}appEventAction;

typedef TSignal5<appEventCode, int, appEventAction, const EVENT_HANDLER *, const CConfigTable*> SIG_EVENT;

typedef struct tagEVENT_LATCH
{
	void*	handler;			// 
	SIG_EVENT::SigProc proc;	// 
	int		second;				// 
}EVENT_LATCH;

typedef struct tagEVENT_ACTIVE
{
	VD_BOOL			inSection;			// 
	VD_BOOL			inStopping;			// 
	const EVENT_HANDLER*	parameter;			// 
	const CONFIG_WORKSHEET*	workSheet;			// 
	EVENT_LATCH		latch[MAX_EVENT_LATCH_NUMBER]; // 
	int				latchNumber;		// 
}EVENT_ACTIVE;

typedef struct tagEVENT_INFO
{
	appEventCode	code;
	int				index;
	const EVENT_HANDLER*	parameter;			// 
}EVENT_INFO;

class CAppEventManager : public CObject
{
	typedef std::map<int, EVENT_ACTIVE, std::less<int>, pool_allocator<EVENT_ACTIVE> > MAP_EVENT;

private:
	CAppEventManager(void);
	void onTimer(uint arg);
	void checkTimeSectionAll();

public:
	PATTERN_SINGLETON_DECLARE(CAppEventManager);

	VD_BOOL attach(void* handler, SIG_EVENT::SigProc proc);
	VD_BOOL detach(void* handler, SIG_EVENT::SigProc proc);
	VD_BOOL checkTimeSection(const CONFIG_WORKSHEET *workSheet);
	void notify(appEventCode code, int index = 0, appEventAction action = appEventStart, const EVENT_HANDLER *param = NULL, const CONFIG_WORKSHEET *workSheet = NULL, const CConfigTable* data = NULL);
	static const char*getEventName(appEventCode code);
	void getNextEvent();
	VD_BOOL getNextEvent(void* handler, EVENT_INFO* info);
	void latchEvent(void* handler, SIG_EVENT::SigProc proc, appEventCode code, int index, int second);
	void dump();

private:
	SIG_EVENT m_sigEventHandler;
	MAP_EVENT m_mapEventActive;
	CMutex m_mutex;
	CTimer m_timer;
	SYSTEM_TIME m_oldTime;
	VD_BOOL	m_latchAllowed;		// 
	MAP_EVENT::iterator m_pi;	// 
};

#endif
