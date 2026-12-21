/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: DevExCapture.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __DEV_PREVIEW_CAPTURE_H__
#define __DEV_PREVIEW_CAPTURE_H__

#include "APIs/ExCapture.h"
#include "APIs/Capture.h"
#include "MultiTask/Thread.h"
#include "MultiTask/Timer.h"
#include "System/Object.h"
#include "System/Signals.h"
#include "System/Packet.h"

class CExCaptureManager;
class CDevExCapture : public CThread
{
public:
	typedef TSignal2<int, CPacket *>::SigProc SIG_DEV_CAP_BUFFER;

	PATTERN_SINGLETON_DECLARE(CDevExCapture);
	CDevExCapture();
	~CDevExCapture();
	static	int GetChannels ();// 
	static	VD_BOOL GetCaps(CAPTURE_CAPS * pCaps);// 
	VD_BOOL SetVstd(uint dwStandard);	// 
	VD_BOOL SetFormat(uchar Compression, uchar BitRateControl, uchar ImageSize, uchar ImageQuality,uchar FramesPerSecond);// 
	VD_BOOL SetColor(uchar Brightness, uchar	Contrast, uchar Saturation, uchar Hue, uchar Gain);// 
	VD_BOOL SetTime(SYSTEM_TIME * pSysTime);
	VD_BOOL Start(CObject * pObj, SIG_DEV_CAP_BUFFER pProc, uint dwFlags);// 
	VD_BOOL Stop(CObject * pObj, SIG_DEV_CAP_BUFFER pProc);
	
	//! I
	VD_BOOL SetIFrame();

	uint GetBitRate();
	virtual void ThreadProc(){};
	void OnData(CPacket *);

private:
	int		m_iChannel;
	uint	m_dwBytes;
	uint	m_dwBytesOld;
	uint	m_dwBytesMask;
	uint64_t	m_Time;
	TSignal2<int, CPacket *> m_sigBuffer;

	static CExCaptureManager* m_pManager;
};

class CExCaptureManager : public CThread
{
public:
	CExCaptureManager();
	~CExCaptureManager();
	void Start();
	void Stop();
	void Init(int iChannel, CDevExCapture *);
	void ThreadProc();
protected:
private:
	CDevExCapture * m_pDevCap[N_SYS_CH];
	int m_iUser;
	CMutex m_Mutex;
};

#endif// __DEV_PREVIEW_CAPTURE_H__
