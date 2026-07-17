//
//  "$Id$"
//
//  Copyright (c)1992-2007, Shanghai VisionDigi Technology CO.LTD.
//  All Rights Reserved.
//
//	Description:	
//	Revisions:		Year-Month-Day  SVN-Author  Modification
//

#ifndef __INTER_UPGRADER_H__
#define __INTER_UPGRADER_H__

#include "System/Object.h"
#include "MultiTask/Timer.h"
#include "Configs/ConfigBase.h"
#include "Functions/Upgrader.h"

#if defined(TUTK)  //||  defined(EDMPCLOUD) 
#include "mbedtls/rsa.h"
#include "mbedtls/pk.h"
#include "mbedtls/error.h"
#include "mbedtls/ctr_drbg.h"
#include "mbedtls/entropy.h"
#endif



#define PATH_UPGRADE_DIR_APP    "/var/upgrade" 
#ifdef ONVIFNEW
#include "Intervideo/Onvif/Onvif_Server_Api.h"
#endif

#ifdef FUNCTION_SUPPORT_98_UPGRADE
#include "AuxLibs/Zlib/zzip.h"

///////////////////////////////////////////////////////////////////////////////
////////////////// plugin of zzip for memory block vector access

struct MemBlock
{
	uchar *base;
	uint size;
	uint offset;
	MemBlock* next;
};


struct MemBlockVecFd
{
	struct MemBlock* start;
	struct MemBlock* current;
	zzip_off_t pos;
	zzip_off_t size;
};
const zzip_plugin_io* get_mbv_io();

#ifndef _DEF_FUNCTION_SUPPORT_97XX

#if (defined(VN_IPC)&&defined(INTER_UPGRADER))  // VC2700
const ulong BUFSIZE = (10*1024*1024);
#elif defined(INTER_UPGRADER)
const ulong BUFSIZE = (16*1024*1024);
#else
const ulong BUFSIZE = (32*1024*1024);	//98
#endif
#elif (defined(VN_IPC)&&defined(__INTERVIDEO_))  // VC2
const ulong BUFSIZE = (10*1024*1024);	
#else
const ulong BUFSIZE = (16*1024*1024);	//97
#endif//_DEF_FUNCTION_SUPPORT_97XX

#else//FUNCTION_SUPPORT_98_UPGRADE

#if (defined(VN_IPC)&&defined(__INTERVIDEO_))
const ulong BUFSIZE = (10*1024*1024);
#else
const ulong BUFSIZE = (16*1024*1024);
#endif

#endif//FUNCTION_SUPPORT_98_UPGRADE


#define MAX_MTD_NAME	32
#define MAX_MTD_TABLE	16
#define MD5_LEN			32

typedef struct
{
	char chCorp[16];
	char chDevice[20];
	char chVersion[24];
	unsigned int uiCurTime; 
	char chFilePath[100];
	char chMd5[33];
	char chHwVersion[23];
	char chRestore;
	char upgradeMode;
	char signVery[512];
	char chReserved[34];
}T_TarHeader;//size=228

typedef struct
{
	int num;
	unsigned long addr;
	unsigned long size;
	unsigned long erasesize;
	char name[MAX_MTD_NAME];
} T_MtdInfo;

typedef struct
{
	unsigned long addr;
	unsigned long size;
} T_FsStruct;


typedef struct _msg
{
	int cmd;
	int isHead;
	char filename[32];
	int fileLen;
}UpgraderMsg;


class CUpgrader
{
public:
	enum
	{
		MALLOC_UPGRADER_BUF_SIZE = BUFSIZE,	
	};

public:	
	PATTERN_SINGLETON_DECLARE(CUpgrader);
		
	bool prepare();

	bool appendData(const uchar* data, uint len, uint buf_len = 0);

	bool setFile(const char* filename,int fileLen);

	bool cancel();

	bool execute();
	
	bool getState();
	bool CheckUpgradeHeade(char *upgradeBuf,int &HeadLen);
	bool CheckUpgradeSpace(const int nFileLen);
	bool CheckFileMd5Valid();
	int UpgradeByDaemon(int bHead = 0);

private:
	CUpgrader();
	~CUpgrader();
	void StopAllfun();

private:
	bool burnPartition();
	int BurnPartition();
	int WriteFlashData(const char *fileName, unsigned long addr, unsigned long size);
	int GetPartSize(const char *pchPart, unsigned int *piPartTotalsz, unsigned int *piPartLastsz);
	void upgrade(uint param);

	void notify();

	void cleanup();

	static int UpdateProgress(int iProgress);	

	void onProgress(uint param);

#ifdef FUNCTION_SUPPORT_98_UPGRADE
	int getZipFileDir();

	bool getUpgradeType(uchar *pUpgradeBuf);

	bool burnZipFile(const char* filename, const char* mtdname, ulong start, ulong erasesize);
	
	bool burnBinFile();

	bool burnExtZipFile(const char* command, const char* filename, const char* dir, ulong erasesize);
#endif

private:
	CTimer				m_starter;
	CConfigTable		m_info;
	CMutex				m_mutex;
	
	uchar*				m_pUpgradeBuf;	
	uint				m_totalSize;	
	std::string			m_filename;		
	static int			m_iProgress;	
	CTimer				m_ProTimer;		

	char m_acmd5[MD5_LEN+1];
#ifdef FUNCTION_SUPPORT_98_UPGRADE
	ZZIP_DIR 			*m_pzipFileDir	;
	bool				m_isZipUpgrade;	
	uint				m_doneSize;		
	bool				m_bNeedreboot;
#endif
};

int verify_sign(unsigned char* hashData,int hashLen,unsigned char *signData,int signDataLen);

#endif // __INTER_UPGRADER_H__

