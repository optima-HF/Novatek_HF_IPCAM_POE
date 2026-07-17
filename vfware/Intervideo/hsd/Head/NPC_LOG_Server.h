/*----------------------------------------------------------------------------
 * Copyright(c)  :  NPC CORPORTAION All Rights Reserved                       
 * FileName      :  NPC_LOG_Server.h
 * Version       :  1.1
 * Author        :  CCH
 * DateTime      :  2011-07-24
 * Description   :  NPC
 *----------------------------------------------------------------------------*/

#ifndef __NPC_LOG_SERVER_H
#define __NPC_LOG_SERVER_H

#include "../Head/NPC_TypeDef.h"

//--------------------------------------------------------------------------------

#ifdef _NPC_LOG_EXPORTS
	#define NPC_LOG_API __declspec(dllexport)
#else
	#ifdef _NPC_LOG_IMPORT
		#define NPC_LOG_API __declspec(dllimport)
	#else
		#define NPC_LOG_API
	#endif
#endif


//--------------------------------------------------------------------------------

#define NPC_D_LOG_MAX_LOGINFO_LEN				512					//

//--------------------------------------------------------------------------------

#define NPC_D_LOGTYPE_SEVERITY							0			//
#define NPC_D_LOGTYPE_IMPORTANCE						1			//
#define NPC_D_LOGTYPE_GENERAL							2			//
#define NPC_D_LOGTYPE_PROMPT							3			//



typedef struct _NPC_S_LOG_INFO_DATA
{
	NPC_CHAR							sLogTime[20];				// YYYY-MM-DD HH:MM:SS
	NPC_INT								iLogType;					//0123
	NPC_CHAR							sLogInfo[NPC_D_LOG_MAX_LOGINFO_LEN];	//'\0'

} NPC_S_LOG_INFO_DATA, *PNPC_S_LOG_INFO_DATA;



//-------------------------------------------------------------------------------
#ifdef __cplusplus
extern "C"
{
#endif


NPC_LOG_API	NPC_VOID	NPC_F_LOG_SR_SetLogDir(
	IN		PNPC_CHAR						in_pLogDir					//NULL.\Log
	);

//NULL
NPC_LOG_API	NPC_VOID	NPC_F_LOG_SR_SetLogFileName(
	IN		PNPC_CHAR						in_pLogFileName				//NULL
	);

//KBNPC_F_LOG_SR_SetLogFileName
NPC_LOG_API	NPC_VOID	NPC_F_LOG_SR_SetMaxLogFileSize(
	IN		NPC_DWORD						in_dwMaxFileSize			//KB0
	);


NPC_LOG_API	NPC_VOID	NPC_F_LOG_SR_SetRecvLogQueue(
	IN		NPC_HANDLE						in_hRecvLogQueue			//
	);


NPC_LOG_API	NPC_VOID	NPC_F_LOG_SR_SetIfShowLog(
	IN		NPC_BOOL						in_bIfShowLog				//
	);


NPC_LOG_API	NPC_VOID	NPC_F_LOG_SR_SetIfShowInfoWriteFile(
	IN		NPC_BOOL						in_bIfShowWrite				//
	);


NPC_LOG_API	NPC_VOID	NPC_F_LOG_SR_SetIfShowEnglishLogHead(
	IN		NPC_BOOL						in_bIfShowEnglishLogHead	//
	);


NPC_LOG_API	NPC_VOID	NPC_F_LOG_SR_SetIfWriteLogToFile(
	IN		NPC_BOOL						in_bIfWriteLogToFile		//
	);


//-------------------------------------------------------------------------------

NPC_LOG_API	NPC_BOOL	NPC_F_LOG_SR_StartLogService(
	IN		NPC_USHORT						in_usLogTcpPort				//
	);


NPC_LOG_API	NPC_VOID	NPC_F_LOG_SR_StopLogService();


//-------------------------------------------------------------------------------

NPC_LOG_API	NPC_BOOL	NPC_F_LOG_SR_StartLogUpClient(
	IN		PNPC_CHAR						in_pLogName,				//
	IN		PNPC_CHAR						in_pLogObjId,				//ID
	IN		PNPC_CHAR						in_pUpSrvIpaddr,			//IP
	IN		NPC_USHORT						in_usUpSrvPort				//
	);


NPC_LOG_API	NPC_VOID	NPC_F_LOG_SR_StopLogUpClient();


//-------------------------------------------------------------------------------

NPC_LOG_API	NPC_VOID	NPC_F_LOG_SR_WriteLog(
	IN		PNPC_CHAR						in_pLogInfo,				//
	IN		NPC_INT							in_iLogType=NPC_D_LOGTYPE_GENERAL		//
	);

//()
NPC_LOG_API	NPC_VOID	NPC_F_LOG_SR_ShowInfo(
	IN		PNPC_CHAR						in_pInfo					//
	);

//()
NPC_LOG_API	NPC_VOID	NPC_F_LOG_SR_ShowInfoEx(
	IN		PNPC_CHAR						in_pInfo					//
	);

#ifdef __cplusplus
}
#endif


#endif


