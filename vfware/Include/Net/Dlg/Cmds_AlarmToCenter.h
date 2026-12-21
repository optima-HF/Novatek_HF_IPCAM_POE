/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Cmds_AlarmToCenter.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

/********************************************************************
created:	2008/01/12
created:	12:1:2008   10:21
filename: 	e:\code\mnt\src\BaseA6\Net\Cmds_AlarmToCenter.h
file path:	e:\code\mnt\src\BaseA6\Net
file base:	Cmds_AlarmToCenter
file ext:	h
author:		

purpose:	
*********************************************************************/

#ifndef _CMDS_ALARMTOCENTER_H
#define _CMDS_ALARMTOCENTER_H

#include "MultiTask/Thread.h"
#include "System/AppEvent.h"

//!  
typedef struct __config_alarm_info_t
{
	// 
	uint	 iAlarmType;
	// 
	int	iAlarmMask;
}CONFIG_ALARM_INFO_T;

class CmdsAlarmToCenter : public CThread
{
private:
	enum alarm_type_to_center
	{
		alarm_type_to_center_reserved = 0,
		alarm_type_to_center_extern,
		alarm_type_to_center_motion,
		alarm_type_to_center_loss,
		alarm_type_to_center_blind,
		alarm_type_to_center_audio,
		alarm_type_to_center_diskfull,
		alarm_type_to_center_diskerror,
		alarm_type_to_center_485error,
		alarm_type_to_center_232error,
	#ifdef FUNCTION_SAVIA_INTELLIGENT
		alarm_type_to_center_intelligent = 10,//add by ilena zhou 2009-12-13
	#endif		
		alarm_type_to_center_region,
		alarm_type_to_center_tripwire,
		alarm_type_to_center_special = 150,
		alarm_type_to_center_com,
		alarm_type_to_center_gps = 155,
		alarm_type_to_center_boshi,
		alarm_type_to_center_files = 159,
	};
public:
	//!
	PATTERN_SINGLETON_DECLARE(CmdsAlarmToCenter);

	CmdsAlarmToCenter();

	~CmdsAlarmToCenter();

  	bool Start();

private:
	//!
	void ThreadProc(void);
	
	//!, 
	void ProcessAlarmInfo(appEventAction action, appEventCode code, int index);	

	//!,,
	void onAppEvent(appEventCode code, int index, appEventAction action, EVENT_HANDLER *param, const CConfigTable* data = NULL);

private:
	uint m_eventState[appEventAll];
};

#define g_AlarmToCenter (*CmdsAlarmToCenter::instance())

#endif
