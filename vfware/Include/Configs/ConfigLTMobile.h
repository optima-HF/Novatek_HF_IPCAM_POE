/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: ConfigLTMobile.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __CONFIG_LTMOBILE__
#define __CONFIG_LTMOBILE__

#include "ConfigBase.h"

typedef struct tagCONFIG_LTMOBILE
{
	uint enable;//!
	uint extern_port;//
	char uid[64];
	char Reserved[64];
} CONFIG_LTMOBILE;

typedef TConfig<CONFIG_LTMOBILE, 1, 4> CConfigLTMobile;

#endif

