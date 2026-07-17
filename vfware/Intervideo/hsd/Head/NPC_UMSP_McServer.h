/*----------------------------------------------------------------------------
 * Copyright(c)  :  NPC CORPORTAION All Rights Reserved                       
 * FileName      :  NPC_UMSP_McServer.h
 * Version       :  1.0
 * Author        :  CCH
 * DateTime      :  2013-08-10
 * Description   :  UMSP
 *----------------------------------------------------------------------------*/

#ifndef __NPC_UMSP_MCSERVER_H
#define __NPC_UMSP_MCSERVER_H

#include "../Head/NPC_TypeDef.h"
#include "../Head/NPC_UMSP_DataDef.h"


//-------------------------------------------------------------------------------

NPC_BOOL	NPC_F_UMSP_MC_StartMcServer(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData				//
	);


NPC_VOID	NPC_F_UMSP_MC_StopMcServer(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData				//
	);


NPC_BOOL	NPC_F_UMSP_MC_InitData(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData				//
	);


NPC_VOID	NPC_F_UMSP_MC_UninitData(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData				//
	);


NPC_BOOL	NPC_F_UMSP_MC_ReadConfig(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData				//
	);


NPC_BOOL	NPC_F_UMSP_MC_ReadDynamicConfig(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData				//
	);


//-------------------------------------------------------------------------------

NPC_BOOL	NPC_F_UMSP_MC_StartThread(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData				//
	);


NPC_VOID	NPC_F_UMSP_MC_QuitThread(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData				//
	);


NPC_VOID	NPC_F_UMSP_MC_ThreadWork(
	IN		PNPC_VOID								in_pParameter				//
	);


NPC_VOID	NPC_F_UMSP_MC_DoTimer(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData				//
	);


//-------------------------------------------------------------------------------

NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E2_OPEN_MEDIA_STREAM(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E2_CLOSE_MEDIA_STREAM(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E2_PTZ_CTRL(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);

//I
NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E2_FORCE_I_FRAME(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);



NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E2_GET_VIDEO_QUALITY_CAP(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E2_GET_VIDEO_QUALITY_LEVEL(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E2_SET_VIDEO_QUALITY_LEVEL(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);



NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E2_FILE_QUERY(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E2_NSP_FILE_QUERY(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E2_FILE_RANGE_QUERY(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E2_FILE_DATA_QUERY(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E2_FILE_OPEN(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);

//,
NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E2_FILE_OPEN_BY_TIME(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E2_FILE_CLOSE(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E2_FILE_READ(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E2_FILE_SEEK(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E2_FILE_SEEK_BY_TIME(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E2_FILE_QVIDEO(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);

//I
NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E2_FILE_ONLY_IFRAME(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E2_FILE_RECOVER_ALLFRAME(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);



NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E2_TALK_START(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E2_TALK_STOP(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E2_GUARD(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E2_UNGUARD(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E3_MODIFY_USER_PWD(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E3_GET_CONFIG(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E3_SET_CONFIG(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E3_GET_DEF_CONFIG(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E3_IEC_IMP_CONFIG(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E3_IEC_EXP_CONFIG(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);




NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E3_QUERY_NET_INFO(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E3_MODIFY_NET_ADDR(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


//-----------------------------------------------------------------------------------

NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E3_COM_OPEN(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E3_COM_CLOSE(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);

//()
NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E3_COM_SEND_DATA(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);

//()()
NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E3_COM_SUBS_DATA(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


//-----------------------------------------------------------------------------------

NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E3_UNS_ADD_USER(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E3_UNS_DEL_USER(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E3_UNS_GET_USER_POP(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E3_UNS_SET_USER_POP(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


//-----------------------------------------------------------------------------------

NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E7_CUSTOM(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);

//-----------------------------------------------------------------------------------

NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E7_TRANS_DATA(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


//-----------------------------------------------------------------------------------

NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E7_RMY_QUERY_ABILITY(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);

//()()
NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E7_RMY_REBOOT(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);

//()()
NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E7_RMY_STOP(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);



//-----------------------------------------------------------------------------------

NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E7_DUP_QUERY_DEV_VER_INFO(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E7_DUP_REQU_UPGRADE(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E7_DUP_QUERY_PROGRESS(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E7_DUP_QUERY_TRANS_POS(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


NPC_VOID	NPC_F_UMSP_MC_DoProEvent_EVENT_E7_DUP_UPGRADE_DATA(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);



//-----------------------------------------------------------------------------------

NPC_VOID	NPC_F_UMSP_MC_DoProEvent_MEDIA_E8_AUDIO_FRAME(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


//-----------------------------------------------------------------------------------
//01I2P
NPC_INT		NPC_F_UMSP_MC_CheckFrameType(
	IN		PNPC_BYTE								in_pFrameDataBuf,			//
	IN		NPC_INT									in_iFrameDataLen			//
	);

#if 0
//-----------------------------------------------------------------------------------

NPC_BOOL	NPC_F_UMSP_MC_StartRecord(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_UMSP_CAMERA_DATA					in_pCameraData,				//
	IN		NPC_INT									in_iChNo,					//
	IN		NPC_INT									in_iFrameRate				//
	);


NPC_VOID	NPC_F_UMSP_MC_StopRecord(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_UMSP_CAMERA_DATA					in_pCameraData				//
	);
#endif

//-----------------------------------------------------------------------------------

NPC_BOOL	NPC_F_UMSP_MC_FindFile(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		NPC_INT									in_iChNo,					//
	IN		PNPC_S_TD_DATE_TIME						in_pStartTime,				//
	IN		PNPC_S_TD_DATE_TIME						in_pEndTime,				//
	OUT		PNPC_INT								out_pFileNum,				//
	OUT		PNPC_BYTE*								out_ppFileInfoDataBuf,		//
	OUT		PNPC_INT								out_pFileInfoDataBufSize,	//
	OUT		PNPC_INT								out_pFileInfoDataLen		//
	);


NPC_BOOL	NPC_F_UMSP_MC_NspFindFile(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		NPC_INT									in_iChNo,					//
	IN		NPC_INT									in_iStreamNo,				//
	IN		PNPC_S_TD_DATE_TIME						in_pStartTime,				//
	IN		PNPC_S_TD_DATE_TIME						in_pEndTime,				//
	OUT		PNPC_INT								out_pFileNum,				//
	OUT		PNPC_BYTE*								out_ppFileInfoDataBuf,		//NPC_S_MON_MPS_FILE_HEAD_INFO
	OUT		PNPC_INT								out_pFileInfoDataBufSize,	//
	OUT		PNPC_INT								out_pFileInfoDataLen		//
	);



NPC_BOOL	NPC_F_UMSP_MC_GetFileRange(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		NPC_INT									in_iChNo,					//
	IN		NPC_INT									in_iStreamNo,				//
	IN		PNPC_S_TD_DATE_TIME						in_pStartTime,				//
	IN		PNPC_S_TD_DATE_TIME						in_pEndTime,				//
	OUT		PNPC_INT								out_pFileNum,				//
	OUT		PNPC_BYTE*								out_ppFileInfoDataBuf,		//NPC_S_MON_MPS_FILE_HEAD_INFO
	OUT		PNPC_INT								out_pFileInfoDataBufSize,	//
	OUT		PNPC_INT								out_pFileInfoDataLen		//
	);

NPC_BOOL	NPC_F_UMSP_MC_GetFileDataQuery(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		NPC_INT									in_iChNo,					//
	IN		NPC_INT									in_iStreamNo,				//
	IN		PNPC_S_TD_DATE							in_pStartTime,				//
	IN		PNPC_S_TD_DATE							in_pEndTime,				//
	OUT		PNPC_INT								out_pFileNum,				//
	OUT		PNPC_BYTE*								out_ppFileInfoDataBuf,		//NPC_S_MON_MPS_FILE_HEAD_INFO
	OUT		PNPC_INT								out_pFileInfoDataBufSize,	//
	OUT		PNPC_INT								out_pFileInfoDataLen		//
	);

//,
NPC_BOOL	NPC_F_UMSP_MC_NspFindFirstFile(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		NPC_INT									in_iChNo,					//
	IN		NPC_INT									in_iStreamNo,				//
	IN		PNPC_S_TD_DATE_TIME						in_pStartTime,				//
	IN		PNPC_S_TD_DATE_TIME						in_pEndTime,				//
	INOUT	PNPC_S_MON_MPS_FILE_HEAD_INFO			io_pFileInfo				//
	);


NPC_BOOL	NPC_F_UMSP_MC_ReadRecFileInfo(
	IN		PNPC_CHAR								in_pFileName,				//
	OUT		PNPC_S_NAV_AV_FORMAT					out_pAvFormat,				//
	OUT		PNPC_CHAR								out_pRecBeginTime,			//YYYY-MM-DD HH:MM:SS
	OUT		PNPC_CHAR								out_pRecEndTime,			//YYYY-MM-DD HH:MM:SS
	OUT		PNPC_DWORD								out_pRecTimeLen				//
	);


//-----------------------------------------------------------------------------------
//NPC_D_MON_CSD_DPS_ERROR_CODE_*
NPC_INT		NPC_F_UMSP_MC_File_OpenFile(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_CHAR								in_pFileFlag,				//
	IN		NPC_DWORD								in_dwStartOffsetDataPos,	//
	IN		NPC_DWORD								in_dwStartOffsetTimePos,	//
	OUT		PNPC_DWORD								out_pFileReadId,			//ID
	OUT		PNPC_S_MON_MPS_FILE_INFO				out_pFileInfo				//
	);

//NPC_D_MON_CSD_DPS_ERROR_CODE_*
NPC_INT		NPC_F_UMSP_MC_File_OpenFile_BY_TIME(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_CHAR								in_pFileFlag,				//
	IN		NPC_DWORD								in_dwStartOffsetDataPos,	//
	IN		NPC_DWORD								in_dwStartOffsetTimePos,	//
	OUT		PNPC_DWORD								out_pFileReadId,			//ID
	OUT		PNPC_S_MON_MPS_FILE_INFO				out_pFileInfo				//
	);


NPC_VOID	NPC_F_UMSP_MC_File_CloseFile(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		NPC_DWORD								in_dwFileReadId				//ID
	);

//NPC_D_MON_CSD_DPS_ERROR_CODE_*
NPC_INT		NPC_F_UMSP_MC_File_SeekFile(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		NPC_DWORD								in_dwFileReadId,			//ID
	IN		NPC_DWORD								in_dwOffsetTimePos			//
	);
	
NPC_INT 	NPC_F_UMSP_MC_File_SeekFileByTime(
		IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
		IN		NPC_DWORD								in_dwFileReadId,			//ID
		IN		NPC_S_TD_DATE_TIME						in_dwOffsetTimePos			//
	);



NPC_BOOL	NPC_F_UMSP_MC_File_GetFileVideoParam(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		NPC_DWORD								in_dwFileReadId,			//ID
	OUT		PNPC_INT								out_pFrameRate,				//
	OUT		PNPC_INT								out_pGOP					//GOP
	);


NPC_BOOL	NPC_F_UMSP_MC_File_SendMediaFrameData(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_UMSP_FILE_WORK_DATA				in_pFileWorkData,			//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen,				//
	IN		NPC_INT									in_iEndFlag,				//012
	IN		NPC_INT									in_iMediaType,				//01
	IN		NPC_CHAR								in_cFrameType,				//‘I’‘P’‘B’
	IN		NPC_DWORD								in_dwTimestamp,				//
	IN		NPC_DWORD								in_dwRecOffsetTime,			//
	IN		PNPC_BYTE								in_pMediaDataBuf,			//
	IN		NPC_INT									in_iMediaDataLen			//
	);

//ID
PNPC_S_UMSP_FILE_WORK_DATA		NPC_F_UMSP_MC_File_QueryFileWorkDataByFileReadId(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		NPC_DWORD								in_dwFileReadId				//ID
	);


//-----------------------------------------------------------------------------------

NPC_LONG	NPC_F_UMSP_MC_ComputeFileSize(
	IN		PNPC_CHAR								in_pFileName				//
	);


//-----------------------------------------------------------------------------------

NPC_VOID	NPC_F_UMSP_MC_DoAlarmState(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData				//
	);


NPC_BOOL	NPC_F_UMSP_MC_SendAlarmMsg(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_UMSP_CAMERA_DATA					in_pCameraData,				//
	IN		NPC_INT									in_iChNo,					//
	IN		NPC_INT									in_iAlarmEvent,				//
	IN		NPC_INT									in_iAlarmState				//
	);


NPC_BOOL	NPC_F_UMSP_MC_SendCloseMediaStreamMsg(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		NPC_INT									in_iChNo,					//
	IN		NPC_INT									in_iStreamNo				//
	);


NPC_BOOL	NPC_F_UMSP_MC_SendCloseTalkMsg(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		NPC_INT									in_iChNo					//
	);


//-----------------------------------------------------------------------------------
//0129
NPC_INT		NPC_F_UMSP_MC_ModifyUserPwd(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_CHAR								in_pUserName,				//
	IN		PNPC_CHAR								in_pOldPwd,					//
	IN		PNPC_CHAR								in_pNewPwd					//
	);


NPC_INT		NPC_F_UMSP_MC_QueryNetInfo(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	OUT		PNPC_INT								out_pNetCardNum,			//
	OUT		PNPC_BYTE								out_ppNetCardDataBuf,		//NPC_S_DPS_MSG_BODY_EVENT_E3_NET_CARD_INFO
	OUT		PNPC_INT								out_pNetCardDataLen			//
	);


//------------------------------------------------------------------------------------------
//MP3
NPC_BOOL	NPC_F_UMSP_MC_DoCustomEvent_QUERY_MP3_FILE_LIST(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);

//MP3
NPC_BOOL	NPC_F_UMSP_MC_DoCustomEvent_DELETE_MP3_FILE(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);

//MP3
NPC_BOOL	NPC_F_UMSP_MC_DoCustomEvent_START_PLAY_MP3_FILE(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);

//MP3
NPC_BOOL	NPC_F_UMSP_MC_DoCustomEvent_STOP_PLAY_MP3_FILE(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


NPC_BOOL	NPC_F_UMSP_MC_DoCustomEvent_CTRL_VOLUME(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


NPC_BOOL	NPC_F_UMSP_MC_DoCustomEvent_START_UPLOAD_MP3_FILE(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


NPC_BOOL	NPC_F_UMSP_MC_DoCustomEvent_STOP_UPLOAD_MP3_FILE(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


NPC_BOOL	NPC_F_UMSP_MC_DoCustomEvent_UPLOAD_FILE_DATA(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD						in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iMsgDataLen				//
	);


//------------------------------------------------------------------------------------------

NPC_BOOL	NPC_F_UMSP_MC_CloseVideoStream(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData				//
	);


//------------------------------------------------------------------------------------------
//ID
NPC_VOID	NPC_F_UMSP_MC_CreateAlarmId(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	OUT		PNPC_CHAR								out_pAlarmId				//ID
	);


NPC_VOID	NPC_F_UMSP_MC_SendAlarmInfo(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		NPC_INT									in_iChNo,					//
	IN		NPC_INT									in_iAlarmEvent,				//
	IN		PNPC_CHAR								in_pAlarmInfo				//
	);

NPC_VOID NPC_F_UMSP_FILECAM_SDK_RealDataCallBack(
	IN		NPC_INT									in_iMediaType,				//
	IN		PNPC_BYTE								in_pMediaDataBuf,			//
	IN		NPC_INT									in_iMediaDataLen,			//
	IN		NPC_DWORD								in_dwUserData				//
	);
//int FindFrame(const PNPC_BYTE Buffer, NPC_INT Bufferlen, NPC_INT *FrameType, NPC_INT *FrameLen, NPC_INT *HeadLen);

//------------------------------------------------------------------------------------------

NPC_BOOL	NPC_F_UMSP_MC_DoCustomEvent_ENTER_SUBFUNC(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		PNPC_S_DPS_MSG_HEAD 					in_pMsgHead,				//
	IN		PNPC_BYTE								in_pMsgDataBuf, 			//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT 								in_iMsgDataLen				//
	);


NPC_BOOL	NPC_F_UMSP_MC_SendDeviceStatus(
	IN		PNPC_S_UMSP_MCSRV_DATA					in_pMcSrvData,				//
	IN		NPC_INT									in_iChNo,					//
	IN		NPC_INT									in_iSignal					//
	);

#endif


