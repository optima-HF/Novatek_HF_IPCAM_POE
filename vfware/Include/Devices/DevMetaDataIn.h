/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: DevMetaDataIn.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef _DEVMETADATAIN_H
#define _DEVMETADATAIN_H

#include "APIs/Audio.h"
#include "MultiTask/Thread.h"
#include "MultiTask/Timer.h"
#include "System/Object.h"
#include "System/Signals.h"
#include "System/Packet.h"
#include "MultiTask/Timer.h"
class CMetaDataInManager;

/*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/

#ifndef DEV_ALARM_META_TYPES_DEFINED
#define DEV_ALARM_META_TYPES_DEFINED

enum{
	MD_ALARM_FALSE = 0,			//
	MD_ALARM_TRUE,				//
};

enum
{
    NO_ANY_ALARM 		= 0,				//
    IOPORT_ALARM,						//IO
    MD_ALARM,							//
    VIDEO_LOST,      					//
};

#endif /* DEV_ALARM_META_TYPES_DEFINED */

class CDevMetaDataIn : public CObject
{
public:
	typedef TSignal2<int, CPacket *>::SigProc SIG_DEV_CAP_BUFFER;

	CDevMetaDataIn(int iChannel);
	~CDevMetaDataIn();
	VD_BOOL Start(CObject * pObj, SIG_DEV_CAP_BUFFER pProc);// 
	VD_BOOL Stop(CObject * pObj, SIG_DEV_CAP_BUFFER pProc);
	virtual void ThreadProc(){};
	void OnData(CPacket *);
	static CDevMetaDataIn* instance(int iChannle); 

private:
	int		m_iChannel;
	uint	m_dwBytes;
	uint	m_dwBytesOld;
	uint	m_dwBytesMask;
	uint	m_Time;
	TSignal2<int, CPacket *> m_sigBuffer;

	static CDevMetaDataIn* _instance[N_METADATA_IN]; 
	static CMutex singMutex[N_METADATA_IN];
};

/*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/

class CMetaDataInManager : public CThread
{
public:
	PATTERN_SINGLETON_DECLARE(CMetaDataInManager);
	CMetaDataInManager();
	~CMetaDataInManager();
	void Start();
	void Stop();
	void Init(int iChannel, CDevMetaDataIn *);
	void ThreadProc();
	int SetAlarmState(int Channel, int AlmType,int AlmAction);
	int DelaySetAlarmState(int AlmAction);
	int PackAlarmStream(int iChannel,int type, unsigned char* pBuffer, unsigned pdwCount);
	char*  FunUTCtime();
protected:

private:
	CDevMetaDataIn * m_pDevCap[N_METADATA_IN];
	int m_iUser;
	CMutex m_Mutex;
	int MotionAlmStatus[N_METADATA_IN];
	static volatile int m_alarmState;
private:
	 CTimer m_cTimer;	

};
#define g_MetaData (*CMetaDataInManager::instance())
#endif 
