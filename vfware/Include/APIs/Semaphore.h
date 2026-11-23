/************************************************************\
* Copyright (c)2012-2013, Shenzhen Sworix Technology CO.LTD.
* All Rights Reserved.
* 
* FileName: semaphore.h
* Author: 
* Version: 1.0
* Date: 2012-09-06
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
