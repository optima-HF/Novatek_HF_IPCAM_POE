/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: BlindDetect.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __PAL_BLINDDETECT_H__
#define __PAL_BLINDDETECT_H__

#ifdef __cplusplus
extern "C" {
#endif

/// \defgroup BlindDetectAPI API Blind Detect
/// 
///	\n :
/// \code
///    ===========================
///                |
///        *BlindDetectGetCaps
///                |
///         BlindDetectCreate
///    +-----------|
///    |   BlindDetectGetState
///    |   BlindDetectSetParameter
///    +-----------|
///       BlindDetectDestory
///                |
///    ===========================
/// \endcode
/// @{

/// 
typedef struct BLIND_DETECT_CAPS
{
	unsigned int Enabled;			///< 10
}BLIND_DETECT_CAPS;

/// 
typedef struct BLIND_DETECT_PARAM
{
	unsigned char	Level;            	///< 	0 - 3 // 0 - 30
	int		Enable;				///< 10
}BLIND_DETECT_PARAM;


/// 
/// 
/// \param 
/// \retval <0 
/// \retval 0 
int BlindDetectCreate(void);


/// 
/// 
/// \param 
/// \retval <0 
/// \retval 0 
int BlindDetectDestory(void);


/// 
/// 
/// \param [out] pData unsigned intunsigned int
///       100
/// \retval 0  
/// \retval <0  
int BlindDetectGetState(unsigned int* pData);


/// 
/// 
/// \param [in] channel 
/// \param [in] pParam BLIND_DETECT_ Param
/// \retval 0  
/// \retval <0  
int BlindDetectSetParameter(int channel, BLIND_DETECT_PARAM *pParam);


/// 
/// 
/// \param [out] pCaps BLIND_DETECT _CAPS
/// \retval 0  
/// \retval <0  
int BlindDetectGetCaps(BLIND_DETECT_CAPS * pCaps);

/// @} end of group

#ifdef __cplusplus
}
#endif

#endif 
