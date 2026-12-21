/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: va.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

/******************************************************************************
	created:	2009/11/30
	created:	30:11:2009   11:26
	filename: 	\src\valib\inc\va.h
	file path:	\src\valib\inc
	file base:	va
	file ext:	h
	author:		MAWEI
	
	purpose:
	note:12-29
******************************************************************************/

#ifndef __VA_H__
#define __VA_H__

//#ifndef WIN32

#ifdef __cplusplus
extern "C" {
#endif
#ifdef WIN32_DLL
#ifdef VA_EXPORTS
#define VA_API __declspec(dllexport)
#else
#define VA_API __declspec(dllimport)
#endif
#else
#define VA_API
#endif

#define VA_CH_NO 16

//()
#define Need_VideoQuality	 0x1
//()
#define Need_MoitionAnalyze	 0x2

#define VS_SHAKE			0x1
#define VS_FLOST			0x2
#define VS_LIGHT			0x4
#define VS_DARK				0x8
#define VS_NOISE			0x10
#define VS_SIMPLE			0x20

typedef struct VA_RECT
{
	unsigned char left;
	unsigned char top;
	unsigned char right;
	unsigned char bottom;
}VA_RECT;

typedef struct VA_LINE
{
	unsigned char	A_X;	
	unsigned char	A_Y;	
	unsigned char   B_X;
	unsigned char   B_Y;
}VA_LINE;

typedef enum RECTTYPE 
{
	VA_RL_NOT_USED,
	VA_RL_RECT,
	VA_RL_REV_RECT,
	VA_RL_LINE,
	VA_RL_REV_LINE
}RECTTYPE;

typedef struct VA_RECT_LINE
{
	unsigned char state;//RECTTYPE	
	union
	{
		VA_RECT mrect;
		VA_LINE mline;
	}type_t;

#ifdef WIN32
}VA_RECT_LINE;
#else
}__attribute__ ((packed)) VA_RECT_LINE;
#endif

typedef struct VA_CAMMOVE{
	unsigned short			h;	
	unsigned short			v;	
}VA_CAMMOVE;

typedef struct 
{
	int		 		nWidth;				// 	
	int				nHeight;			// 
	unsigned char * data_y;				// y
	int				time_interval;		// 
	unsigned int    Resize;				//  CIF01D112
	unsigned int    taskmsk;			// 
	VA_RECT_LINE	mrectline[16];		// 
	unsigned int	va_arg0;			// 0
	unsigned int	va_arg1;			// 1
	unsigned int	va_arg2;			// 
	unsigned int	va_arg3;			// 
	int				rsv[60];			// 
} VA_INPUT_PARAM;

typedef struct 
{
//Need_VideoQuality
	unsigned int	VideoState;			//
	unsigned int	VideoState_rsv1;	//
	unsigned int	VideoState_rsv2;	//
	unsigned int	VideoState_rsv3;	//
//Need_MoitionAnalyze
	unsigned short	HitStateInfor[4];	//
	VA_CAMMOVE		CameraMotion;		//
	unsigned int	NumObj;				//
//
	int				rsv[32];			// 
	void* 			pY;					// y
	int 			nWidth;				// 
	int 			nHeight;			// 
	unsigned char * VA_test_data1;		// 
	unsigned char * VA_test_data2;		// 
}VA_OUTPUT_PARAM;


/* $Function		:	VA_Process
== ============================================================================
== Description		:	
== Return			:	0			- 
==					:	<0 			-  
= ============================================================================
*/
VA_API int VA_Process(void* handle, VA_INPUT_PARAM* deci, VA_OUTPUT_PARAM* deco);
/* $Function		:	VA_lib_Open
== ============================================================================
== Description		:	
== Return			:	>  0			- 
==					:	== 0			- 
= ============================================================================
*/
VA_API void* VA_lib_Open();

/* $Function		:	VA_lib_Close
== ============================================================================
== Description		:	
== ============================================================================
*/
VA_API void VA_lib_Close(void* handle);


#ifdef __cplusplus
}
#endif
#endif

//#endif
