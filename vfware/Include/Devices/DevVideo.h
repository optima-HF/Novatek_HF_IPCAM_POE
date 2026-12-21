/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: DevVideo.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __DEV_VIDEO_H__
#define __DEV_VIDEO_H__

#include "APIs/Video.h"
#include "System/CMOS.h"
#include "Configs/ConfigVideoColor.h"

VD_BOOL GetCaps(WHITE_LEVEL_CAPS * pCaps);

class CDevVideo
{
public:
	CDevVideo(int video);
	virtual ~CDevVideo();

public:
	//!  
	static	int 	GetChannels ();		

	VD_BOOL SetControl(int channel, VIDEO_CONTROL* cVCtrl);
	VD_BOOL SetColor(int channel, VIDEOCOLOR_PARAM color);

#ifdef FUN_SUPPORT_COLOR_TYPE
	VD_BOOL SetColorEx(int channel, VIDEOCOLOR_PARAM color, VIDEOCOLOR_PARAM_EX colorEx);
#endif

	VD_BOOL SetCover(int channel, int index, VD_RECT *pRect, uint Color, int Enable);
	VD_BOOL SetVstd(int channel, uint dwStandard);	
	void WriteRegister(uchar Chip, uchar Page, uchar Register, uchar Data);
	uchar ReadRegister(uchar Chip, uchar Page, uchar Register);
	
	static CDevVideo* instance(int index = 0); 

private:
	uchar m_CurrentOutputMode;
/*end*/
private:
	uchar m_Output;
	CCMOS m_CMOS;
	VD_BOOL m_bTVMonitorOpened;
	int	m_index;
	static CDevVideo* _instance[N_VIDEO_OUT]; 
	static CMutex singMutex[N_VIDEO_OUT];
};

#endif// __DEV_VIDEO_H__

