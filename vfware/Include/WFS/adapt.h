/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: adapt.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __FS_ADAPT_H_
#define __FS_ADAPT_H_

#include <stdio.h>
#include <time.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifndef FILE_INFO_DEFINED
/// \struct FileInfo
/// \brief 
typedef struct _FileInfo
{
	char	name[108];		///< ()
	uint	attrib;			///< 
	uint64	time_create;	///< 
	uint64	time_access;	///< 
	uint64	time_write;		///< 
	uint64	size;			///< 
}FileInfo;
#define FILE_INFO_DEFINED
#endif

/// 
typedef struct _PARTITION_INFO
{
	uint64 start_sector;		///< 
	uint64 total_sector;		///< 
}PARTITION_INFO;

/// 
typedef struct DHFS_INIT_INFO		//
{
	void (*wakup)(uint disk_no);	//
	void (*lock)();					//
	void (*unlock)();				//
	int (*recover)(uchar *, uint *, int); // 
}DHFS_INIT_INFO;

/// ,
/// \param [in] info 
/// \retval < 0 
/// \retval 0 
int wfs_fs_init(DHFS_INIT_INFO* info);

/// 
/// \param [in] disk_no 
/// \param [in] part 
/// \retval < 0 
/// \retval 0 
int wfs_fs_mount(uint disk_no, uint part);

/// 
/// \param [in] disk_no 
/// \param [in] part 
/// \retval < 0 
/// \retval 0 
int wfs_fs_umount(uint disk_no, uint part);

/// 
/// \param [in] disk_no 
/// \param [out] info 
/// \param [in/out] 4
/// \retval < 0 
/// \retval 0 
int wfs_read_partitions(uint disk_no,PARTITION_INFO* info, uint num);

/// 
/// \param [in] disk_no 
/// \param [in] info 
/// \param [in] num 
/// \retval 0 
/// \retval < 0 
int wfs_write_partitions(uint disk_no,PARTITION_INFO* info, uint num);

/// dh_use_adapt(1) 
void wfs_use_adapt(int enable);

/// 
/// \param [in] argc 
/// \param [in] argv 
/// \retval 0 
/// \retval !0 
//int dh_console(int argc, char * argv[]);

/// 0
/// \param [in] filename 
/// \param [in] mode rb  wb 
/// \retval 0  
/// \retval !0  
FILE* wfs_fopen(const char *filename, const char *mode);

/// 
/// \param [in] fp 
/// \retval < 0 
/// \retval 0 
int wfs_fclose(FILE *fp);

/// ,512
/// \param [out] data 
/// \param [in] size ().
/// \param [in] count 
/// \param [in] fp 
/// \retval >0  
/// \retval <=0 
size_t wfs_fread(void *data, size_t size, size_t count, FILE *fp);

///  512
/// \param [out] data 
/// \param [in] size ().
/// \param [in] count 
/// \param [in] fp 
/// \retval >0  
/// \retval <=0 
size_t wfs_fwrite(const void *data, size_t size, size_t count, FILE *fp);

/// 
/// \param [in] fp 
/// \retval < 0 
/// \retval 0 
int wfs_fflush(FILE *fp);

/// 
/// \param [in] fp 
/// \param [in] off 
/// \param [in] from ,<stdio.h>
///				SEEK_CUR SEEK_ENDSEEK_SET
/// \retval -1 
/// \return  0 
int wfs_fseek(FILE *fp, long off, int from);

/// 
/// \param [in] 
/// \retval >= 0 
/// \retval < 0 
long wfs_ftell(FILE *fp);

/// 
/// \param [out] data 
/// \param [in] size ()
/// \param [in] fp 
/// \retval 0  
/// \retval !0  
char * wfs_fgets(char *data, int len, FILE *fp);

/// 
/// \param [in] s 
/// \retval > 0 
/// \retval <=0  
int wfs_fputs(const char *data, FILE * );

/// 
/// \param oldName 
/// \param oldName 
/// \retval 0 
/// \retval !0 
int wfs_rename(const char *oldname, const char *newname);

/// 
/// \param fileName 
/// \retval < 0  ()
/// \retval 0 
int wfs_remove(const char *path);

/// 
/// \param [in] filename 
/// \param [in] fileinfo 
/// \retval < 0 
/// \retval > 0 (wfs_findnext())
long wfs_findfirst(const char *filename, FileInfo *fileinfo);

/// 
/// \param [in] dh_findfirst()
/// \param [in] fileinfo 
/// \retval < 0 
/// \retval 0 
int wfs_findnext(long handle, FileInfo *fileinfo);

/// 
/// \retval < 0 
/// \retval 0 
int wfs_findclose(long);

/// 
/// \param [in] 
/// \retval < 0 ()
/// \retval 0 
int wfs_mkdir(const char *dirname);

/// 
/// \param [in] dirname 
/// \retval < 0 ()
/// \retval 0 
int wfs_rmdir(const char *dirname);

/// 
/// \param [in] path 
/// \param [out] userFreeBytes 
/// \param [out] totalBytes 
/// \param [out] totalFreeBytes 
///        userFreeBytestotalFreeBytes
int wfs_statfs(const char *path, uint64* userFreeBytes, uint64* totalBytes, uint64* totalFreeBytes);

#ifdef __cplusplus
}
#endif

#endif //__FS_ADAPT_H_

