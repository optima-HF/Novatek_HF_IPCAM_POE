/*----------------------------------------------------------------------------
 * Copyright(c)  :  NPC CORPORTAION All Rights Reserved                       
 * FileName      :  NPC_CS_OpenServer.h
 * Version       :  1.1
 * Author        :  Johnny
 * DateTime      :  2021-11-24
 * Description   :  
 *----------------------------------------------------------------------------*/

#ifndef __NPC_CS_OPENSERVER_H
#define __NPC_CS_OPENSERVER_H

#include "NPC_CS_DevCloudServer.h"

//---------------------------------------------------------------------

#define		NPC_OPEN_VER_010001					"1.0.1"
#define		NPC_OPEN_VER_010002					"1.0.2"
#define		NPC_OPEN_VER_010003					"1.0.3"
#define		NPC_OPEN_VER_010004					"1.0.4"


#define		NPC_OPEN_LANGUAGE_DEFAULT			"en"						//
#define		NPC_OPEN_LANGUAGE_SAM_CH			"zh-CN"						//
#define		NPC_OPEN_LANGUAGE_TRA_CH			"zh-TW"						//
#define		NPC_OPEN_LANGUAGE_EN				"en"						//



#define		NPC_OPEN_FUNC_PATH_FL_GET			"/oss/face/list/get"		//


//---------------------------------------------------------------------
#ifdef __cplusplus
extern "C"
{
#endif

//////////////////////////////////////////////////////////////////////////

NPC_CLOUD_API NPC_INT	NP_F_OPEN_Send(
	IN	NPC_HANDLE						in_hCSHdl,				//[IN]
	IN	PNPC_CHAR						in_pVerNo,				//[IN]
	IN	PNPC_CHAR						in_pLanguage,			//[IN]
	IN	PNPC_CHAR						in_pFuncPath,			//[IN]/oss/face/list/get
	IN	PNPC_CHAR						in_pPacketMsg,			//[IN]
	IN	NPC_INT							in_iPacketLen,			//[IN]
	IN	NPC_INT							in_iTimeOut,			//[IN]
	OUT	PNPC_INT						in_pCode,				//[OUT]
	OUT	PNPC_CHAR						*in_ppResMsg,			//[OUT]NPC_F_OPEN_Free
	OUT	PNPC_INT						in_pResLen				//[OUT]
	);


NPC_CLOUD_API NPC_INT	NPC_F_OPEN_Free(										
	IN	NPC_HANDLE						in_hCSHdl,				//[IN]
	IN	PNPC_CHAR						*in_ppResMsg			//[OUT]NPC_F_OPEN_Free
	);

#ifdef __cplusplus
}
#endif

#endif