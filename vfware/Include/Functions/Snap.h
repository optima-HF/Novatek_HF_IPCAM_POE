/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Snap.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __SNAP_H__
#define __SNAP_H__

#include "Devices/DevCapture.h"
#include "System/AppEvent.h"
#include "Configs/ConfigGeneral.h"
#include "Configs/ConfigRecord.h"
#include "Configs/ConfigEncode.h"
#include "System/DHFile.h"

#define N_SNAP_PACKET 150

typedef struct tagSNAPDATA
{
	int iLength;					/*!<  */
	int iPktNum;					/*!<  */
	SYSTEM_TIME sys_Createtime;		/*!<  */
	CPacket *pPkt[N_SNAP_PACKET];	/*!<  */
}Snap_Data;


typedef struct tagSNAPGROUP
{
	appEventCode	appCode;		/*!<  */
	int				iIndex;			/*!<  */
	uint			dwChannel;		/*!<  */		
	int				iTimes;
	int				counts;
	int				iChanIndex;

}Snap_Group;

class CSnapBuffer
{
public:
	enum snapDirection
	{
		snapForward,	/*!<  */
		snapBackward	/*!<  */
	};

	CSnapBuffer();

	~CSnapBuffer();

	void init(int iNum);
	
	void pushData(CPacket* pPacket, uchar byFlag, DHTIME* pDHTime);

	int popData(Snap_Data* pSnap, snapDirection iDirection);

	int popData(Snap_Data* pSnap, int seconds);

	void clearData();

	int getSnapNum();
private:
	Snap_Data	*m_pSnapData;//! 

	int m_iFront;		//! 
	int m_iRear;		//! 
	int m_iSize;		//! 
};

/*!
	\class CSnap
	\brief 
*/
class CSnap : public CObject
{
#ifdef SNAP_NET_THREAD_MULTI
	typedef struct PACKET_SNAP
	{
		CPacket* pPacket;
		uint dwFrameFlag;
	}PACKET_SNAP;
	typedef std::list<PACKET_SNAP> PACKET_LIST_SNAP;
#endif

public:
	enum snapStateType
	{
		snapStateStop = 0,
		snapStateStart,
		snapStateReadyStop
	};

	enum snapTriggerMode
	{
		snapTriggerOver,      /**/
		snapTriggerTimer,    /**/
		snapTriggerEdgeALM,     /**/
		snapTriggerEdgeDYN,     /**/
		snapTriggerPeriod,   /**/
		snapTriggerManual,  /**/
	};

	//! 
	CSnap();

	//! 
	~CSnap();

	//! 
	void init(int iNum, int iChannel);

	//!	
	VD_BOOL start(snapTriggerMode snapMode);

	//! 
	VD_BOOL stop();
	//
	VD_BOOL stopSnap();

	uchar getState();

	//! 
	int getSnap(Snap_Data *pSnap, int seconds);

	//! 
	int getSnap(Snap_Data *pSnap, CSnapBuffer::snapDirection iDirection);
	
#ifdef SNAP_NET_THREAD_MULTI
	int storageHDD(int channel,CPacket *pPacket , uchar byFlag);
	bool DosStorage();
#endif	
	int storageHDD(CPacket *pPkt, uchar flag);

	/*web */
	int SendPic(CPacket *pPacket,uchar byFlag,uchar byType,DHTIME *pDHTIME);

private:

	//! 
	void OnSnap(int iChannel, uint dwStreamType, CPacket *pPacket);

private:
	
#ifdef SNAP_NET_THREAD_MULTI
	PACKET_LIST_SNAP m_packet_list;
	uint m_packet_count; //!m_packet_list
	CMutex	m_mutex_list;
#endif	

	int 			m_iChannel;					//! 

	int 			m_iSnapCount;
	CMutex 			m_SnapMutex;				//! 
	
	CSnapBuffer 	m_Buffer;			//! 

	int				m_iSnapState;				//!0x01 0x10
	CMutex			m_SnapRecMutex;		//!
	CDHFile			m_DHFile;			/*!< */
	//int 				m_iCount;     /**/

	STM_ATT			m_Attr;				/*!<  */
	STM_ATT			m_CurrentAttr;				/*!*/

	snapTriggerMode	m_workMode;		///<  */
	
	VD_BOOL			m_bContinued;
	
	DHTIME			m_startDHTime;

	DHTIME          m_sSnapFirstTime;          // 

	

#define DHSNAP_BUF_SIZE 	512*1024
	uchar 				m_tmpBuf[DHSNAP_BUF_SIZE];
	uint 				m_tmpBuf_len;
};

#ifdef SNAP_NET_THREAD_MULTI
class CSnapManager: public CThread
#else
class CSnapManager : public CObject
#endif
{
public:
	PATTERN_SINGLETON_DECLARE(CSnapManager);

	//! 
	CSnapManager();

	//! 
	~CSnapManager();

	void start();

	void stop();
	int onSnap(int argc, char **argv);

	void startSnap(int snapType, int iChannel);

	void startSnap(appEventCode appcode, int index, int iChannel, void *pData);

	void stopSnap(int snapType, int iChannel);

	void stopSnap(appEventCode appcode, int index, int iChannel);

	bool isSendPicEmail();
	int getSnapDataByDir(Snap_Data *pSnap,int iChn,CSnapBuffer::snapDirection iDir);
	void SynSnapCfg();

    int storageHDD(int channel,CPacket *pPacket , uchar byFlag, bool force = false);

	//! 
	VD_BOOL CheckSection(uint arg, int iChannel);
private:

#ifdef SNAP_NET_THREAD_MULTI
	void ThreadProc();
#endif

	void onConfigSnap(CConfigSnap& cCfgSnap, int& iRet);
	void AppConfigSnap(CONFIG_SNAP *pConfigSnap,int iChn);

	void onAppEvent(appEventCode code, int index, appEventAction action, EVENT_HANDLER *param, const CConfigTable* pData);

	void sendPolicy(Snap_Group *pGroup, int iChannel);
	void sendISTCPolicy(Snap_Group *pGroup, int iChannel);

private:
	CConfigSnap m_cCfgSnap;
	
	CSnap*		m_pSnap[N_SYS_CH];			//! 

	int			m_iInterval;				/*!<  */
	
	uchar		m_iSnapType[N_SYS_CH];

	bool 		m_bSendPicEmailEn;		//
};

#define g_Snap (*CSnapManager::instance())

#endif

