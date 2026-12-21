/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: DevAudioIn.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef _DEVAUDIOIN_H
#define _DEVAUDIOIN_H

#include "APIs/Audio.h"
#include "MultiTask/Thread.h"
#include "MultiTask/Timer.h"
#include "System/Object.h"
#include "System/Signals.h"
#include "System/Packet.h"

class CAudioInManager;

/*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/

class CDevAudioIn : public CObject
{
public:
	typedef TSignal2<int, CPacket *>::SigProc SIG_DEV_CAP_BUFFER;

	CDevAudioIn(int iChannel);
	~CDevAudioIn();
	static	int GetChannels ();// 
	static	VD_BOOL GetCaps(AUDIOIN_CAPS * pCaps);// 	
	int SetFormat(int iChannel, AUDIOIN_FORMAT * pFormat);
	int GetFormat(int iChannel, AUDIOIN_FORMAT * pFormat);
	static	int GetFormats(AUDIOIN_FORMAT* pFormat, int iMax);
	VD_BOOL Start(CObject * pObj, SIG_DEV_CAP_BUFFER pProc);// 
	VD_BOOL Stop(CObject * pObj, SIG_DEV_CAP_BUFFER pProc);
	virtual void ThreadProc(){};
	void OnData(CPacket *);
	static CDevAudioIn* instance(int iChannle); 

private:
	int		m_iChannel;
	uint	m_dwBytes;
	uint	m_dwBytesOld;
	uint	m_dwBytesMask;
	uint	m_Time;
	TSignal2<int, CPacket *> m_sigBuffer;

	static CAudioInManager* m_pManager;
	static CDevAudioIn* _instance[N_AUDIO_IN]; 
	static CMutex singMutex[N_AUDIO_IN];
};

/*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/

class CAudioInManager : public CThread
{
public:
	CAudioInManager();
	~CAudioInManager();
	void Start();
	void Stop();
	void Init(int iChannel, CDevAudioIn *);
	void ThreadProc();
protected:

private:
	CDevAudioIn * m_pDevCap[N_AUDIO_IN];
	int m_iUser;
	CMutex m_Mutex;
};

#endif // _DEVAUDIOIN_H
