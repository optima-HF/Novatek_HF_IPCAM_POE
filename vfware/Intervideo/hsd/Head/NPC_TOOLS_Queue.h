/*----------------------------------------------------------------------------
 * Copyright(c)  :  XXXX CORPORTAION  All Rights Reserved                       
 * FileName      :  NPC_TOOLS_Queue.h
 * Version       :  1.1
 * Author        :  CCH
 * DateTime      :  2010-05-26
 * Description   :  NPC
 *----------------------------------------------------------------------------*/

#ifndef __NPC_TOOLS_QUEUE_H
#define __NPC_TOOLS_QUEUE_H

#include "../Head/NPC_TypeDef.h"


//--------------------------------------------------------------------------------

#ifdef _WIN32
	#ifdef _NPC_QUEUE_EXPORTS
		#define NPC_QUEUE_API __declspec(dllexport)
	#else
		#ifdef _NPC_QUEUE_IMPORT
			#define NPC_QUEUE_API __declspec(dllimport)
		#else
			#define NPC_QUEUE_API
		#endif
	#endif
#else
	#define NPC_QUEUE_API
#endif


//---------------------------------------------------------------------
#ifdef _WIN32
// C++ support
#ifdef __cplusplus
extern "C"
{
#endif
#endif


//-----------------------------------------------------------------------------

NPC_QUEUE_API	NPC_BOOL	NPC_F_TOOLS_QUEUE_InitQueue(
	IN		NPC_HANDLE*		in_hQueue,			//
	IN		NPC_INT			in_iQueueSize=10000	//
	);


NPC_QUEUE_API	NPC_VOID	NPC_F_TOOLS_QUEUE_FreeQueue(
	IN		NPC_HANDLE*		in_hQueue		//
	);

//-----------------------------------------------------------------------------------

NPC_QUEUE_API	NPC_BOOL	NPC_F_TOOLS_QUEUE_SetData(
	IN		NPC_HANDLE		in_hQueue,		//
	IN		PNPC_BYTE		in_pData,		//
	IN		NPC_INT			in_iDataLen,	//
	IN		NPC_INT			in_iTimeout		//
	);


NPC_QUEUE_API	NPC_BOOL	NPC_F_TOOLS_QUEUE_GetData(
	IN		NPC_HANDLE		in_hQueue,		//
	OUT		PNPC_BYTE		out_pData,		//
	OUT		PNPC_INT		out_pDataLen,	//
	IN		NPC_INT			in_iTimeout		//
	);


NPC_QUEUE_API	NPC_BOOL	NPC_F_TOOLS_QUEUE_GetDataEx(
	IN		NPC_HANDLE		in_hQueue,		//
	OUT		PNPC_BYTE*		out_ppData,		//NPC_F_TOOLS_QUEUE_FreeMemory
	OUT		PNPC_INT		out_pDataLen,	//
	OUT		PNPC_INT		out_pBufSize,	//
	IN		NPC_INT			in_iTimeout		//
	);


NPC_QUEUE_API	NPC_BOOL	NPC_F_TOOLS_QUEUE_MoveData(
	IN		NPC_HANDLE		in_hQueue		//
	);

//--------------------------------------------------------------------------------

NPC_QUEUE_API	NPC_INT		NPC_F_TOOLS_QUEUE_GetCount(
	IN		NPC_HANDLE		in_hQueue		//
	);


NPC_QUEUE_API	HANDLE		NPC_F_TOOLS_QUEUE_GetReadEventHandle(
	IN		NPC_HANDLE		in_hQueue		//
	);


NPC_QUEUE_API	HANDLE		NPC_F_TOOLS_QUEUE_GetWriteEventHandle(
	IN		NPC_HANDLE		in_hQueue		//
	);

#ifdef _WIN32

NPC_QUEUE_API	HANDLE		NPC_F_TOOLS_QUEUE_GetWinReadEventHandle(
	IN		NPC_HANDLE		in_hQueue		//
	);


NPC_QUEUE_API	HANDLE		NPC_F_TOOLS_QUEUE_GetWinWriteEventHandle(
	IN		NPC_HANDLE		in_hQueue		//
	);


NPC_QUEUE_API	NPC_VOID	NPC_F_TOOLS_QUEUE_SetMsgWnd(
	IN		NPC_HANDLE		in_hQueue,		//
	IN		NPC_HWND		in_hWnd,		//
	IN		NPC_UINT		in_uMsg			//ID
	);
#endif


NPC_QUEUE_API	NPC_VOID	NPC_F_TOOLS_QUEUE_SetMaxStoreDataNum(
	IN		NPC_HANDLE		in_hQueue,		//
	IN		NPC_INT			in_iNum			//
	);

//DLL
NPC_QUEUE_API	NPC_VOID	NPC_F_TOOLS_QUEUE_FreeMemory(
	IN		PNPC_BYTE*		in_ppDataPos	//
	);


NPC_QUEUE_API	NPC_DWORD	NPC_F_TOOLS_QUEUE_QueryQueueDataTotalLen(
	IN		NPC_HANDLE		in_hQueue		//
	);


#ifdef _WIN32
// C++ support
#ifdef __cplusplus
}
#endif
#endif


#endif
