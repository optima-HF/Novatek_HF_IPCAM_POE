/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Telnet.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef _TELNET_H
#define _TELNET_H

#ifdef DBG_PROXY
#include "System/ZxCCInterface.h"
using namespace ez_Poco;

#define CHANNEL_ID_MAX 4
/**************************************************************************
*                                                                   *
**************************************************************************/

class CTelNet:public CSearialTelNetOut
{
public:
	CTelNet();
	virtual ~CTelNet();
	virtual Int32 SendOut(const char* content, int len);
protected:
private:
};
#endif


#endif // #ifndef _TELNET_H
