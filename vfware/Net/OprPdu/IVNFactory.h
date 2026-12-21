/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: IVNFactory.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#pragma once

#include "System/Object.h"
#include "System/ABuffer.h"
#include "System/Packet.h"

class CIVnPdu;

class CVNFactory:public CObject
{
public:

	CVNFactory();
	~CVNFactory();

	int ProcessFactoryCmd(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	//int SetSysTime(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);

	//int QueryChanTitle(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	//int ModChanTitle(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);

	//int SetExtAlarm(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	//int SimuAlarmIn(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	//int SimuAlarmOut(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	
	//int ForceIFrame(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	//int CtrlPantz(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
private:
	int StartAudioIn(int channel);
	int StopAudioIn(int channel);
	int StopAudioTest();
	void OnStopAudio(int arg);

	int OnAudioData(int iChannel, CPacket *pPacket);

	bool					m_AudioInInit;//
	unsigned long long int	m_AudioPts;//,
	char 					m_audioBuf[320];//G711
	int 					m_audioBufPos;//
	int						m_FrameCount;//,25
	CABuffer				m_ptkBufAudio;//,320

	CTimer					m_TimerStopAudio;

};

