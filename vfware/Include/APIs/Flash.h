/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Flash.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __PAL_FLASH_H__
#define __PAL_FLASH_H__

#ifdef __cplusplus
extern "C" {
#endif

/// \defgroup FLASH API
/// Flash
///	\n 
/// \code
///    ===========================
///                |
///            FlashInit
///                |
///           FlashGetSectorSize
///                |-------------+
///            FlashRead         |
///            FlashErase        |
///            FlashWrite        |
///                |-------------+
///           FlashGetSectorSize
///                |
///    ===========================
/// \endcode
/// @{

/// \defgroup FlashAPI API Flash
/// FlashAPIlualuaflash
///	
/// \note FlashGetSectorSizeFlashGetClientArea
/// @{

/// Flash
/// \return 0 
/// \return < 0
int FlashInit(void);

/// Flash
/// 
/// \param [out] buf 
/// \param [in] addr 
/// \param [in] cnt 
/// \retval 0  
/// \retval <0  
int	FlashRead(unsigned char *buf, unsigned long addr, unsigned long cnt);

/// Flash
/// \param [in] addr 
/// \return 0 
/// \return -1 
int	 FlashErase(unsigned long addr);

/// Flash
/// 
/// \param [out] buf 
/// \param [in] addr 
/// \param [in] cnt 
/// \retval 0  
/// \retval <0  
int	FlashWrite(unsigned char *buf, unsigned long addr, unsigned long cnt);

/// Flash
/// 
/// \param [out] size 
/// \retval 0  
/// \retval <0  
int FlashGetSectorSize(unsigned long *size);

/// Flash
/// \return 0 
/// \return < 0 
int FlashDestroy(void);

/// @} end of group

#ifdef __cplusplus
}
#endif

#endif //__FLASH_API_H__

