/************************************************************************
**GNetWork Modularization
*************************************************************************
**		(C)Copyright 2008, Shenzhen Sworix Technology Co., Ltd.
**							All Rights Reserved
**File Name:	GNetDataType.h
**Version:		Version 0.01
**Purpose:		//
**Author:		
**Created:		2008-2-26	9:45
**Modified:		None
**Modify Reason:None
*************************************************************************/
#pragma once

#ifndef __GNET_DATA_TYPE_H__
#define	__GNET_DATA_TYPE_H__

#ifdef  __cplusplus
extern "C" {
#endif

typedef	unsigned long			GNET_DWORD;			//
typedef signed long				GNET_SDWORD;		//
typedef	unsigned short			GNET_WORD;			//
typedef signed short			GNET_SWORD;			//
typedef unsigned char			GNET_BYTE;			//
typedef	signed char				GNET_SBYTE;			//
typedef	unsigned int			GNET_UINT;			//INT
typedef signed int				GNET_INT;			//INT
typedef signed int				GNET_SIZE_T;		//
typedef void					GNET_VOID;			//VOID

typedef char*					GNET_PSTR;			//
typedef const char*				GNET_PCSTR;			//
typedef GNET_WORD				GNET_PORT16;		//16
#ifndef BOOL
typedef	signed int				BOOL;				//BOOL
#endif
typedef enum __gnet_bool
{
	gnet_false = 0,
	gnet_true,
}GNET_BOOL;

#ifndef GNET_TRUE
#define	GNET_TRUE				1
#else
#error "GNET_TRUE"
#endif

#ifndef GNET_FALSE
#define	GNET_FALSE				0
#else
#error "GNET_TRUE"
#endif

#ifndef GNET_OK
#define	GNET_OK					0
#else
#error "GNET_OK"
#endif

#ifndef GNET_NULL
#define	GNET_NULL				0
#else
#error "GNET_NULL"
#endif

#define GNET_MODULE_VERSION(name_v, major_v, min_v, fix_v)	\
									#name_v " Version:" #major_v "." #min_v "." #fix_v

#ifdef  __cplusplus
}
#endif

#endif	/*	__GNET_DATA_TYPE_H__	*/
