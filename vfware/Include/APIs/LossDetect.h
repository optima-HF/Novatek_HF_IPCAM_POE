/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: LossDetect.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __PAL_LOSSDETECT_H__
#define __PAL_LOSSDETECT_H__

#ifdef __cplusplus
extern "C" {
#endif

/// \defgroup LossDetectAPI API Loss Detect
/// 
///	\n :
/// \code
///    ===========================
///                |
///        *LossDetectGetCaps
///                |
///         LossDetectCreate
///    +-----------|
///    |   LossDetectGetState
///    +-----------|
///       LossDetectDestory
///                |
///    ===========================
/// \endcode
/// @{

/// 
typedef struct LOSS_DETECT_CAPS
{
	unsigned int Enabled;		///< 10
}LOSS_DETECT_CAPS;


/// 
/// 
/// \param 
/// \retval <0 
/// \retval 0 
int LossDetectCreate(void);


/// 
/// 
/// \param 
/// \retval <0 
/// \retval 0 
int LossDetectDestory(void);


/// 
/// 
/// \param [out] pData unsigned intunsigned int
///        10
///        0
/// \retval 0  
/// \retval <0  
int LossDetectGetState(unsigned int* pData);


/// 
/// 
/// \param [out] pCaps LOSS_DETECT _CAPS
/// \retval 0  
/// \retval <0  
int LossDetectGetCaps(LOSS_DETECT_CAPS * pCaps);

/// @} end of group

#ifdef __cplusplus
}
#endif

#endif 
