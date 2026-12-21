/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Memory.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __PAL_MEMORY_H__
#define __PAL_MEMORY_H__

#ifdef __cplusplus
extern "C" {
#endif

/// \defgroup MemoryAPI API Memory
/// API
///	/ 
///	\n :
/// \code
///    ===========================
///                |
///           MemoryAlloc
///   +------------|            
///   |     MemorySetLength 
///   |      MemoryAddRef  
///   |      MemoryRelease  
///   +------------|             
///    ===========================
/// \endcode
/// @{

typedef struct MEMORY_BLOCK
{
	/// 
	void *		handle;

	/// 
	unsigned char*		ptr;

	/// 32
	unsigned char*		header;

	/// 
	unsigned int		length;	

	/// 2nKbytesn1Kbytes
	/// 
	unsigned int		size;

	/// 
	struct MEMORY_BLOCK *next;

	/// 
	struct MEMORY_BLOCK *prev;

	/// 1
	unsigned int		flag1;

	/// 2
	unsigned int		flag2;
}MEMORY_BLOCK;


/// 
/// 
/// \param [out] pBlock MEMORY_BLOCK
/// \param [in] dwBytes .
/// \retval 0  
/// \retval <0  
int MemoryAlloc(MEMORY_BLOCK * pBlock, unsigned int dwBytes);


/// 
/// 
/// \param [in] hMemory  
/// \param [in] dwBytes 
/// \retval 0  
/// \retval <0  
int MemorySetLength(void *hMemory, unsigned int dwBytes);


/// 
/// 
/// \param [in] hMemory 
/// \retval 0  
/// \retval <0  
int MemoryAddRef(void *hMemory);


/// 1MemoryAddRef
/// 
/// 
/// \param [in] hMemory 
/// \retval 0  
/// \retval <0  
int MemoryRelease(void * hMemory);

/// PKT_OWN_*
void MemorySetOwner(void * hMemory, int owner);

/// Packet 1  = 1KB Packet usage 
unsigned int MemoryGetUsedKB(void);

/// Packet 1  = 1KB
unsigned int MemoryGetFreeKB(void);


/// malloc
/// 
/// \param [in] nSize .
/// \retval 0  
/// \retval !0 
void *ExtraMemoryAlloc(int nSize);


/// free
/// 
/// \param [in] pBuf .
/// \return
void ExtraMemoryFree(void *pBuf);

//bspISP
void CameraSetConfigParam(int state);

/// Allocate contiguous memory from HDAL media pool (nvtmpp).
/// Falls back is caller's responsibility; returns 0 on success.
int HdalUserMemAlloc(const char *name, unsigned int size, void **virt_addr, unsigned long *phy_addr);

/// Free memory allocated by HdalUserMemAlloc.
int HdalUserMemFree(unsigned long phy_addr, void *virt_addr);

/// @}

#ifdef __cplusplus
}
#endif

#endif 
