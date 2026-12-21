/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Semaphore.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __PAL_SEMAPHORE_H__
#define __PAL_SEMAPHORE_H__

#ifdef __cplusplus
extern "C" {
#endif

/// \defgroup SemaphoreAPI API Semaphore
/// API
///	\n :
/// \code
///    ================================
///                |
///         SemaphoreCreate
///                |------------------+
///    SemaphorePost,SemaphorePend    |
///                |------------------+
///        SemaphoreDestory
///                |
///    ================================
/// \endcode
/// @{


/// 
/// 
/// \param [out] phSemaphore 
/// \param [in] dwInitialCount 
/// \retval 0  
/// \retval <0  
int SemaphoreCreate(void * *phSemaphore, unsigned int dwInitialCount);


/// 
/// 
/// \param [in] hSemaphore 
/// \retval 0  
/// \retval <0 
int SemaphoreDestory(void * hSemaphore);


/// 
/// 
/// \param [in] hSemaphore 
/// \retval 0  
/// \retval <0  
int SemaphorePend(void * hSemaphore);


/// 
/// 
/// \param [in] hSemaphore 
/// \retval 0  
/// \retval <0  
int SemaphorePost(void * hSemaphore);

/// @} end of group

#ifdef __cplusplus
}
#endif

#endif 
