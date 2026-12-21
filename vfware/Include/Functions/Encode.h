/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Encode.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __ENCODE_H__
#define __ENCODE_H__

#include "APIs/Capture.h"
#include "System/File.h"
#include "MultiTask/Mutex.h"
#include "MultiTask/Timer.h"

#include "Configs/ConfigVideoColor.h"
#include "Configs/ConfigGeneral.h"
#include "Configs/ConfigEncode.h"
#include "Configs/ConfigVideoWidget.h"
#include "Configs/ConfigLocation.h"
#include "Configs/ConfigChannelTitle.h"
#include "Configs/ConfigCamera.h"
#include "System/BaseTypedef.h"


//! OSD
enum OSD_LAYOUT
{
	OSD_BOTTOM_LEFT_CORNER = 1,			/*!<  */
	OSD_BOTTOM_CENTER,					/*!<  */
	OSD_BOTTOM_RIGHT_CORNER,			/*!<  */
	OSD_LEFT_CENTER,					/*!<  */
	OSD_CENTER,							/*!<  */
	OSD_RIGHT_CENTER,					/*!<  */
	OSD_TOP_LEFT_CORNER,				/*!<  */
	OSD_TOP_CENTER,						/*!<  */
	OSD_TOP_RIGHT_CORNER				/*!<  */
};

typedef struct OSD_TITLE
{
	int enable;
	int layout;
	char content[32];
}OSDTITLE;

#define N_OSD_TITLE 8

class CEncode : public CObject
{
public:
	PATTERN_SINGLETON_DECLARE(CEncode);

	CEncode();
	virtual ~CEncode();
	
	//! 
	VD_BOOL Start();

private:
	//! 
	void SetInfoTitle(CAPTURE_TITLE_PARAM_V2 *pTitle, VD_PCRECT pRect, VD_PCSTR str, int iChannel);
public:
	//! 
	void setOSDTitle(int index, int layout, VD_BOOL enable, VD_PCSTR str, int iChannel);
	
	//! 
	void ClearInfoTitle(int iChannel);

	//! DSP
	VD_BOOL IsAlive();
	
	//! 
	void setEncodeType(int irecType, int iChannel);

	//! 

	//! 
	int getEncodeType(int iChannel);

	void getCapFormat(CAPTURE_FORMAT format[]);
		//! 
	void SetTimeChannelTitle(int index, int iChannel);
	void UpdateConfig();
	void StartMonitorColor();
	void StopMonitorColor();
	void StopMonitor();

private:
	void GetColorFormat(unsigned int &colorformat,int isshowweek);
	//! 
	void onConfigEncode(CConfigEncode& cConfigEncode, int& iRet);

	//! 
	void onConfigVideoWidget(CConfigVideoWidget& cConfigVideoWidget, int& iRet);

	//! 
	void onConfigVideoColor(CConfigVideoColor& cConfigVideoColor, int& iRet);
	 //
	void onConfigCameraprofile(CConfigCameraprofile& cConfigVC, int& iRet);
#ifdef FUN_SUPPORT_COLOR_TYPE
        void onConfigVideoColorEx(CConfigVideoColor_EX & cConfigVC, int& iRet);
#endif

	/// 
	void onConfigVideoControl(CConfigVideoControl& cConfigVCtrl, int& iRet);

	//! 
	void onConfigLocation(CConfigLocation& cConfigLocation, int &iRet);

	//
	void onConfigOsdweek(CConfigOsdWeek& cConfigOsdweek, int &iRet);
	//! 
	void onConfigChannelTitle(CConfigChannelTitle& config, int& ret);
    
#ifdef FUNC_MUTILINE_TITLE      
    void OnConfigMutlineTitle(CConfigMutlineTitle& config, int& ret);	
#endif

#ifdef _SUPPORT_OSD_ZOOM_
	void onConfigOSDParam(CConfigOSDParam& config, int& ret);
#endif
#ifdef FUN_SUPPORT_SUPPLY_LIGHT
	void onConfigSupplyLight(CConfigSupplyLight& config, int& iRet);
	void SupplyLightMonitor(uint arg);//
#endif
	//! m_EncodeTimer
	void Monitor(uint arg);
	void ColorMonitor(uint arg);//

	//! 
	void AppEncodeConfig(CONFIG_ENCODE& cfgNew, CONFIG_ENCODE& cfgOld, int iChannel, uint dwStreamRestart = 0xffffffff);

	void CompareEncode(CONFIG_ENCODE& cfgNew, CONFIG_ENCODE& cfgOld, 
		uint* dwStreamChanged, int iChannel);

	uint costPower(int iChannel);
	
	void autoAdjustFrame(CONFIG_ENCODE& cfgEncode, int iChannel);

private:
	CConfigEncode		m_cCfgEncode;					/*!<  */
	CConfigVideoWidget	m_cCfgVideoWidget;				/*!<  */
	CConfigVideoColor	m_cCfgColor;					/*1<  */
	CConfigCameraprofile m_cameraprofile;
	CConfigVideoControl m_cCfgControl;					/*!<  */
	CConfigOsdWeek      m_osdweek;
 #ifdef FUNC_MUTILINE_TITLE       
    CConfigMutlineTitle m_ConfigMutlineTitle;	
 #endif


#ifdef FUN_SUPPORT_COLOR_TYPE
	CConfigVideoColor_EX m_cCfgColorEx;					/*1<  */
#endif
	
#ifdef _SUPPORT_OSD_ZOOM_
	CConfigOSDParam m_ConfigOSDParam;
#endif

#ifdef FUN_SUPPORT_SUPPLY_LIGHT
	CConfigSupplyLight 	m_cCfgSupplyLight;
#endif

	CMutex				m_ResetCapMutex;				/*!< DSP */
	VD_BOOL				m_ResetCapTimes[N_SYS_CH];		/*!< 11 */
	
	CTimer				m_EncodeTimer;					/*!<  */
	CTimer				m_ColorTimer;	//
	CTimer				m_SupplyLightTimer;	//

	int					m_CurColorIndex[N_SYS_CH];		/*!<  */	

	uint				m_dwStreamMask;

	int					m_iEncodeType[N_SYS_CH];

	int 				m_iSnapType[N_SYS_CH];

	OSDTITLE			m_OSDTitle[N_SYS_CH][N_OSD_TITLE];

	int					m_CoverNum;

};
void convertSize(VD_RECT& desRect, VD_RECT& srcRect, VD_SIZE& size);

#define g_Encode (*CEncode::instance())

#endif
