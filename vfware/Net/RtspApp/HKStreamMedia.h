/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: HKStreamMedia.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef HK_RTSP_MEDIA_H__
#define HK_RTSP_MEDIA_H__

#ifdef HK_PARIVATE

#include <Net/NetIo/NetIo.h>
#include <Net/NetIo/HttpPdu.h>
#include <MultiTask/Thread.h>
#include <MultiTask/Mutex.h>
#include <MultiTask/Guard.h>
#include <APIs/Capture.h>
#include <Configs/ConfigEncode.h>
#include <list>

#define MAX_SLICE_NUM 8
#define FRAME_KEY_LEN 4
#define HK_MAX_FRAME_LEN   (1024*128)
#define HK_NAL_RTP_PACKET_SIZE   1400 
#define HK_RTSP_CLIENT_NUM 8

typedef enum
{ 
    HK_RTSP_TCP = 0,
    HK_RTSP_UDP = 1,
    HK_RTSP_OVER_MULTI_CAST = 2, /* wq */
    HK_RTSP_OVER_NR  = 3
}HK_RTSP;

typedef struct
{
    int sliceNum;
	struct
	{
		int len;
		char *value;
	}sliceNode[MAX_SLICE_NUM];
}HK_SliceInfo;

typedef struct
{
    int type;
	union
	{
		struct
		{
			int interleavedRtp;
			int interleavedRtcp;
			CEventHandler * tcpTransRtpRtcp;
		}tcpTrans;
		struct
		{
			CEventHandler * udpTransRtp;
			CEventHandler * udpTransRtcp;
		}udpTrans;
	}trans;
}HK_RTP_PARA;

typedef enum __HK_manager_enum_
{
    HK_PFrame_all= 0,
    HK_PFrame_None,
    HK_IFrame_None,
	
}HKManager_enum;

class CHKRtspMedia;
class HKCMediaProc : public CThread
{	
public:
	HKCMediaProc(const char *name, CHKRtspMedia *media);
	virtual ~HKCMediaProc();

	void ThreadProc();
	VD_BOOL PutPacket(int iChannel, uint iCodeType, CPacket *pPacket);
	void ClearPacket();
private:

	typedef struct tagPACKET_VIDEO
	{
		CPacket* pPacket;
		uint dwStreamType;
		uint channel;
	}PACKET_VIDEO;
	typedef std::list<PACKET_VIDEO> PACKET_LIST_VIDEO;
	PACKET_LIST_VIDEO m_packet_list;
	CMutex	m_mutex_list;
	int m_packet_count;
	int m_packet_length;
	CHKRtspMedia *m_Meida;
};

class CHKRtspMedia : public CObject
{
public:
	typedef enum
	{
		HK_MEDIA_STATE_INIT = 0,
		HK_MEDIA_STATE_PLAY,
		HK_MEDIA_STATE_PAUSE,
		HK_MEDIA_STATE_TERMDOWN,
		HK_MEDIA_STATE_NR,
	}HK_MEDIA_STATE;
	typedef std::vector<CPacket *> BufferList; 
public:
	CHKRtspMedia();
	virtual ~CHKRtspMedia();
	
    virtual int StartMedia();
	virtual int StopMedia();
	virtual void SetPara(void *para) {}
	void OnCapture(int iChannel, uint iCodeType, CPacket *pPacket);
	int GetMeidaState();
	int SetMeidaState(int state);
	int GetResolution() ;
	int SetChannel(int channel);
	int GetChannel();
	int GetVideoFormat();
	int SetStreamType(int stream);
	int GetStreamType();
	int SetTransHandler(CEventHandler *pHandler);
	void AddTimeStamp();
	void AddAudioTimeStamp();
	uint GetAudioTimeStamp();
    uint GetTimeStamp();
	ushort GetSeqNum();
	void AddSeqNum();
	int PutPacket(CPacket *ptk);
    int GetPacket(CPacket *& ptk);
	void VideoProc(int iChannel, uint iCodeType, CPacket *pPacket);
    void Init();

        int  NetStateDetect(int iDataLen);        
        int   DigiChNetStateDetect(int iDataLen);
        
        VD_INT32 m_iBitRate;
        VD_INT32 m_iResolution;
        
	int SendAudio(int ich,char *date,int length,bool marker);

    int parse_DQT( struct rtp_jpeg *out, char *d, int len );
    int parse_SOF( struct rtp_jpeg *out, char *d, int len );
    int parse_DHT( struct rtp_jpeg *out, char *d, int len );
    int jpeg_process_frame( struct frame *f, void *d );
    
//    void rtp_jpeg_init(void * _p);
    void jpeg_packet_rtp(char *_pInputBuffer, int _iLength);
    
private:
	void OnEncodeChange(CConfigEncode *pConfigEncode, int &ret);
	int NetRecv(CEventHandler *pHandler);
	void ProccessMediaStream(char *data, int len);
	void SendSlice(char *data, int len, VD_BOOL lastSlice);
	CPacket *GeneralRtpPacket(char nalHeader, char *data, int len, int fragIndex, VD_BOOL marker);
	void SendH265Slice(char *data, int len, VD_BOOL lastSlice);
	CPacket *GeneralH265RtpPacket(char nalHeader, char *data, int len, int fragIndex, VD_BOOL marker);
	
public:	
    HK_RTP_PARA m_TransPara;
	int m_iFPS;
    int emAdjustStat;
    CMutex m_MedaiMutex;
	
protected:
	int m_MediaState;
	BufferList m_BufferList;
	CMutex m_BufferListMutex;
	uint m_FrameCount;
	uint64_t m_SecCount;
	HKCMediaProc *m_MediaProc;
	VD_BOOL m_BFirstIframe;
	
private:
	int m_Channel;
	int m_videoformat;
	int m_StreamType;
	CABuffer m_ptkBuf;
	CEventHandler *m_TransHandler;
	uint m_RtpTimestamp;
	uint m_AudioTimeStamp;
	ushort m_SeqNum;
	uint64_t m_Ssrc;
	CConfigEncode* m_pCfgEncode;
	struct timeval m_LastDetectTime;
	struct timeval m_LastTime;
};

class CHKMediaManager : public CObject
{
public:
	CHKMediaManager();
	~CHKMediaManager();

	PATTERN_SINGLETON_DECLARE(CHKMediaManager);

	CHKRtspMedia * GetMedia();
	bool ReleaseMedia(CHKRtspMedia * media);

private:
	CHKRtspMedia **mediaList;
	CMutex m_Mutex;
};

#define g_HKMediaManager (*CHKMediaManager::instance())


extern const char HKsliceFlag[FRAME_KEY_LEN] ;
extern const int HKFTLOff[PACK_TYPE_FRAME_NUM];//frameTypeLen
extern const int HKFTHLen[PACK_TYPE_FRAME_NUM] ;//frameTypeHeader
extern const unsigned char HKframeTypeFlag[PACK_TYPE_FRAME_NUM][FRAME_KEY_LEN];
extern const unsigned char HKhisSpsFlag[CAPTURE_SIZE_EXT_NR][16];
extern const unsigned char HKhisPpsFlag[CAPTURE_SIZE_EXT_NR][8];

typedef void (CObject::*VNVideoProc)(int chn, int stream, CPacket *pPacket);

#endif
#endif
