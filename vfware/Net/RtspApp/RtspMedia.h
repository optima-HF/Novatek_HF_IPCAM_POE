/*!*******************************************************************
**                  Rtsp Module for General Network
*********************************************************************
**
**        (c)Copyright 2010,Visiondigi Technology Stock Co.Ltd.
**                          All Rights Reserved
**
**File Name:              RtspMedia.h
**Version:                  Version 0.01
**Author:                  
**Created:                2010-5-6   16:40
**Modified:               
**Modify Reason: 
**Description:            ;CRtspRtp
**                        CVapVedio
*********************************************************************/

#ifndef __RTSP_MEDIA_VEDIO_H__
#define __RTSP_MEDIA_VEDIO_H__

#include <deque>
#include "Devices/DevHDiskReader.h"
#include "System/Object.h"
#include "MultiTask/Mutex.h"
#include "MultiTask/Thread.h"
#include "System/Packet.h"
#include "Configs/ConfigEncode.h"
#include "ez_libs/ez_socket/ez_socket.h"
#include "System/ABuffer.h"
#include "TaskTimer.h"
#include "FrameGeneral.h"
#include "nal_decode.h"
#include "Functions/jpeg.h"

class CRtspSession;
class CRtspSharedCaptureHub;

#define EXTRA_STREAM_NUM CHL_FUNCTION_NUM  //


typedef enum
{
    HanderRtsp   = 0,
	HanderVRtp,
    HanderVRtcp,
    HanderARtp,
    HanderARtcp,
    HanderABackRtp,
    HanderABackRtcp,
    HanderRtspNr,
}eRtspHandler;

typedef enum
{
    RtspVedio   = 0,
    RtspAudio   = 1,
    RtspAudioBack   = 2,
    RtspMediaNr = 3,
}eRtspMedia;

typedef enum
{
    RTP_OVER_TCP = 0,
    RTP_OVER_UDP = 1,
    RTP_OVER_MULTI_CAST = 2,
    RTP_OVER_NR  = 3,
}eRtpModle;

typedef enum
{   
    MEDIA_VEDIO = 0,
    MEDIA_PLAY = 1,
    MEDIA_DOWNLOAD =2,
}eMediaType;

typedef struct _RTPHDR_
{
    // little endian
    unsigned char csrccount:4;
    unsigned char extension:1;
    unsigned char padding:1;
    unsigned char version:2;
    
    unsigned char payloadtype:7;
    unsigned char marker:1;
    
    unsigned short seqnum;

    unsigned int timestamp;
    unsigned int ssrc;

}RTPHDR;
#define RTPHDR_SIZE (sizeof(RTPHDR))

#define GET_MEDIA_TYPE(x)           (*((uchar *)(x->GetBuffer())))
#define SET_MEDIA_TYPE(x,y)         (*((uchar *)(x->GetBuffer())) = y)
#define GET_MEDIA_BUF(x)            (x->GetBuffer() + MEDIA_TYPE_OFF)  
#define GET_MEDIA_BUF_LEN(x)        (x->GetLength() - MEDIA_TYPE_OFF)
#define MEDIA_TYPE_OFF 4
#define BEGIN_VRTP(x)  (x-1)
#define END_VRTP(x)    (x+1)


typedef enum 
{
    SPEED_SLOW_T16    = 0,
    SPEED_SLOW_T8     = 1,
    SPEED_SLOW_T4     = 2,
    SPEED_SLOW_T2     = 3,
    SPEED_NORMAL      = 4,
    SPEED_QUICK_T2    = 5,
    SPEED_QUICK_T4    = 6,
    SPEED_QUICK_T8    = 7,
    SPEED_QUICK_T16   = 8,
    SPEED_NR          = 9,
}ePlaySpeed;

const double g_PlaySpeed[SPEED_NR] =
{
    0.0625,
    0.125,
    0.25,
    0.5,// 1/2
    1,
    2,
    4,
    8,
    16,
};

class CRtspMedia : public CObject
{
    friend class CRtspSharedCaptureHub;
public:
    #define MAX_BUFFER_LEN (1024 * 1024)     //1M
    #define MAX_PACK_LEN (900)     /* B220: 600 -> 900, byte cap below binds first */
#define MAX_QUEUE_BYTES (1024 * 1024)  /* B220: 384KB -> 1MB; one I frame is ~200KB, 384KB truncated frames on every burst */
#define RTSP_SEND_TIMEOUT_MS (3000) /* 3 */
#define RTSP_SEND_HARD_STALL_MS (30000) /* TCP */
    typedef std::deque<CPacket *> RtpQueue;
    
public:
    CRtspMedia(CRtspSession *rtspsession);
    virtual ~CRtspMedia();
    
    virtual bool StartMedia() = 0;
    virtual bool StopMedia() = 0;
    
    virtual void OnCapture(int iChannel, uint iCodeType, CPacket *pPacket);
    virtual VD_BOOL DoMediaTask(int media,
        VD_BOOL stopAfterCurrentPacket = VD_FALSE);
    virtual int GetChannel();
    virtual int SetChannel(int Channel);
    virtual int GetVideoFormat();
    virtual int GetStreamType();
    virtual int SetStreamType(int dwStreamType);
    virtual VD_BOOL IsAudioOn();
    virtual void SetSSRC(unsigned long ssrc, int mediaType = RtspVedio);//eRtspMedia
    virtual int GetResolution() = 0;
    virtual VD_BOOL SetInterleaved(eRtspHandler type,int value);
    virtual VD_BOOL SetRtspModel(eRtpModle mode);
    virtual eRtpModle GetRtspModel();

    virtual VD_BOOL SetMediaType(eMediaType mediaType);
    virtual eMediaType GetMediaType();
    virtual VD_BOOL SetVedioTime(char *strTime);
    virtual void SetQueueReleaseFlag(VD_BOOL flag);
    virtual VD_BOOL IsSharedCapture() const;
    virtual unsigned long GetQueueDepth(int media);
    virtual VD_BOOL HasPartialSend(int media);
    
    virtual void OnConfig(const char *cmd, char *para);
	
    ushort SendFrame( uint ts, uint ssrc,
                   uchar *jpeg_data, int len, uchar type,
                   uchar typespec, int width, int height, int dri,
                   uchar q, uchar *lqt, uchar *cqt);
    virtual void ClearQueue(int media);  
protected:
    virtual void PrcocessVideo(int iCh, CPacket *pPacket,uint iCodeType);
    virtual void PrcocessH265Video(int iCh, CPacket *pPacket,uint iCodeType);
	//
    virtual void PrcocessJpegVideo(int iCh, CPacket *pPacket,uint iCodeType);

    virtual void PrcocessMultiVideo(int iCh, CPacket *pPacket,uint iCodeType);
    virtual void PrcocessDigiChVideo(int iCh, CPacket *pPacket,uint iCodeType);
    virtual int PrcocessSliceInfo();
    virtual int PrcocessH265SliceInfo();
       
    volatile int m_iFPS;
    int m_Resolution ;
    SYSTEM_TIME m_StartTime;
    SYSTEM_TIME m_EndTime;

    volatile bool m_bMonitor;    //
    bool m_bFistIFrame;
    uchar m_stFrameType; //
    char m_jpgrtpbuffer[JPEG_MAX_PAYLOAD_LEN];
    //rtsprtsp
    CRtspSession *m_RtspSession;  
    
protected:
    virtual void PacketFU_A(char* pBuffer, int iLen, bool bFlags , unsigned char nal_header ,int Nums);
    virtual int sendFU_A(int iCh,char* fui,char* fuh,char* data, int len, bool bMarker);
    virtual void PacketH265FU(char* pBuffer, int iLen, bool bFlags , unsigned char nal_header ,int Nums);
    virtual int sendH265FU(int iCh,H265FU_Indicator *fui,char* fuh,char* data, int len, bool bMarker);
    virtual void SetTimestamp(int mediaType, int timeOff);
    virtual VD_BOOL SendPacket(CPacket *ptk, int mediaType);
    VD_BOOL EnqueuePacket(CPacket *ptk, int mediaType);
    /*  m_MediaMutex  */
    size_t DropStaleQueueForIFrame();
    VD_BOOL EnqueuePacketBatch(const RtpQueue &packets, bool isIFrame);
    VD_BOOL StageVideoPacket(CPacket *ptk, bool marker);
    VD_BOOL CommitVideoPacketBatch();
    void AbortVideoPacketBatch();
    void TraceSendBacklog(int media, unsigned int sentPackets,
        unsigned long sentBytes, unsigned int zeroSendCount,
        unsigned int taskStartMs);
    //virtual void ClearQueue(int media);
    virtual unsigned short getSequenceNum(int mediaType = RtspVedio);
    virtual int sendAudio(int iCh, char* data, int len, bool bMarker);
    /* / I  G.711  */
    void FeedLiveAudio(int iCh, uchar *data, uint len, uchar flag);

    virtual int parse_DQT( struct rtp_jpeg *out, char *d, int len );
    virtual int parse_SOF( struct rtp_jpeg *out, char *d, int len );
    virtual int parse_DHT( struct rtp_jpeg *out, char *d, int len );
    virtual int jpeg_process_frame( struct frame *f, void *d );
    
    virtual void rtp_jpeg_init(void * _p);
    virtual void jpeg_packet_rtp(char *_pInputBuffer, int _iLength);
    
    bool m_flag;
    int m_iSplitNo;
    bool m_bSplit1toNext;

    unsigned long m_ulRtpTimestamp[RtspMediaNr];
    unsigned long m_ulSSRC[RtspMediaNr];
    unsigned short m_usSeq[RtspMediaNr];
    
    int m_iChannel;
    int m_videoformat;
    int m_iStreamType;
    VD_BOOL m_bAudioOn;

    //rtp over rtsp(TCP) 1,UDP 2
    eRtpModle m_rtpModel;
    
    //RTSP over tcpID
    int m_Interleaved[HanderRtspNr];
    int m_Magic;
    
    //Rtp
    CABuffer  m_cabRtpPacket;

	CABuffer	m_ptkBufAudio;//,320,160
	bool		m_audioHeaderSeen; /*  */

	unsigned char m_frame_bufOut[1024];
	
    RtpQueue m_RtpQueue[HanderRtspNr];
    CMutex m_szMutex[HanderRtspNr];
	CMutex m_MediaMutex;//,
	CMutex m_SendMutex[HanderRtspNr]; /* / */
    
    //
    unsigned long   m_iDataLen[HanderRtspNr]; 
    
    //rtspSessionx(ms).
    //rtspSesionSetMaxPeriodTime.
    CTaskTimer m_TaskTimer;

    VD_BOOL m_QueueReleaseFlag;//,VD_FALSE;
    eMediaType m_MediaType;

    int m_iFrameHeadLen;
	int m_nal_rtp_packet_size;//,
	bool m_sendFailedFlag[HanderRtspNr];//
	unsigned int m_sendTimeoutCnt[HanderRtspNr]; /*  */
	unsigned int m_sendTimeoutStartMs[HanderRtspNr]; /*  */
	unsigned int m_sendOffset[HanderRtspNr]; /* RTP-over-TCP */
	unsigned int m_sendRecordStartMs[HanderRtspNr]; /* TCP */
	bool m_sendHardStallFlag[HanderRtspNr]; /*  */
	unsigned int m_lastCongestionLogMs[HanderRtspNr]; /*  */
	unsigned int m_statsLastLogMs; /* RTSP30 */
	unsigned long m_statsEnqueuedFrames;
	unsigned long m_statsEnqueuedPackets;
	unsigned long m_statsEnqueuedBytes;
	unsigned long m_statsSentPackets;
	unsigned long m_statsSentBytes;
	unsigned long m_statsZeroSendCount;
	unsigned long m_statsFrameDropCount;
	unsigned long m_statsMaxQueuePackets;
	unsigned long m_statsMaxQueueBytes;
	unsigned long m_statsMaxFramePackets;
	unsigned long m_statsMaxIFramePackets;
	unsigned int m_statsWaitIStartMs; /* I */
	volatile int m_forceIReq; /* B220: queue overflow -> ask encoder for an I frame (consumed outside locks) */
	unsigned int m_lastForceIMs;
	bool m_dropQueueRequested[HanderRtspNr]; /*  */
	bool m_bSharedCapture; /*  Hub  */
	bool m_bSharedWaitI; /*  I  */
	unsigned long m_sharedDropTimestamp; /*  */
	RtpQueue m_PendingVideoPackets; /*  RTP FU/NAL */
	unsigned long m_pendingVideoTimestamp;
	unsigned char m_h265NalType; /* P HEVC NAL type FU  */
	unsigned int m_rtspDropWaitICnt; /*  I  I  [RTSP_DROP]  */
};

class CRtspMediaVideo : public CRtspMedia
{
public:
    CRtspMediaVideo(CRtspSession *rtspsession) ;
    virtual ~CRtspMediaVideo();
    
    virtual bool StartMedia();
    virtual bool StopMedia();
    virtual int GetResolution();
private:
    CConfigEncode* m_pCfgEncode;
    virtual void OnEncodeChange(CConfigEncode *pConfigEncode, int &ret);
};

/*
 * 
 * / CDevCapture  RTP Packet
 *  payload 
 */
class CRtspSharedCaptureHub : public CObject
{
public:
    PATTERN_SINGLETON_DECLARE(CRtspSharedCaptureHub);

    CRtspSharedCaptureHub();
    virtual ~CRtspSharedCaptureHub();

    VD_BOOL Acquire(CRtspMediaVideo *media);
    VD_BOOL Release(CRtspMediaVideo *media);
    void OnCapture(int iChannel, uint iCodeType, CPacket *pPacket);
    VD_BOOL Publish(CRtspMedia *source, CPacket *packet, int mediaType);
    VD_BOOL PublishBatch(CRtspMedia *source, const CRtspMedia::RtpQueue &packets);

private:
    enum { MAX_SHARED_SUBSCRIBERS = 32, MAX_SHARED_GROUPS = 32 };

    typedef struct
    {
        CRtspMediaVideo *source;
        CRtspMediaVideo *subscribers[MAX_SHARED_SUBSCRIBERS];
        int count;
        int rtpModel;
        int videoInterleaved;
        int audioInterleaved;
        unsigned long videoSSRC;
        unsigned long audioSSRC;
        VD_BOOL forceWaitI;
    } SharedGroup;

    typedef struct
    {
        SharedGroup groups[MAX_SHARED_GROUPS];
        int groupCount;
        VD_BOOL captureStarted;
    } SharedStream;

    int FindGroup(SharedStream &stream, CRtspMediaVideo *media);
    int FindMedia(SharedGroup &group, CRtspMediaVideo *media);
    void ResetGroup(SharedGroup &group);

    CMutex m_Mutex;
    CMutex m_CaptureMutex; /*  Start/Stop Hub  */
    SharedStream m_Streams[N_SYS_CH][CHL_FUNCTION_NUM];
    SharedGroup *m_DispatchGroup;
};

#define g_RtspSharedCaptureHub (*CRtspSharedCaptureHub::instance())

/*  */
class CRtspMediaVideoMulti : public CRtspMediaVideo
{
public:
    CRtspMediaVideoMulti(CRtspSession *rtspsession);
    virtual ~CRtspMediaVideoMulti();
    
    VD_BOOL GetLocalPort(VD_UINT16 &usLocalPort);
    VD_VOID SetLocalPort(VD_UINT16 usLocalPort);
    VD_BOOL CreateUdp();
    
protected:
    void PrcocessMultiVideo(int iCh, CPacket *pPacket,uint iCodeType);

private:
    VD_INT32 m_iSocket;
    VD_INT8  m_acPeerIp[16];
    
    VD_UINT16 m_usRemotePort;
    VD_UINT16 m_usLocalPort;
};

class CRtspMediaVideoMultiManager:public CObject
{
public:
    PATTERN_SINGLETON_DECLARE(CRtspMediaVideoMultiManager);

    CRtspMediaVideoMultiManager();
    virtual ~CRtspMediaVideoMultiManager();

    /* : ich  iFlag 0  1  */
    CRtspMediaVideoMulti *GetRtspMedia(CRtspSession *rtspsession,VD_INT32 iCh,VD_INT32 iFlag);
    VD_BOOL  ReleaseRtspMedia(CRtspMediaVideoMulti * pRtspMediaVideo);

private:
    CMutex m_Mutex;
    CRtspMediaVideoMulti *m_apRtspMedia[N_SYS_CH*2];
    VD_INT32 m_iRefNum[N_SYS_CH*2];

};

#define g_RtspMediaVideoMultiManager (*CRtspMediaVideoMultiManager::instance())
   
class CRtspMediaRecord : public CRtspMedia
{
public:
    CRtspMediaRecord(CRtspSession *rtspsession);
    virtual ~CRtspMediaRecord();
    
    bool StartMedia();
    bool StopMedia();
    int GetResolution();    
    void TestVideoFile();
    VD_BOOL SetSpeed(ePlaySpeed speed);
    
private:
    void OnRecord(int iCMD, CPacket *pPacket, int iCh);
    void OnRecordYY(int iCMD, CPacket *pPacket, int iCh);
    void OnReSolution(int iCMD, CPacket *pPacket, int iCh);
    void OnConfig(const char *cmd, char *para);
    
    CFrameGeneral *m_FrameParse;
    CDevHDiskReader *m_DiskReader;
    uint GetTimeStamp(uchar *datebuf);
    
    uint m_RecTimeOff;        //
    uint m_BeginTime;
    int m_Speed; // > 1< 0,= 0 = 1
    int m_SleepTime;
#ifdef RTSP_RECORD_TEST
    uint m_RecTimeStamp;
    uint m_CurrentTime;
#endif
};

#endif

