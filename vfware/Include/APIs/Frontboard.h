/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Frontboard.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __PAL_FRONTBOARD_H__
#define __PAL_FRONTBOARD_H__

#ifdef __cplusplus
extern "C" {
#endif

/// \defgroup FrontboardAPI API Frontboard
/// API
/// USB104
/// \n :
/// \code
///    =========================================
///                   |                         
///              FrontboardCreate                  
///         +---------|      
///         |    FrontboardRead    
///         |    FrontboardWrite   
///         +---------|      	
///             FrontboardDestory                  
///                   |                         
///    =========================================
/// \endcode
/// @{


/// 
/// 
/// \param 
/// \retval <0 
/// \retval 0 
int FrontboardCreate(void);


/// 
/// 
/// \param 
/// \retval <0 
/// \retval 0 
int FrontboardDestory(void);


/// 
/// 
/// \param [out] pData 
/// \param [in] nBytes 
/// \return>0  
/// \retval <=0 
int FrontboardRead(void* pData, unsigned int nBytes);


/// 
/// 
/// \param [in] pData 
/// \param [in] nBytes 
/// \return>0  
/// \retval <=0  
int FrontboardWrite(void* pData, unsigned int nBytes);

/// @} end of group

#ifdef __cplusplus
}
#endif

#endif 
