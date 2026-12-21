/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Video.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __PAL_VIDEO_H__
#define __PAL_VIDEO_H__

#include "Types.h"

#ifdef __cplusplus
extern "C" {
#endif

/// \defgroup VideoAPI API Video
/// API
///	\n :
/// \code
///    =======================================================
///                |                            
///          VideoGetCaps            
///                |                            
///           VideoCreate                      
///      +---------|--------------+----------------------+     
///      |         |(In)          |(Out)                 |(Others)
///      |   VideoSetColor   VideoSwitch         VideoWriteRegister         
///      |   VideoSetCover VideoSetBkColor        VideoReadRegister
///      |   VideoSetVstd   VideoSetTVMargin        VideoMatrix
///      |         |        VideoSetTVColor      VideoSwitchTVMonitor
///      |         |                           VideoSwitchVGAMonitor
///      |         |      VideoSetOutputAdapter          |
///      |         |      VideoSetOutputAdapter          |
///      |         |              |                      |
///      +---------|--------------+----------------------+          
///            VideoDestory   
///                |                            
///    =======================================================
/// \endcode
/// @{

/// 
enum video_standard_t {
	VIDEO_STANDARD_PAL = 0,	///< PAL
	VIDEO_STANDARD_NTSC,	///< NTSC
	VIDEO_STANDARD_SECAM	///< SECAM
};

/// 
typedef struct VIDEO_COLOR{
	unsigned char	Brightness;		///< 0-100
	unsigned char	Contrast;		///< 0-100
	unsigned char 	Saturation;		///< 0-100
	unsigned char 	Hue;			///< 0-100
	unsigned char 	Gain;			///< 0-100bit7
	unsigned char	WhiteBalance;	///< bit7.0x0,0x1,0x2,,
	unsigned short	nAcutance;       ///< 0-15, 88
	unsigned char	nNrStyle;			//
	char   nNrTfStrength;		//
	char	nNrSfStrength;		//
	unsigned char	n3DNR;				//3D
	unsigned char reserved;
}VIDEO_COLOR;

/// VGA
typedef struct VGA_RESOLUTION {
	int	Width;						///< 
	int	Height;						///< 
} VGA_RESOLUTION;


/// 
enum video_cover_t {
	VIDEO_COVER_WINDOW_CLEAR = 0,	///< 
	VIDEO_COVER_WINDOW_DRAW,		///< 
	VIDEO_COVER_FULLSCREEN_DRAW,	///< 
	VIDEO_COVER_FULLSCREEN_CLEAR	///< 
};

/// 
typedef struct VIDEO_COVER_PARAM
{
	/// 
	VIDEO_RECT	rect;

	/// 160x00BBGGRR
	unsigned int		color;

	///  video_cover_t 
	///  
	/// 
	int			enable;
}VIDEO_COVER_PARAM;

/// 
enum video_switch_t{
	VIDEO_SWITCH_MONITOR = 0,	///< 
	VIDEO_SWITCH_PLAY			///< 
};

/// 
enum video_output_t{
	VIDEO_OUTPUT_AUTO = 0,	///< 
	VIDEO_OUTPUT_VGA,		///< VGA
	VIDEO_OUTPUT_TV,		///< TV
	VIDEO_OUTPUT_VGA_LCD	///< LCD VGA
};

/// 
typedef struct VIDEO_CAPS
{
	/// TV10
	unsigned char TVColor;

	/// 
	/// \note pic_attr
} VIDEO_CAPS;				


/// 
/// 
/// \param 
/// \retval <0 
/// \retval 0 
int VideoCreate(void);


/// 
/// 
/// \param 
/// \retval <0 
/// \retval 0 
int VideoDestory(void);


/// 
/// 
/// \param [in] channel 
/// \param [in] pColor VIDEO _ COLOR
/// \retval 0  
/// \retval <0  
int VideoSetColor(int channel, VIDEO_COLOR * pColor);

/// 
/// \note mask 1: 0:
enum pic_attr
{
	PIC_COLOR, ///< ,,,,
	PIC_BACKLIGHT,///< 
	PIC_EXPOSAL, 	///< 
	PIC_AUTOC2BW, ///< 
	PIC_MIRROR,		//
	PIC_FLIP,		//
	PIC_MASKNUM,  ///< 
};
 
/// 
typedef struct VIDEO_CONTROL
{
	unsigned char  Exposure;		///<  1-6:; 0:
	unsigned char  Backlight;		///<  1:; 0:
	unsigned char  AutoColor2BW;	///<  1:; 0:
	unsigned char  Mirror;			//<   1  0
}VIDEO_CONTROL;
 
/// 
/// 
/// \param [in] channel 
/// \param [in] pColor VIDEO_CONTROL
/// \retval 0  
/// \retval <0  
int VideoSetControl(int channel, VIDEO_CONTROL * pColor);


/// 
/// 
/// \param [in] channel 
/// \param [in] index 
/// \param [in] pParam VIDEO_COVER_PARAM
/// \retval 0  
/// \retval <0  
int VideoSetCover(int channel, int index, VIDEO_COVER_PARAM *pParam);


/// 
/// 
/// \param [in] channel 
/// \param [in] dwStandard video_standard_t
/// \retval 0  
/// \retval <0  
int VideoSetVstd(int channel,unsigned int dwStandard);	


/// 
/// 
/// \param [in] Chip 
/// \param [in] Page 
/// \param [in] Register 
/// \param [in] Data 
/// \return 
void VideoWriteRegister(unsigned char Chip, unsigned char Page, unsigned char Register, unsigned char Data);


/// 
/// 
/// \param [in] Chip 
/// \param [in] Page 
/// \param [in] Register 
/// \return
unsigned char VideoReadRegister(unsigned char Chip, unsigned char Page, unsigned char Register);


/// 
/// \param [in] dwType 
/// \retval 0  
/// \retval <0  
int VideoSwitch(unsigned int dwType);


/// TV 4
/// 40-100
/// 
/// 
/// \param [in] left 0-100 0
/// \param [in] top 0-100 0
/// \param [in] right 0-100 0
/// \param [in] bottom 0-100 0
/// \retval 0  
/// \retval <0  
int VideoSetTVMargin(unsigned char left, unsigned char top, unsigned char right, unsigned char bottom);


/// TV
/// 
/// \param [in] brightness 0-100 50
/// \param [in] contrast 0-100 50
/// \retval 0  
/// \retval <0  
int VideoSetTVColor(unsigned char brightness, unsigned char contrast);


/// 
/// 
/// \param [in] type video_output_t
/// \retval 0  
/// \retval <0  
int VideoSetOutputAdapter(unsigned char type);


/// 
/// 
/// \param [out] ptype video_output_t
/// \retval 0  
/// \retval <0  
int VideoGetOutputAdapter(unsigned char *ptype);


/// 
/// 
/// \param [in]  channelIn 
/// \param [in]  channelOut 
/// \retval 0  
/// \retval <0  
int VideoMatrix(unsigned char channelIn,unsigned char channelOut);


/// TV
/// 
/// \param [in] open TRUE-TVFALSE-TV
/// \retval 0  
/// \retval <0  
int VideoSwitchTVMonitor(int open);


/// VGA
/// 
/// \param [in] open TRUE-VGAFALSE-VGA
/// \retval 0  
/// \retval <0  
int VideoSwitchVGAMonitor(int open);

/// 
/// 
/// \param [out] pCaps VIDEO_CAPS
/// \retval 0  
/// \retval <0  
int VideoGetCaps(VIDEO_CAPS * pCaps);


/// .
/// 
/// \param [in] color 160x00BBGGRR
/// \retval 0  
/// \retval <0  
int VideoSetBkColor(unsigned int color);


typedef struct tagWHITE_LEVEL_CAPS
{
	int	 enable;		// 10
}WHITE_LEVEL_CAPS;

/*
	:
	=0:
	:
*/
int WhiteLevelGetCaps(WHITE_LEVEL_CAPS * pCaps);


/// VGA
/// \param [in] resolution 
/// \retval 0 
/// \retval < 0 
/// \note 800*6001024*7681280*10241366*7681400*900
int VideoSetResolution(const VGA_RESOLUTION *resolution); 

/// VGA
/// \param [out] resolution 
/// \retval 0 
/// \retval < 0 
/// \note 800*6001024*7681280*10241366*7681400*900
int VideoGetResolution(VGA_RESOLUTION *resolution); 

/// @} end of group

#ifdef __cplusplus
}
#endif

#endif 
