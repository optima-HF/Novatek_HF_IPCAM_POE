/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: General.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __GENERAL_H__
#define __GENERAL_H__

#include "Language.h"
#include "MultiTask/Timer.h"
#include "Record.h"
#include "System/Log.h"
#include "Configs/ConfigLocation.h"

class CGeneral : public CObject
{
public:
	PATTERN_SINGLETON_DECLARE(CGeneral);
	CGeneral();
	virtual ~CGeneral();
	
	VD_BOOL Start();
	VD_BOOL Stop();

	/** Re-apply ROI map from saved VideoRoimap config (call after encode channels are ready, e.g. after SetFormat). */
	void ApplyRoimapConfig();
	
//	uint GetStandbyTime();

	//! , iToleranceSeconds
	VD_BOOL UpdateSystemTime(SYSTEM_TIME *systime, int iToleranceSeconds = 0);

	void OnDetect(uint arg);
private:

	//! Location
	void onConfigLocation(CConfigLocation& cCfgLocation, int& ret);
	void onConfigRoimap(CConfigVideoRoimap& cCfgRoimap, int& ret);

private:
	CConfigLocation		m_CCfgLocation;
	CConfigVideoRoimap	m_CCfgRoimap;
	CTimer				m_DetectTimer;				/*!<  */
	DHTIME				m_DHTime;				/*!<  */
	CMutex				m_UpdateTimeMutex;			/* , */
};

#define g_General (*CGeneral::instance())

#endif// __GENERAL_H__
