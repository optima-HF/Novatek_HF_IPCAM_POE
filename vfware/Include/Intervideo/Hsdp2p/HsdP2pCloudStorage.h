#ifndef __HSD_P2P_CLOUD_STORAGE_H__
#define __HSD_P2P_CLOUD_STORAGE_H__

#ifdef HSDP2P_CLOUD_STORAGE

#include "Devices/DevCapture.h"
#include "System/ABuffer.h"
#include "../../../Intervideo/hsd/Head/NPC_CS_DevCloudServer.h"
#include "../../../Intervideo/hsd/Head/NPC_UMSP_HttpAPI.h"


//#define CLOUD_AUTH_KEY 	"N2E5MGM2OTU4ODg0NmFhMjk1" 	// key
#define CLOUD_AUTH_KEY 	"PTMJ8TTKP2S4AM" 	// key


typedef struct _HSD_CLOUD_FILEURLID
{
	unsigned char sFileId[128];		//ID
	unsigned char sFileURL[1024];	//URL
}stHsdFileUrlID;

class CHsdP2pCloudStorage: public CThread
{
public:

	enum
	{
		CLOUD_STREAM_DATA,
		CLOUD_STREAM_HEAD,
		CLOUD_STREAM_TRAIL,
	};

	PATTERN_SINGLETON_DECLARE(CHsdP2pCloudStorage);

	CHsdP2pCloudStorage();
	~CHsdP2pCloudStorage();

	bool Start();
	bool Stop();
	void ThreadProc();

	void SetEventStartFlag(int iFlag);	
	void SetEventStopFlag(int iFlag);
	
	int DealVideoStreamTS(void *VData , unsigned int DataLen,unsigned long Duration);

	//!  TS
	int SendVideoStreamTS(void *VData , unsigned int DataLen,unsigned long Duration);

	int SendLiveStreamTS(void *VData , unsigned int DataLen,unsigned long Duration);

	int CaptureImgAndProcess();

	bool VideoDataProcess();

	int startLive();

	int stopLive();

private:

	
	//
	bool GetInfoFromFile();
	
	//
	bool CheckNetState();

	//
	int StartCloudStorageService();
	
	//
	int StopCloudStorageService();
	
	//
	bool CloudStorage_NP_F_CS_QuerPop(int ieventType);
	
	//ID
	int CloudStorage_NP_F_CS_GenerateEventId(NPC_INT iEventType,NPC_INT iAlarmType,int icodeType,NPC_INT iDuration,PNPC_ULONG out_pEventId);

	//ID
	int CloudStorage_NP_F_CS_DeleteEventId(NPC_UINT uiEventId);
	
	//
	int CloudStorage_NP_F_CS_CreateUploadTask(NPC_ULONG uEventId,int ifileType,int icodeType,unsigned int bThumbFlag,unsigned int *uiTaskId);
	
	//
	int	CloudStorage_NP_F_CS_CloseUploadTask(unsigned int uiTaskId);

	//
	int CloudStorage_NP_F_CS_Upload(unsigned char *pSendData,unsigned int uiDataLen, unsigned int uiTaskId);

	//
	int CloudStorage_NP_F_CS_UploadFileInfoToCloud(PNPC_S_CS_FILE_INFO tFileInfo,unsigned int uiTaskId,PNPC_CHAR pRemark,stHsdFileUrlID *stOutUrlId);
	
	//ID
	void CloudStorage_NPC_F_UMSP_MC_CreateAlarmId(char *out_pAlarmId);

	//
	void CloudStorage_NPC_DevSendAlarmMsg(unsigned char *in_pFileId,unsigned char *in_link_img_id,unsigned char *in_pPicURL,char *in_pUmid,int in_iChannelNo,int in_iAlarmType);

	// 
	void JpegOnSnap(int iChannel, uint dwStreamType, CPacket *pPacket);
	
	//jpeg
	bool CheckJpegFromat(unsigned char *Cbuffer,unsigned long ulength);
	
	//
	int StartVideoAndImgCap(int StreamType);
	
	void OnCapture(int iChannel, uint iStreamType, CPacket *pPacket);

	int StopVideoAndImgCap(int StreamType);

	//TS 
	// 1
	int CloudStorage_F_HSL_MediaCreate(); 
	//!  2
	int CloudStorage_F_HSL_InputMedia(unsigned char *ucDataBuff, unsigned int dataLength, bool keyFrame, bool audio);
	
	bool SendVideoToServer();

	//
	int ProcessImg(CPacket* pFile , int iAlarmType);

	void onConfigEncode(CConfigEncode& cConfigEncode, int& iRet);
	
	int SendVideoData(uchar *pData, unsigned int iLen, unsigned char iChannel, unsigned char iStreamType, unsigned char FrameType);

	void OnVideoData(int iChannel, uint iCodeType, CPacket *pPacket);
	
	bool ClearPacketList();

	bool ClearCapturePacketList();

private:
	
	typedef struct _CPACKET_CAPTURE {
        int chn;
        CPacket* pPacket;
        unsigned int dwStreamType;
		unsigned long Duration;
	}CPACKET_CAPTURE;
	typedef std::list<CPACKET_CAPTURE> V_PACKET_LIST; //

	int				m_iChannelNo;				//
	int				m_channel;
	int				m_StreamType;

	bool			m_bInit;//
	
	bool			m_bMainIFrame;//I
	bool			m_bSubIFrame;//I

	stHsdFileUrlID	m_pictureUrlId;//

	SYSTEM_TIME 	m_eventStartTime;
	SYSTEM_TIME 	m_eventEndTime;
	SYSTEM_TIME 	m_LiveStartTime;

	CConfigEncode	m_cCfgEncode;
	int 			m_CloudFps;	//
	int				m_CloudAudio;//
	int				m_CloudGOP;  //I
	int				m_CloudCompression;// 

	int				m_iVideoStatus;//0-,1-,2-,3-
	int				m_iLiveStatus;//,0-,1-

	bool			m_bMainStreamStart;//
	bool			m_bSubStreamStart;//

	void *			m_pCSHdl;					//
	void  			*m_HSLMediaHandle ; //HLS
	
	char			m_sNetDevId[100];				//UUID
	char			m_sNetDevMac[32]; 			//Mac
	char			m_sMonServerAddr[100];			//

	bool            m_bNeedSendPictureFlag;  	//0-, 1-

	CPacket* 		m_pPicPkt;//
	int 			m_PicWriteLength;
	int             m_PictureFlag;//0-,1-
	
	CMutex			m_SnapMutex;				//! m_pPkt
	CMutex			m_Mutex;


	unsigned long 	m_ulEventId;//ID
	int 			m_iAlarmType;
	int				m_iEventIsVideo;// 1, 2

	int 			m_packet_count;//
	CMutex 			m_mutex_list;//
	V_PACKET_LIST 	m_packet_list;

	int 			m_packet_capture_count;//
	CMutex 			m_mutex_capture_list;//
	V_PACKET_LIST 	m_packet_capture_list;

	CABuffer 		m_ptkBufMain;  // buffer
	CABuffer		m_ptkBufSub;
	CABuffer		m_ptkBufAudio;//,320
	CABuffer		m_ptkBufAudioTmp;//
};


#define g_HsdCloudStorage (*CHsdP2pCloudStorage::instance())


#endif
#endif


