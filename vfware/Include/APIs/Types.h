/************************************************************\
* Copyright (c)2012-2013, Shenzhen Sworix Technology Technology CO.LTD.
* All Rights Reserved.
* 
* FileName: Types.h
* Author: 
* Version: 1.0
* Date: 2012-09-06
* Description: 
* 
\************************************************************/


#ifndef __PAL_TYPES_H__
#define __PAL_TYPES_H__


/// 
typedef struct tagSYSTEM_TIME
{
	int  year;		///<    
	int  month;		///< January = 1, February = 2, and so on.   
	int  day;		///<    
	int  wday;		///< Sunday = 0, Monday = 1, and so on   
	int  hour;		///<    
	int  minute;	///<    
	int  second;	///<    
	int  isdst;		///<    
} SYSTEM_TIME;

/// 
/// - , , 
/// , , , 
/// ;
/// - , , 
/// (0, 0, RELATIVE_MAX_X, RELATIVE_MAX_Y), 
/// , 1. (
/// aw*ah):
/// (ax, ay)(rx, ry):
/// \code
/// rx = ax * RELATIVE_MAX_X / aw;
/// ry = ay * RELATIVE_MAX_Y / ah;
/// \endcode
/// (rx, ry)(ax, ay):
/// \code
/// ax = rx * aw / RELATIVE_MAX_X;
/// ay = ry * ah / RELATIVE_MAX_Y;
/// \endcode
/// :
/// \code
/// #define RELATIVE_MAX_X 8192
/// #define RELATIVE_MAX_Y 8192
/// \endcode
///
typedef struct VIDEO_RECT
{
	unsigned short	left;			///< x
	unsigned short	top;			///< y
	unsigned short	right;			///< x
	unsigned short	bottom;			///< y
}VIDEO_RECT;

typedef struct {
	int left;
	int top;
	int right;
	int bottom;
}RECT_T;

#endif
