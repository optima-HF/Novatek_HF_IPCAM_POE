/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: RtmpClientThread.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifdef RTMP_CLIENT
#ifndef RTMPCLIENTTHREAD_H
#define RTMPCLIENTTHREAD_H


#include "librtmp/rtmp.h"
#include "librtmp/xiecc_rtmp.h"

#include "MultiTask/Thread.h"
#include "System/Object.h"
#include "Configs/ConfigManager.h"
#include "System/DevSearch.h"
#include "Functions/Snap.h"
#include "System/ABuffer.h"



class CRtmpClientThread:public CThread
{
public:
	PATTERN_SINGLETON_DECLARE(CRtmpClientThread);
	CRtmpClientThread();
	~CRtmpClientThread();

	bool Start();
	bool Stop(bool bWaited = false);

	void OnCapture(int iChannel, uint iStreamType, CPacket *pPacket);

	bool GetConnectStatus();

	void SetConnectAgain();
	
private:
	void ThreadProc();

	int ClearPacketList();

	int SendVideoToServer();

	int OnVideoData(int iChannel, uint iCodeType, CPacket *pPacket);
	
	int SendVideoData(uchar *pData, unsigned int iLen, unsigned char iChannel, unsigned char iStreamType, unsigned char FrameType);

	void onConfigEncode(CConfigEncode& cConfigEncode, int& iRet);

	
private:
	typedef struct PACKET_CAPTURE {
		int chn;
		CPacket* pPacket;
		uint dwStreamType;
	}PACKET_CAPTURE;

	typedef std::list<PACKET_CAPTURE> PACKET_LIST;
	
	uint		m_packet_count;
	PACKET_LIST	m_packet_list;
	CMutex		m_mutex_list;
	unsigned int m_MainPts; //,

	CABuffer	m_ptkBufMain;

	bool m_status;
	bool m_waitIFreamFlag;

	CConfigRTMPClient m_RTMPClientTable;
	CConfigEncode	m_cCfgEncode;
	int			m_MainFps;  //

	unsigned int m_pts;
    unsigned int m_dts;
	volatile bool m_resync;            /* B251: queue overflowed -> drop partial frame, wait for next I frame */
	unsigned long long m_ptsStartMs;   /* B251: wall clock at publish start, used to resync m_pts */

};

#define g_CRtmpClientThread (*CRtmpClientThread::instance())

#endif

#endif //RTMP_CLIENT
