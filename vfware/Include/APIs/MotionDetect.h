/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: MotionDetect.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __PAL_MOTIONDETECT_H__
#define __PAL_MOTIONDETECT_H__

#ifdef __cplusplus
extern "C" {
#endif

/// \defgroup MotionDetectAPI API Motion Detect
/// 
///	\n :
/// \code
///    ============================
///                  |
///         *MotionDetectGetCaps
///                  |
///          MotionDetectCreate
///     +------------|
///     |   MotionDetectGetState
///     | MotionDetectSetParameter
///     |   MotionDetectGetResult
///     |   MotionDetectShowHint
///     +------------|
///         MotionDetectDestory
///                  |
///    ============================
/// \endcode
/// @{

/// 
typedef struct MOTION_DETECT_PARAM
{
	/// 
	int		iLevel;

	/// 1
	/// 0unsigned int
	/// 017
	/// 
	unsigned int	win[32];

	/// 
	unsigned char	sensitiveness;

	/// 
	unsigned char	fieldinterval;

	/// 10
	int		enable;
}MOTION_DETECT_PARAM;

/// 
typedef struct MOTION_DETECT_RESULT
{
	/// 1
	/// 0unsigned int
	/// 017
	/// 
	unsigned int	win[18];
}MOTION_DETECT_RESULT;

/// 
typedef struct MOTION_DETECT_CAPS
{
	unsigned int Enabled;			///< 10
	unsigned int GridLines;		///< 
	unsigned int GridRows;			///< 
	unsigned char  Result;			///< 
	unsigned char  Hint;				///< 
}MOTION_DETECT_CAPS;


/// 
/// 
/// \param 
/// \retval <0 
/// \retval 0 
int MotionDetectCreate(void);


/// 
/// 
/// \param 
/// \retval <0 
/// \retval 0 
int MotionDetectDestory(void);


/// 
/// 
/// \param [out] pData unsigned intunsigned int
///        10
///        0
/// \retval 0  
/// \retval <0  
int MotionDetectGetState(unsigned int* pData);


/// 
/// 
/// \param [in] channel 
/// \param [in] pResult MOTION_DETECT_RESULT
/// \retval 0  
/// \retval <0  
int MotionDetectGetResult(int channel, MOTION_DETECT_RESULT *pResult);


/// 
/// 
/// \param [in] channel 
/// \param [in] enable 10
/// \retval 0  
/// \retval <0  
int MotionDetectShowHint(int channel, int enable);


/// 
/// 
/// \param [in] channel 
/// \param [in] pParam MOTION_DETECT_PARAM
/// \retval 0  
/// \retval <0  
int MotionDetectSetParameter(int channel, MOTION_DETECT_PARAM *pParam);


/// 
/// 
/// \param [out] pCaps MOTION_DETECT_CAPS
/// \retval 0  
/// \retval <0  
int MotionDetectGetCaps(MOTION_DETECT_CAPS * pCaps);

/// @} end of group

#ifdef __cplusplus
}
#endif

#endif 
