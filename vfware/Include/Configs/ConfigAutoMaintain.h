/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: ConfigAutoMaintain.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __CONFIG_AUTOMAINTAIN__
#define __CONFIG_AUTOMAINTAIN__

#include "ConfigBase.h"


static ENUM_MAP em_autorebootday[] =
{
	{"Never", 0},
	{"All", 1},
	{"Sunday", 2},
	{"Monday", 3},
	{"Tuesday", 4},
	{"Wednesday", 5},
	{"Thursday", 6},
	{"Friday", 7},
	{"Saturday", 8},
	{NULL, }
};

//!
typedef struct tagCONFIG_AUTOMAINTAIN
{
	/*!< 	“Never”, “Everyday”, “Sunday”, “Monday”, 
		Tuesday”, “Wednesday”, “Thursday”, “Friday”, “Saturday”*/	
	int iAutoRebootDay;	
	//!	[0, 23]	
	int iAutoRebootHour;
	//!()	[0, 30]
	int iAutoDeleteFilesDays;	
} CONFIG_AUTOMAINTAIN;

typedef TConfig<CONFIG_AUTOMAINTAIN, 1, 4> CConfigAutoMaintain;
#endif //__CONFIG_AUTOMAINTAIN__

