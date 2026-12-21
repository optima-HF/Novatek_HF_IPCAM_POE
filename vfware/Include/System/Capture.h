/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Capture.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __SYS_CAPTURE_H__
#define __SYS_CAPTURE_H__

#include "Types.h"
#include "APIs/Video.h"

#ifdef __cplusplus
extern "C" {
#endif

/// 
/// \noteRecord.cpp
enum capture_size_wja_t {
	CAPTURE_SIZE_WJA_D1=0, ///< 720*576(PAL) 720*480(NTSC)
	CAPTURE_SIZE_WJA_HD1, ///< 352*576(PAL) 352*480(NTSC)
	CAPTURE_SIZE_WJA_BCIF, ///< 720*288(PAL) 720*240(NTSC)
	CAPTURE_SIZE_WJA_CIF, ///< 352*288(PAL) 352*240(NTSC)
	CAPTURE_SIZE_WJA_QCIF, ///< 176*144(PAL) 176*120(NTSC)
	CAPTURE_SIZE_WJA_VGA, ///< 640*480(PAL) 640*480(NTSC)
	CAPTURE_SIZE_WJA_QVGA, ///< 320*240(PAL) 320*240(NTSC)
	CAPTURE_SIZE_WJA_SVCD, ///< 480*480(PAL) 480*480(NTSC)
	CAPTURE_SIZE_WJA_QQVGA, ///< 160*128(PAL) 160*128(NTSC)
	CAPTURE_SIZE_WJA_720P = 9, ///< 1280*720    720p
	CAPTURE_SIZE_WJA_1080P = 10, ///< 1920*1080  1080p 
	CAPTURE_SIZE_WJA_SVGA=11, // <  800*592
	CAPTURE_SIZE_WJA_XVGA=12, // <  1024*768    VGA2800
	CAPTURE_SIZE_WJA_WXGA=13, // <  1280*800
	CAPTURE_SIZE_WJA_SXGA=14, // <  1280*1024  
	CAPTURE_SIZE_WJA_WSXGA=15, // <  1600*1024  
	CAPTURE_SIZE_WJA_UXGA=16, // <  1600*1200
	CAPTURE_SIZE_WJA_WUXGA=17, // <  1920*1200
	CAPTURE_SIZE_WJA_1280_960 = 18, // < 1280*960(CAPTURE_SIZE_1_3M)
	CAPTURE_SIZE_WJA_300W = 19, //2304*1296  <W:H=16:9
	CAPTURE_SIZE_WJA_500W = 20, //2592*1944  <W:H=4:3
	CAPTURE_SIZE_WJA_600W = 21, //3072*2048  <W:H=16:9
	CAPTURE_SIZE_WJA_800W = 22, //3840*2160  <W:H=16:9
	CAPTURE_SIZE_WJA_4K = 23, //4096*2160    <W:H=16:9
	CAPTURE_SIZE_WJA_8K = 24, //7680*4320    <W:H=16:9
	CAPTURE_SIZE_WJA_400W = 25, //2560*1440   <W:H=16:9    NVR2560x1440,modify by hgj@2020.9.7
	CAPTURE_SIZE_WJA_2880_1620 = 26, //2880*1620  5MP  W:H=16:9
	/*Added by william:2021.11.05*/
	CAPTURE_SIZE_WJA_2560_1536 = 27, //2560*1536  4MP
	CAPTURE_SIZE_WJA_2560_1920 = 28, //2560*1920  5MP  <W:H=4:3  
	CAPTURE_SIZE_WJA_2688_1520 = 29, 
	CAPTURE_SIZE_WJA_NR ///< 
};


//! 
#ifdef _VENDOR_APHD_CHNAME
#define RASTER_LENGTH 2048
#elif FUNC_MUTILINE_TITLE
#define RASTER_LENGTH 1024*16
#else
#define RASTER_LENGTH 1024
#endif

typedef enum 
{
    OSD_OVERLAY_TIME = 0, 	//   
    OSD_OVERLAY_TITLE,    	// 
    OSD_OVERLAY_MARKER,   	//
    OSD_OVERLAY_CUSTOM,	 	//
    OSD_OVERLAY_SIGNAL,	 	//
    OSD_OVERLAY_MULTILINE,	//
    OSD_OVERLAY_PRESET, 	//

    OSD_OVERLAY_MJ_TEMP, //
    OSD_OVERLAY_MJ_POS,  //
    OSD_OVERLAY_MULTINFO,//OSDvi
    OSD_OVERLAY_NR
}OSD_OVERLAY_TYPE;

typedef struct osd_zoom_s
{
    unsigned char char_width;
    unsigned char char_height;
    unsigned char img_width;
    unsigned char img_height;
} OSD_ZOOM_S;

typedef enum
{
	OSD_TYPE_VENC,	//!
	OSD_TYPE_SNAP	//!
}OSD_TYPE_E;

typedef struct TAG_OSD_FONT_BG_COLOR
{
    int channle;        //channe no witch begins from 0(end to g_nCapture),reserved now;
    OSD_TYPE_E type;    //osd to stream,OSD_TYPE_VENC or OSD_TYPE_SNAP,reserved now;
    int osdIndex;       //begins from 0(end to 3),0 is title, 1 is time,reserved now;
    int rgbFontColor;    
	int rgbFontBgColor;
}OSD_FONT_BG_COLOR;

typedef struct
{
    union tag_osd_zoom
	{
        unsigned int size;
		OSD_ZOOM_S venc_zoom;
    }u;
	unsigned int res[3];
}CAPTURE_OSD_ZOOM;

/*
EventType,,1:,2,
enable,,1:,2:
channel,,
*/
int UpdateVBRValue(int EventType,int enable ,int channel,CAPTURE_FORMAT format[]) ;

//OSD
///OSDZoom
void InitOsdSize(int channel);
int SetOSDSize(CAPTURE_OSD_ZOOM * OSDZoom, int channel);
int GetOSDSize(CAPTURE_OSD_ZOOM* OSDZoom, int channel);
int Osd_SetFontBgColor(OSD_FONT_BG_COLOR *rgbColor);
int Osd_GetFontBgColor(OSD_FONT_BG_COLOR *rgbColor);
int OSD_LoadBmp(const char *filename, char** data, unsigned short * width, unsigned short * height );
int OSD_ReleaseBmp(char* data);

#ifdef __cplusplus
}
#endif

#endif 
