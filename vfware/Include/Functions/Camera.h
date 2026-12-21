/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Camera.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __CAMERA_H_
#define __CAMERA_H_

#include "Configs/ConfigCamera.h"
#include "System/BaseTypedef.h"


class CCamera : CObject
{
public:
	PATTERN_SINGLETON_DECLARE(CCamera);
	CCamera();
	~CCamera();
	void UpdateConfig();
	void Start();

private:
	void onConfigCamera(CConfigCamera* pConfig, int& ret);
	void onConfigCameraExt(CConfigCameraExt* pConfig, int& ret);
	void onConfigCameraAdd(CConfigCameraADD* cConfigCameraAdd, int& ret);
	void onConfigCameraISP(CConfigCamerISP* cConfigCameraIsp, int& ret);
	void onConfigFaceSnap(CConfigFaceSnap* cConfigFaceSnap, int& ret);
	void onConfigCameraWB(CConfigWhiteBalance* cConfigCameraWb, int& ret);
	int FlipTS2WJA(int type);
	int FlipWJA2TS(int type);
		
	int OnConsole(int argc, char **argv);
	void OnHelp(const char* opr, const char* value1, const char* value2);
	
protected:
private:
	CConfigCamera	m_CcfgCamera;
	CConfigCameraExt   m_ConfigCameraExt;
	CConfigCameraADD   m_CcfgCameraAdd;
	CConfigCamerISP  m_CcfgCameraIsp;
	CConfigFaceSnap		m_cfgFaceSnap;
	CConfigWhiteBalance  m_cfgCameraWb;
};

#define g_Camera (*CCamera::instance())

#endif
