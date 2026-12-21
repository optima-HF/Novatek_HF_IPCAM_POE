/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: CommFactory.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __COMM_FACTORY_H__
#define __COMM_FACTORY_H__

#include "Comm_Base.h"

class CCommFactory : public CObject
{
public:
	CCommFactory();
	~CCommFactory();	

	CCommBase * Create(int iProductID);
};

#endif

