/*----------------------------------------------------------------------------
 * Copyright(c)  :  NPC CORPORTAION All Rights Reserved                       
 * FileName      :  NPC_SYS_Thread_DataDef.h
 * Version       :  1.1
 * Author        :  CCH
 * DateTime      :  2012-01-20
 * Description   :  NPC
 *----------------------------------------------------------------------------*/

#ifndef __NPC_SYS_THREAD_DATADEF_H
#define __NPC_SYS_THREAD_DATADEF_H

#include "../Head/NPC_TypeDef.h"

#ifdef _WIN32
#define NPC_D_THREAD_MAX_WAIT_OBJ_NUM					64			//
#else
#define NPC_D_THREAD_MAX_WAIT_OBJ_NUM					64			//
#endif



typedef struct _NPC_S_THREAD_DATA
{
	//NPC_BOOL						bRunFlag;						//

#ifdef _WIN32
	NPC_DWORD						dwThreadId;						//ID
	HANDLE							hThread;						//
#else
	pthread_t						t_thread_data;					//
	NPC_BOOL						bIfCreated;						//
	pthread_mutex_t					t_mutex_lock;					//
	NPC_BOOL						bIfInitMutex;					//
	pthread_cond_t					cond_exit_notify;				//
	NPC_BOOL						bIfInitCond;					//
#endif

	fNPC_F_THREAD_StartProc			pThreadProc;					//
	PNPC_VOID						pThreadParam;					//

	NPC_INT							iEndFlag;						//

} NPC_S_THREAD_DATA, *PNPC_S_THREAD_DATA;


typedef struct _NPC_S_THREAD_MUTEX_DATA
{
#ifdef _WIN32
	CRITICAL_SECTION				crsMutex;						//
#else
	pthread_mutex_t					mutex_lock;						//
#endif

} NPC_S_THREAD_MUTEX_DATA, *PNPC_S_THREAD_MUTEX_DATA;


typedef struct _NPC_S_THREAD_EVENT_DATA
{
#ifdef _WIN32
	NPC_HANDLE						hEvent;							//
#else
	pthread_mutex_t					t_mutex_lock;					//
	NPC_BOOL						bIfInitMutex;					//

	pthread_cond_t					cond_event;						//
	NPC_BOOL						bIfInitCond;					//

	NPC_BOOL						bSingleFlag;					//TRUEFALSE
	NPC_BOOL						bManualReset; 					//

	NPC_HANDLE						hWaitObjTable[NPC_D_THREAD_MAX_WAIT_OBJ_NUM];	//
#endif

} NPC_S_THREAD_EVENT_DATA, *PNPC_S_THREAD_EVENT_DATA;


typedef struct _NPC_S_THREAD_SEM_DATA
{
#ifdef _WIN32
	NPC_HANDLE						hSemaphore;						//
#else
	pthread_mutex_t					t_mutex_lock;					//
	NPC_BOOL						bIfInitMutex;					//

	pthread_cond_t					cond_event;						//
	NPC_BOOL						bIfInitCond;					//

	NPC_UINT						uiSemNum;						//
	NPC_UINT						uiMaxSemNum;					//
#endif

} NPC_S_THREAD_SEM_DATA, *PNPC_S_THREAD_SEM_DATA;


typedef struct _NPC_S_THREAD_WAITOBJ_DATA
{
	NPC_INT							iObjNum;						//

#ifdef _WIN32
	NPC_HANDLE						hWaitObjTable[NPC_D_THREAD_MAX_WAIT_OBJ_NUM];		//
#else
	pthread_mutex_t					t_mutex_lock;					//
	NPC_BOOL						bIfInitMutex;					//

	pthread_cond_t					cond_event;						//
	NPC_BOOL						bIfInitCond;					//

	NPC_HANDLE						hWaitObjTable[NPC_D_THREAD_MAX_WAIT_OBJ_NUM];		//
	NPC_BOOL						bObjSigFlag[NPC_D_THREAD_MAX_WAIT_OBJ_NUM];			//
#endif

} NPC_S_THREAD_WAITOBJ_DATA, *PNPC_S_THREAD_WAITOBJ_DATA;



#endif
