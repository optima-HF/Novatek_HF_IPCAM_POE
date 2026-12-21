/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: FtpDownBreak.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

/********************************************************************
	created:	2008/02/20
	created:	20:2:2008   11:53
	filename: 	Net\libftp\FtpDownBreak.h
	file path:	Net\libftp
	file base:	FtpDownBreak
	file ext:	h
	author:		
	
	purpose:	ftp 
*********************************************************************/
#ifndef _FTP_DOWN_BREAK_H_
#define _FTP_DOWN_BREAK_H_

/************************************************************************/
/* CFtpDownloadBreak                                                    */
/************************************************************************/

#include "System/File.h"
#include "Net/libftp/IFtp.h"

/***/
class CSplitePath
{
public:
	CSplitePath();
	~CSplitePath(){};
	void SetSplitSymbol(const int tmp_ch);
	void DoSplit(const char * szPath );
	char * GetDir();
	char * GetName();
protected:
private:
	char m_dir[256];
	char m_name[256];
	int m_split_symbol;
	bool dir_split;	/***/
	bool name_split;/***/
};

class CFtpDownloadBreak
{

//#define FDB_DEBUG	1 

public:
	CFtpDownloadBreak(char * ServerIP, int ServerPort, char * username, char * password);
	~CFtpDownloadBreak();

	/**
	*
	*@param[in] local_file: 
	*@param[in] server_file: 
	*@return 0--
	*/
	int FtpDownFile(const char * local_file, const char * server_file);
protected:
private:
	IFtp * m_ftp_download;
	char m_temp[4096];//
};

#endif
