/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Mouse.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __PAL_MOUSE_H__
#define __PAL_MOUSE_H__

#ifdef __cplusplus
extern "C" {
#endif

/// \defgroup MouseAPI API Mouse
/// API
///	\n :
/// \code
///    ===========================
///                |
///           MouseCreate
///                |--------+
///           MouseGetData  |
///                |--------+
///           MouseDestory
///                |
///    ===========================
/// \endcode
/// @{

#define MOUSE_LBUTTON			0x1			///< 
#define MOUSE_RBUTTON			0x2			///< 
#define MOUSE_MBUTTON			0x4			///< 
#define MOUSE_TOUCHSCREEN		0x80		///< 

/// 
typedef struct MOUSE_DATA
{
	/// 310\b MOUSE_XXX
	/// 10
	///  
	unsigned char	key;

	/// x[-127,128]
	signed char		x;

	/// y[-127,128]
	signed char		y;

	/// [-127,128]
	signed char		z;

	/// x
	unsigned short	ax;

	/// y
	unsigned short	ay;	
} MOUSE_DATA;


/// 
/// 
/// \param 
/// \retval <0 
/// \retval 0 
int MouseCreate(void);


/// 
/// 
/// \param 
/// \retval <0 
/// \retval 0 
int MouseDestory(void);


/// 
/// 500ms
/// 
/// \param [out] pData MOUSE_DATA
/// \retval 0 
/// \retval <0 
int MouseGetData(MOUSE_DATA * pData);

/// @} end of group

#ifdef __cplusplus
}
#endif

#endif 
