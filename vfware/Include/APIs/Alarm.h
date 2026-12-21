/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Alarm.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __PAL_ALARM_H__
#define __PAL_ALARM_H__

#ifdef __cplusplus
extern "C" {
#endif

/// \defgroup AlarmAPI API Alarm
/// 
///	\n :
/// \code
///    ===========================
///                |
///   *AlarmGetInSlots,AlarmGetOutSlots
///                |
///           AlarmCreate
///                |------------+
///       AlarmRead,AlarmWrite  |
///                |------------+
///           AlarmDestory
///                |
///    ===========================
/// \endcode
/// @{


/// 
/// \return 
int AlarmGetInSlots(void);

/// 
/// \return 
int AlarmGetOutSlots(void);

/// 
/// \retval <0 
/// \retval 0 
int AlarmCreate(void);

/// 
/// \retval <0 
/// \retval 0 
int AlarmDestory(void);

/// 
/// \param [out] pData unsigned intunsigned int
///	       100
/// \retval >0  
/// \retval <=0 
int AlarmRead(unsigned int* pData);

/// 
/// \param [in] pData unsigned intunsigned int
///	       10
/// \return >0  
/// \retval <=0 
int AlarmWrite(unsigned int* pData);

/// 
/// \param [out] iValue 10
/// \retval <0 
/// \retval 0 
int ExDeviceReset(unsigned int iValue);

/// GPIO
/// \param [out] pData uintuintGPIO
///        100
///        4GPIObit0
/// \retval 0  
/// \retval <0 
int ExDeviceRead(unsigned char* pData);

/// @} end of group

#ifdef __cplusplus
}
#endif

#endif

