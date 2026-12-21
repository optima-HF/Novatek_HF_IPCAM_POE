/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: AutoMaintain.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __AUTOMAINTAIN_H__
#define __AUTOMAINTAIN_H__


#include "System/File.h"
#include "MultiTask/Timer.h"
#include "Configs/ConfigAutoMaintain.h"

//
enum auto_reboot_day 
{
	DAY_NERVER = 0,		//
	EVERYDAY,			//
	SUNDAY,			  //
	MONDAY,       //
	TUESDAY,      //
	WEDNESDAY,    //
	THURSDAY,     //
	FRIDAY,       //
	SATURDAY     //
};

enum auto_delete_file_time
{
	TIME_NERVER = 0,	  //
	ONE_DAY,      //24
	TWO_DAY,      //48
	THREE_DAY,    //72
	FOUR_DAY,     //96
	ONE_WEEK,     //
	ONE_MONTH		//
};

enum maintain_type
{
	MAINTAIN_REBOOT,
	MAINTAIN_DELETE_FILES,

	MAINTAIN_TYPES,
};

const char * const AUTO_VERSION="0308";

#define AUTO_CUR_VERSION ((uint)((uint)'A'<<24 | (uint)'T'<<16 | (uint)'O'<<8 | (uint)AUTO_VERSION))

//struct CONFIG_AUTO
//{
//	VER_CONFIG verConfig;		/*!  */
//	int		AutoRebootDay;		/*! 0-, 1-, 2-, 3-,..... */
//	int		AutoRebootTime;		/*! 0-0:00 1-1:00,........23-:23:00 */
//	int		AutoDeleteFilesTime;	/*! 0-, 1-24H, 2-48H, 3-72H, 4-96H, 5-ONE WEEK, 6-ONE MONTH */
//};

typedef void (CObject:: * MAINTAINPROC)(uint wParam);

class CAutoMaintain : CObject
{
public:
	PATTERN_SINGLETON_DECLARE(CAutoMaintain);
	CAutoMaintain();
	~CAutoMaintain();
	void Start();
//	BOOL SaveAutoConfig(CONFIG_AUTO * pconAuto);
//	BOOL LoadAutoConfig(CONFIG_AUTO * pconAuto);
	void OnConfigAutoMaintain(CConfigAutoMaintain& config, int& ret);

	void CheckTimer();

private:
	void OnReboot(uint par);
	void OnTimer(uint par);
//	BOOL ReadConfig();
	VD_BOOL IsMaintainNow(int iMaintainType);
//	void OnConChanged();
    void OnDelOldFile(uint par);

protected:
private:
	MAINTAINPROC m_pfnMaintain[MAINTAIN_TYPES];
	SYSTEM_TIME m_LastTime[MAINTAIN_TYPES];
	CTimer m_timerAuto;
	CFile m_fileAutoConfig;
	//CONFIG_AUTO m_conAuto;
	//CONFIG_AUTO m_conDefaultAuto;
	CConfigAutoMaintain m_ConfigAutoMaintain;

	int						m_productCode;
	int						m_customCode;

	int						m_NormallyFlag;
	int						m_CheckTimerFailedCount;
	
	CMutex m_mutexCout;
};

#define g_AutoMaintain (*CAutoMaintain::instance())

#endif
