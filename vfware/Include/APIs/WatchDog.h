/************************************************************\
* Copyright (c)2012-2013, Shenzhen Sworix Technology CO.LTD.
* All Rights Reserved.
* 
* FileName: WatchDog.h
* Author: 
* Version: 1.0
* Date: 2012-09-06
* Description: 
* 
\************************************************************/


#ifndef __PAL_WATCHDOG_H__
#define __PAL_WATCHDOG_H__

#ifdef __cplusplus
extern "C" {
#endif

/// \defgroup WatchDogAPI API Watch Dog
/// API.
/// @{

/// 
/// \param 
/// \retval <0 
/// \retval 0 
int WatchdogCreate(void);

/// 
/// \param 
/// \retval <0 
/// \retval 0 
int WatchdogDestory(void);

/// 
/// \param [in] data 
/// \param [in] nBytes 
/// \return 0 
/// \return < 0 
int WatchdogWrite(void* pdata, unsigned int nBytes);

int WatchdogClear(void);

/// @} end of group

#ifdef __cplusplus
}
#endif

#endif 
