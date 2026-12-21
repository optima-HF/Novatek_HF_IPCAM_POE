/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: IntAlarm.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __INTELLIGENT_ALARM_API_H__
#define __INTELLIGENT_ALARM_API_H__


#ifdef __cplusplus
extern "C" {
#endif

/// \def group Intelligent Alarm API API Intelligent Alarm
/// 
///	\n :
/// \code
///    ===========================
///                |
///        *IntelligentAlarmGetCaps
///                |
///         IntelligentAlarmCreate
///    +-----------|
///    |   IntelligentAlarmGetEvent
///    |   IntelligentAlarmSetState
///    +-----------|
///       IntelligentAlarmDestory
///                |
///    ===========================
/// \endcode
/// @{

/// 
typedef struct Intelligent_Alarm_CAPS
{
	unsigned int number;		///< n0
}Intelligent_Alarm_CAPS;


/// 
/// 
/// \param 
/// \retval <0 
/// \retval 0 
int IntelligentAlarmCreate(void);


/// 
/// 
/// \param 
/// \retval <0 
/// \retval 0 
int IntelligentAlarmDestory(void);


/// 
/// 
/// \param [in] serverip saviaip
/// \param [out] pData 810
/// \retval 0  
/// \retval <0  
int IntelligentAlarmGetEvent(IPADDR serverip, int *pData);


/// 
/// 
/// \param [in] serverip saviaip
/// \param [in] State 810
/// \retval 0  
/// \retval <0  
int IntelligentAlarmSetState(IPADDR ip, int State);


/// 
/// 
/// \param [out] pCaps Intelligent_Alarm _CAPS
/// \retval 0  
/// \retval <0  
int IntelligentAlarmGetCaps(Intelligent_Alarm_CAPS * pCaps);

/// @} end of group

#ifdef __cplusplus
}
#endif

#endif //__Intelligent_Alarm_API_H__

