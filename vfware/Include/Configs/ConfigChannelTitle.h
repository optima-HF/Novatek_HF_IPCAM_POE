/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: ConfigChannelTitle.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __CONFIG_CHANNELTITLE__
#define __CONFIG_CHANNELTITLE__

#include "ConfigBase.h"


#define CHANNEL_NAME_MAX_LEN 64

//!
typedef struct tagCONFIG_CHANNELTITLE
{
	//!
	char strName[CHANNEL_NAME_MAX_LEN];
	//!	64
	int64 iSerialNo;	
} CONFIG_CHANNELTITLE;

#ifdef FUNC_MUTILINE_TITLE
#define CHANNEL_MUTLINE_MAX_LEN 320

//
typedef struct tagCONFIG_MUTLINETITLE
{
	//!
	char strName[CHANNEL_MUTLINE_MAX_LEN];
	//!	64
	int64 iSerialNo;	
} CONFIG_MUTLINETITLE;
typedef TConfig<CONFIG_MUTLINETITLE, N_SYS_CH, 4> CConfigMutlineTitle;

#endif

typedef struct tagCONFIG_OSDPARAM
{
    uint size; //,122  1ucZoomAbility
    uint index;//
    uint res[2]; //
}CONFIG_OSDPARAM;

//
#define CHANNEL_CUSTOM_TITLE_MAX_LEN 64
typedef struct tagCONFIG_CUSTOM_TITLE
{
	//!
	char strTitle[CHANNEL_CUSTOM_TITLE_MAX_LEN];
	//!	64
	int64 iSerialNo;	
} CONFIG_CUSTOM_TITLE;

typedef TConfig<CONFIG_CHANNELTITLE, N_SYS_CH, 4> CConfigChannelTitle;
typedef TConfig<CONFIG_OSDPARAM, N_SYS_CH, 4> CConfigOSDParam;
typedef TConfig<CONFIG_CUSTOM_TITLE, N_SYS_CH, 4> CConfigCustomTitle;

#endif //__CONFIG_CHANNELTITLE__

