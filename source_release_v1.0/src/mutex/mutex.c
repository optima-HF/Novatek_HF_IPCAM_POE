/************************************************************\
* Copyright (c)2012-2013, Wanjiaan Interconnected Technology CO.LTD.
* All Rights Reserved.
* 
* FileName: mutex.c
* Author: 
* Version: 1.0
* Date: 2012-09-06
* Description: 
* 
\************************************************************/


#include "DVRDEF.H"

#include "dvr_inc.h"
#include "dvr_debug.h"
#include <pthread.h>
#include "PAL/Mutex.h"

#ifdef REC_MUTEX
//#warning "Use recursive mutex!"

int MutexCreate(HANDLE *phMutex,int nType)
{
	int ret;	
	pthread_mutex_t *lock;
	pthread_mutexattr_t attr;


	lock = ts_malloc(sizeof(pthread_mutex_t));
	if (lock == NULL)
	{
		ERR_PRINT("No Mem\n");
		return -ENOMEM;
	}
	
	switch (nType) 
	{
		case MUTEX_FAST:
		{
			ret = pthread_mutex_init(lock, NULL);
			if( ret != 0 )
			{
				ts_free(lock);
				errno = ret;
				ERR_PRINT("Pthread Mutex Init: %s\n", strerror(ret));
				*phMutex = (HANDLE)(NULL);
				return -ret;
			}
			break;
		}
		case MUTEX_RECURSIVE:
		{

 		if ((ret = pthread_mutexattr_init(&attr)) != 0)
 		{
 			ts_free(lock);
 			ERR_PRINT("Pthread_mutexattr_init Failed\n");	
 			return -ENOMEM;
 		}
 		
		 if ((ret = pthread_mutexattr_settype(&attr,PTHREAD_MUTEX_RECURSIVE_NP)) != 0)
		 {
		 	ts_free(lock);
		 	ERR_PRINT("Can't Set Recursive Type\n");
		 	*phMutex = (HANDLE)(NULL);
		 	return -ret;
		 }
		 
		 if ((ret = pthread_mutex_init(lock, &attr)) != 0)
		 {
		 	ERR_PRINT("Can't Create Recursive Mutex\n");
		 	*phMutex = (HANDLE)(NULL);
		 	return -ret;
		 }
		}
		break;
		default:
		{
			ret = pthread_mutex_init(lock, NULL);
			if( ret != 0 )
			{
				ts_free(lock);
				errno = ret;
				ERR_PRINT("Pthread Mutex Init: %s\n", strerror(ret));
				*phMutex = (HANDLE)(NULL);
				return -ret;
			}
			break;
		}
			
	}
	
	*phMutex = (HANDLE)lock;

	return 0;
}

#else
#warning "Not Use recursive mutex!"

/************************************************************************
 * mutex create
 *
 * ret :	= 0		success
 * 		< 0		false
 ************************************************************************/
int MutexCreate(HANDLE* phmutex)
{
	int			ret;
	pthread_mutex_t *	lock;
	
	lock = (pthread_mutex_t *)malloc(sizeof(pthread_mutex_t));
	if (lock)
	{
		ret = pthread_mutex_init(lock, NULL);
		if (ret != 0)
		{
			free(lock);
			errno	= ret;
			ERR_PRINT("Pthread Mutex Init\n");
			*phmutex	= (HANDLE)(NULL);
			return -ret;
		}
	
		*phmutex = (HANDLE)lock;
	
		return 0;
	}
	
	ERR_PRINT(("MutexCreate No Mem\n"));
	return -1;
} /* end MutexCreate */
#endif

/************************************************************************
 * mutex destory
 *
 * ret :	= 0		success
 * 		< 0		false
 ************************************************************************/
int MutexDestory(HANDLE hmutex)
{
	pthread_mutex_destroy((pthread_mutex_t *)hmutex);

	free((void*)hmutex);
	return 0;
} /* end MutexDestory */

/************************************************************************
 * mutex enter
 *
 * ret :	= 0		success
 * 		< 0		false
 ************************************************************************/
int MutexEnter(HANDLE hmutex)
{
 return -pthread_mutex_lock((pthread_mutex_t *)hmutex);
} /* end MutexEnter */

/************************************************************************
 * Mutex leave
 *
 * ret :	= 0		success
 * 		< 0		false
 ************************************************************************/
int MutexLeave(HANDLE hmutex)
{
 return -pthread_mutex_unlock((pthread_mutex_t *)hmutex);
} /* end MutexLeave */


/************************************************************************
 * mutex create
 *
 * ret :	= 0		success
 * 		< 0		false
 ************************************************************************/
int RWMutexCreate(HANDLE* phmutex)
{
	int			ret;
	pthread_rwlock_t *lock;
	
	lock = (pthread_rwlock_t *)malloc(sizeof(pthread_rwlock_t));
	if (lock)
	{
		ret = pthread_rwlock_init(lock, NULL);
		if (ret != 0)
		{
			free(lock);
			errno	= ret;
			ERR_PRINT("Pthread Mutex Init\n");
			*phmutex	= (HANDLE)(NULL);
			return -ret;
		}
	
		*phmutex = (HANDLE)lock;
	
		return 0;
	}
	
	return -1;
} /* end MutexCreate */

/************************************************************************
 * mutex destory
 *
 * ret :	= 0		success
 * 		< 0		false
 ************************************************************************/
int RWMutexDestory(HANDLE hmutex)
{
	pthread_rwlock_destroy((pthread_rwlock_t *)hmutex);

	free((void*)hmutex);
	return 0;
} /* end MutexDestory */

/************************************************************************
 * mutex enter
 *
 * ret :	= 0		success
 * 		< 0		false
 ************************************************************************/
int WriteMutexEnter(HANDLE hmutex)
{
 return -pthread_rwlock_wrlock((pthread_rwlock_t *)hmutex);
} /* end MutexEnter */

int ReadMutexEnter(HANDLE hmutex)
{
 return -pthread_rwlock_rdlock((pthread_rwlock_t *)hmutex);
} /* end MutexEnter */

/************************************************************************
 * Mutex leave
 *
 * ret :	= 0		success
 * 		< 0		false
 ************************************************************************/
int WriteMutexLeave(HANDLE hmutex)
{
 return -pthread_rwlock_unlock((pthread_rwlock_t *)hmutex);
} /* end MutexLeave */

int ReadMutexLeave(HANDLE hmutex)
{
 return -pthread_rwlock_unlock((pthread_rwlock_t *)hmutex);
} /* end MutexLeave */

