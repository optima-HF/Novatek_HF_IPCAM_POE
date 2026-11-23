

#ifndef __COMM_NORMAL_H__
#define __COMM_NORMAL_H__

#include "Comm_Base.h"

/*!
	\class Comm_Common
	\brief	
*/
class CComm_Common : public CCommBase
{
public:
	CComm_Common();
	 ~CComm_Common();
	int Start();
};

class CComm_Matrix: public CCommBase
{
public:
	CComm_Matrix();
	~CComm_Matrix();
};

#endif
