/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: PtzCmd.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __PTZ_CMD_H__
#define __PTZ_CMD_H__

#ifdef __cplusplus
extern "C" {
#endif

#define ProtocolNum 40
#define NAME_MAX_LEN 16

#define N_PTZ_ALARM_IN 8		//! 

#define PTZ_NAMELEN		10		//
#define PRO_CMD_LEN		16		//

#define ALARM_PTZLINK_NUMS 4		//added by wyf on 20100919


//! 
enum PTZ_FUNCTION_TYPE
{
	PTZ_WITH_VIDEO,
	PTZ_WITHOUT_VIDEO,
};

//! LUA
enum PTZ_OPT {
	PTZ_DIRECTION = 1,		/*!<  */
	PTZ_ZOOM,				/*!<  */
	PTZ_FOCUS,				/*!<  */
	PTZ_IRIS,				/*!<  */
	PTZ_ALARM,				/*!<  */
	PTZ_LIGHT,				/*!<  */
	PTZ_SETPRESET,			/*!<  */
	PTZ_CLEARPRESET,		/*!<  */
	PTZ_GOTOPRESET,			/*!<  */
	PTZ_AUTOPANON,			/*!<  */
	PTZ_AUTOPANOFF,			/*!<  */
	PTZ_SETLIMIT,			/*!<  */
	PTZ_AUTOSCANON,			/*!<  */
	PTZ_AUTOSCANOFF,		/*!<  */
	PTZ_ADDTOUR,			/*!<  */
	PTZ_DELETETOUR,			/*!<  */
	PTZ_STARTTOUR,			/*!<  */
	PTZ_STOPTOUR,			/*!<  */
	PTZ_CLEARTOUR,			/*!<  */
	PTZ_SETPATTERN,			/*!<  */
	PTZ_STARTPATTERN,		/*!<  */
	PTZ_STOPPATTERN,		/*!<  */
	PTZ_CLEARPATTERN,		/*!<  */
	PTZ_POSITION,			/*!<  */
	PTZ_AUX,				/*!<  */
	PTZ_MENU,				/*!<  */
	PTZ_EXIT,				/*!<  */
	PTZ_ENTER,				/*!<  */
	PTZ_ESC,				/*!<  */
	PTZ_MENUUPDOWN,			/*!<  */
	PTZ_MENULEFTRIGHT,		/*!<  */
	PTZ_MATRIXSWITCH,		/*!<  */
	PTZ_FLIP,				/*!< */
	PTZ_RESET,				/*!< */
	PTZ_LIGHTCONTROLLER,	/*!<  */
	PTZ_OPT_NUM				/*!<  */
};

// LUA
enum PTZ_OPT_ACT
{
	PTZ_OPT_NONE = 0,
	PTZ_OPT_LEFTUP = 1,
	PTZ_OPT_UP,
	PTZ_OPT_RIGHTUP,
	PTZ_OPT_LEFT,
	PTZ_OPT_RIGHT,

	//6
	PTZ_OPT_LEFTDOWN,
	PTZ_OPT_DOWN,
	PTZ_OPT_RIGHTDOWN,
	PTZ_OPT_ZOOM_WIDE,
	PTZ_OPT_ZOOM_TELE,

	//11
	PTZ_OPT_FOCUS_FAR,
	PTZ_OPT_FOCUS_NEAR,
	PTZ_OPT_IRIS_LARGE,
	PTZ_OPT_IRIS_SMALL,
	PTZ_OPT_ALARM_SEARCH,

	//16
	PTZ_OPT_LIGHT_ON,
	PTZ_OPT_LIGHT_OFF,
	PTZ_OPT_SETPRESET,
	PTZ_OPT_CLEARPRESET,
	PTZ_OPT_GOTOPRESET,

	//21
	PTZ_OPT_AUTOPANON,
	PTZ_OPT_AUTOPANOFF,
	PTZ_OPT_SETLEFTLIMIT,
	PTZ_OPT_SETRIGHTLIMIT,
	PTZ_OPT_AUTOSCANON,

	//26
	PTZ_OPT_AUTOSCANOFF,
	PTZ_OPT_ADDTOUR,
	PTZ_OPT_DELTOUR,
	PTZ_OPT_STARTTOUR,
	PTZ_OPT_STOPTOUR,

	//31
	PTZ_OPT_CLEARTOUR,
	PTZ_OPT_SETPATTERNBEGIN,
	PTZ_OPT_SETPATTERNEND,
	PTZ_OPT_STARTPATTERN,
	PTZ_OPT_STOPPATTERN,

	//36
	PTZ_OPT_CLEARPATTERN,
	PTZ_OPT_POSITION,
	PTZ_OPT_AUXON,
	PTZ_OPT_AUXOFF,
	PTZ_OPT_MENU,

	//41
	PTZ_OPT_EXIT,
	PTZ_OPT_ENTER,
	PTZ_OPT_ESC,
	PTZ_OPT_MENUUP,
	PTZ_OPT_MENUDOWN,

	//46
	PTZ_OPT_MENULEFT,
	PTZ_OPT_MENURIGHT,
	PTZ_OPT_SWITCH,
	//49
	PTZ_OPT_FLIP,
	PTZ_OPT_RESET,
	PTZ_MATRIX_SWITCH,//
	PTZ_LIGHT_CONTROLLER,//
	
	//53
	PTZ_OPT_SETPRESETNAME,		// 
	PTZ_OPT_ALARMPTZ,			// 
	PTZ_OPT_STANDARD,

	//56  /**/
	PTZ_OPT_SETTOURSTART,
	PTZ_OPT_ADDPRESET,
	PTZ_OPT_SETTOURSTOP,
	
	PTZ_OPT_AUTOHOME,
	PTZ_OPT_SETAUTOHOME,
	PTZ_OPT_WAITETIME,
	//62
	PTZ_OPT_POWERRESET,
	PTZ_OPT_VIDEOBLIND,
	PTZ_OPT_BLINDSET,
	PTZ_OPT_BLINDDEL,
	PTZ_OPT_SETPARAM,
	PTZ_OPT_QUERYPPARAM,
	PTZ_OPT_SETHD,
	PTZ_OPT_QUERYHD,
	PTZ_OPT_SETSTANDARD,
	PTZ_OPT_TRANSPARENT,	
	PTZ_OPT_POSITIONIN, //
	PTZ_OPT_POSITIONOUT, //
	PTZ_OPT_SENSOR,   // sensor 
	PTZ_OPT_INIT_END,
};

enum PTZ_TYPE
{
	PTZ_DEV = 1,			/*!<  */
	PTZ_MATRIX = 2,			/*!<  */
};

// 
enum standard
{
	standardUp = 0,
	standardDown,
	standardLeft,
	standardRight,
	standardZoomWide,
	standardZoomTele,
	standardFocusFar,
	standardFocusNear,
	standardIrisLarge,
	standardIrisSmall,
};

enum PTZ_OPT_PARAM
{
	PTZ_ARG_POSITIVE = 1,
	PTZ_ARG_ZERO = 0,
	PTZ_ARG_NEGATIVE = -1,
	PTZ_ARG_NONE = 0xfffffff,
};

//! 
typedef struct 
{
	int cmd;						/*!  */
	int arg1;						/*! 1 */
	int arg2;						/*! 2 */
	int arg3;						/*! 3 */
	int reserved;					/*! , */
}PTZ_OPT_STRUCT;


#ifdef __cplusplus
}
#endif

#endif //__PTZ_CMD_H__
