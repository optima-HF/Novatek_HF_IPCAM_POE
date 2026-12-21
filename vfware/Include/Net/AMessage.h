/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: AMessage.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef _AMESSAGE_H
#define _AMESSAGE_H

#include "ez_libs/ez_socket/ez_socket.h"
#include "ez_libs/ezutil/str_opr.h"

#include "System/ABuffer.h"

#include "System/BaseTypedef.h"

#include "MultiTask/Semaphore.h"
#include "MultiTask/Mutex.h"

/*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/

enum EnMsgType
{
    EnMsgType_Video,
    EnMsgType_Cmd,
    EnMsgType_Auto,
    EnMsgType_UnKnown,
};

enum EnQueueType
{
    EnQueueType_Video,
    EnQueueType_Cmd,
    EnQueueType_All,
};

/*  */
typedef struct __dlg_msg
{
	int iDlgNo;
	int iCmd;
	int iSubCmd;
	int iChannel;
    int iCodeType;//

	int iDataLen;
	void *pData;
}
DLG_MSG;

/*
 *  9*2 = 20
 * 
 * 
 */
/* , |  */
#define  DEFAULT_MAX_QUEUE_NUM_CMD		30

#define  DEFAULT_MAX_QUEUE_NUM_VIDEO	400
#define  DEFAULT_MIN_QUEUE_NUM_VIDEO	50

#define  DEFAULT_MAX_QUEUE_NUM_RECORD_VIDEO	50
#define  DEFAULT_MIN_QUEUE_NUM_RECORD_VIDEO	30

/*
 * 
 * 
 * 
 */
#define MAX_RESERVE_PROCESS_BUFF_SIZE 1024+32

//#define USE_MSG_TIME_MARK 1

/*  */
class CQueueNode
{
public:
	int iDlgNo;
	int iCmd;
	int iSubCmd;
	int iChannel;
    int iCodeType;

	/*  */
	void *pData;
	/*  */
	CABuffer cabProcMsgBuf;
#ifdef USE_MSG_TIME_MARK
	time_t ttMark;
#endif

	int Initialize(const int InitMode = 0);
	/* = */
	CQueueNode& operator = (const DLG_MSG& msg);
};

class CCircleQueue
{
public:

	/*! 
	  * \param  iCmdMsgNodeNum 
	  * \param  iVideoMsgNodeNum 
	  * \return void
	  */
	CCircleQueue(
	    const uint iCmdMsgNodeNum = DEFAULT_MAX_QUEUE_NUM_CMD,
	    const uint iVideoMsgNodeNum = DEFAULT_MIN_QUEUE_NUM_VIDEO);

	~CCircleQueue();

	/*! 
	  * \param  iCmdNodeReservedBuf  -- 
	  * \param  iVideoNodeReservedBuf  -- 
	  * \return : SUCCESS_RET Good, <br> < 0 failed
	  */
	int Initialize(
	    const uint iCmdNodeReservedBuf = MAX_RESERVE_PROCESS_BUFF_SIZE,
	    const uint iVideoNodeReservedBuf = 0,
	    const int InitMode = 0);
	int DeInitialize(const int InitMode = 0);

	/*! 
	  * \param  InitMode 
	  * \return : 0 , <0 
	  */
	int Clear(const int InitMode = 0);
	int Clean(const EnMsgType MsgType=EnMsgType_Cmd);

	/*! 
	  * \param  pMsg 
	  * \param  MsgType 
	  * \return : 0 , <0 
	  */
	int PushBack(const DLG_MSG *pMsg, const EnMsgType MsgType=EnMsgType_Cmd);

	/*! ——, CMDVIDEO, 
	  * !!! : PopUp
	  * \param  void
	  * \return : NULL 
	  */
	CQueueNode * GetFront();

	/*! ——
	  * \param  void
	  * \return : NULL 
	  */
	CQueueNode * GetFront(EnMsgType MsgType);

	CQueueNode * GetFront_NoBlock();

	/*! ——, 
	  * PopUp
	  * \param  void
	  * \return : 0  -1 
	  */
	int PopUp();

	/*! 
	  * \param  QueueType 
	  * \return : true , false 
	  */
	bool IsQueueFull(EnQueueType QueueType = EnQueueType_Cmd);

	/*! 
	  * \param  QueueType 
	  * \return : 
	  */
	int GetWaitMsgSize(EnMsgType QueueType = EnMsgType_Cmd);
	/*! 
	  * \param  QueueType 
	  * \return : 
	  */
	int GetMsgNodeSize(EnMsgType QueueType = EnMsgType_Cmd);

	/*! IDLE
	  * \param  void
	  * \return : true , false 
	  */
	bool IsIdle();

	/*! IDLE
	  * \param  void
	  * \return : 
	  */
	int GetIdleTime();

	bool IsRunning();
	void SetRunning(bool m_bRunning = true);

	time_t LastDealTime();

	void SetThrIdx(int __iThrIdx);
	int GetThrIdx();

private:

	int PushBack_Cmd(const DLG_MSG *);
	int PushBack_Video(const DLG_MSG *);

	int PopUp_Cmd(const DLG_MSG *);
	int PopUp_Video(const DLG_MSG *);

	CQueueNode * GetFront_Cmd();
	CQueueNode * GetFront_Video();

	/*! 
	  * 
	  * 
	  * \param  void
	  * \return void
	  */
	void TagDealTime();

	// 
	ushort m_iMsgNodeNumCmd;
	ushort m_iMsgNodeNumVideo;

	uint m_iNodeReservedBufCmd;
	uint m_iNodeReservedBufVideo;

	/* , 0 */
	int m_iThrIdx;
	/*  */
	/*  */
	time_t m_iLastDealTime;

	/* ? */
	bool m_bRunning;

	/*  */
	/* */
	int m_iRecvIndexCmd;
	/* */
	int m_iDealIndexCmd;
	/*  */
	int m_iWaitMsgSizeCmd;
	/*  */
	CQueueNode *m_pMsgNodeCmd;

	/*  */
	/* */
	int m_iRecvIndexVideo;
	/* */
	int m_iDealIndexVideo;
	/*  */
	int m_iWaitMsgSizeVideo;

	/*  */
	CQueueNode *m_pMsgNodeVideo;

	/* job count */
	CSemaphore *m_pSemJobCount;
	/* video message queue mutex var */
	CMutex *m_pMutexWaitMsgVideo;
	/* command message queue mutex var */
	CMutex *m_pMutexWaitMsgCmd;


	// 
	EnMsgType m_enLastDoNode;
};

#endif // _AMESSAGE_H

