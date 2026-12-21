/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: FaceCapture.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __FACE_CAPTURE_H__
#define __FACE_CAPTURE_H__

#ifdef FACE_CAPTURE

#include "Configs/ConfigCamera.h"
#include "MultiTask/Thread.h"
#include "Configs/ConfigEncode.h"

///< 
typedef enum 
{
	AI_FACE_ALG_Ingenic, //< T01
	AI_FACE_ALG_Horizon, //< X1
	AI_FACE_ALG_MorningCV, //< 
	AI_FACE_ALG_NR,
}AI_FACE_ALG_TYPE_E;


class CFaceCapture:public CThread
{
public:

	PATTERN_SINGLETON_DECLARE(CFaceCapture);
	CFaceCapture();
	~CFaceCapture();
    
	void onConfigFaceSnap(CConfigFaceSnap& cConfigFaceSnap, int& iRet);
    void onConfigEncode(CConfigEncode& cConfigEncode, int& iRet);
	void ThreadProc();
	int  Start();
	int  Stop();

private:
    

	CConfigFaceSnap     m_cfgFaceSnap; 
    CConfigEncode       m_cCfgEncode;
	
};
#define g_FaceCapture (*CFaceCapture::instance())

#endif
#endif // __FACE_CAPTURE_H__

