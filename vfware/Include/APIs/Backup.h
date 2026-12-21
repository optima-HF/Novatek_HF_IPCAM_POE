/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Backup.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __PAL_BACKUP_H__
#define __PAL_BACKUP_H__

#ifdef __cplusplus
extern "C" {
#endif

#ifdef WIN32
	typedef unsigned __int64		_uint64;
#else
	typedef long long				_uint64;
#endif

/// \defgroup BackupAPI API Backup
/// 
///	\n :
/// \code
///    ===========================
///                |
///         BackupGetDevices
///                |
///            BackupFormat
///                |
///            BackupStart
///                |
///                |------------+
///           BackupFileOpen    |
///                |            | 
///           BackupFileStuff   |
///                |            |
///           BackupFileClose   | 
///                |            |
///                |------------+
///            BackupStop
///                |
///    ===========================
/// \endcode
/// @{

/// 
typedef enum BDEV_TYTE
{
	BT_WFS,			///< 
	BT_DISK,			///< 
	BT_CDRW				///< 
} BDEV_TYPE;

/// 
typedef enum BDEV_BUS
{
	BB_USB,				///< USB
	BB_1394,			///< 1394
	BB_IDE,				///< IDE
	BB_SATA,
	BB_MMC
} BDEV_BUS;

typedef enum BDEV_FILE
{
	BF_FAT32,
	BF_NTFS,
} BDEV_FILE;

/// 
typedef struct BACKUP_DEVICE
{
	struct BACKUP_DEVICE		*prev;	///< 
	struct BACKUP_DEVICE		*next;	///< 
	char		name[32];		///< 
	int			type;			///< BDEV_TYTE
	int			bus;			///< BDEV_BUS
	unsigned int	capability;	///< Kilo-Bytes
	unsigned int	remain;		///< Kilo-Bytes
	char		directory[124];	///<  
	int			filesystem;		///< ()BDEV_FILE
	int			flag;			///< 1
	void		*priv;			///< 
} BACKUP_DEVICE;

/// 
typedef struct BACKUP_FILE
{
	char				name[128];	///< 	
	_uint64				length;		///< Kilo-Bytes 2006-01-05 
} BACKUP_FILE;

/// 
enum backup_ret_t 
{
	BACKUP_RET_OK,					///< 
	BACKUP_RET_DEVERR,				///< 
	BACKUP_RET_OVER					///< 
};

/// 
/// 
/// \param [out] pDevList BACKUP_DEVICE
/// \param [in,out]  iMax 
///        
/// \retval 0  
/// \retval <0  
int BackupGetDevices(BACKUP_DEVICE *pDevList, int *iMax);


/// 
/// 
/// \param [in] pDev 
/// \param [in] pFileList BACKUP_FILE
/// \param [in] dwCount 
/// \retval 0  
/// \retval <0  
int BackupStart(BACKUP_DEVICE * pDev, BACKUP_FILE *pFileList, unsigned int dwCount);


/// 
/// 
/// \param [in] pDev 
/// \param [in] iEjectFlag 10
/// \retval 0  
/// \retval <0  
int BackupStop(BACKUP_DEVICE * pDev, int iEjectFlag);


/// 
/// 
/// \param [in] pDev  
/// \retval 0  
/// \retval <0  
int BackupFormat(BACKUP_DEVICE * pDev);


/// 
/// 
/// \param [in] pDev 
/// \param [out] pLength Kilo-Bytes
/// \retval 0  
/// \retval <0  
int BackupGetRemainSpace(BACKUP_DEVICE * pDev, unsigned int *pLength);


/// 
/// 
/// \param [in] pDev 
/// \param [in] pFile 
/// \retval 0  
/// \retval <0  
int BackupFileOpen(BACKUP_DEVICE * pDev, BACKUP_FILE * pFile);


/// iFile
/// 
/// \param [in] pDev 
/// \param [in] pBuffer 
/// \param [in] dwLength 
/// \retval 0  
/// \retval -1 
int BackupFileStuff(BACKUP_DEVICE * pDev, unsigned char * pBuffer, unsigned int dwLength);


/// 
/// 
/// \param [in] pDev 
/// \retval 0  
/// \retval <0  
int BackupFileClose(BACKUP_DEVICE * pDev);


/// @} end of group

#ifdef __cplusplus
}
#endif

#endif 
