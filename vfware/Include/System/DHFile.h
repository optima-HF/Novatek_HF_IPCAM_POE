/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: DHFile.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __DH_FILE_H__
#define __DH_FILE_H__

#include "APIs/Ide.h"
#include "MultiTask/Thread.h"
#include "MultiTask/Mutex.h"
#include "MultiTask/Guard.h"
#include "WFS/wfs.h"
#include "Packet.h"
#include "Object.h"

#ifdef RECORD_NET_THREAD_MULTI 

#define PACKET_GROUP_MAX_COUNT 32

typedef struct PACKET_RECORD
{
	CPacket *pPacket;
	uint	dwStartPos; //!packet 
	uint	dwCount;//!packet
}PACKET_RECORD;
typedef struct PACKET_GROUP_RECORD
{
	PACKET_RECORD pPacketRecord[PACKET_GROUP_MAX_COUNT];
	int 	count;	//!
}PACKET_GROUP_RECORD;

#endif

struct STM_ATT {		//32
	uchar	chan;		//
	uchar	type;		//av
	uchar	imgq;		//
	uchar	alrm;		//
	SYSTEM_TIME	time;	//
	VD_BOOL	redu;		//
	uint	driver_type;//
};

struct STM_INFO {		//32
	uchar	chan;		//
	uchar	av;			//av
	uchar	image;		//44
	uchar	alarm;		//
	SYSTEM_TIME		stime;		//
	SYSTEM_TIME		etime;		//
	uint	len;		//, KB!!!
	uint	csize;		//, KB!!!
};

#define NORMAL_DRIVER_TYPE 0x3
#define SNAP_DRIVER_TYPE 16
#define ANY_FILE_TYPE		0xff

#define DHFILE_INAVLID_POSITION 0xFFFFFFFF
class CDHFile {
	friend class CDriverManager;

	enum OpenFlags {
	    modeRead =          0x0000,
	    modeWrite =         0x0001,
	};

public:
	CDHFile();
	virtual ~CDHFile();

	enum SeekPosition { begin = 0x0, current = 0x1, end = 0x2 };
public:
	VD_BOOL Create(STM_ATT *att);
	VD_BOOL Open ();
	uint Read(void *pBuffer, uint dwCount);
	uint Write(void *pBuffer, uint dwCount, VD_BOOL bPacket = FALSE);
#ifdef RECORD_NET_THREAD_MULTI 
	VD_BOOL WriteGroup(PACKET_GROUP_RECORD* pPacketGroup);
#endif
	VD_BOOL Write(CPacket *pPacket);
	VD_BOOL Flush();
	VD_BOOL Close();
	VD_BOOL Pack();
	VD_BOOL LimitTime(SYSTEM_TIME *end_time);
	VD_BOOL Locate(int chan, SYSTEM_TIME *start_time, uint type = ANY_FILE_TYPE, uint driver_type = NORMAL_DRIVER_TYPE);
	VD_BOOL Locate(FILE_INFO *pinfo);
	VD_BOOL Locate(uint dwDisk, uint dwClus);
	VD_BOOL Locate(uint dwDisk, uint dwPart,uint dwClus);
	int Seek(uint lOff, uint nFrom);
	VD_BOOL SeekTime(int lOff, uint nFrom);
	VD_BOOL SeekDHTime(SYSTEM_TIME * psSysTime);
	VD_BOOL GotoChannel (int chan);		//
	VD_BOOL NextFile (VD_BOOL bLoop = TRUE, uint type = ANY_FILE_TYPE, uint driver_type = NORMAL_DRIVER_TYPE);	//
	VD_BOOL PrevFile (VD_BOOL bLoop = TRUE, uint type = ANY_FILE_TYPE, uint driver_type = NORMAL_DRIVER_TYPE);	// 
	VD_BOOL GetLastFile(int chan, uint type = ANY_FILE_TYPE, uint driver_type = NORMAL_DRIVER_TYPE);
	
	VD_BOOL Normalize(FILE_INFO *pinfo, DHTIME start_time, DHTIME end_time);
	VD_BOOL GetInfo(STM_INFO *info);
	uint GetPosition();
	VD_BOOL GetCurTime(SYSTEM_TIME *time);
	VD_BOOL GetList(uint chan, SYSTEM_TIME* start_time, SYSTEM_TIME* end_time, uint type, uint *num, FILE_INFO *info, uint hint = 0, uint driver_type = NORMAL_DRIVER_TYPE);
	VD_BOOL GetCardList(uint dwChannel, SYSTEM_TIME* start_time, SYSTEM_TIME* end_time, const char * pStr, uint *num, FILE_INFO *info);
	VD_BOOL GetAttr(STM_ATT *att);
	VD_BOOL IsFull(uint *stat, uint driver_type = DRIVER_READ_WRITE);
	VD_BOOL IsOpened();
	VD_BOOL SetFileHoldTime(int second);
	
private:
	VD_BOOL OnPack();
	VD_BOOL _Flush();
	VD_BOOL _Update();
#ifdef RECORD_NET_THREAD_MULTI 
	uint Write_no_mutex(void *pBuffer, uint dwCount, VD_BOOL bPacket = FALSE);

#endif	
    uint CheckData(void *pBuffer, uint positionStart, uint len);

private:
	static	CMutex m_Mutex;			//
	static	CMutex m_SearchMutex;	//, m_Mutex, 
	CPacket	* m_pPacket;//32K
	uchar * m_pBuffer;//32K
#ifdef _FUN_SD_RECORD
	FILE 	*m_pFileHandle;
	char	m_FileName[128];
	unsigned long long int	m_FileSize;
	unsigned char 	m_fileAlarmType;
	unsigned char 	m_fileStreamType;
	SYSTEM_TIME		m_start_time;			///< 
	SYSTEM_TIME		m_end_time;				///< 
#endif
	DHFILE	m_hFile;
	uint	m_Position;		//
	uint   m_PositionBufferStart;// m_Position
	uint   m_dwLength;		//
	uint	m_dwLengthLimited;//
	uint	m_dwMode;//

	STM_ATT m_Attr;	//
};
#endif //__DH_FILE_H__

