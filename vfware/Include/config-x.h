/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: config-x.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __config_x_h__
#define __config_x_h__

#if defined(WIN32) || defined(IPC_x86)
	#define PRTSC_DIR "Win32/PrtSc"		//
	#define CONFIG_DIR "Win32/Config"		//
	#define LOG_DIR "Win32/Log"			//
	#define PROFILE_DIR "Common/lua"		//Lua
	#define FONT_BIN "Common/FontBin"	//
	#define DATA_DIR "Win32/Pics"  //
	#define FONT_DIR "Win32/Log" //
	#define	FONT_DEFAULT_DIR "Win32/Strings" //
	#define LOGO_DIR "Win32/Logo"	//Logo
	#define WEB_DIR	"Win32/web"		//Web
	#define APPVER_FILE_PATH "Win32/verinfo"
	#define DEVINFO_INI "Win32/devinfo.ini"
	#define HSDCFG_INI "Win32/npc_nts_client_config.ini"
#elif defined(DVR_HI)
	#define PRTSC_DIR ""

	#define CONFIG_DIR "/mnt/mtd/Config"
	#define LOG_DIR "/mnt/mtd/Log"
	#define PROFILE_DIR "/mnt/custom/lua"
	#define DATA_DIR "/usr/data/Data"
	#define FONT_BIN "/var/Data"
	#define	FONT_DIR "/mnt/custom" //
	#define FONT_DEFAULT_DIR "/usr/data/Data"	//
	#define LOGO_DIR "/usr/data/Data/logo"	//Logo
	#define WEB_DIR "/mnt/web"
	#define APPVER_FILE_PATH "/mnt/custom/verinfo"
	#define DEVINFO_INI "/mnt/mtd/Config/devinfo.ini"
	#define HSDCFG0_INI "/mnt/custom/npc_nts_client_config.ini"
	#define HSDCFG_INI "/mnt/mtd/Config/npc_nts_client_config.ini"

#endif

#endif //__config_x_h__

