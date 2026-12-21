/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: ReadFile.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __READFILE_H__
#define __READFILE_H__

#include "System/DHFile.h"
#include "Functions/Record.h"


#define DISK_SEARCH_NUM  128

//Add by kyle xu in 20160129
enum playback_speed_t 
{
	LPLAY_SPEED_SLOW4 = 16,		///< 4
	LPLAY_SPEED_SLOW3 = 8,		///< 3
	LPLAY_SPEED_SLOW2 = 4,		///< 2
	LPLAY_SPEED_SLOW1 = 2,		///< 1
	LPLAY_SPEED_NORMAL =1,		///< 
	LPLAY_SPEED_FAST1 = 2,		///< 1
	LPLAY_SPEED_FAST2 = 4,		///< 2
	LPLAY_SPEED_FAST3 = 8,		///< 3
	LPLAY_SPEED_FAST4 = 16		///< 4
};

typedef struct DiskFileInfo 
{
	FILE_INFO	m_File;
	char        m_name[64];   //
}DISK_FILEINFO;

typedef struct DiskFileBuf 
{
	unsigned char	FileBuf[64*1024];   //(p)
	unsigned int    nUsedBufSize;       //buf
	unsigned int    nCountBufSize;      //buf
	int             nUsedFrame;         //
	int             nCountFrame;        //
	int             nFrameSize[32];     //32p
	int             nFrameType[32];     //32
}DISK_FILEBUF;

//   
class CReadFile : public CObject
{
public:
	PATTERN_SINGLETON_DECLARE(CReadFile);
	CReadFile();
	~CReadFile();

	int  DiskSearch(uint chanmask, SYSTEM_TIME* start_time, SYSTEM_TIME* end_time, uint type, uint *num, DISK_FILEINFO *pinfo);
	int  DiskOpenFile(char	*pFileName,int *nIndex);
	void DiskCloseFile();
	
	int DiskGetFrameData(uchar* data, uint *plength, uint *pFrameType, uint *pFrameIndex, uint *pTimestamp);

	//Add by kyle xu in 20160129
	void  RecordMargin(int iMarginChanged);
	int  DiskGetKeyFrameData(uchar* data, uint *plength, uint *pFrameType, uint *pFrameIndex,  uint *pTimestamp, int value);

	DISK_FILEINFO	    m_FileList[DISK_SEARCH_NUM];	      
	unsigned int          m_FileCount;             //

	int SetFileList(DISK_FILEINFO *filelist);

private:
	int DiskReadData(uchar* data, uint length);
	int FindByName(char*  recordname);    //
	
private:
	SYSTEM_TIME			m_FileStartTime;    //Add by kyle xu in 20160129
	int 				m_FileTotalTime;	 //
	
	CDHFile *           pm_DiskFile;              
	//DISK_FILEINFO	    m_FileList[DISK_SEARCH_NUM];	      
	//unsigned int        m_FileCount;             //          
	uint                m_FrameIndex;            //index
	DISK_FILEBUF        m_CacheBuf;              //
	uint                m_Timestamp;             //  ms
	uint                m_Frametime;             //  ms  //Add by kyle xu in 20160129
};

#define g_ReadFile (*CReadFile::instance())

#endif// __READFILE_H__

