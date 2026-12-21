/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: ConfigGeneral.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __CONFIG_GENERAL__
#define __CONFIG_GENERAL__

#include "ConfigBase.h"
#include "APIs/Video.h"

static ENUM_MAP em_overwrite[] = 
{
	{"StopRecord", 0},
	{"OverWrite", 1},
	{NULL,	},
};


//!	
typedef struct tagCONFIG_GENERAL
{	
	/*!< :[0, 998] */	
	int iLocalNo;
	/*!<  "OverWrite", "StopRecord" */		
	int iOverWrite;
	/*!<  */
	int iSnapInterval;
	char chMachineName[32];
	/*!<LCD*/
	int	 iLCDScreenClsDown;
	/*!<  */
	int iVideoStartOutPut;
	//!()	[0, 120]
	int iScreenSaveTime;
	//!()	[0, 120]
	int iAutoLogout;	
#if defined(DEF_RESOLUTION_ADJUST)
	/// ,enum_videout_type
	int iFixType;
#endif
	char iProductModel[64];	/// 
} CONFIG_GENERAL;

typedef TConfig<CONFIG_GENERAL, 1, 4> CConfigGeneral;

#endif //__CONFIG_GENERAL__
