//
//  "$Id: dhfs.h 290 2008-12-17 10:21:46Z liwj $"
//
//  Copyright (c)1992-2007, RealVision Technology CO., LTD.
//  All Rights Reserved.
//
//	Description:	
//	Revisions:		Year-Month-Day  SVN-Author  Modification
//

#ifndef __WFS_H_
#define __WFS_H_

#include "System/Types.h"

#ifdef __cplusplus
extern "C" {
#endif

// 
typedef int DHFILE;

// 
enum FileSystemErrorCode
{
	FS_NO_ERROR		= 0,
	FS_OK			= FS_NO_ERROR,	///< 
	FS_NO_HANLE		= 1,		///< 
	FS_EOF			= 2,		///< 
	FS_READ_ERROR	= 3,		///< 
	FS_WRITE_ERROR	= 4,		///< 
	FS_NO_SPACE		= 5,		///< 
	FS_NO_EXIST_FILE = 6,		///< 
	FS_ERROR		= 7,		///< 
	FS_OVERLAY		= 8,		///< 
	FS_MUST_REINIT	= 9,		///< 
	FS_UD_NOT_VALID	= 10,		///< 
	FS_INVALID_HANDLE	= 11,	///< 
	FS_INVALID_FILENAME = 12,	///< 
	FS_ALREADY_EXISTS	= 13,	///< 
	FS_TIME_ERROR	= 14,		///< 
	FS_BAD_DISK		= 15,		///< 
	FS_NO_HDD		= 16,			//
};

enum
{
	FILE_READ_SINGLE = 1,		///< 
	ALL_CHANNELS	 = 255,
};

/// 
enum FileSystemDriverTypes
{
	DRIVER_TYPE_BASE	= 0,	///< 
	DRIVER_READ_WRITE	= 0,	///< 
	DRIVER_READ_ONLY	= 1,	///< 
	DRIVER_EVENTS		= 2,	///< 
	DRIVER_REDUNDANT	= 3,	///< 
	DRIVER_SNAPSHOT		= 4,	///< 
	DRIVER_BACKUP		= 5,			//
    DRIVER_GENERIC		= 6,			//
    DRIVER_RESERVE		= 7,			//
    DRIVER_TYPE_NR		= 8,			//
	DRIVER_UNUSED		= 0xff,	///< 
};

/// 
enum FileSystemFileTypes
{
	F_COMMON	= 0x00,		///< 
	F_ALERT		= 0x01,		///< 
	F_DYNAMIC	= 0x02,		///< 
	F_CARD		= 0x03,		///< 
	F_HAND		= 0x04,		///< 
	F_2SND		= 0x05,     ///< 
};
#ifndef __SMALL_FILE_TIME_DEFINED__
#define __SMALL_FILE_TIME_DEFINED__
//
typedef struct _DHTIME								
{
#ifdef __BIG_ENDIAN__
	uint year		:6;				//		2000-2063	
	uint month		:4;				//		1-12		
	uint day		:5;				//		1-31		
	uint hour		:5;				//		0-23		
	uint minute		:6;				//		0-59		
	uint second		:6;				//		0-59	
#else
	uint second		:6;				//		0-59		
	uint minute		:6;				//		0-59		
	uint hour		:5;				//		0-23		
	uint day		:5;				//		1-31		
	uint month		:4;				//		1-12		
	uint year		:6;				//		2000-2063	
#endif
}DHTIME,*pDHTIME;

#endif

//
typedef struct _DRIVER_INFO{
	uint	driver_type;		///< 
	uint	is_current;			///< 
	uint	section_count;		///< 
	DHTIME  start_time1;		///< 1
	DHTIME	end_time1;			///< 1
	uint	two_part;			///< 
	DHTIME	start_time2;		///< 2
	DHTIME	end_time2;			///< 2
	uint	total_space;		///< MB
	uint	remain_space;		///< MB
	uint	error_flag;			///< 
	uint	index;				///< 
}DRIVER_INFO,*pDRIVER_INFO;

//
typedef struct _DRIVER_SECTION{
	DHTIME start_time;			///< 
	DHTIME end_time;			///< 
}DRIVER_SECTION,*pDRIVER_SECTION;

//
typedef struct _SYS_USE_INFO
{
	uchar	drive_num;					///< 
	uchar	work_drive ;				///< 
	uchar   not_work_num;				///< 
	uchar   not_work_driver;			///< 
	uint	drive_space;				///< ,MB
	uint	remain_space ;				///< ,MB
	uint	drive_free_space;			///< ,MB

	DHTIME	start_time;					///< 
	DHTIME	end_time;					///< 
	uint	cur_work_free_space;		///< (),MB
	uint	cur_work_overlay_space;		///< (),MB
	uint  not_work_space;				///< ,MB
	uint  not_work_free_space;		///< ,MB
	uint  error_space;				///< ,MB
}SYS_USE_INFO,*pSYS_USE_INFO;

///< ,
typedef struct _FILE_INFO
{
	uchar		channel;				///< 
	uchar		alarm;					///< 
	uchar		rev;					///< 
	uchar		video_audio;			///< 
	uchar		image;					///< 
	uchar		hint;					///< 
	DHTIME		start_time ;			///< 
	DHTIME		end_time ;				///< 
	uint		file_length ;			///< KB
	uint		disk_no;				///< 
	uint		disk_part;				///< 
	uint		first_clus_no ;			///< 
	uint		ud_no;					///< 
	char		base_name[24];			///< 
	char		ext_name[4];			///< 
	uint		checked;				///< 
}FILE_INFO,*pFILE_INFO;

//
typedef struct _USER_DATA{
	union{
		uchar b_ud[8];
		ushort w_ud[4];
		uint dw_ud[2];
	}ud8;
	uchar b8;
	uchar b9;
	uchar channel;
	uchar flag;  //loop num
}USER_DATA,*pUSER_DATA;

typedef struct _DISK_ERROR_INFO64
{
	uint readmask;		///< 
	uint writemask;	///< 
	uint64 offset[32];	///< 
	uint removemask;	///<  
}DISK_ERROR_INFO64, *pDISK_ERROR_INFO64;

typedef struct _DRIVER_MT_HOOK		///< 
{
	void (*wakup)(uint disk_no);	///< 
	void (*lock)();					///< 
	void (*unlock)();				///< 
	int (*recover_hook)(uchar *, uint *, int);
}DRIVER_MT_HOOK;

//#ifdef WIN32

//
void clear_time(DHTIME *ptime);
uint iszero_time(DHTIME t);
int compare_time(DHTIME t1,DHTIME t2);
uint is_leap_year(int year);
int time_to_day(DHTIME t);
int time_to_second(DHTIME t);
DHTIME second_to_time(int second);
int changeto_second(DHTIME end_time, DHTIME start_time);
int compare_in_time(DHTIME t,DHTIME t1,DHTIME t2);
void display_time(DHTIME t);
DHTIME add_time(DHTIME time, int second);
//#endif//WIN32

/// 
int wfs_file_sys_init(uint *pwork_num, DHTIME *shutdown_time);
uint wfs_get_fs_info(pSYS_USE_INFO pinfo);
uint wfs_disk_full(uint driver_type);
uint wfs_file_set_max_len(uint second);
uint wfs_file_set_hold_time(int second);//
void wfs_array_driver(); // 

/// 
uint wfs_format_disk(uint disk_no);
uint wfs_format_driver(uint disk_no, uint part, uint sec_per_clus);

//
uint wfs_get_driver_type(uint disk_no,uint part,uint *pdriver_type);
uint wfs_set_driver_type(uint disk_no,uint part,uint driver_type);
uint wfs_get_driver_info(uint disk_no,uint part,DRIVER_INFO *pdriver_info);
uint wfs_get_driver_section(uint disk_no,uint part, uint index, DRIVER_SECTION *pdriver_section);
void wfs_wakeup_curr_driver();
void wfs_wakeup_driver(uint disk_no);
void wfs_set_driver_standy(uint disk_no, int minutes);
uint wfs_scan_disk64(DISK_ERROR_INFO64 *pError);
void wfs_set_driver_mt_hook(DRIVER_MT_HOOK *hook);
void wfs_set_driver_standy_multi(int minutes);
uint wfs_parole_driver(uint disk_no,uint part);

//
uint wfs_file_open(DHFILE* p_handle,uchar read_mode,uint sys_use);
uint wfs_file_sync(DHFILE handle,uchar channel,DHFILE handle1);
uint wfs_file_create(uchar channel,uchar video,uchar alarm,uchar image, DHTIME time, uint redu, uint driver_type, DHFILE *p_handle);
uint wfs_file_read(DHFILE handle,uchar *pbuf,uint sec_num);
uint wfs_file_write(DHFILE handle,uchar *pbuf, uint sec_num);
uint wfs_file_close(DHFILE handle);
uint wfs_file_break(DHFILE handle);

//
uint wfs_file_list(uchar channel,DHTIME start_time,DHTIME end_time,uint *pmax_ret_num,pFILE_INFO pfile_info,uchar type, uchar hint, uint driver_type);
uint wfs_file_goto_prev(DHFILE handle, uint loop, uchar type, uint driver_type);
uint wfs_file_goto_next(DHFILE handle, uint loop, uchar type, uint driver_type);
uint wfs_file_goto_chan_last(DHFILE handle, uchar channel, uchar type, uint driver_type);
uint wfs_file_goto(DHFILE handle,uchar channel,DHTIME time, uchar type, uint driver_type);
uint wfs_file_goto_list(DHFILE handle,pFILE_INFO pfile_list);
uint wfs_file_goto_clus(DHFILE handle,uint disk, uint part, uint clus);
uint wfs_file_moveto_len(DHFILE handle,uint len);
uint wfs_file_moveto_time(DHFILE handle,DHTIME time);
uint wfs_file_move_second(DHFILE handle,uint bback,uint second);
uint wfs_file_move_size(DHFILE handle,uint bback,uint sector);

//
uint wfs_get_file_info(DHFILE handle,uchar *channel,uchar *alarm, uchar *image_quality,uchar *video_audio);
uint wfs_get_file_info2(DHFILE handle,DHTIME * pstart_time,DHTIME * pend_time,uint64 *plen);
uint wfs_get_cur_time(DHFILE handle,DHTIME *pstart_time,uint *ms,uint *curr_offset);
uint wfs_get_clus_size(DHFILE handle,uint *clus_size);
uint wfs_get_file_pos(DHFILE handle,uint *pposition);

// 
int wfs_console(int argc, char * argv[]);

//
int wfs_file_sys_check();

#ifdef __cplusplus
}
#endif

#endif //__WFS_H_

