#ifndef __ONVIF_CAM_VIDEO_H__
#define __ONVIF_CAM_VIDEO_H__
#include <sys/prctl.h>

#include "System/BaseTypedef.h"
#include "System/Object.h"
#include "Media/ICapture.h"
#include "Devices/DevCapture.h"
#include "System/UserManager.h"
#include "APIs/Net.h"
#include "System/ABuffer.h"

#define SET_THREAD_NAME(name) (prctl(PR_SET_NAME, (unsigned long)name))

class COnvifCamVideo :public CThread
{
	public:
		PATTERN_SINGLETON_DECLARE(COnvifCamVideo);
		COnvifCamVideo();
		~COnvifCamVideo();
	public:
		int  ProSockfd0; //RPOFILE 
		int  ProSockfd1; //RPOFILE 
		VD_INT32 Start(int Channel, int StreamType);
		VD_INT32 Stop (int Channel, int StreamType);		
	private:
		VD_INT32 UpdateEncodeCfg();
		int GetSnapData(int iChn,char *FileName);
		int SavePicture(int Chn, char *PathName);
		VD_INT32 OnVideoData(int iChannel, uint iCodeType, CPacket *pPacket);
		VD_INT32 SendVideoData(uchar *pData, unsigned int iLen, unsigned char iChannel, unsigned char iStreamType, unsigned char FrameType);
		void OnCapture(int iChannel, uint iStreamType, CPacket *pPacket);
		bool SendVideoToServer();
		void ThreadProc();
	private:
		int       m_MainFps;  //
		int       m_MainReslution; //
		int       m_SubFps;  //
		int       m_SubReslution; //
		CPacket   *pSnapBuffer;	
		

		typedef struct PACKET_CAPTURE {
		        int chn;
		        CPacket* pPacket;
		        uint dwStreamType;
		public:
			uint			m_dwState;
			uint  			m_initFlag;
		}PACKET_CAPTURE;

		typedef std::list<PACKET_CAPTURE> PACKET_LIST;

		bool		m_bMainStreamStart;//
		bool		m_bSubStreamStart;//

		uint m_packet_count;
		PACKET_LIST m_packet_list;
		CMutex m_mutex_list;
		CABuffer m_ptkBufMain;
		CABuffer m_ptkBufSecond;
};

#define g_OnvifVideo (*COnvifCamVideo::instance())
#endif


