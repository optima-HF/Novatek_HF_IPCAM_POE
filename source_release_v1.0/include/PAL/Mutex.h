/************************************************************\
* Copyright (c)2012-2013, Shenzhen Sworix Technology CO.LTD.
* All Rights Reserved.
* 
* FileName: mutex.h
* Author: 
* Version: 1.0
* Date: 2012-09-06
* Description: 
* 
\************************************************************/

#ifndef __PAL_MUTEX_H__
#define __PAL_MUTEX_H__

#ifdef __cplusplus
extern "C" {
#endif

/// \defgroup MutexAPI API Mutex
/// Mutex API wrapping OS-specific mutex objects.
/// \n Call flow:
/// \code
/// ===========================
/// |
/// MutexCreate
/// |------------+
/// MutexEnter,MutexLeave |
/// |------------+
/// MutexDestory
/// |
/// ===========================
/// \endcode
/// @{

/// Mutex type
enum mutex_type
{
	/// Fast mutex: if the critical section is held, additional acquire attempts block.
	MUTEX_FAST = 0,

	/// Recursive mutex: the owning thread may re-enter; acquire and release counts must match.
	MUTEX_RECURSIVE,
};


/// Create a mutex.
/// 
/// \param [out] phMutex Output mutex handle on success.
/// \param [in] nType Mutex type from mutex_type.
/// \retval 0 success
/// \retval <0 failure
int MutexCreate(void * *phMutex, int nType);


/// Destroy a mutex.
/// 
/// \param [in] hMutex Mutex handle.
/// \retval 0 success
/// \retval <0 failure
int MutexDestory(void *hMutex);


/// Enter the critical section.
/// 
/// \param [in] hMutex Mutex handle.
/// \retval 0 success
/// \retval <0 failure
int MutexEnter(void * hMutex);


/// Leave the critical section.
/// 
/// \param [in] hMutex Mutex handle.
/// \retval 0 success
/// \retval <0 failure
int MutexLeave(void * hMutex);

/// Create a read/write lock.
/// 
/// \param [out] phMutex Output RW lock handle on success.
/// \retval 0 success
/// \retval <0 failure
int RWMutexCreate(void * *phMutex);


/// Destroy a read/write lock.
/// 
/// \param [in] hMutex RW lock handle.
/// \retval 0 success
/// \retval <0 failure
int RWMutexDestory(void * hMutex);


/// Enter the read critical section.
/// 
/// \param [in] hMutex RW lock handle.
/// \retval 0 success
/// \retval <0 failure
int ReadMutexEnter(void * hMutex);


/// Enter the write critical section.
/// 
/// \param [in] hMutex RW lock handle.
/// \retval 0 success
/// \retval <0 failure
int WriteMutexEnter(void * hMutex);

/// Leave the read critical section.
/// 
/// \param [in] hMutex RW lock handle.
/// \retval 0 success
/// \retval <0 failure
int ReadMutexLeave(void * hMutex);

/// Leave the write critical section.
/// 
/// \param [in] hMutex RW lock handle.
/// \retval 0 success
/// \retval <0 failure
int WriteMutexLeave(void * hMutex);

/// @} end of group

#ifdef __cplusplus
}
#endif

#endif 
