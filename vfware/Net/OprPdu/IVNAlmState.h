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





