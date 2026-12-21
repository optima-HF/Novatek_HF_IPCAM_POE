/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Packet.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __PACKET_H__
#define __PACKET_H__

#if defined(WIN32)
	#pragma warning (disable : 4786)
#endif
#include <deque>

#include <assert.h>
#include "Support.h"
#include "MultiTask/Mutex.h"
#include "MultiTask/Guard.h"
#include "Object.h"
#include "Functions/Camera.h"
#include "Functions/Encode.h"
#include "System/BaseTypedef.h"
#include "Configs/ConfigVideoColor.h"

//#define PKT_HDR_SIZE 104
//ushort->int zhy 20150710 
//#define PKT_HDR_SIZE (104+8*4)
#define PKT_PAGE_SIZE (1024)
//#define PKT_KILOS_DEFAULT (4096)
#define PKT_KILOS_DEFAULT (4096 * 4) //     4M

enum PackFlagInfo
{
	PACK_FLAG_NONE,
	PACK_FLAG_BREAK = 1
};

/* */
enum PackTypeFlag
{
	PACK_TYPE_FRAME_P=0,
	PACK_TYPE_FRAME_I,
	PACK_TYPE_FRAME_B,
	PACK_TYPE_FRAME_AUDIO,
	PACK_TYPE_FRAME_JEPG,
	PACK_TYPE_FRAME_MOTION,
	PACK_TYPE_FRAME_NUM,
	PACK_TYPE_FRAME_NULL=0xff,/**/
};

/*  */
enum FrameBeginEndFlag
{
	PACK_CONTAIN_FRAME_NONHT = 0, /*, */
	PACK_CONTAIN_FRAME_HEAD, /**/
	PACK_CONTAIN_FRAME_TRAIL,/**/
	PACK_CONTAIN_FRAME_HEADTRAIL,/*  */
	PACK_CONTAIN_FRAME_MOTION_HEAD = 5,
	PACK_CONTAIN_FRAME_NUM,
	
};

#define FRAME_MAX_NUM (8)

//! 
typedef struct
{
	uchar FrameType;					/*!<  */
	uchar FrameFlag;					/*!<  */
	ushort FramePos;					/*!<  */
	uint FrameLength;					/*!<  */
	ushort DataLength;					/*!<  */
	uchar streamVesion;					/*:0:v0 1:x1*/
	uchar reserve;					/**/
}FRAMEINFO;

//! 
typedef struct
{
	FRAMEINFO FrameInfo[FRAME_MAX_NUM];  /*!<  */
	uchar			PacketInfo;								 /*!<  */
	uchar			Reserve[7];								 /*!<  */
}PKT_HEAD_INFO;

#define PKT_HDR_SIZE sizeof(PKT_HEAD_INFO)

/* AddRef(owner) 0  */
enum
{
	PKT_OWN_NONE = 0,
	PKT_OWN_CAP  = 1,	/*  CapList */
	PKT_OWN_SD   = 2,	/* SD  /  */
	PKT_OWN_PRE  = 3,	/*  */
	PKT_OWN_NET  = 4,	/*  */
	PKT_OWN_WEB  = 5,	/* WebSocket  */
	PKT_OWN_RTSP = 6,	/* RTSP / ONVIF / HK */
	PKT_OWN_FTP  = 7,
	PKT_OWN_NUM  = 8
};

/*  >=95%  GetPacket/PrintfPacketUsage  */
typedef void (*PacketStallFn)(int usedKB, int totalKB);
void PacketSetStallHook(PacketStallFn fn);

class CPacketManager;
////////////////////////////////////////////////////////////////////////////////////
// CPacket
////////////////////////////////////////////////////////////////////////////////////
class CPacket {
	
public:
	uint	PutBuffer(void * pdat, uint dwLength);
	uchar *	GetBuffer();
	uint    SetLength(uint dwLength);		//	
	uint	GetLength();					//
	uint	GetSize();						//
	uint	GetLeft();						//
	uchar *	GetHeader();					//
	void	ClearHeader();					//
	uint	Release(int iId=-1);
	uint	AddRef(int iId=-1);
	uint	GetRef();
	void	SetOwner(int owner);
	int		GetOwner();
	void	GetSysTime(SYSTEM_TIME *time);
	void	SetSysTime(SYSTEM_TIME *time);

	int		m_iLastUId;

private:
	uchar *	m_pBuffer;		//
	uint	m_Size;			//
	uint	m_Length;		//
	uint	m_RefCount;		//
	CMutex	m_Mutex;		//
	SYSTEM_TIME  m_SysTime;  //
	uchar	m_Header[PKT_HDR_SIZE];
	CPacket *m_pNext;
	int		m_owner;
	int		m_inUse;

private:
	CPacket();
	~CPacket();
	void Init();

	friend class CPacketManager;
};

class CPacketManager {
	
	typedef struct _PBN{//packet buffer node
		_PBN *	pPrev;
		_PBN *	pNext;
		int		nIndex;
	}PBN;

	typedef struct _PBA{//packet buffer array
		PBN *	pArray;
		PBN *	pHeader;
		uint	nCount;
	}PBA;

public:
	/// 
	/// \param totalSize 
	///		   8M Bytes
	/// \param pageSize 2^nK 
	///		   1K Bytes
	static void config(int totalSize, int pageSize );
	/*
	 * @brief linuxmalloc, new ,
	 * 
	 * bDelay : true false:
	 */
	static void MemoryDelay(bool bDelay);
public:
	PATTERN_SINGLETON_DECLARE(CPacketManager);
	CPacketManager();
	~CPacketManager();
	
public:
	CPacket*	GetPacket(uint dwBytes = 0);
	void		PutPacket(CPacket *pPacket);
	uint		GetBufferSize();
	void		PrintfPacketUsage();
	void		DumpNodes();
	void		Test();

	uint		GetFreeSize();
	uint		GetUsedSize();

private:
	CPacket*	AllocPacket();
	void		FreePacket(CPacket *p);
	void		InsertFree(PBN * & pHeader, PBN * pThis);
	void		RemoveFree(PBN * & pHeader, PBN * pThis);
	
private:
	uchar *		m_pOriginBuffer;
	uchar *		m_pBuffer;
	bool		m_bHdalBuffer;
	unsigned long	m_hdalPhyAddr;
	CMutex		m_Mutex;
	PBA 		m_PBAs[32];//
	int			m_nTypes;
	int			m_nPages;
	enum		{ NALL = 1024 };
	CPacket*	m_pFreeList;	

	static	int	m_pageSize;
	static	int	m_totalSize;
	static bool s_bMemeoryDelay;
	CTimer		m_Timer;
	enum		{ PKT_OBJ_POOLS = 8 };
	CPacket*	m_objPool[PKT_OBJ_POOLS];
	int			m_objPoolCnt[PKT_OBJ_POOLS];
	int			m_objPoolNum;
	void		TrackPacketShells(CPacket *q, int n);
};

#define g_PacketManager (*CPacketManager::instance())

int findFirstFrame(CPacket *pPkt, int itype = PACK_TYPE_FRAME_I);

//int findFirstMotionFrame(CPacket *pPkt);

VD_BOOL getFirstFrameTime(CPacket *pPkt, DHTIME *pDHTime, int itype = PACK_TYPE_FRAME_I);

int getPackFlag(CPacket *pPkt);

VD_BOOL getImageSizeFromPacket(CPacket* pPkt, VD_SIZE* pSize, int itype = PACK_TYPE_FRAME_I);

//
int GetFrameHeadInfo(const uchar* Buffer, unsigned int Bufferlen, int *FrameType, unsigned int *FrameLen, int *HeadLen);

int GetFrameHeadInfoEx(const uchar* Buffer, unsigned int Bufferlen, int *FrameType, unsigned int *FrameLen, int *HeadLen, int *FrameRate);


#endif// __PACKET_H__
