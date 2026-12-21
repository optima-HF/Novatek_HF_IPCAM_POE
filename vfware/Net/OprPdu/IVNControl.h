/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: IVNControl.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#pragma once

#include "System/Object.h"
class CIVnPdu;

class CVNControl:public CObject
{
public:

	CVNControl();
	~CVNControl();

	int SetOsdTitle(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int SetSysTime(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);

	int QueryChanTitle(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int ModChanTitle(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);

	int SetExtAlarm(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int SimuAlarmIn(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int SimuAlarmOut(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	
	int ForceIFrame(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int CtrlPantz(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);

};

