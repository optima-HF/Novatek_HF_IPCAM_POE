/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: HttpSnap.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __HTTP_SNAP_H__
#define __HTTP_SNAP_H__


#ifdef _SUPPORT_HTTP_SNAP

#include "Functions/Snap.h"
#include "MultiTask/Thread.h"
#include "System/ABuffer.h"

class CHttpSnap: public CThread
{
public:
	PATTERN_SINGLETON_DECLARE(CHttpSnap);
	CHttpSnap();
	~CHttpSnap();

	bool Start();
	bool Stop(bool bWaited = false);

	bool SendAudioToClient();

	bool GetSnapFrame();

private:

	void OnCapture(int iChannel, uint iStreamType, CPacket *pPacket);
	
	void JpegOnSnap(int iChannel, uint dwStreamType, CPacket *pPacket);
	
	bool StartSnapShot();
	
	bool StopSnapShot();

	bool StartAudio();

	void ThreadProc();

	int HttpsocketCreate(int* pFD);

	int sendPic(int* pFD);

	int sendTxt(int* pFD, int statusCode);

	int sendSysRunTime(int* pFD, unsigned long runTime);
	
	bool OnVideoData(int iChannel, uint iCodeType, CPacket *pPacket);
	
	bool SendVideoData(uchar *pData, unsigned int iLen, unsigned char iChannel, unsigned char iStreamType, unsigned char FrameType);
	
	bool ClearPacketList();
	
private:

	CConfigEncode	m_CfgEncode;

	CPacket* 		m_pPicPkt;					//
	CPacket* 		m_pPicturePkt;				//
	int 			m_PicWriteLength;
	CMutex			m_SnapMutex;				//! m_pPkt

	int				m_HttpSnapPort;
	int				m_PictureWidth;				//
	int				m_PictureHeight;			//

	typedef struct PACKET_CAPTURE {
			int chn;
			CPacket* pPacket;
			uint dwStreamType;
	}PACKET_CAPTURE;
	typedef std::list<PACKET_CAPTURE> PACKET_LIST;

	uint		m_packet_count;
	PACKET_LIST	m_packet_list;
	CMutex		m_mutex_list;

	CABuffer	m_ptkBufAudio;//,320
	CABuffer	m_ptkBufAudioTmp;//

	unsigned char audioBuffer[2560]; 
	
};

#define g_HttpSnap (*CHttpSnap::instance())

#endif
#endif

