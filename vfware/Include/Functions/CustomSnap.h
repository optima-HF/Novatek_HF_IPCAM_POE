/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: CustomSnap.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __Custom_Snap_H__
#define __Custom_Snap_H__
#ifdef ENC_SUPPORT_CUSTOMTOMSNAP

#include "MultiTask/Thread.h"
#include "System/Packet.h"
#include <sys/socket.h>
#include "System/Object.h"
#include "System/Version.h"
#include <netinet/in.h>
#include <arpa/inet.h>
#include "Configs/ConfigNet.h"

#define FACE_HEAD_LEN  16



class CDevAlarm;

class CCustomSnap:public CThread
{
public:
	PATTERN_SINGLETON_DECLARE(CCustomSnap);
	CCustomSnap();
	~CCustomSnap();
	void ThreadProc();
	void SnapResultProc();
	int Start();
	int Stop();
	void OnCapture(int iChannel, uint dwStreamType, CPacket *pPacket);
private:
	int StartCapture();
	int StopCapture();
	int SendPictureToNet(uchar *pbuffer,int frameLength);
	void PushQUEUE(uchar *pbuffer,int frameLength);
	int ConnectNet();
	CPacket*            m_ptmpPacket;                       ///< ,
	uint 				m_write_len;                        ///< 
	int lumi_state;
	int m_iChannel;
	int isStartCapture;
	VD_HANDLE           m_CustomSnapThread;
	CPacket*            m_SendPacket;//
	CSemaphore m_Semaphore;
	CMutex m_Mutex;
	int m_msg;
	int m_sockfd;
	int m_CounterAlarm;
	int mAlarmState;
	uint64 m_CurTime;	//
	int mOldState;
	CConifgCustomSnaptel m_CustomSnaptel;
	CDevAlarm 		*m_pDevAlarm;
};


#define g_CustomSnap (*CCustomSnap::instance())


#endif

#endif

