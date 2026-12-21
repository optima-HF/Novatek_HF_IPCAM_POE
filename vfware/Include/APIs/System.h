/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: System.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __PAL_SYSTEMM_H__
#define __PAL_SYSTEMM_H__

#include "Types.h"
#include <pthread.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/// 1024
typedef struct SystemInfo
{
	/// 
	char processor[32];

	/// 
	char serialNumber[32];

	/// type_serialsIPC_F725
	char deviceType[32];

	/// xx.xx20
	/// 1.00
	char hardwareVersion[8];

	/// 
	char appAutoStart; 
	
	/// 
	char reserved[916];
}SystemInfo;


/// 
typedef struct SYSTEM_CAPS
{
	/// Kilo-Bytes
	unsigned int MemoryTotal;

	/// Kilo-Bytes
	unsigned int MemoryLeft;
	
	unsigned int Reserve6;	//
	unsigned char Reserve5; //

	unsigned char HasAudioBoard;	 //

	unsigned char Reserve4; //
	unsigned char Reserve3; //

	unsigned char HasPtzBoard; //

	unsigned char Reserve2; //

	unsigned char HasNatFunc; //NAT ,10
	unsigned char HasPIPFunc; //PIP ,10
	unsigned char HasSpotFunc; //SPOT ,10
	unsigned char HasIntelFunc; // ,10

	unsigned char Reserve1; //
	unsigned char Reserve0; //

	unsigned char HasJPEGFunc; //JPEG ,10
	unsigned char HasAudioFunc; // ,10
	unsigned char FrontSwithType; //
	unsigned char HasNoCvbsFunc; //CVBS
	unsigned char HasCombEncFunc; //
	unsigned char HasTwoWayComFunc; //2
	unsigned char HasPOEFunc; //POE

	unsigned char reserved;
}SYSTEM_CAPS;


/// 
enum system_upgrade_state
{
	SYSTEM_UPGRADE_OVER = 0,
	SYSTEM_UPGRADE_INIT = 1,
	SYSTEM_UPGRADE_RUNNING = 2
};

typedef struct tagSYSTEM_PRODUCT_INFO
{
	unsigned char	date[4];
	unsigned char	ad;
	unsigned char	oem;
	unsigned char	version;
	unsigned char	diskNum;
	char 			ext_info[18];
	char			reserved[10];
}SYSTEM_PRODUCT_INFO;

typedef struct tagSYSTEM_SLOTS_INFO
{
	int				boardid;
	unsigned char	video;
	unsigned char	audio;
	unsigned char	almin;
	unsigned char	almout;
	unsigned char	ptz;
	unsigned char	cvbs;
	char			resv[6];
}SYSTEM_SLOTS_INFO;

int SystemTimeToTimestamp(SYSTEM_TIME *time, time_t *timestamp);

/// , 
/// ,, .
/// 
/// \param [out] pTime SYSTEM_TIME
/// \retval 0  
/// \retval <0  
int SystemGetCurrentTime(SYSTEM_TIME * pTime);


/// 
/// 
/// \param [in] pTime SYSTEM_TIME
/// \retval 0  
/// \retval <0  
int SystemSetCurrentTime(SYSTEM_TIME * pTime);


/// 
/// 
/// \param 
/// \return 
/// \note 49.7
uint64_t SystemGetMSCount(void);


/// , 
/// 
/// \param 
/// \return 
uint64_t SystemGetUSCount(void);


/// CPU
/// 
/// \param 
/// \return CPU
int SystemGetCPUUsage(void);

/// CPU
/// 
/// \param 
/// \return 0, <0 
int SystemBindCPU_T(int cpu_id, pthread_t tid);

/// CPU
/// 
/// \param 
/// \return 0, <0 
int SystemBindCPU_P(int cpu_id, pid_t pid);

/// 
/// 
/// \param [out] pCaps SYSTEM_CAPS
/// \retval 0  
/// \retval <0  
SYSTEM_CAPS *SystemGetCaps(void);

//,
unsigned long long sys_getTimeTick();

//,
unsigned long long sys_checkLostMscTime(unsigned long long checkTime);


/// 
/// 
/// \param [in] dwMilliSeconds 
void SystemMsSleep(unsigned int dwMilliSeconds);


/// 
void SystemUSleep(unsigned int dwMicroSeconds);


/// 
/// 
/// \param [in] dwFrequence 
/// \param [in] dwDuration 
void SystemBeep(unsigned int dwFrequence, unsigned int dwDuration );

/// 
void SystemReboot(void);

/// 
void SystemShutdown(void);

/// shell.
int SystemShell(const char * pcmd);

/// B220: drop clean page cache directly (no fork, no sync).
int SystemDropCaches(void);

/// pname()PID.
int SystemGetPID(const char * pname);

/// killpid.
int SystemKillPID(const int pid);

/// killpname().
int SystemKillName(const char * pname);


int SystemGetProductInfo(SYSTEM_PRODUCT_INFO *pInfo);
int SysGetHWSlots(SYSTEM_SLOTS_INFO *slotInfo);
int SystemGetDeviceType(char* type, int len);
int SystemGetSupportPad(unsigned int *pad, int len);

int SystemGetCloudId(unsigned char* CloudId);

int SystemGetCloudIdV2(unsigned char* CloudId);

/// 
unsigned char SystemReadRegister(unsigned char port, unsigned char bit, int setdir);

/// 
void SystemWriteRegister(unsigned char port, unsigned char bit, unsigned char value, int setdir);

/// 
void ApplicationRestart(void);


/// 
void ApplicationExit(void);

/// 
/// \return 0 
/// \return < 0 
int CryptoCreate(void);

/// 
/// \return 0 
/// \return < 0 
int CryptoDestory(void);

/// ,12832
/// \param [in] zone (0 ... 3)
/// \param [in] wdata 
/// \param [in] len 
/// \return 
int CryptoWrite(int zone, const unsigned char *wdata, int len);

/// 12832
/// \param [in] zone (0 ... 3)
/// \param [out] wdata 
/// \param [in] len 
/// \return 
int CryptoRead(int zone, unsigned char *rdata, int len);

/// 
int CryptoFuse(void);

int CheckSystemReset(void);

//0-(), 1-, -1-
int CheckSystemDoorBell(void);

//RTC,0-,1-
int CheckRtcSupport();

//Software clock fallback for boards without a working RTC (persisted in /mnt/mtd/Config/softclock.bin)
//SoftClockSave: store current UTC (async-signal-safe), SoftClockEstimate: estimate current UTC at boot, 0 if unknown
//SoftClockStart: start the periodic saver thread
int SoftClockSave(void);
long SoftClockEstimate(long floor_utc);
int SoftClockStart(void);

/// @} end of group

#ifdef __cplusplus
}
#endif

#endif
