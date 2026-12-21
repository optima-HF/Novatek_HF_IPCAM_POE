/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Ide.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __PAL_IDE_H__
#define __PAL_IDE_H__

#ifdef __cplusplus
extern "C" {
#endif

#ifdef WIN32
	typedef unsigned __int64		_uint64;
#else
	typedef long long				_uint64;
#endif

/// \defgroup IDEAPI API IDE
/// API IDE
///	SD Card
///	\n 
/// \code
///    ===========================
///                |
///            ide_init
///                |
///           *ide_getinfo
///                |------------+
///            ide_read         |
///            ide_write        |
///            ide_wakeup       |
///         ide_setstandby      |
///      ide_setstandby_multi   |
///                |------------+
///    ===========================
/// \endcode
/// \note ide_readide_writeIPOide_read_dmaide_write_dmaDMA
/// \nIPODMA
/// @{

#define IDE_SECTOR_SIZE 512

/// IDE
typedef struct IDE_INFO64
{
	/// ,ide_msk1
	/// ide_bad1. , : 1
	/// IDE01
	/// 1
	int		ide_num;

	///< IDEIDE
	int		ide_port;

	/// IDEIDE
	/// bit0IDE0bit1IDE0
	/// bit2IDE1bit3IDE1
	unsigned int	ide_msk;
	
	/// IDEIDE
	/// ide_msk
	unsigned int	ide_bad;
	
	/// IDE_SECTOR_SIZE
	/// 32
	_uint64			ide_cap[32];
} IDE_INFO64, *pIDE_INFO64;


/// IDE
/// 
/// \param 
/// \retval 0  
/// \retval <0  
int ide_init(void);


/// IDE
/// 
/// \param [out] info IDE_INFO
/// \return>=0  
/// \retval <0  
int ide_getinfo64(IDE_INFO64 *info);


/// PIO, ide_bad, 
/// ide_num
/// 
/// \param [in] dev 
/// \param [in] sectors 
/// \param [in] offs 
/// \param [out] pdat 
/// \retval 0  
/// \retval <0  
int ide_read64(unsigned short dev, unsigned short sectors, _uint64 offs, void * pdat);


/// PIO
/// 
/// \param [in] dev 
/// \param [in] sectors 
/// \param [in] offs 
/// \param [in] pdat 
/// \retval 0  
/// \retval <0  
int ide_write64(unsigned short dev, unsigned short sectors, _uint64 offs, void * pdat);


/// 
/// 
/// 
/// \param [in] ide_no 
/// \retval 0  
/// \retval <0  
int ide_wakeup(unsigned short ide_no);


/// 
/// 
/// \param [in] ide_no 
/// \param [in] minutes  
/// \retval 0  
/// \retval <0  
int ide_setstandby(unsigned short ide_no,int minutes);


/// 
/// 
/// \param [in] ide_mask IDE_INFO
/// \param [in] minutes  
/// \retval 0  
/// \retval <0  
/// \see IDE_INFO
int ide_setstandby_multi(unsigned long ide_mask, int minutes);


/// 
/// \param [in] hotplug ,diskno
///					remove 10
/// \retval 0	
/// \retval < 0 
int ide_hotplug_proc(void (*hotplug)(unsigned int diskno, int remove));

/// @} end of group

#ifdef __cplusplus
}
#endif

#endif 
