/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Play.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __PAL_VIDEODEC_H__
#define __PAL_VIDEODEC_H__

#include "Types.h"

#ifdef __cplusplus
extern "C" {
#endif

/// \defgroup PlayAPI API Play
/// 
///	\n :
/// \code
///    =======================================================
///                   |                            
///	         *PlayGetChannels       
///             PlayGetCaps            
///                   |                            
///              PlayCreate                      
///       +-----------|      
///       |      PlaySetVstd                 	
///       |           |           	 
///       |       PlayStart       
///       | +---------|-------------+--------------+     
///       | |         |(Data)       |(Ctrl)        |(Ctrl)
///       | |   PlayGetBuffer   PlayPause     PlaySetRect          
///       | |         |             |        PlaySetVolume
///       | |    PlayPutBuffer  PlayStep      PlayGetTime
///       | |         |             |       PlaySetDirection
///       | |    PlaySetEof     PlayResume   PlaySetSpeed
///       | |     PlayFlush         |              |
///       | +---------|-------------+--------------+          
///       |        PlayStop   
///       +-----------|      
///              PlayDestory                       
///                   |                            
///    =======================================================
/// \endcode
/// @{

enum search_type
{
	BY_TIME = 0,
	BY_CARD,
	BY_MAX,
};

/// 
typedef struct PLAY_BLOCK
{
	/// 
	unsigned int		length;

	/// 0
	/// 
	int			offset;		
}PLAY_BLOCK;

/// 
typedef struct PLAY_CAPS
{
	/// play_speed_t
	/// 10
	unsigned int ForwardSpeed;

	/// play_speed_t
	/// 10
	unsigned int BackwardSpeed;

	/// play_direction_t
	/// 10
	unsigned int StepDirection;

	/// 0-1-
	unsigned char  VolumeControl;

	/// 
	unsigned char  Reserved[3];		
}PLAY_CAPS;

/// 
enum play_speed_t {
	PLAY_SPEED_SLOW4,		///< 4
	PLAY_SPEED_SLOW3,		///< 3
	PLAY_SPEED_SLOW2,		///< 2
	PLAY_SPEED_SLOW1,		///< 1
	PLAY_SPEED_NORMAL,		///< 
	PLAY_SPEED_FAST1,		///< 1
	PLAY_SPEED_FAST2,		///< 2
	PLAY_SPEED_FAST3,		///< 3
	PLAY_SPEED_FAST4		///< 4
};

/// 
enum play_direction_t {	
	PLAY_DIRECTION_FORWARD,	///< 
	PLAY_DIRECTION_BACKWARD	///< 
};


/// 1
/// PlayGetChannels2
/// 001123
/// 
/// 
/// 
/// \param 
/// \return
int PlayGetChannels(void);


/// 
/// 
/// \param [in] channel 
/// \retval <0 
/// \retval 0 
int PlayCreate(int channel);


/// 
/// 
/// \param [in] channel 
/// \retval <0 
/// \retval 0 
int PlayDestory(int channel);


/// , EOF, TOF.
/// 
/// \param [in] channel 
/// \retval 0  
/// \retval <0  
int PlayStart(int channel);


/// 
/// 
/// \param [in] channel 
/// \retval 0  
/// \retval <0  
int PlayStop(int channel);


/// 
/// 
/// \param [in] channel 
/// \retval 0  
/// \retval <0  
int PlayPause(int channel, int iStillShow);


/// 
/// 
/// \param [in] channel 
/// \retval 0  
/// \retval <0  
int PlayResume(int channel);


/// I
/// 
/// \param [in] channel 
/// \retval 0  
/// \retval <0  
int PlayFlush(int channel);


/// EOF, 
/// PlayGetBuffer, pBlock
/// 0, , .
///
/// \param [in] channel 
/// \param [out] pBlock PLAY_BLOCK
///        PlayPutBuffer
/// 	   API
///        
/// \retval 0  0
/// \retval <0   /// \see   PlaySetEof, PlaySetTof, PlayPutBuffer
int PlayGetBuffer(int channel, PLAY_BLOCK *pBlock);


/// , 
/// 
/// \param [in] channel 
/// \param [in] pBuffer 
/// \param [in] dwCount 
/// \retval 0  
/// \retval <0  
int PlayPutBuffer(int channel, unsigned char * pBuffer, unsigned int dwCount);


/// 
/// 
/// \param [in] channel 
/// \param [in] dwSpeed \a  play_speed_t 
///       
/// \retval 0  
/// \retval <0  
int PlaySetSpeed(int channel, unsigned int dwSpeed);


/// 
/// 
/// 
/// \param [in] channel 
/// \param [in] pSourceRect 
/// \param [in] pDestRect 
/// \retval 0  
/// \retval <0  
int PlaySetRect(int channel, VIDEO_RECT *pSourceRect, VIDEO_RECT *pDestRect);


/// 
/// 
/// \param [in] channel 
/// \param [in] dwStandard 
/// \retval 0  
/// \retval <0  
int PlaySetVstd(int channel,unsigned int dwStandard);


/// 
/// 
/// \param [in] channel 
/// \param [in] dwDirection play_direction_t
/// \retval 0  
/// \retval <0  
/// \see play_direction_t
int PlaySetDirection(int channel, unsigned int dwDirection);


/// 
/// 
/// \param [in] channel 
/// \param [in] dwLVolume 0-100
/// \param [in] dwRVolume 0-100
/// \retval 0  
/// \retval <0  
int PlaySetVolume(int channel, unsigned int dwLVolume, unsigned int dwRVolume);


/// 
/// 
/// 
/// 
/// \param [in] channel 
/// \param [in] dwFrames 
/// \retval 0  
/// \retval <0  
int PlayStep(int channel, unsigned int dwFrames);


/// 
/// , 
/// ,, .
/// 
/// \param [in] channel 
/// \param [out] pTime SystemTime
/// \retval 0  
/// \retval <0  
int PlayGetTime(int channel, SYSTEM_TIME* pTime);


/// 
/// 
/// \param [in] channel 
/// \param [in] iLevel 1-4
/// \retval 0  
/// \retval <0  
int PlaySetQuality(int channel, int iLevel);


/// 
/// 
/// \param [out] pCaps PLAY_CAPS
/// \retval 0  
/// \retval <0  
int PlayGetCaps(PLAY_CAPS * pCaps);


/// End of File
///  
/// 
/// \param [in] iChannel 
/// \param [in] bIsEof true-FALST-
/// \retval 0  
/// \retval <0  
/// \see	PlayGetBuffer, PlayStart
void PlaySetEof(int iChannel, int bIsEof);

/// .
/// 
/// \param [in] color 160x00BBGGRR
/// \retval 0  
/// \retval <0  
int PlaySetBkColor(unsigned int color);


/// Tail of File
/// Tof 
///  
/// 
///
/// \param [in] channel 
/// \param [in] bIsTof true-FALST-
/// \retval 0  
/// \retval <0  /// \see	PlayGetBuffer, PlayStart
int PlaySetTof(int channel, int bIsTof);

/// @} end of group

#ifdef __cplusplus
}
#endif

#endif 
