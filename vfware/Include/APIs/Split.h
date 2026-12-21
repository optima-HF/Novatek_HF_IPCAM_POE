/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Split.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __PAL_SPLIT_H__
#define __PAL_SPLIT_H__

#include "Types.h"

#ifdef __cplusplus
extern "C" {
#endif

/// \defgroup SplitAPI API Split
/// Z
///	\n :
/// \code
///    ================================
///                |
///          SplitGetCaps
///                |
///           SplitCreate
///                |-------------+
///          SplitSetVstd        |
///          SplitCombine        |
///        SplitGetRect          |
///       SplitGetBlankRects     |
///       SplitGetFullRect       |
///                |-------------+
///          SplitDestory
///                |
///    ================================
/// \endcode
/// @{

/// 
typedef struct SPLIT_CAPS
{
	/// splitt1
	/// 0
	unsigned int dwCombine;
}SPLIT_CAPS;

/// 
enum split_combine_t
{
	/// 
	SPLIT1,

	/// 00-112-3
	///	\n :
	/// \code
	/// +-------------+
	/// |------+------|
	/// | 1    |   2  |
	/// |------+------|
	/// +-------------+
	/// \endcode
	SPLIT2,	
	
	/// 2*200-314-7
	SPLIT4,
	
	/// 0-70-7
	/// 8-158-15
	/// 8
	///	\n :
	/// \code
	/// +--------------------+------+
	/// |                    |  2   |
	/// |                    |------|
	/// |         1          |  3   |
	/// |                    |------|
	/// |                    |  4   |
	/// |------+------+------|------|
	/// |  8   |  7   |  6   |  5   |
	/// +------+------+------+------+
	/// \endcode
	SPLIT8,

	/// 3*300-7
	/// 18-15
	SPLIT9,	

	/// 4*400-15116-31
	/// 
	SPLIT16,

	/// 
	///	\n :
	/// \code
	/// +-------------+
	/// | 1           |
	/// |      +------|
	/// |      |   2  |
	/// +------+------+
	/// \endcode
	SPLITPIP,

	/// 658
	SPLIT6,

	SPLIT12,
	

	/// 
	SPLIT_NR,		
};


/// 
/// 
/// \param 
/// \retval <0 
/// \retval 0 
int SplitCreate(void);


/// 
/// 
/// \param 
/// \retval <0 
/// \retval 0 
int SplitDestory(void);


/// 
/// 
/// \param [in] dwStandard video_standard_t
/// \retval 0  
/// \retval <0  
int SplitSetVstd(unsigned int dwStandard);	


/// 
/// 
/// \param [in] dwMode splitt
/// \param [in] dwIndex 
/// \retval 0  
/// \retval <0  
int SplitCombine(unsigned int dwMode, unsigned int dwIndex);


/// 
/// 
/// \param [in] channel 
/// \param [out] pRect VIDEO_RECT
/// \retval 0  
/// \retval <0  
int SplitGetRect(int channel, VIDEO_RECT * pRect);


///  98
///  4 
/// 
/// 
/// \param [out] pRect VIDEO_RECT
///        
/// 	   
/// \retval <0   
/// \retval >=0  
int SplitGetBlankRects(VIDEO_RECT * pRect);


/// , , , 
/// 9,9, 
/// 
/// \param [out] pRect VIDEO_RECT
/// \retval <0   
/// \retval >=0  
int SplitGetFullRect(VIDEO_RECT * pRect);


/// 
/// 
/// \param [out] pCaps SPLIT_CAPS
/// \retval 0  
/// \retval <0  
int SplitGetCaps(SPLIT_CAPS * pCaps);

/// @} end of group

#ifdef __cplusplus
}
#endif

#endif 
