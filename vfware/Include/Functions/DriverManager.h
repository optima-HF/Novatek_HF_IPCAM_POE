/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: DriverManager.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __DRIVER_MANAGER_H__
#define __DRIVER_MANAGER_H__

#include "System/DVRDEF.H"
#include "APIs/Ide.h"
#include "System/File.h"
#include "WFS/wfs.h"
#include "System/DHFile.h"
#include "System/Log.h"
#include "System/Signals.h"
#include "MultiTask/Thread.h"
#include "MultiTask/Mutex.h"
#include "MultiTask/Guard.h"
#include "MultiTask/Timer.h"
#include "Devices/DeviceManager.h"
#include "Configs/ConfigEvents.h"

typedef enum _hdd_alarm_type
{
	TYPE_HDD_ERROR = 0,
	TYPE_HDD_NOSPACE,
	TYPE_HDD_NONE,
}HDD_ALARM_TYPE;
class CDriverManager : public CThread
{
	friend void dhfile_hook_wakeup(uint disk_no);
	friend void dhfile_hook_lock();
	friend void dhfile_hook_unlock();

	
public:
	PATTERN_SINGLETON_DECLARE(CDriverManager);
	CDriverManager();
	virtual ~CDriverManager();
	
	typedef TSignal2<uint, int>::SigProc SIG_HDDALARM_BUFFER;
	VD_BOOL Start();
	VD_BOOL Stop();	
	
	//
	void InitializeFS();
	uint GetFSError();
	void UpdateState();
	VD_BOOL ScanDisk(DISK_ERROR_INFO64 *pError);
	VD_BOOL IsFull(uint *stat, uint driver_type = DRIVER_READ_WRITE);
	VD_BOOL IsSnapExist();
	VD_BOOL IsFormatDriver();
	VD_BOOL GetIdeInfo(IDE_INFO64 *pide_info);
	VD_BOOL GetDriverInfo(uint disk_no,uint part,DRIVER_INFO *pdriver_info);
	VD_BOOL SetDriverType(uint disk_no,uint part,uint driver_type);	
	VD_BOOL GetDriverType(uint disk_no,uint part,uint* pdriver_type);
	VD_BOOL FormatDisk(uint disk_no);
	
	VD_BOOL FormatDriver(uint disk_no,uint part);
	VD_BOOL ParoleDriver(uint disk_no,uint part);
	VD_BOOL GetDriverSection(uint disk_no,uint part, uint index, DRIVER_SECTION *pdriver_section);
	VD_BOOL GetFSInfo(SYS_USE_INFO *info);
	VD_BOOL WakeupCurrDriver();

	//
	void StartHddAlm();
	void OnHddAlmTimer(uint param);

	//
	void NotifyHDDError(appEventCode appCode);
	void NotifyHDDSpace(int iPercent);
	void NotifyHDDNone();
	void NotifyHDDState();//
	//[B208] SD(NTFS/exFAT/)1
	int GetSdNeedFormat(char *fsName, int nameLen);

	//! 
	void SetAlarmState(VD_BOOL bState);

	//! 
	VD_BOOL GetAlarmState();

	//add by nike.xie 2009-07-08  
	VD_BOOL GetHDDNotExistFlag();
	VD_BOOL CheckHDDNotExist();

	//
	uint GetHDDErrorState(int type);		//;type == 0----type == 1----

	// 
	void onConfigStorageNotExist(CConfigStorageNotExist* pConfig, int& ret);
	void onConfigStorageFailure(CConfigStorageFailure* pConfig, int& ret);
	void onConfigStorageLowSpace(CConfigStorageLowSpace* pConfig, int& ret);

	//status 0-SD,1-SD
	int SetSdStatus(int status);
private:	
	void ThreadProc();
	VD_BOOL Dispatch(VD_MSG &msg);


public:
	VD_BOOL       m_bSnapExist;	
private:
	CMutex	m_Mutex;
	CTimer 	m_TimerHDDAlarm;	

	CDHFile m_DHFile;
	VD_BOOL	m_bHDDLowerAlarmed; 		//
	VD_BOOL	m_bStopHDDRrrorAlarm;		//
	VD_BOOL	m_bStopNOHDDAlarm;			//

	VD_BOOL      m_bHDDNotExistFlag;              //add by nike.xie 2009-07-08 

	uint m_dwHddErrState;				//
	uint m_dwHddSpaceState;			//

	
	uint  m_dwFSError;
	uint  m_dwFull[DRIVER_TYPE_NR];
	
	VD_BOOL	m_AlarmState;
	VD_BOOL      m_bFormatDriver;   //
	
	CConfigStorageNotExist	m_configStorageNotExist;	/*!<  */
	CConfigStorageFailure	m_configStorageFailure;		/*!<  */
	CConfigStorageLowSpace	m_configStorageLowSpace;	/*!<  */
};
#define g_DriverManager (*CDriverManager::instance())
#endif// __DRIVER_MANAGER_H__

