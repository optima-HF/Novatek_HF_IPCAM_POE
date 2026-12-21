/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Comm_Base.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __COMM_BASE_H__
#define __COMM_BASE_H__

#include "AuxLibs/Lua/ScriptEngine.h"
#include "Devices/DevComm.h"
#include "MultiTask/Timer.h"

#include "System/AppEvent.h"

extern int g_nCapture;


enum channel_recd_type
{
	OPEN_INSURANCE_DOOR_RECD = 0xe0,
	CLOSE_INSURANCE_DOOR_RECD = 0xe1,
	MONEY_OUT_NOTICE_RECD= 0xf1,
	MONEY_OUT_SUCCESS_RECD=0xf2,
};

enum sysstateinfo
{
	CAMERA_STATE = 0,
	ALARM_STATE = 16,
	ENVIROMENT_ALARM = 17,
	HDD_STATE = 19,
	RECD_STATE = 20,
	ALL_STATE_LENGTH = 32
};

enum dvrstateinfo
{
	NO_ALARM = 0,
	SYS_UNSTABLE_ALARM = 1,	//!
	DISK_ERROR_ALARM, 		//!
	OTHER_ALARM, 	//!
	SMOKE_ALARM ,	//!
	FRAG_ALARM ,	//!
	CONCUSS_ALARM , //!
	DISK_FULL_ALARM, //!
	
	STATE_NORMAL = 0xa0,
	STATE_BLIND ,
	STATE_RECORDING ,
	STATE_VIDEOLOSS ,
};

enum LuaDataType
{
	NIL_TYPE = 0,
	NUMBER_TYPE,
	C_STRING_TYPE,
	BOOLEAN_TYPE,
	COM_TYPE_NUM
};

class CCommBase : public CObject
{
public:
	CCommBase();
	virtual ~CCommBase();
	virtual void OnData(void *pdat, int len);
	virtual void OnNoneData();

	virtual int KeyParse(uchar *pBuffer);

	virtual int Start(CObject * pObj, CDevComm::SIG_DEV_COMM_DATA Proc);
	virtual int Start();
	virtual int Stop();

	VD_BOOL GetState();

	static uint	m_DisconTime;					/*!<  */
private:

	void OnDetectData(uint arg);

	//
	virtual void onAppEvent(appEventCode code, int index, appEventAction action, EVENT_HANDLER *param, const CConfigTable* data);
	
protected:
	CDevComm		*m_pDevComm;
				
	

	static VD_BOOL		m_bBroken;

	uchar			m_byBuffer[1024];
	int				m_iLen;


private:
	static int      m_ReadTimes;			/*!< 1*/
	static CTimer	m_Timer;				/*!<  */	
	static uint	m_ContinuousTime;		/*!<  */ 

};

#endif

