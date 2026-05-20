#pragma once

#include "System/Object.h"

class CIVnPdu;
#include <map>

class CVNUser
{
public:

	CVNUser();
	~CVNUser();

	int ReqUserAuth(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int CtrlAuthSwitch(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);

private:
	int QueryUserGroup(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int AddUserGroup(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int DelUserGroup(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int ModUserGroup(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int QueryUserAuth(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);

	int AddUser(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int ModUser(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int DelUser(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int QueryUser(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int ModPwd(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);	
#ifdef LOCK_REMOTE_USER	
	int QueryUStatus(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int ModUStatus(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
#endif
};





