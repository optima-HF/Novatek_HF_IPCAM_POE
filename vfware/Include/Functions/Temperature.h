/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Temperature.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __TEMPERATURE_DETECTION_H__
#define __TEMPERATURE_DETECTION_H__

#ifdef TEMP_DETECT

#include "APIs/ZigBee.h"
#include "MultiTask/Thread.h"
#include "System/ZxCCInterface.h"

#define TEMPERATURE_RES_X	32
#define TEMPERATURE_RES_Y	32

#define TEMP_DATA_NUM 1024
#define DAT_BUF_LEN 4096

class CTemperatureDetection : public CThread
#ifdef DBG_PROXY
, public CICCInterface
#endif
{
public:

	PATTERN_SINGLETON_DECLARE(CTemperatureDetection);
    
	CTemperatureDetection();
	~CTemperatureDetection();
	
	///< 
    bool Start();
	
	///< 
	bool Stop();
	
    ///< 
    double checkTemperature();
	
	///< 
	double getTemperature() { return m_curTemperature;}
	
	///< 
	int calibrationChip();
	
	///< 
	void init_temp_sensor();

	int getAllTemp(float *fBuf, int *iNum);
	
	bool getShowIRImage();
	
#ifdef DBG_PROXY
	//CICCInterface
	int OnCommand(CCmd &command);
#endif

private:

	void ThreadProc();
	int getAllTempByCMD();

private:
	double              m_curTemperature;                   ///< 
	CMutex				m_Mutex;
	int					m_iRange;
	bool				m_bShowIRImage; ///< OSD0-1-
	float				m_fIRTemp[TEMP_DATA_NUM];
	bool				m_bLedTest; ///< led0-1-88.88
};

#define g_TempDetect (*CTemperatureDetection::instance())

#endif
#endif //__TEMPERATURE_DETECTION_H__

