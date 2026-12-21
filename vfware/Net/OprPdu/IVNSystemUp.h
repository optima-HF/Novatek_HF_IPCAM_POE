/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: IVNSystemUp.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#pragma once

#include "System/Object.h"

#include "Functions/Upgrader.h"
#include "MultiTask/Timer.h"
#include "System/AppEvent.h"
#include "System/BaseTypedef.h"

class CIVnPdu;
struct conn ;

class CVNSystemUp:public CObject
{
public:

	CVNSystemUp();
	virtual ~CVNSystemUp();

	int SysUpdate(struct conn *pConnect ,CIVnPdu*& pReqPDU);

private:
	uint m_Total_Size;		 /*!< */
	uint m_Updata_Len;

	CTimer *m_pNetUpTimer;/*!< */

	DVRIP m_szHdr;		/*!< */
	
	struct conn* m_pOpr;
	CMutex	m_mutex;

	int m_iUpStatus;
	
	void onDataTimer(ulong arg);

	void onTimer(ulong arg);

	void onAppEvent(appEventCode code, int index, appEventAction action, EVENT_HANDLER *param, const CConfigTable* data);	
};





