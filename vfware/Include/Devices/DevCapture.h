/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: DevCapture.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __DEV_CAPTURE_H__
#define __DEV_CAPTURE_H__
#include "ez_libs/ezutil/Unicode.h"
#include "System/Signals.h"
#include "APIs/Capture.h"
#include "APIs/hicap_isp.h"
#include "MultiTask/Thread.h"
#include "MultiTask/Timer.h"
#include "System/Object.h"
#include "System/Packet.h"
#include "System/Locales.h"
#include "Media/ICapture.h"

extern int g_nCapture;
//! 
 #ifdef _VENDOR_APHD_CHNAME
#define RASTER_LENGTH 2048
#elif FUNC_MUTILINE_TITLE
#define RASTER_LENGTH 1024*16
#else
#define RASTER_LENGTH 1024
#endif

//! 
enum DataUsedType
{
	DATA_READY =0x0,			/*!<   */
	DATA_BUFFER = 0x01,			/*!<   */
	DATA_RECORD = 0x02,			/*!< */
	DATA_MONITOR = 0x04,		/*!<   */
	DATA_2SND = 0x08,		    /*!<   */
	DATA_ALL = 0xf				/*!<  */
};

//!  
VD_BOOL GetCaps(CAPTURE_CAPS * pCaps);

//!  
VD_BOOL GetExtCaps(CAPTURE_EXT_STREAM * pCaps);	

//! */
VD_BOOL GetDspInfo(CAPTURE_DSPINFO *pDspInfo);

VD_BOOL GetChnCaps(int chn, CAPTURE_CAPS * pCaps);

class CCaptureManager;
class CDevBufManager;
/*!
	\class CDevCapture
	\brief 
*/
class CDevCapture : /*public CThread,*/ public ICapture
{
	friend class CCaptureManager;

public:
	//! 
	typedef TSignal3<int, uint, CPacket *>::SigProc SIG_DEV_CAP_BUFFER;
	
	//! 
	CDevCapture(LOGIC_CHN iChannel, ANALOG_CHN analog_chn);

	//! 
	~CDevCapture();
	uint 		m_streamType;
	/*int BindAnalogChn(ANALOG_CHN analog_chn);*/
	ANALOG_CHN& GetAnalogChn();

	//!  
	static	int 	GetChannels ();

	//! 
	static void 	Synchronize();

	//! 
	VD_BOOL SetVstd(uint dwStandard);
	//!
//#ifdef LINUX
//	VD_BOOL CreatSnap(void);
//#endif

	//! 
	VD_BOOL SetCover(VD_RECT *pRect, uint Color, int Enable, int index = 0);

	//! 
	VD_BOOL SetTime(SYSTEM_TIME * pSysTime);

	//! 
	VD_BOOL SetFormat( CAPTURE_FORMAT *pFormat, uint dwType = CHL_MAIN_T);	
	
	//! 
	VD_BOOL getImageSize(capture_size_t* pSize, uint dwType = CHL_MAIN_T);
	
    //! 
    const CAPTURE_FORMAT * GetFormat(uint dwType = CHL_MAIN_T) const;

	//! I
	VD_BOOL SetIFrame(uint dwStreamType = CHL_MAIN_T);

#if 0
	VD_BOOL SetTimeTitle(int x, int y, int length);
	VD_BOOL SetChanTitle(int x, int y, char * str, int length);
	VD_BOOL SetChanTitle(int x, int y, int length);
	VD_BOOL ReSetTimeTitle();
	void SetTimeTleEn(uchar enable);
	void SetChanTleEn(uchar enable);
#endif
	//! 
	VD_BOOL SetTitle(CAPTURE_TITLE_PARAM_V2 *pTitle, VD_PCRECT pRect, VD_PCSTR str = NULL, FONTSIZE fontsize = FONTSIZE_NORMAL);
#ifdef FUNC_MUTILINE_TITLE
    VD_BOOL SetMultiLineTitle(CAPTURE_TITLE_PARAM_V2 *pTitle, VD_PCRECT pRect, VD_PCSTR str = NULL, FONTSIZE fontsize = FONTSIZE_NORMAL);
#endif   
	//! 
	VD_BOOL Start(CObject * pObj, SIG_DEV_CAP_BUFFER pProc, uint dwFlags,uint dwStreamType = CHL_MAIN_T);
	
	//! 
	VD_BOOL Start(uint dwStreamType = CHL_MAIN_T);

	//! 
	VD_BOOL Stop(CObject * pObj, SIG_DEV_CAP_BUFFER pProc, uint dwFlags, uint dwStreamType = CHL_MAIN_T);

	//! 
	VD_BOOL Stop(uint dwStreamType = CHL_MAIN_T);
	
	//! 
	VD_BOOL GetState(uint dwStreamType = CHL_MAIN_T);

	uint GetBufferLength();
	
	//! I
	void  SetIFrameNum(int number);
	
	//! 
	VD_BOOL adjustPreBuffer();

	//! 
	uint GetBitRate(int dwType = CHL_MAIN_T);
	
	//! 
	void CalculateBitRate();
    
	//! 1
	void CalculateExBitRate();
	
	////! 
	//void ThreadProc();

	//! 
	void OnData(CPacket *pPacket, int chn, uint dwType);

	//! 
	void OnRecData(CPacket ** pPacket);

	//! 
	int GetVolume(int *pVolume);
	//  added by billhe at 2009-5-20
	uint GetMonitorCount();
	/*  monitor  JPEG BITMSK(stream) */
	uint GetMonStreamType() const;

	/*  stream  monitor  JPEG  */
	void ResetMonitorSlot(uint dwStreamType);

#ifdef _2761_EXCEPTION_CHK_
	//2761
	//frame
	void ChkAVException();

	int GetAVException();
#endif

//#ifdef DVR_GB
//	//! 
//	VD_BOOL SetSnapParam(char imgq, int second,  int millisecond);
//
//	//! 
//	VD_BOOL GetSnapBuffer(CPacket **pPkt);
//#endif
	//! 
	static CDevCapture* instance(LOGIC_CHN iChannel); 

	static CCaptureManager* getManager();
	static void stopAllCapture();
	//! 
	static void TextToRaster(uchar * pBuffer, VD_PSIZE pSize, VD_PCRECT pRect, VD_PCSTR str, FONTSIZE fontsize = FONTSIZE_NORMAL);

private:	
	// 
	void statFrameInfo(CPacket *packet);
	/*  Clear 1 */
	void ResetMonitorSignal(uint dwStreamType);

private:
	LOGIC_CHN	m_logic_chn; //!, 0-1:
	ANALOG_CHN 	m_iChannel;		/*!<  */
	uint		m_dwBytes;		/*!<   */
	uint64_t	m_dwMS;			/*!<  */
	uint		m_BitRate;		/*!<  */
    
	uint		m_dwExBytes;		/*!<   */
	uint64_t	m_dwExMS;			/*!<  */
	uint		m_ExBitRate;		/*!<  */
	uint        m_dwMonitorCnt;     /*  added by billhe at 2009-5-20 */
	CMutex          m_OsdMutex;
	uint        m_dwRecordCnt;
#if 0
	uchar	m_TimeTleEn;
	uchar	m_ChanTleEn;
	int		m_TimeTitleX;
	int		m_TimeTitleY;
	int		m_TimeTitleW;
	char		m_TitleStr[NAME_LEN + 1];				/*!<  */
#endif

	//uchar		m_RasterBuf[1024*1024];				/*!<  */

	TSignal3<int,uint, CPacket *> *m_psigMonitor[CHL_FUNCTION_NUM]; /*!< */
	TSignal3<int,uint,  CPacket *> m_sigRecord;		/*!<  */

	CMutex				m_sigMutex;

	uint				m_MonStreamType;				/*!<  */
	uint				m_RecType;						/*!< ,  */
	uint				m_RecType2snd;                  /*!< ,  */
	int					m_preSeconds;					///< 
	VD_BOOL				m_preBufferState;

	//static CBufferManager	m_BufferManager;			/*!<  */
	static CDevBufManager	*m_pBufferManager;			///< 
	static CCaptureManager* m_pManager;					/*!<  */
	static CDevCapture* _instance[N_SYS_CH];			/*!<  */
	static CMutex singMutex[N_SYS_CH];

#ifdef _FUN_RECORD_MULTISTREAM
	TSignal3<int,uint,	CPacket *> m_sigRecord2snd; 	/*!<  */
#endif
	CAPTURE_FORMAT m_captureFormat[CHL_FUNCTION_NUM];

	// 
	enum{maxFrameType = 5};
	struct FrameStatInfo
	{
		int frameNumber;
		int totalSize;
		int maxSize;
	}m_frameStatInfo[maxFrameType];
	int m_packetNumber;
	int m_maxFramesInPacket;
	int m_totalFrames;
	uint64_t m_firstIPacketTime;
	uint64_t m_IFrameDelayMax;

#ifdef _2761_EXCEPTION_CHK_
	//0
	//12
	//
	//
	int m_AVExceptionStatus;  
	int m_LastAudioFrames;
	int m_LastVideoFrames;
	//
	int m_ExceptionTimes;
#endif
};

/*!
	\class CCaptureManager
	\brief DevCapture
*/
class CCaptureManager : public CThread
{
public:
	//! 
	CCaptureManager();

	//! 
	~CCaptureManager();
	
	//! 
	void Init(int iChannel, CDevCapture *pDev);

	//! 
	void OnCap(uint arg);	

	//! 
	void SetTitle();
	
	//! 
	void Start();

	//! 
	void Stop();
	
	//! 
	void ThreadProc();

	// 
	void dumpStatInfo();

private:
	CDevCapture *	m_pDevCap[N_SYS_CH];		/*!<  */
	int				m_iUser;					/*!<  */
	CMutex			m_Mutex;					/*!<  */
	CTimer			m_BitRateTimer;				/*!<  */

	int m_statTime;	// 
};

#endif// __DEV_CAPTURE_H__

