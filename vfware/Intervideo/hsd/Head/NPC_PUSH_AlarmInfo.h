/*----------------------------------------------------------------------------
 * Copyright(c)  :  CORPORTAION  All Rights Reserved                       
 * FileName      :  NPC_PUSH_AlarmInfo.h
 * Version       :  1.0
 * Author        :  XJL
 * DateTime      :  2020-06-29
 * Description   :  -
 *----------------------------------------------------------------------------*/

#ifndef __NPC_PUSH_ALARMINFO_H
#define __NPC_PUSH_ALARMINFO_H

#include "NPC_TypeDef.h"

///////////////////////////////////////////////////////////////////////////////
//V1
typedef struct _NPC_S_ALARM_PUSH_EX_INFO_V1
{
	NPC_INT										iLinkFileType;				//0=1=UMSP
	
	NPC_CHAR									sLinkVedioId[32];			//IDiLinkFileType=1
	NPC_CHAR									sLinkImgId[32];				//IDiLinkFileType=1

	NPC_CHAR									sPushImgUrl[256];			//URLhttp://xxx/***.jpg

	NPC_CHAR									sRes[128];					//
	
} NPC_S_ALARM_PUSH_EX_INFO_V1, *PNPC_S_ALARM_PUSH_EX_INFO_V1;
#endif

