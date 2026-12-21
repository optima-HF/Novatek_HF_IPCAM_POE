/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: DevCapBuf.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __DEV_CAPBUF_H__
#define __DEV_CAPBUF_H__

#include "System/Packet.h"
#include "System/list.h"
#include "System/Object.h"

typedef struct bufferBlock
{
	CPacket* 			pPacket;		///< the addr of packet
	int 				iChannel;		///< 	
	struct 	list_head 	timeList;		///< 
	struct	list_head 	channelList;	///< 
}BUFFER_BLOCK;

class CDevBufManager
{
public:	
	PATTERN_SINGLETON_DECLARE(CDevBufManager);

	/// 
	int pushBuffer(CPacket *pPkt, int iChannel);
	
	/// 
	int popBuffer(CPacket **pPkt, int iChannel);	
	
	/// 
	void setBuffer(int iSeconds, int iChannel);
	
	/// 
	void clear(int iChannel);

	void FreeBuf();
	
	void dump();

	uint GetUsedBytes();
	uint GetCapBytes();
	/* / keepBytes */
	int Shed(uint keepBytes);

private:
	CDevBufManager();
	~CDevBufManager();
	
	void delList(struct list_head *pFrom, struct list_head *pTo);

private:
	BUFFER_BLOCK*		m_pBuffer;     						///< 
	uint				m_iSize;							///< 
	uint				m_iLength;								///< 
	
	struct 	list_head 	m_prerecordList;					///< 
	struct	list_head	m_channelList[N_SYS_CH];			///< 
	struct	list_head	m_recordList;						///< 
	struct	list_head	m_emptyList;						///< 

	VD_BOOL				m_bDataGetting[N_SYS_CH];	
	VD_BOOL				m_bExit;//

	CMutex				m_bufferMutex;
};

#endif
