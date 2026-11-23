#ifndef __HSD_P2P_CAM_VIDEO_H__
#define __HSD_P2P_CAM_VIDEO_H__
#include <sys/prctl.h>

#include "System/BaseTypedef.h"
#include "System/Object.h"
#include "Media/ICapture.h"
#include "Devices/DevCapture.h"
#include "System/UserManager.h"
#include "APIs/Net.h"
#include "System/ABuffer.h"

#define SET_THREAD_NAME(name) (prctl(PR_SET_NAME, (unsigned long)name))

class CHsdP2pCamVideo :public CThread
{
public:
	CHsdP2pCamVideo();
	~CHsdP2pCamVideo();
public:
	VD_INT32 Start(int Channel, int StreamType,unsigned int	 in_dwUserData);
	VD_INT32 Stop (int Channel, int StreamType);

	VD_INT32 SetRequestVideoChn(int chn, int type, int isstart);
	
private:
	VD_INT32 UpdateEncodeCfg();
	VD_INT32 OnVideoData(int iChannel, uint iCodeType, CPacket *pPacket);
	VD_INT32 SendVideoData(uchar *pData, unsigned int iLen, unsigned char iChannel, unsigned char iStreamType, unsigned char FrameType);
	void OnCapture(int iChannel, uint iStreamType, CPacket *pPacket);
	bool SendVideoToServer();
	void ThreadProc();
	void onConfigEncode(CConfigEncode& cConfigEncode, int& iRet);

	bool ClearPacketList();

	void onConfigCamera(CConfigCameraADD* cConfigCamera, int& ret);
	
private:
	int       m_MainFps;  //
	int		  m_MainAudio;//
	int       m_MainReslution; //
	int       m_SubFps;  //
	int		  m_SubAudio;//
	int       m_SubReslution; //
	
	bool		m_bMainStreamStart;//
	bool		m_bSubStreamStart;//
	
	unsigned int	 m_dwUserData;
	CConfigEncode		m_cCfgEncode;
	typedef struct PACKET_CAPTURE {
	        int chn;
	        CPacket* pPacket;
	        uint dwStreamType;
	}PACKET_CAPTURE;

	typedef std::list<PACKET_CAPTURE> PACKET_LIST;

	bool		m_bMainIFrame;//I
	bool		m_bSubIFrame;//I

	int m_packet_count;
	PACKET_LIST m_packet_list;
	CMutex m_mutex_list;
	unsigned char m_bIsFirstFrame;
	CABuffer m_ptkBufMain;
	CABuffer m_ptkBufSecond;
	CABuffer m_ptkBufAudio;//,320
	CABuffer m_ptkBufAudioTmp;//

	char 	m_channel[2][2];
	CConfigCameraADD m_cfgCamera;
};

#endif


