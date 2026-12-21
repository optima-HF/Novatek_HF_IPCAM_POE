/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Record.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __RECORD_H__
#define __RECORD_H__


#include "System/DHFile.h"
#include "System/File.h"
#include "MultiTask/Timer.h"
#include "Devices/DevCapture.h"
#include "Configs/ConfigGeneral.h"
#include "Configs/ConfigEncode.h"
#include "Configs/ConfigRecord.h"
#include "System/AppEvent.h"
#include "Configs/ConfigNet.h"

#include "Linkage.h"

//
#define REC_SYS					0x0001		/*!< 	*/
#define REC_TIM					0x0002		/*!< 	*/
#define REC_MTD					0x0004		/*!< 	*/
#define REC_ALM					0x0008		/*!< 	*/
#define REC_CRD					0x0010		/*!< 	*/
#define REC_MAN					0x0020		/*!< 	*/
#define REC_CLS					0x0040		/*!<  */
#define REC_ALL					0x007e		/*!< ()	*/

//! 
/*!



*/
typedef struct {
	uint	Type;		/*!<  */
	uint	Length;		/*!< 				*/
	DHTIME	Time;		/*!< GUI*/
} CUSTOM_MESSAGE_HEADER;


//!WTN
enum record_control
{
	CLOSED_REC,						/*!<  */
	MANUAL_REC,						/*!<  →  [H] */
	AUTOMATIC_REC,					/*!< /(+) →  [R]  */
	EVENT_REC,						/*!< /CMOS 2bit  */
	CONTROL_REC,					/*!<  CMOS 2bit */
};

enum storageInfoTypes
{
	storageInfoCard = 0,
	storageInfoFrame = 1,
	storageInfoMotion = 2
};

enum recFileTypes
{
	recFileAudio = 0x01,
	recFileVideo = 0x02,
	recFileAV = recFileAudio | recFileVideo
};

enum storagePathTypes
{
	HDD_STORAGE,      /*!< /SD */
	FTP_STORAGE,      /*!< FTP */
	NAS_STORAGE,      /*!< NAS */	
	MAX_STORAGE,
};

//! 
typedef struct tagInfoGroup
{
	VD_BOOL bUsed;							/*!<  FALSE:TRUE:*/
	int iStartPos;						/*!< () */
	int iLength;						/*!<  */
}DHINFORGROUP;

//! 64
typedef struct tagDHFILEHEAD 
{
	uchar			DHHead[4];			/*!<  DHII*/
	int				iTotalLen;			/*!<  */
	DHINFORGROUP	FrameIndex;			/*!< I */
	DHINFORGROUP	MotionIndex;		/*!<  */
	DHINFORGROUP	CardIndex;			/*!<  */
	uchar			Reserved[20];		/*!<  */
}DHFILEHEAD;

class VD_IStorage : public CObject
{
public:
	VD_IStorage(void* p);
	virtual ~VD_IStorage();
	virtual VD_BOOL createStorage(int iChannel) = 0;
	virtual VD_BOOL closeStorage(int iChannel) = 0;
	virtual VD_BOOL writeStorage(void *pBuffer, uint dwCount) = 0;


	virtual uint getLength() = 0;
	virtual VD_BOOL setInfo(void* pContext, int iLength, storageInfoTypes type) = 0;

};

class CDHStorage : public VD_IStorage
{
public:
	CDHStorage(void* pAttr, int iChannel, enum capture_channel_t type);
	~CDHStorage();

	VD_BOOL createStorage(int iChannel);
	VD_BOOL closeStorage(int iChannel);
	VD_BOOL writeStorage(void* pBuffer, uint dwCount);

#ifdef RECORD_NET_THREAD_MULTI
	VD_BOOL writeStorage(CPacket *pPacket, uint dwCount, uint start_pos);
#endif	

	uint getLength();
	VD_BOOL setInfo(void* pContext, int iLength, storageInfoTypes type);

private:
	int					m_iChannel;
	STM_ATT*			m_pAttr;
	CDHFile				m_cDHFile;
	CPacket*			m_pHeadPacket;

	CMutex				m_StorageMutex;
	
#ifdef RECORD_NET_THREAD_MULTI
#define DHSTORE_BUF_SIZE 	512*1024
	//! 
	//!
	PACKET_GROUP_RECORD	m_packet_group;
	//!packet group
	uint				m_pg_totoal_len;
#else
#define DHSTORE_BUF_SIZE 	32*1024
#endif

	uchar 				m_tmpBuf[DHSTORE_BUF_SIZE];
	uint 				m_tmpBuf_len;
    
    int                 m_RecFlag;//0-1-2-, 3-

	enum capture_channel_t  m_RecordType;
};

class CRemoteStorage : public VD_IStorage
{
public:
	CRemoteStorage(void* pAttr, int iChannel, enum capture_channel_t type);
	~CRemoteStorage();

	VD_BOOL createStorage(int iChannel);
	VD_BOOL closeStorage(int iChannel);
    VD_BOOL writeStorage(void* pBuffer, uint dwCount) {return FALSE;}
    
	VD_BOOL writeStorage(int iChannel, CPacket *pPacket, uint dwCount);
	void armFtpAlarmClip();
	bool ftpClipActive() const;
	//!  FTP  SD 
	void flushFtpAlarmClip();

	uint getLength() {return -1;}
	VD_BOOL setInfo(void* pContext, int iLength, storageInfoTypes type) {return FALSE;}

private:
	bool FtpAlarmUploadAllowed() const;
	void PackFtpAlarmClip();
	bool FtpAlarmClipReached(CPacket *pPacket) const;
	void BeginFtpAlarmClip();
	void recoverStaleFtpAlarmArmLocked();

    enum 
    {
        RemoteRecCreate,
        RemoteRecData,
        RemoteRecPack
    };

	int					m_iChannel;
	STM_ATT*			m_pAttr;

	CMutex				m_StorageMutex;

    int                 m_RecFlag;//0-1-2-
	uint				m_alarmClipSeq;
	uint				m_seenAlarmClipSeq;
	VD_BOOL				m_alarmClipDone;
	VD_BOOL				m_alarmClipTiming;
	VD_BOOL				m_ftpUploadWasEnabled;
	DHTIME				m_alarmClipStart;
	unsigned long long	m_alarmClipStartMs;
	unsigned long long	m_alarmClipArmMs;

	enum capture_channel_t  m_RecordType;
};

class CMicroSdStorage : public VD_IStorage
{
public:
	CMicroSdStorage(void* pAttr, int iChannel, enum capture_channel_t type);
	~CMicroSdStorage();

	VD_BOOL createStorage(int iChannel);
	VD_BOOL closeStorage(int iChannel);
    VD_BOOL writeStorage(void* pBuffer, uint dwCount) {return FALSE;}
    
	VD_BOOL writeStorage(int iChannel, CPacket *pPacket, uint dwCount);

	uint getLength() {return -1;}
	VD_BOOL setInfo(void* pContext, int iLength, storageInfoTypes type) {return FALSE;}

private:
    enum 
    {
        MicroSdRecCreate,
        MicroSdRecData,
        MicroSdRecPack
    };

	int					m_iChannel;
	STM_ATT*			m_pAttr;
	CMutex				m_StorageMutex;
    int                 m_RecFlag;//0-1-2-

	enum capture_channel_t  m_RecordType;
};

enum packetTypes
{
	packetNone = 0,			/*1<  */
	packetAuto = 1,			/*!<  */
	packetForce = 2,		/*!<  */
	packetChanged = 3,		/*!<  */
	packetAdvanced = 4		///< 
};

class CRecordStorage : public VD_IStorage
{
#ifdef RECORD_NET_THREAD_MULTI

	typedef struct PACKET_RECORD
	{
		CPacket* pPacket;
		uint dwStreamType;
	}PACKET_RECORD;
	typedef std::list<PACKET_RECORD> PACKET_LIST_RECORD;
#endif

public:
	CRecordStorage(int iChannel, enum capture_channel_t type, STM_ATT * pAttr, CMutex* pMutex);

	~CRecordStorage();

	VD_BOOL createStorage(int iChannel);
	VD_BOOL closeStorage(int iChannel);
	VD_BOOL writeStorage(void *pBuffer, uint dwCount);
	VD_BOOL writeStorage(int iChannel, CPacket *pPacket, uint dwCount);
	uint getLength();
	VD_BOOL setInfo(void* pContext, int iLength, storageInfoTypes type);

	void onRecord(int iChannel, uint dwStreamType, CPacket *pPacket);
	VD_BOOL start(VD_BOOL bPre);
	VD_BOOL stop(VD_BOOL bPre);
	VD_BOOL pack(packetTypes type = packetAuto);
	packetTypes getPackType() const;
	void armFtpAlarmClip();
	bool ftpClipActive() const;
	void flushFtpAlarmClip();
	
#ifdef RECORD_NET_THREAD_MULTI
	VD_BOOL writePacket(CPacket *pPacket, uint dwCount, uint start_pos);
	bool DoPreview();
#endif
private:
	int								m_iChannel;	
	ICapture*						m_pDevCapture;
	CDHStorage*						m_pDhfsStorage;			/*!<  */
	CRemoteStorage*					m_pRemoteStorage;		/*!< FTP/SMB */

	CMicroSdStorage*				m_pSdRecStorage;		/*!<  */
	VD_IStorage*					m_pDirectStorage;		/*!< USB */
	packetTypes						m_bPacketType;
	VD_BOOL							m_bPre;
	CMutex*							m_pMutex;						///<  
	VD_SIZE							m_imgSize;
	unsigned char						m_codecTag;				///< B251: I frame start-code byte of the file being written (H264/H265), used to split on codec switch
    const enum capture_channel_t  	m_RecordType;
    const enum DataUsedType       	m_DataType;


#ifdef RECORD_NET_THREAD_MULTI
	void SaveRecord(int iChannel, uint dwStreamType, CPacket *pPacket);
	PACKET_LIST_RECORD m_packet_list;
	uint m_packet_count; //!m_packet_list
	CMutex	m_mutex_list;
#endif

	bool							m_onRecordStart; ///< I

};


/*!
\class CRecord
\brief 
*/
class CRecord : public CObject
{
	friend class CRecordManager;

private:
	CRecord(int iChannel, enum capture_channel_t type);
	~CRecord();

	//! 
	VD_BOOL Start(uint arg);
	
	//! 
	VD_BOOL Stop(uint arg);
	
	//! 
	VD_BOOL Pack(packetTypes types = packetAuto);

	//! 
	uint getMode();

	//! 
	void switchEncodeType(uint arg);

	//! 
	int checkStart(uint arg);
	
	//! 
	int checkStop(uint arg);
	
	//! 
	void setFileInfo(const MEDIA_FORMAT& format);
	
	//! 
	void setFileType(uint rec_mode);

	//! legacy tag; REC_MTD files are always F_DYNAMIC now (kept for call-site compat)
	void setSmartAlarmTag(bool on);

	//! ????????????????????? FTP ???????
		//! ????????????????????? FTP ???????
	void armFtpAlarmClip();
	bool ftpClipActive() const;
	
	
	//! 
	VD_BOOL setInfo(void * pcontext, uint length, storageInfoTypes type);
	
	//! 
	void setRedundancy(uchar redundancy);
	
	//! 
	int getPacketLen(SYSTEM_TIME *pTime);
	
	//! 
	void updateSystemTime(SYSTEM_TIME *systime);

	int getFileLength();

	packetTypes getPackType() const;

	CRecordStorage	m_RecordStorage;		/*!<  */	
private:
	int				m_iChannel;				/*!<  */
	
	STM_ATT			m_Attr;					/*!<  */
	

	uint			m_recMode;				/*!<  */
	CMutex			m_RecordMutex;
	enum capture_channel_t m_Record_Type;
	volatile bool	m_smartAlarm;
};

/* One file at a time, same as RTK: an event packs the current file and the next
 * file takes the event type. A second file written beside the 5-minute file
 * overlaps on the timeline, so HF_EVT_SD_REC stays off. */

#ifdef HF_EVT_SD_REC
#include <deque>

/*!
	In Basic (continuous) mode an event is written to its own main-stream SD file (CSdRecord writer slot 1)
	next to the normal 5-minute file, starting with the last ~5s before the event, so it no longer cuts
	the normal file. Packets come from the monitor signal: the record signal shares one pre-record buffer
	between all of its consumers.
*/
class CEventSdRecorder : public CObject
{
public:
	CEventSdRecorder();

	//! once per second; wantFeed: continuous recording is running, keep the pre-record ring filled
	void tick(int iChannel, bool wantFeed);
	bool start(int iChannel, uint mode, bool smart);
	bool stop(uint mode);
	void stopAll();
	bool holds(uint mode);
	//! close the current file at the next I frame and go on in a new one
	void requestPack();
	void shutdown();

private:
	struct RingItem
	{
		CPacket *pkt;
		unsigned long long ms;
		int iPos;		/*!< offset of the first I frame in the packet, -1: none */
	};

	void onCapture(int iChannel, uint dwStreamType, CPacket *pPacket);
	void setFeed(bool on);
	void ringTrimLocked(unsigned long long now);
	void ringPopLocked(size_t count);
	void ringClearLocked();
	void backlogFlushLocked(int maxCount);
	void backlogClearLocked();
	bool createFileLocked(CPacket *pPacket, int iPos);
	void closeFileLocked();
	void writeLocked(CPacket *pPacket, int offset);

	CMutex			m_mutex;
	int				m_iChannel;
	volatile bool	m_feedOn;
	volatile unsigned long long m_lastPktMs;
	uint			m_mode;				/*!< REC_MTD / REC_ALM held */
	bool			m_smart;
	int				m_state;			/*!< 0 idle, 1 waiting for an I frame, 2 writing */
	bool			m_packPending;
	unsigned long long m_fileStartMs;
	STM_ATT			m_attr;
	std::deque<RingItem> m_ring;
	uint			m_ringBytes;
	std::deque<RingItem> m_backlog;		/*!< pre-record packets not yet queued to the SD writer */
	uint			m_backlogBytes;
};
#endif

//???????????????
class CRecordManager : public CThread
{
public:
	PATTERN_SINGLETON_DECLARE(CRecordManager);

	//! 
	CRecordManager();

	//! 
	~CRecordManager();

	//! 
	VD_BOOL Start();

	//! ,
	VD_BOOL Stop();

	//! 
	uint StartRec(uint arg, int channel = -1);

	//! 
	uint StopRec(uint arg, int channel = -1);

	//! 
	uint GetState(uint arg = 0);

	//! 
	uint GetRecMode(int iChannel);

	uint64 LoadRecordControl();

	void AppRecordControl(uint64 RecCtrl);
	
	VD_BOOL SaveRecordControl(uint64 RecCtrl, VD_BOOL bLogSave);
	
	//! 
	void UpdateSystemTime(SYSTEM_TIME *systime);

	//! 
	int CheckLimit(uint arg, int iChannel);
    
    //! 
	VD_BOOL CheckStoragePath(int storageType, int fileType = 0, int iChannel = -1);


	//! 
	VD_BOOL setInfo(void * pcontext, uint length, storageInfoTypes type, int iChannel);

	//! 
	void pack(packetTypes types, int iChannel);

	int getLength(int channel);

	packetTypes getPackType(int channel) const;
	
 #ifdef RECORD_NET_THREAD_MULTI

	void OnTimer(uint arg);       //
#endif

        /*  */
	void StopPreRecord();
#ifdef _FUN_RECORD_MULTISTREAM
	CONFIG_RECORD_MULTI_STREAM & GetMultiRecordMode();
    void OnMultiRecord(CConfigRecordMultiStream* pConfigMultiRecord, int &ret);
	int SetMultiRecordMode(CONFIG_RECORD_MULTI_STREAM* cfg);
#endif

private:
	//! , 
	void ThreadProc();

	//! 
	void dateChanged(SYSTEM_TIME *current_time);
	
	//! 
	void timerWork(SYSTEM_TIME *pTime);
	
	//! 
	void timerPack(SYSTEM_TIME *pTime, int iChannel);
	
	//! 
	VD_BOOL CheckSection(uint arg, int iChannel);
	//!,flag=01
	void ConvertState(CONFIG_WORKSHEET* psheet, const CONFIG_RECSTATE* pState, VD_BOOL type);
	//! CMOS
	VD_BOOL CheckCmos(int iChannel);

	//! 
	void AppRecordConfig(CONFIG_RECORD *pConfig, int iChannel);
	
    //! CMOS  
    int ValidateCMOS(uint64 *dwCMOSValue);

	//! General
	void onConfigGeneral(CConfigGeneral& cCfgGeneral, int& ret);

	//! Encode
	void onConfigEncode(CConfigEncode& cCfgEncode, int& iRet);

	//! 
	void onConfigRecord(CConfigRecord& cCfgRecord, int& iRet);
    
	//! StoragePath
	void onConfigStoragePath(CConfigStoragePath& cCfgStoragePath, int& ret);
    
	//! 
	void onAppEvent(appEventCode code, int index, appEventAction action, EVENT_HANDLER *param, const CConfigTable* pData);
	void kickFtpAlarmClip(int iChannel);
	bool activeEventWantsFtp(int iChannel);

    //!
	uint StartPair(int chn, uint arg);
	uint StopPair(int chn, uint arg);
	VD_BOOL PackPair(int chn, packetTypes types = packetAuto);
	uint getModePair(int chn);
	int getPacketLenPair(int chn, SYSTEM_TIME *pTime);
#ifdef HF_EVT_SD_REC
	bool evtSdRecContinuous(int chn);
	bool evtSdRecLocalAllowed(uint arg);
#endif
private:
	CConfigGeneral	m_cCfgGeneral;			/*!<  */
	CConfigEncode	m_cCfgEncode;			/*!<  */
	CConfigRecord	m_cCfgRecord;			/*!<  */
    CConfigStoragePath m_cCfgStoragePath;   /*!<  */

	CRecord*		m_pRecord[N_SYS_CH];				/*!<  */
	CLinkage		m_cAlarmLinkage[N_SYS_CH];
	CLinkage		m_cMotionLinkage[N_SYS_CH];

	CMutex			m_RecordCtrlMutex;					/*!<  */
	
	SYSTEM_TIME		m_SystemTime;					/*!<  */


	uint64			m_RecControl;					/*!< CMOS */

	VD_BOOL			m_bAllowPack[N_SYS_CH];
	VD_BOOL			m_ftpHoldArmed[N_SYS_CH];

#ifdef RECORD_NET_THREAD_MULTI
	
	CTimer	m_RecordTimer;
#endif
	
#ifdef _FUN_RECORD_MULTISTREAM
    CRecord*  m_pRecord2[N_SYS_CH]; //!2
	CConfigRecordMultiStream m_ConfigMultiRecord;
#endif
#ifdef HF_EVT_SD_REC
	CEventSdRecorder m_EvtSdRec;
#endif
};

#define g_Record (*CRecordManager::instance())

#endif// __RECORD_H__


