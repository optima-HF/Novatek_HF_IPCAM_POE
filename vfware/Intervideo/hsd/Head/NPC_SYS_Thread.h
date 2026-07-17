/*----------------------------------------------------------------------------
 * Copyright(c)  :  NPC CORPORTAION All Rights Reserved                       
 * FileName      :  NPC_SYS_Thread.h
 * Version       :  1.1
 * Author        :  CCH
 * DateTime      :  2012-01-20
 * Description   :  NPC
 *----------------------------------------------------------------------------*/

#ifndef __NPC_SYS_THREAD_H
#define __NPC_SYS_THREAD_H

#include "../Head/NPC_TypeDef.h"


//--------------------------------------------------------------------------------

#ifdef _NPC_THREAD_EXPORTS
	#define NPC_THREAD_API __declspec(dllexport)
#else
	#ifdef _NPC_THREAD_IMPORT
		#define NPC_THREAD_API __declspec(dllimport)
	#else
		#define NPC_THREAD_API
	#endif
#endif


//--------------------------------------------------------------------------------

typedef NPC_VOID (*fNPC_F_THREAD_StartProc)(PNPC_VOID pInParam);


//---------------------------------------------------------------------
#ifdef _WIN32
// C++ support
#ifdef __cplusplus
extern "C"
{
#endif
#endif


//--------------------------------------------------------------------------------

NPC_THREAD_API		NPC_HANDLE	NPC_F_THREAD_CreateThread(
	IN		fNPC_F_THREAD_StartProc			in_pWorkProc,			//
	IN		PNPC_VOID						in_pInParam				//
	);


NPC_THREAD_API		NPC_VOID	NPC_F_THREAD_WaitExitThread(
	IN		NPC_HANDLE						in_hThread,				//
	IN		NPC_INT							in_iTimeout				//
	);


//--------------------------------------------------------------------------------

NPC_THREAD_API		NPC_HANDLE	NPC_F_THREAD_Mutex_Create();


NPC_THREAD_API		NPC_VOID	NPC_F_THREAD_Mutex_Destroy(
	IN		NPC_HANDLE						in_hMutex				//
	);


NPC_THREAD_API		NPC_VOID	NPC_F_THREAD_Mutex_Lock(
	IN		NPC_HANDLE						in_hMutex				//
	);


NPC_THREAD_API		NPC_VOID	NPC_F_THREAD_Mutex_Unlock(
	IN		NPC_HANDLE						in_hMutex				//
	);

//--------------------------------------------------------------------------------

NPC_THREAD_API		NPC_HANDLE	NPC_F_THREAD_Event_Create(
	IN		NPC_BOOL						in_bManualReset, 		//
	IN		NPC_BOOL						in_bInitSigState		//
	);


NPC_THREAD_API		NPC_VOID	NPC_F_THREAD_Event_Destroy(
	IN		NPC_HANDLE						in_hEvent				//
	);


NPC_THREAD_API		NPC_VOID	NPC_F_THREAD_Event_SetEvent(
	IN		NPC_HANDLE						in_hEvent				//
	);


NPC_THREAD_API		NPC_VOID	NPC_F_THREAD_Event_ResetEvent(
	IN		NPC_HANDLE						in_hEvent				//
	);

//TRUEFALSE
NPC_THREAD_API		NPC_BOOL	NPC_F_THREAD_Event_Wait(
	IN		NPC_HANDLE						in_hEvent,				//
	IN		NPC_INT							in_iTimeout				//
	);


#ifdef _WIN32
//WINDOWS
NPC_THREAD_API		HANDLE		NPC_F_THREAD_Event_GetWinEventHandle(
	IN		NPC_HANDLE						in_hEvent				//
	);
#else

NPC_THREAD_API		NPC_BOOL	NPC_F_THREAD_Event_QuerySetWaitObj(
	IN		NPC_HANDLE						in_hEvent,				//
	IN		NPC_HANDLE						in_hWaitObj				//
	);


NPC_THREAD_API		NPC_VOID	NPC_F_THREAD_Event_ClearWaitObj(
	IN		NPC_HANDLE						in_hEvent,				//
	IN		NPC_HANDLE						in_hWaitObj				//
	);


NPC_THREAD_API		NPC_VOID	NPC_F_THREAD_Event_ClearAllWaitObj(
	IN		NPC_HANDLE						in_hEvent				//
	);
#endif


//--------------------------------------------------------------------------------

NPC_THREAD_API		NPC_HANDLE	NPC_F_THREAD_Sem_Create(
	IN		NPC_UINT						in_uiInitSemNum,		//
	IN		NPC_UINT						in_uiMaxSemNum			//
	);


NPC_THREAD_API		NPC_VOID	NPC_F_THREAD_Sem_Destroy(
	IN		NPC_HANDLE						in_hSem					//
	);

//N
NPC_THREAD_API		NPC_VOID	NPC_F_THREAD_Sem_Release(
	IN		NPC_HANDLE						in_hSem,				//
	IN		NPC_UINT						in_uiRelSemNum			//
	);

//TRUEFALSE
NPC_THREAD_API		NPC_BOOL	NPC_F_THREAD_Sem_Wait(
	IN		NPC_HANDLE						in_hSem,				//
	IN		NPC_INT							in_iTimeout				//
	);


//--------------------------------------------------------------------------------

NPC_THREAD_API		NPC_HANDLE	NPC_F_THREAD_WaitObj_Create();


NPC_THREAD_API		NPC_VOID	NPC_F_THREAD_WaitObj_Destroy(
	IN		NPC_HANDLE						in_hWaitObj				//
	);


NPC_THREAD_API		NPC_BOOL	NPC_F_THREAD_WaitObj_AddEvent(
	IN		NPC_HANDLE						in_hWaitObj,			//
	IN		NPC_HANDLE						in_hEvent				//
	);


NPC_THREAD_API		NPC_BOOL	NPC_F_THREAD_WaitObj_DelEvent(
	IN		NPC_HANDLE						in_hWaitObj,			//
	IN		NPC_HANDLE						in_hEvent				//
	);


NPC_THREAD_API		NPC_VOID	NPC_F_THREAD_WaitObj_ClearAllEvent(
	IN		NPC_HANDLE						in_hWaitObj				//
	);

#ifndef _WIN32

NPC_THREAD_API		NPC_VOID	NPC_F_THREAD_WaitObj_SetEventSig(
	IN		NPC_HANDLE						in_hWaitObj,			//
	IN		NPC_HANDLE						in_hEvent				//
	);
#endif

//-1-2
NPC_THREAD_API		NPC_INT		NPC_F_THREAD_WaitObj_WaitEvent(
	IN		NPC_HANDLE						in_hWaitObj,			//
	IN		NPC_BOOL						in_bIfWaitAll,			//
	IN		NPC_INT							in_iTimeout				//
	);


//-----------------------------------------------------------------------------------------------
#ifdef _WIN32

NPC_VOID	NPC_F_THREAD_PR_GetLastErrorInfo(
	IN		NPC_DWORD								in_dwErrorCode,				//
	IN		PNPC_CHAR								in_pErrorBuf,				//
	IN		NPC_INT									in_iErrorBufSize			//
	);
#endif



#ifdef _WIN32
// C++ support
#ifdef __cplusplus
}
#endif
#endif



#endif

