/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: IVNAlmState.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#pragma once

#include "System/Object.h"
#include "System/DVRDEF.H"
#include "System/AppEvent.h"

class CIVnPdu;

class CVNAlmState
{
public:

	CVNAlmState();
	~CVNAlmState();
	int QueryStatInfo(CIVnPdu*& pReqPDU,CIVnPdu*& pRespPDU);

};





