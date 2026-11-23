/************************************************************\
* Copyright (c)2012-2013, Shenzhen Sworix Technology CO.LTD.
* All Rights Reserved.
* 
* FileName: Thread.h
* Author: 
* Version: 1.0
* Date: 2012-09-06
* Description: 
* 
\************************************************************/


#ifndef __PAL_THREAD_H__
#define __PAL_THREAD_H__

#ifdef __cplusplus
extern "C" {
#endif

/// \defgroup ThreadAPI API Thread
/// API
///	\n :
/// \code
///    ===========================
///                |
///           ThreadCreate
///                |------------+
///        ThreadShareSocket    |
///           ThreadGetID       |
///                |------------+
///           ThreadExit
///          ThreadDestory
///                |
///    ===========================
/// \endcode
/// @{


/// 
/// 
/// \param [out] phThread 
/// \param [in] pStartAddress 
/// \param [in] pParameter 
/// \param [in] nPriority 0-127
///        
/// \param [in] dwStatckSize 0
///        
/// \param [in] pName 
/// \retval 0  
/// \retval <0  
int ThreadCreate(void **phThread,
				 void(*pStartAddress)(void *p),
				 void *pParameter,
				 int nPriority,
				 unsigned int dwStatckSize,
				 const char*pName);


/// 
/// 
/// \param [in] hThread 
/// \retval 0  
/// \retval <0 
int ThreadDestory(void * hThread);


/// 
/// 
/// 
/// \param [in] hThread 
/// \param [in] nSocket 
/// \return 
int ThreadShareSocket(void * hThread, int nSocket);


/// 
void ThreadExit(void);


/// ID
/// 
/// \return ID
int ThreadGetID(void);

/// @} end of group

#ifdef __cplusplus
}
#endif

#endif 
