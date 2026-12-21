/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: DevAlarm.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __DEV_ALARM_H__
#define __DEV_ALARM_H__

#include "APIs/Alarm.h"
#include "System/Object.h"
#include "System/DVRDEF.H"

class CDevAlarm : public CObject
{
public:
	PATTERN_SINGLETON_DECLARE(CDevAlarm);
	CDevAlarm();
	virtual ~CDevAlarm();
	static int GetInSlots ();	// 
	static int GetOutSlots();	// 
	uint GetResetState();		// 
	uint GetInState();			// 
	uint GetOutState();		// 
	void SetOutState(uint dwState);			// 
	void AlarmOut(uint dwChannel, VD_BOOL bOpen);	// slot

	uint GetDoorBellState();		// 
protected:
private:
	uint m_dwResetState;		// 
	uint m_dwInState;			// 
	uint m_dwOutState;			// ,1
	uint m_dwSponsor[32];		// 
	uint m_dwDoorBellState;		// 
};

#endif// __DEV_ALARM_H__
