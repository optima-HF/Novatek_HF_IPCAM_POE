/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Comm_Normal.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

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
