/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Mutex.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __PAL_MUTEX_H__
#define __PAL_MUTEX_H__

#ifdef __cplusplus
extern "C" {
#endif

/// \defgroup MutexAPI API Mutex
/// API
///	\n :
/// \code
///    ===========================
///                |
///           MutexCreate
///                |------------+
///      MutexEnter,MutexLeave  |
///                |------------+
///           MutexDestory
///                |
///    ===========================
/// \endcode
/// @{

/// 
enum mutex_type
{
	/// 
	/// 
	MUTEX_FAST = 0,

	/// 
	/// 
	MUTEX_RECURSIVE,
};


/// 
/// 
/// \param [out] phMutex 
/// \param [in] nType mutex_type
/// \retval 0  
/// \retval <0  
int MutexCreate(void * *phMutex, int nType);


/// 
/// 
/// \param [in] hMutex 
/// \retval 0  
/// \retval <0 
int MutexDestory(void *hMutex);


/// 
/// 
/// \param [in] hMutex 
/// \retval 0  
/// \retval <0  
int MutexEnter(void * hMutex);


/// 
/// 
/// \param [in] hMutex 
/// \retval 0  
/// \retval <0  
int MutexLeave(void * hMutex);

/// 
/// 
/// \param [out] phMutex 
/// \retval 0  
/// \retval <0  
int RWMutexCreate(void * *phMutex);


/// 
/// 
/// \param [in] hMutex 
/// \retval 0  
/// \retval <0 
int RWMutexDestory(void * hMutex);


/// 
/// 
/// \param [in] hMutex 
/// \retval 0  
/// \retval <0  
int ReadMutexEnter(void * hMutex);


/// 
/// 
/// \param [in] hMutex 
/// \retval 0  
/// \retval <0  
int WriteMutexEnter(void * hMutex);

/// 
/// 
/// \param [in] hMutex 
/// \retval 0  
/// \retval <0  
int ReadMutexLeave(void * hMutex);

/// 
/// 
/// \param [in] hMutex 
/// \retval 0  
/// \retval <0  
int WriteMutexLeave(void * hMutex);

/// @} end of group

#ifdef __cplusplus
}
#endif

#endif 
