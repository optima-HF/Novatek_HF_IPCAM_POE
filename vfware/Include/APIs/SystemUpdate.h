/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: SystemUpdate.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __UPDATE_34254235423625415425432_H
#define __UPDATE_34254235423625415425432_H

#ifdef __cplusplus
extern "C" {
#endif

#ifndef IN
#define VD_IN const
#endif

#ifndef OUT
#define VD_OUT
#endif

#ifdef WIN32
#define VD_IN const
#define VD_OUT
#endif


/*
 * callback for process preview
 * process: from 1 to 100
 */
typedef int (*update_cb)(int process);

/*
 * check buffer, return value:
 * 0 on success
 * -1: buffer is invalid
 * -2: magic is invalid
 * -3: version is invalid
 * -4: crc is invalid
 */
int update_checkbuffer(VD_IN char *buffer, int size);

/*
 * update, return value:
 * 0 on success
 * -1: buffer is invalid
 * -2: magic is invalid
 * -3: 
 * -4: all version is the same
 * -5: too old version
 * -6: no need update
 * -7: param err
 * -8: out of memory
 */
int update_buffer2device(VD_IN char *buffer, int size, update_cb cb, VD_IN int force_update);

int update_cmpversion(VD_IN char *buffer, VD_OUT char *file_version, VD_OUT char *flash_version);



///  2010-06-02
/// ===================================================
typedef struct RawFlashCaps
{
	int type;			///< Flash0-NAND1-NOR
	int totalSize;		///< 
	int sectorSize;		///< 
	int reserved[29];	///< 
}RawFlashCaps;

/// mtd*,bin
int UpdategetMtdCount();

/// flash
/// \return 0 -1
int UpdategetCaps(int mtdCnt, RawFlashCaps* caps);

/// 
/// \praram mtdname
/// \return 0  < 0
int UpdateRead(const char *mtdname, char *buf, ulong addr, int len);

/// 
/// \praram mtdname
/// \return 0  < 0
int UpdateWrite(const char *mtdname, char*buf, ulong addr, int len);

/// 
/// \praram mtdname
/// \return 0  < 0
int UpdateErase(const char *mtdname, ulong addr, int len);

#ifdef __cplusplus
}
#endif
#endif

