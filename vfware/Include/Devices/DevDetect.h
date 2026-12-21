/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: DevDetect.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __DEV_DETECT_H__
#define __DEV_DETECT_H__

#include "APIs/BlindDetect.h"
#include "APIs/MotionDetect.h"
#include "APIs/LossDetect.h"
#include "System/Object.h"
#include "System/DVRDEF.H"
#ifdef FUNCTION_SAVIA_INTELLIGENT
#include "APIs/IntAlarm.h"
#endif
#if defined (_SUVA) || defined (FUNCTION_INTELLIGENT)
#include "APIs/Analyse.h"
#include "Configs/ConfigEvents.h"
#endif
#include "APIs/Capture.h"

class CDevTripWireDetect : public CObject
{
	public:
		PATTERN_SINGLETON_DECLARE(CDevTripWireDetect);
		CDevTripWireDetect();
		virtual ~CDevTripWireDetect();
		uint GetState(int rule_idex);
	
	private:
		uint m_dwState;
};

class CDevRegionDetect : public CObject
{
public:
	PATTERN_SINGLETON_DECLARE(CDevRegionDetect);
	CDevRegionDetect();
	virtual ~CDevRegionDetect();
	uint GetState(int rule_idex);

private:
	uint m_dwState;
};

class CDevMotionDetect : public CObject
{
public:
	PATTERN_SINGLETON_DECLARE(CDevMotionDetect);
	CDevMotionDetect();
	virtual ~CDevMotionDetect();
	static	VD_BOOL GetCaps(MOTION_DETECT_CAPS * pCaps);
	VD_BOOL SetParameter(int channel, MOTION_DETECT_PARAM *pParam);
	VD_BOOL getDetectParam(int iChannel, MOTION_DETECT_RESULT* pParam);
	uint GetState();
	VD_BOOL ShowHint(int channel, int enable);

private:
	uint m_dwState;
};

class CDevLossDetect : public CObject
{
public:
	PATTERN_SINGLETON_DECLARE(CDevLossDetect);
	CDevLossDetect();
	virtual ~CDevLossDetect();
	static	VD_BOOL GetCaps(LOSS_DETECT_CAPS * pCaps);
	uint GetState();
	uint GetLossState();

private:
	uint m_dwState;
	uint m_dwLossState;
};

class CDevBlindDetect : public CObject
{
public:
	PATTERN_SINGLETON_DECLARE(CDevBlindDetect);
	CDevBlindDetect();
	virtual ~CDevBlindDetect();
	static	VD_BOOL GetCaps(BLIND_DETECT_CAPS * pCaps);
	VD_BOOL SetParameter(int channel, BLIND_DETECT_PARAM *pParam);
	uint GetState();

private:
	uint m_dwState;
};
#ifdef FUNCTION_SAVIA_INTELLIGENT  //add langzi 2009-12-17 savia
//add langzi 2009-12-12
class CDevIntelligentDetect : public CObject
{
public:
	PATTERN_SINGLETON_DECLARE(CDevIntelligentDetect);
	CDevIntelligentDetect();
	virtual ~CDevIntelligentDetect();
	static	VD_BOOL GetCaps(Intelligent_Alarm_CAPS * pCaps);
	VD_BOOL SetParameter(int channel, IPADDR ip, int *pParam);
	int GetState(int channel, IPADDR serverip);

private:
	int m_dwState;
};
#endif
#ifdef FUNCTION_INTELLIGENT
/// 
class CDevAnalyse:public CObject
{
public:
	PATTERN_SINGLETON_DECLARE(CDevAnalyse);
	CDevAnalyse();
	virtual ~CDevAnalyse();

	static VD_BOOL getCaps(ANALYSE_DETECT_CAPS * pCaps);
	int getState();
	VD_BOOL setParameter(int channel, INTELLIGENTTYPE type,ANALYSE_DETECT_PARAM *pParam);
	VD_BOOL getResult(int channel, INTELLIGENTTYPE type, ANALYSE_DETECT_RESULT *pResult);

private:
	uint m_dwAnalyseState;
	//ANALYSE_DETECT_RESULT m_analyseResult;	///< 
};

#endif 

#ifdef _SUVA
/// suva
typedef struct 
{
   	uint AlmState;
	uint RectNum[16] ; //16 
}SUVA_HIT_STAT;

class CDevSuvaAnalyse : public CObject
{
public:
	PATTERN_SINGLETON_DECLARE(CDevSuvaAnalyse);
	CDevSuvaAnalyse();
	virtual ~CDevSuvaAnalyse();

	//static VD_BOOL getCaps(ANALYSE_DETECT_CAPS * pCaps);
	//int getState();
	//VD_BOOL setParameter(int channel, INTELLIGENTTYPE type,ANALYSE_DETECT_PARAM *pParam);
	//VD_BOOL getResult(int channel, INTELLIGENTTYPE type, ANALYSE_DETECT_RESULT *pResult);
    
	void OnConfigSuvaDetect(CConfigSuvaDetect* pConfigSuvaDetect, int &ret);

	// GetState
	int GetState(); 
	SUVA_HIT_STAT* CDevSuvaAnalyse::GetHitState();
	uint CDevSuvaAnalyse::GetFlostState();
	uint CDevSuvaAnalyse::GetShakeState();
	uint CDevSuvaAnalyse::GetLightState();
	uint CDevSuvaAnalyse::GetDarkState();
	uint CDevSuvaAnalyse::GetSimpleState();
	
private:
	//uint m_dwAnalyseState;
	//ANALYSE_DETECT_RESULT m_analyseResult;	///< 
	CConfigSuvaDetect *m_ConfigSuvaDetect;

	SUVA_HIT_STAT m_HitState;
	uint m_ShakeState  ;//;
	uint m_FlostState;  //
	uint m_LightState;
	uint m_DarkState;
	uint m_SimpleState;	//
};


#endif

class CDevHumanoidDetect : public CObject
{
public:
	PATTERN_SINGLETON_DECLARE(CDevHumanoidDetect);
	CDevHumanoidDetect();
	virtual ~CDevHumanoidDetect();
	uint GetState();
private:
	uint m_dwState;
};

class CDevVehicleDetect : public CObject
{
public:
	PATTERN_SINGLETON_DECLARE(CDevVehicleDetect);
	CDevVehicleDetect();
	virtual ~CDevVehicleDetect();
	uint GetState();
private:
	uint m_dwState;
};


class CDevCryDetect : public CObject
{
public:
	PATTERN_SINGLETON_DECLARE(CDevCryDetect);
	CDevCryDetect();
	virtual ~CDevCryDetect();
	uint GetState();
private:
	uint m_dwState;
};

class CDevAbnormalSoundDetect : public CObject
{
public:
	PATTERN_SINGLETON_DECLARE(CDevAbnormalSoundDetect);
	CDevAbnormalSoundDetect();
	virtual ~CDevAbnormalSoundDetect();
	uint GetState();
private:
	uint m_dwState;
};

class CDevEbikeDetect : public CObject
{
public:
	PATTERN_SINGLETON_DECLARE(CDevEbikeDetect);
	CDevEbikeDetect();
	virtual ~CDevEbikeDetect();
	uint GetState();
private:
	uint m_dwState;
};

class CDevFaceDetect : public CObject
{
public:
	PATTERN_SINGLETON_DECLARE(CDevFaceDetect);
	CDevFaceDetect();
	virtual ~CDevFaceDetect();
	uint GetState();
private:
	uint m_dwState;
};

class CDevFlameDetect : public CObject
{
public:
	PATTERN_SINGLETON_DECLARE(CDevFlameDetect);
	CDevFlameDetect();
	virtual ~CDevFlameDetect();
	uint GetState();
private:
	uint m_dwState;
};



#endif// __DEV_DETECT_H__
