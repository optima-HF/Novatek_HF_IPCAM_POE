/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Cmos.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __PAL_CMOS_H__
#define __PAL_CMOS_H__

#ifdef __cplusplus
extern "C" {
#endif

/// \defgroup CMOSAPI API CMOS
/// CMOSAPICMOS
/// 32, RTC
/// @{


/// CMOS
/// 
/// \param [in] offs 
/// \param [out] pdat 
/// \param [in] len 
/// \retval 0  
/// \retval <0  
int CMOSRead(int offs, void * pdat, int len);


/// CMOS
/// 
/// \param [in] offs 
/// \param [in] pdat 
/// \param [in] len 
/// \retval 0  
/// \retval <0  
int CMOSWrite(int offs, void * pdat, int len);

/// @} end of group

#ifdef __cplusplus
}
#endif

#endif 
