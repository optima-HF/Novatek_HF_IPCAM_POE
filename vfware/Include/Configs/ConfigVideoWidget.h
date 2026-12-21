/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: ConfigVideoWidget.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __CONFIG_VIDEOWIDGET__
#define __CONFIG_VIDEOWIDGET__

#include "ConfigBase.h"
#include "APIs/Capture.h"

#define COVERNUM 8 //

//!
typedef struct  tagVIDEO_WIDGET
{
	
	VD_COLORREF rgbaFrontground;		/*!< RGB */	
	VD_COLORREF rgbaBackground;		/*!< RGB*/	
	VD_RECT	rcRelativePos;			/*!< *8191 */	
	VD_BOOL	bPreviewBlend;			/*!<  */	
	VD_BOOL	bEncodeBlend;			/*!<  */
} VIDEO_WIDGET;

typedef struct  tagNET_VIDEO_WIDGET
{
	unsigned short  usChannel;
	unsigned short	 usRes;	
	VIDEO_WIDGET	dstWidget;
} NET_VIDEO_WIDGET;

//
#define COVERNUM 8
#define MARKERNUM 1
typedef struct  tagNET_VIDEO_COVER
{
	unsigned short usChannel;
	unsigned short	 usCoverNum;	/*!<  */
	VIDEO_WIDGET	dstCovers[COVERNUM];
} NET_VIDEO_COVER;

//!
typedef struct tagCONFIG_VIDEOWIDGET
{
	VIDEO_WIDGET	dstCovers[COVERNUM];
	VIDEO_WIDGET	ChannelTitle;
	VIDEO_WIDGET	TimeTitle;
	int				iCoverNum;		/*!<  */
	VIDEO_WIDGET	dstMarkers[MARKERNUM];
	int             iMarkerNum;     /*!<  */
	VIDEO_WIDGET 	CustomTitle;
	VIDEO_WIDGET 	SignalTitle;    /*!<  */
} CONFIG_VIDEOWIDGET;

typedef TConfig<CONFIG_VIDEOWIDGET, N_SYS_CH, 4> CConfigVideoWidget;
typedef struct tagCONFIG_OSDWEEK
{
	int IsShow;
	int Reserve;
} CONFIG_OSDWEEK;
typedef TConfig<CONFIG_OSDWEEK, N_SYS_CH, 4> CConfigOsdWeek;

// rts_av_roimap_cfg
#define VIDEO_ROIMAP_MAX 8
typedef struct tagCONFIG_VIDEO_ROIMAP_AREA
{
	int TopLeftX;
	int TopLeftY;
	int BotRightX;
	int BotRightY;
}CONFIG_VIDEO_ROIMAP_AREA;

typedef struct tagCONFIG_VIDEO_ROIMAP
{
	int Enable; /**< enable ROI map */
	int AreaNum; /**< ROI map area quantity */
	int QpLevel; /**< CTU level map, 0 ~ 100 */
	CONFIG_VIDEO_ROIMAP_AREA Area[VIDEO_ROIMAP_MAX];
}CONFIG_VIDEO_ROIMAP;
typedef TConfig<CONFIG_VIDEO_ROIMAP, N_SYS_CH, 4> CConfigVideoRoimap;

void exchangeRect(CConfigExchange& configExchange, CConfigTable& table, VD_RECT& rect);
#endif //__CONFIG_VIDEOWIDGET__
