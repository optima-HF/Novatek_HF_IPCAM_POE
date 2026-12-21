/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: ConfigLocation.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __CONFIG_LOCATION__
#define __CONFIG_LOCATION__

#include "APIs/Video.h"
#include "System/AppConfig.h"


#include "ConfigBase.h"
#include "Language.h"

enum dst_rule
{
	DST_OFF = 0,	//
	DST_AUSTRALIA,	//
	DST_ITALY,		//
	DST_AMERICAN,	//
	DST_NR			//
};

enum dst_dir
{
	DIR_N = 0,	//
	DIR_S,	//
	DIR_E,	//
	DIR_W,	//
};

static ENUM_MAP emVideoFormat[] = 
{
	{"Notset", NOTSET},
	{"PAL", VIDEO_STANDARD_PAL},
	{"NTSC", VIDEO_STANDARD_NTSC},
	{"SECAM", VIDEO_STANDARD_SECAM},
	{NULL,	},
};

static ENUM_MAP emLanguage[] = 
{
	{"Notset", NOTSET},
	{"English", ENGLISH},
	{"SimpChinese", CHINESE_S},
	{"TradChinese", CHINESE_T},
	{"Italian", ITALIAN},
	{"Spanish", SPANISH},
	{"Japanese", JAPANESE},
	{"Russian", RUSSIAN},
	{"French", FRENCH},
	{"German", GERMAN},
	{"Portugal",PORTUGAL},
	{"Turkey",TURKEY},
	{"Poland",POLAND},
	{"Romanian",ROMANIAN},
	{"Hungarian",HUNGARIAN},
	{"Finnish",FINNISH},
	{"Estonian",ESTONIAN},
	{"Korean",KOREAN},
	{"Farsi",FARSI},
	{"Dansk",DANSK},
	{"Bulgaria",BULGARIA},
	{"Arabic",ARABIC},		
	{"HEBREW",HEBREW},
	{NULL,	},
};

static ENUM_MAP emDateFormat[] = 
{
	{"YYMMDD", DF_YYMMDD},
	{"MMDDYY", DF_MMDDYY},
	{"DDMMYY", DF_DDMMYY},
	{NULL,	},
};

static ENUM_MAP emDateSeparator[] = 
{
	//{".", DS_DOT},
	{"-", DS_DASH},
	{"/", DS_SLASH},
	{" ", DS_SPACE},
	{NULL,	},
};

static ENUM_MAP emTimeFormat[] = 
{
	{"12", TF_12},
	{"24", TF_24},
	{NULL,	},
};

static ENUM_MAP emDSTRule[] = 
{
	{"Off", DST_OFF},
	{"Australia", DST_AUSTRALIA},
	{"Italy", DST_ITALY},
	{"American", DST_AMERICAN},
	{NULL,	},
};

static ENUM_MAP emCoordinateDir[] = 
{
	{"N", DIR_N},
	{"S", DIR_S},
	{"E", DIR_E},
	{"W", DIR_W},
	{NULL,	},
};

#define DST_START 0
#define DST_END 1



typedef  struct tagDSTTIMES
{
	int Hour;
	int Minute;
}DSTTIMES;

//! 
typedef struct tagDST_POINT
{
	//!year [2000,2037]
	int	iYear;
	//!month from January=1 [1,12]
	int	iMonth;
	//!1:first  to2 3 4 -1:last one   0:[-1,4]
	int	iWeek;
	union
	{
		int	iWeekDay;	//!weekday from sunday=0	[0, 6]
		int    iDays;//!day from one=1[0, 31]
	};
	DSTTIMES time;
} DST_POINT;

// 
typedef struct tagDST_DMS
{	
	int iDegree;		//
	int iMinute;		//
	double iSecond;		//
	int iDirection;   //  N  S  E  W
}DST_DMS;

// 
typedef struct tagLocationDMS_t
{	
	DST_DMS latitude; //
	DST_DMS longitude; //
}CoordinateDMS;

//!
typedef struct tagCONFIG_LOCATION
{
	int iVideoFormat;		/*!< :“PAL”, “NTSC”, “SECAM” */	
	int iLanguage;			/*!< :“English”, “SimpChinese”, “TradChinese”, “Italian”, “Spanish”, “Japanese”, “Russian”, “French”, “German” */	
	int iOldLanguage;          //add by nike.xie 
	int iDateFormat;		/*!< :“YYMMDD”, “MMDDYY”, “DDMMYY” */
	int iDateSeparator;		/*!< :“-”, “/”, “ ” */
	int iTimeFormat;		/*!< :“12”, “24” */
	int iDSTRule;			/*!<  */
	int iWorkDay;        /*!< */
	//int iFreeDay;        /*!< */
	DST_POINT	iDST[2];
	CoordinateDMS iCoordinateDMS; //  
} CONFIG_LOCATION;

typedef TConfig<CONFIG_LOCATION, 1, 4> CConfigLocation;
#endif //__CONFIG_LOCATION__
