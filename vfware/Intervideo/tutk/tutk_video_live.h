#ifndef __TUTK_VIDEO_LIVE_H__
#define __TUTK_VIDEO_LIVE_H__

#include "MultiTask/Thread.h"
#include "System/Object.h"

#include "Functions/Record.h"

#include <sys/prctl.h>

#include "System/BaseTypedef.h"
#include "System/Object.h"
#include "Media/ICapture.h"
#include "Devices/DevCapture.h"
#include "System/UserManager.h"
#include "APIs/Net.h"
#include "System/ABuffer.h"

#include "IOTCAPIs.h"
#include "AVAPIs.h"
#include "P2PCam/AVFRAMEINFO.h"
#include "P2PCam/AVIOCTRLDEFs.h"

class TUTKVideoLiveThread: public CThread
{
public:
	TUTKVideoLiveThread();
	~TUTKVideoLiveThread();
	static TUTKVideoLiveThread *getInstance();
	int Start(int Channel, int StreamType);
	int Stop(int Channel, int StreamType);

private:
	virtual void ThreadProc();

	int SendVideoToServer();

	int OnVideoData(int iChannel, uint iCodeType, CPacket *pPacket);
	
	void OnCapture(int iChannel, uint iStreamType, CPacket *pPacket);

	int SendVideoData(uchar *pData, unsigned int iLen, unsigned char iChannel, unsigned char iStreamType, unsigned char FrameType);
		
	int TUTKClearPacketList();

	void onConfigEncode(CConfigEncode& cConfigEncode, int& iRet);
private:
	//bool		m_bMainIFrame;//I
	//bool		m_bSubIFrame;//I
	
	typedef struct PACKET_CAPTURE {
			int chn;
			CPacket* pPacket;
			uint dwStreamType;
	}PACKET_CAPTURE;
	
	typedef std::list<PACKET_CAPTURE> PACKET_LIST;
	
	bool		m_bMainStreamStart;//
	bool		m_bSubStreamStart;//

	CConfigEncode	m_cCfgEncode;
	int			m_MainFps;  //
	int			m_MainAudio;//

	int			m_SubFps;  //
	int			m_SubAudio;//
	
	unsigned int m_MainPts; //,
	unsigned int m_AudioPts; //,
	unsigned int m_SubPts; //,
	//unsigned int	m_time_zone;

	uint		m_packet_count;
	PACKET_LIST	m_packet_list;
	CMutex		m_mutex_list;
	unsigned char m_bIsFirstFrame;
	
	CABuffer	m_ptkBufMain;
	CABuffer	m_ptkBufSub;
	CABuffer	m_ptkBufAudio;//,320
	CABuffer	m_ptkBufAudioTmp;//

	unsigned int m_videoMainFrameCount;
	unsigned int m_videoSubFrameCount;
	unsigned int m_audioFrameCount;

private:
	static TUTKVideoLiveThread *m_Instance;
	static CMutex m_mutex;
};



class TUTKAudioTalkThread: public CThread
{
public:
	TUTKAudioTalkThread();
	~TUTKAudioTalkThread();
	static TUTKAudioTalkThread *getInstance();

	int GetThreadStatus();
	int Start(int userIndex);
	int Stop();

private:
	virtual void ThreadProc();

	int PutAuidoOutData(const unsigned char *buf, unsigned int len, FRAMEINFO_t *pFrameInfo);

private:
	int m_userIndex;
	

private:
	static TUTKAudioTalkThread *m_Instance;
	static CMutex m_mutex;

};
#endif //__TUTK_VIDEO_LIVE_H__
