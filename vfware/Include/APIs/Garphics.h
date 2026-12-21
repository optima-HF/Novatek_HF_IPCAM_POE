/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Garphics.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __PAL_GRAPHICS_H__
#define __PAL_GRAPHICS_H__

#include "Types.h"

#ifdef __cplusplus
extern "C" {
#endif

/// \defgroup GraphicsAPI API Graphics
/// FrameBufferOverlay
/// 
/// \n :
/// \code
///    =========================================
///                   |                         
///             GraphicsCreate                  
///         +---------|------------------+      
///         |   GraphicsSetVstd          |
///         |         |            GraphicsSetAlpha
///         |  GraphicsGetBuffer  GraphicsSetColorKey
///         |         |                  |   
///         +---------|------------------+  
///            GraphicsDestory                  
///                   |                         
///    =========================================
/// \endcode
/// @{

/// 
typedef struct GRAPHICS_SURFACE
{
	unsigned char *mem;	///< 
	unsigned char *mem0;	///< 
	unsigned char *mem1;	///< 
	int pitch;	///< 
	int width;	///< 
	int height;	///< 
	int format;	///< graphics_color_format_t
} GRAPHICS_SURFACE;

/// 
enum graphics_color_format_t{  
	GRAPHICS_CF_RGB555,	///< 16XRRRRRGG GGGBBBBB
	GRAPHICS_CF_RGB565,	///< 16RRRRRGGG GGGBBBBB
};

/// 
/// 
/// \param 
/// \retval <0 
/// \retval 0 
int GraphicsCreate(void);

/// 
/// 
/// \param 
/// \retval <0 
/// \retval 0 
int GraphicsDestory(void);

/// 
/// 
/// \param [in]  dwStandard video_standard_t
/// \retval 0  
/// \retval <0  
int GraphicsSetVstd(unsigned int dwStandard);	

/// 
/// 
/// \param [out] pBuffer GRAPHICS_SURFACEGDI
///        GDIGDI
///        GDI
/// \retval 0  
/// \retval <0  
int GraphicsGetBuffer(GRAPHICS_SURFACE * pBuffer);

/// 
/// 
/// \param [in] alpha 
///        0-255
/// \param [in] delta 
///        0
/// \retval 0  
/// \retval <0  
int GraphicsSetAlpha(int alpha, int delta);

/// 
/// 
/// 
/// \param [in] dwKeyLow 160x00BBGGRR
/// \param [in] dwKeyHigh 160x00BBGGRR
/// \retval 0  
/// \retval <0  
int GraphicsSetColorKey(unsigned int dwKeyLow, unsigned int dwKeyHigh);

/// 
/// 
/// \param [in] x x
/// \param [in] y y
/// \retval 0  
/// \retval <0  
int GraphicsSetCursorPos(int x, int y);

/// GUI
/// \param [in] w x
/// \param [in[ h y
/// \return 0 
/// \retval < 0 
int GraphicsSetResolution(int w, int h);

/// OSD
/// \param [in] rect 
/// \param [in] resv 
/// \return 0 
/// \retval < 0 
int GraphicsDeFlicker(RECT_T *rect, int level);

/// @} end of group

#ifdef __cplusplus
}
#endif

#endif 
