/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: ConfigOnvif.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __CONFIG_CONFIGOnvif__
#define __CONFIG_CONFIGOnvif__

#include "ConfigBase.h"

#ifdef ONVIFNEW
#define ONVIF_USER_MAX_NUM 8  //
#define ONVIF_USER_NAME_PASSW_LEN			24	//

typedef enum tagOnvifUserLevel
{
	Onvif_UserLevel_Admin 		= 0x10,
	Onvif_UserLevel_Operator,
	Onvif_UserLevel_User,
	Onvif_UserLevel_Anonymous,
	Onvif_UserLevel_Extended
}OnvifUserLevel;

typedef struct tagOnvifUserInfo
{	
	char Username[ONVIF_USER_NAME_PASSW_LEN];	
	char Password[ONVIF_USER_NAME_PASSW_LEN];	
	int UserLevel;		//Administrator = 0, Operator = 1, User = 2, Anonymous = 3, Extended = 4 
}OnvifUserInfo;

typedef struct tagOnvifUserList
{	
	int UserNum;
	OnvifUserInfo UserInfo[ONVIF_USER_MAX_NUM];
}OnvifUserList;

typedef struct tagONVIF_SERVER_CONFIG
{
    int iDiscoveryMod;      // say hello
	OnvifUserList UserList; //
	int iDhcpEnable;
	int enable; //onvif
	
}CONFIG_ONVIF_SERVER;

typedef TConfig<CONFIG_ONVIF_SERVER,1,4> CConfigOnvifServer;
template<> void exchangeTable<CONFIG_ONVIF_SERVER>(CConfigExchange& xchg, CConfigTable& table, CONFIG_ONVIF_SERVER& config, int index, int app);
#endif //ONVIF

void ConfigOnvif_MarkWebDefaultPasswordDone(void);

/*BEGIN:add by longyuanbin 2019-9-24*/
#ifdef ONVIFNEW
typedef struct tagCONFIG_ANALYTICS_ENGINE_ANALYTICS_MODULE_ELEMENTITEM
{
	char name[64];
	char any[64];
}ANALYTICS_MODULE_ELEMENTITEM;


typedef struct tagCONFIG_ANALYTICS_ENGINE_ANALYTICS_MODULE_SIMPLEITEM
{
	char name[64];
	char value[64];
}ANALYTICS_MODULE_SIMPLEITEM;


typedef struct tagCONFIG_ANALYTICS_ENGINE_ANALYTICSMODULE
{
	char name[64];
	char type[64];
	char attr[64];
	ANALYTICS_MODULE_SIMPLEITEM  SimpleItem;
	ANALYTICS_MODULE_ELEMENTITEM  ElementItem;
}ANALYTICS_ENGINE_ANALYTICSMODULE;

typedef struct tagCONFIG_ANALYTICS_ENGINE
{
	ANALYTICS_ENGINE_ANALYTICSMODULE AnalyticsModule;
}CONFIG_ANALYTICS_ENGINE;


typedef struct tagCONFIG_RULE_ENGINE_PARA_SIMPITEM
{
	char name[64];
	char value[64];
}RULE_ENGINE_PARA_SIMPITEM;

typedef struct tagCONFIG_RULE_ENGINE_PARA_ELEMENTITEM
{
	char name[64];
	char any[64];
}RULE_ENGINE_PARA_ELEMENTITEM;

typedef struct tagCONFIG_RULE_ENGINE_RULE
{
	char name[64];
	char type[64];
	char attr[64];
	RULE_ENGINE_PARA_SIMPITEM SimpleIItem;
	RULE_ENGINE_PARA_ELEMENTITEM ElememtItem;
}CONFIG_RULE_ENGINE_RULE;


typedef struct tagCONFIG_RULE_ENGINE
{
	CONFIG_RULE_ENGINE_RULE EngineRule;
}CONFIG_RULE_ENGINE;

typedef struct tagCONFIG_PROFILE_TOKEN
{
	int EnableFlag;
	char ProfileToken[64];
}CONFIG_PROFILE_TOKEN;

typedef struct tagCONFIG_ANALYTICS_EVENT
{
	CONFIG_PROFILE_TOKEN Token[32];
	char ConfigurationName[64];
	int UseCount;
	char ConfigurationToken[64];
	CONFIG_ANALYTICS_ENGINE AnalyticsEngine;
	CONFIG_RULE_ENGINE      RuleEngine;	
}CONFIG_ANALYTICS_EVENT;

#define PROFILE_COUNT 2
typedef TConfig<CONFIG_ANALYTICS_EVENT,1,4> CConfigOnvifAnalyticsCfg;
template<> void exchangeTable<CONFIG_ANALYTICS_EVENT>(CConfigExchange& xchg, CConfigTable& table, CONFIG_ANALYTICS_EVENT& config, int index, int app);

typedef struct tagOSD_TYPE
{
	int Type;
}OSD_TYPE;

typedef struct tagOSD_POS
{
	int x;
	int y;
}OSD_POS;


typedef struct tagOSD_POSITION
{
	int PosFlag;
	int Type;
	OSD_POS Pos;
}OSD_POSITION;

typedef struct tagOSD_FONTCOLOR
{
	int ColorspaceFlag;
	int TransparentFlag;
	int X;
	int Y;
	int Z;
	int Transparent;
	char Colorspace[256];
}OSD_FONTCOLOR;

typedef struct tagOSD_BACKGROUNDCOLOR
{
	int ColorspaceFlag;
	int TransparentFlag;
	int X;
	int Y;
	int Z;
	int Transparent;
	char Colorspace[256];
}OSD_BACKGROUNDCOLOR;

typedef struct tagOSD_TEXT_CONFIG
{
	int DateFormatFlag;
	int TimeFormatFlag;
	int FontSizeFlag;
	int FontColorFlag;
	int BackgroundColorFlag;
	int PlainTextFlag;
	int Type;
	char DateFormat[64];
	char TimeFormat[64];
	int FontSize;
	OSD_FONTCOLOR FontColor;
	OSD_BACKGROUNDCOLOR BackgroundColor;
	char	PlainText[256];
}OSD_TEXT_CONFIG;

typedef struct tagOSD_IMAGE_CONFIG
{
	char ImagePath[256];
}OSD_IMAGE_CONFIG;

typedef struct tagCONFIG_OSD_CONFIGURATION
{
	int ImageFlag;
	int TextStringFlag;
	char Token[24];
	char VideoSourceConfigToken[24];
	OSD_TYPE Type;
	OSD_POSITION Position;
	OSD_TEXT_CONFIG TextString;
	OSD_IMAGE_CONFIG Image;
}CONFIG_OSD_CONFIGURATION;

typedef TConfig<CONFIG_OSD_CONFIGURATION,1,4> CConfigOnvifOSDs;
template<> void exchangeTable<CONFIG_OSD_CONFIGURATION>(CConfigExchange& xchg, CConfigTable& table, CONFIG_OSD_CONFIGURATION& config, int index, int app);

typedef struct tagPROFILE
{
	int EnableFlag;
	char ProfileToken[24];
}PROFILE;
typedef struct tagCONFIG_AUDIO_DECODE_CONFIGURATION
{
	char Name[24];
	int UserCount;
	char Token[24];
	PROFILE Profile[2];
}CONFIG_AUDIO_DECODE_CONFIGURATION;

typedef TConfig<CONFIG_AUDIO_DECODE_CONFIGURATION,1,4> CConfigOnvifAudioDecodes;
template<> void exchangeTable<CONFIG_AUDIO_DECODE_CONFIGURATION>(CConfigExchange& xchg, CConfigTable& table, CONFIG_AUDIO_DECODE_CONFIGURATION& config, int index, int app);

typedef struct tagCONFIG_AUDIO_SOURCE_CONFIGURATION
{
	PROFILE Profile[2];
	char Name[24];
	int UserCount;
	char Token[24];
}CONFIG_AUDIO_SOURCE_CONFIGURATION;
typedef TConfig<CONFIG_AUDIO_SOURCE_CONFIGURATION,1,4> CConfigOnvifAudioSource;
template<> void exchangeTable<CONFIG_AUDIO_SOURCE_CONFIGURATION>(CConfigExchange& xchg, CConfigTable& table, CONFIG_AUDIO_SOURCE_CONFIGURATION& config, int index, int app);


#endif //ONVIFNEW
/*END:add by longyuanbin */
#endif

