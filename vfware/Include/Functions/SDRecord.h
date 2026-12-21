/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: SDRecord.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __SD_RECORD_H__
#define __SD_RECORD_H__

#ifdef _FUN_SD_RECORD

#include "System/Packet.h"
#include "Net/AMessage.h"
#include "Functions/Record.h"
#include <vector>

#define SD_ROOT_PATH	"/mnt/SDdir"
#define SD_REC_PATH	"/mnt/SDdir/RecMedia"
#define SD_REC_REAL_TIME_PATH	"/mnt/SDdir/RecMedia/RecRealTime"
#define SD_REC_REAL_TIME_PATH_EVT	"/mnt/SDdir/RecMedia/RecRealTimeEvt"
/* writer slot 0: normal (continuous) file, slot 1: parallel event file (main stream) */
#define SD_REC_EVT_SLOT		1
#define SD_REC_SLOT_NUM		2
#define SD_FSCK_REQ_FILE "/mnt/mtd/SdFsckReq"	/* read by /mnt/custom/sd_fsck.sh at boot */

#define SD_REC_QUEUE_MAX		512

//#############################  ###############################
//! 
typedef struct _SD_REC_FILEINFO_
{
    char fileName[2][64];
    CPacket *pPacket;
    /***************************************************
    
    0
    1
    2
    *******************************************************/
    int RecFlag;
	SYSTEM_TIME curtime;
	int iChannel; //
}SD_REC_FILE_INFO;

typedef std::list<SD_REC_FILE_INFO, pool_allocator<SD_REC_FILE_INFO> > REC_MSGQUEUE;

typedef struct _SD_REC_REAL_TIME_INFO_
{
    char recordFileName[128];
	char realTimeFileName[128];
}SD_REC_REAL_TIME_INFO;


class CSdMsgQueue
{
public:
    CSdMsgQueue(int size = 1024);
    ~CSdMsgQueue();

    VD_BOOL VD_SendMessage( SD_REC_FILE_INFO * msg_tmp );
    VD_BOOL VD_RecvMessage( SD_REC_FILE_INFO * msg_tmp, VD_BOOL wait = TRUE);
    VD_BOOL ClearMessage();
	VD_BOOL CheckAndHandleOverload();
    int GetMessageCount();    //
    int GetMessageSize();        //
protected:
private:
    int m_nMsg;
    int m_nMaxMsg;
    CSemaphore m_Semaphore;
    CMutex m_Mutex;
    REC_MSGQUEUE m_msg_queue;
};


//#############################  ###############################

///< ,
typedef struct _REC_FILE_INFO
{
	char			alarm;					///< 
	char			streamType;				///< 0-,1-
	SYSTEM_TIME		start_time ;			///< 
	SYSTEM_TIME		end_time ;				///< 
	char 			fileName[128];
	unsigned long long int	size;			///< ,
} REC_FILE_INFO;

typedef struct _S_QUERY_REC_FILE_INFO
{
    unsigned int file_count;
    std::vector<REC_FILE_INFO > s_rec_file_info;
} S_QUERY_REC_FILE_INFO;

typedef struct _S_DIR_FILE_INFO
{
	unsigned int	d_type;//0-,1-
	char			path[128];//,
	char			d_name[64];//
} S_DIR_FILE_INFO;

typedef struct _S_QUERY_DIR_INFO
{
	unsigned int file_count;
    std::vector<S_DIR_FILE_INFO > s_file_info;
} S_QUERY_DIR_INFO;


typedef struct _SD_DIR_INFO
{
	uint64_t 	totalSize;//SD,KB
	uint64_t 	freeSize;//SD,KB
	uint64_t 	availableSize;//SD,KB
}SD_DIR_INFO;

class CSdRecord : public CThread
{
public:

    PATTERN_SINGLETON_DECLARE(CSdRecord);

    CSdRecord();

    virtual ~CSdRecord();

	int Stop();

    void ThreadProc(void);

    //! RECORD
    void OnRecord(int iChannel, CPacket *pPacket, STM_ATT *pAttr, int RecFlag);
    uint GetQueueDepth() const { return m_onRecCount; }
	/*  */
	void ShedForPacketPool(int usedKB, int totalKB);

	int SdSearchFileByMonth(uint iYear, uint iMonth, uint *dayMask);

	// 
	int SdSearchRecordDayByMonth(uint iYear, uint iMonth, uint *dayMask);

	int SdGetList(SYSTEM_TIME* pstart_time, SYSTEM_TIME* pend_time, S_QUERY_REC_FILE_INFO *pFileInfo, int chan = 0, uint type = 0xff);

	int SdSeekTime(FILE *fp, SYSTEM_TIME* time, SYSTEM_TIME* timeBegin, SYSTEM_TIME* timeEnd);

	int getSdInfo(SD_DIR_INFO *pInfo);

	int checkSdMountStatus();
	
	FILE *SdFopen(const char *pathname, const char *mode);

	int SdFclose(FILE *fileHandle);

	unsigned int SdFtell(FILE *fileHandle);

	int SdFseek(FILE *fileHandle, unsigned int offset, int whence);
	
	int SdRead(unsigned char *inBuffer, int size, FILE *fpR);
	
	int SdWrite(char *outBuffer, int size, FILE *fpW, CPacket *hold = NULL);

	int ClearCaches();

	//SD
	int SdFileSystemCheck();

	//SD
	int SdFormat();

	//status 0-SD,1-SD
	int SetSdStatus(int status);

	int SetReMountStaus(int status);

	//SD,0-,1-SD,2-SD
	int ScanDisk();

	//SD 1=FAT32  0= FAT  -1= 
	int IsFat32(const char *dev);
	//! mount the card at /mnt/SDdir as FAT or exFAT (NULL: partition 1, else whole disk)
	void MountCard(const char *node);

	//[B208] SDFAT(NTFS/exFAT/)1=,fsName
	int GetSdNeedFormat(char *fsName, int nameLen);

private:

    //! SD
    int ProcessorOnRecord(SD_REC_FILE_INFO *MsgQueue);

	int list_dir(char * path, int recursive, S_QUERY_DIR_INFO *pFileInfo, bool ignore = true);

	void mkdirs(char *dir);

	uint GetTimeStamp(uchar *datebuf);

	int getSdDirInfo(SD_DIR_INFO *pInfo);

	void CheckAndDeleteFile();
	void CloseAbandonedFd();
	
    int checkUPgradeSD();


	unsigned int GetTimeStampBySysTime(SYSTEM_TIME* time);

	int closeAllFileHandle();
	
	int replaceFileNameEndTime(const char *srcFileName, const char *newEndTime, char *outBuffer);
	
private:

	FILE					*m_pSdRecWriteFd[2];
	FILE					*m_pSdRecRealTimeFd[2];//,

    CSdMsgQueue				*m_SdRecMsgQueue;/*!< */

    uint 					m_push_OnRec;
    uint					m_recv_OnRec;
	uint 					m_onRecCount;
 
    char					m_SdRecordTranPath[2][128];//
    char					m_recordFileName[2][128];//
	char					m_recordFilePath[2][128];//,
	char					m_newFileName[2][128];
	char					m_fileName[2][64];

	
	int						m_SdStatus;//SD,0-,1-
	int						m_SdHotPlugStatus;//SD,0-,1-
	int						m_reMountFlag;//,0-,1-
	int						m_formatStaus;//,0-,1-
	int						m_bClearCaches;//,0-,1-
	int						m_firstInit;//,0-,1-
	int                     m_SdRecFlag;// 10
	int						m_SdRecordReady;// 0-,1-
	unsigned long long		m_SdReadyEarliestTick;// /1 getSdDirInfo 
	unsigned long long	    m_VoicePromptsLockTimetick;//TF,

	SYSTEM_TIME				m_curTime;///
	SYSTEM_TIME				m_FileCloseTime;//
	SYSTEM_TIME				m_RealTime[2];//
	SYSTEM_TIME				m_recordStartTime[2];//
	SYSTEM_TIME				m_lastFrameTime[2];//
	bool					m_recordStartFixed[2];//I
	
	unsigned int			m_diskRWLength;//
	unsigned int 			m_diskClearCachesFlag;//

	unsigned int			m_fileSyncTick[2];
	unsigned int			m_dropCachesTick;
	SD_DIR_INFO				m_SdInfo;
	SD_REC_REAL_TIME_INFO	m_RealTimeFile[2];

	CMutex					m_SdRecMutex;//
	CMutex					m_SdReadMutex;//
	CMutex					m_RecCountMutex;		//
	CTimer					m_Timer;

	std::vector<FILE*> 		m_fpReadVector;

	CABuffer				m_videoParsePtk;

	bool 					m_createFileFlag[2];
};

#define g_SdRecord (*CSdRecord::instance())


#endif

#endif


