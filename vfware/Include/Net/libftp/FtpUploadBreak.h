/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: FtpUploadBreak.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef _FTP_UPLOAD_BREAK_H
#define _FTP_UPLOAD_BREAK_H
/********************************************************************
	created:	2008/03/18
	created:	18:3:2008   9:21
	filename: 	D:\P_2008.01.22_IPC-AX\Net\libftp\FtpUploadBreak.h
	file path:	D:\P_2008.01.22_IPC-AX\Net\libftp
	file base:	FtpUploadBreak
	file ext:	h
	author:		
	
	purpose:	ftp, 

	example:
	
		CFtpUploadBreakNew * tmp_upload= new CFtpUploadBreakNew("10.6.27.205", 21, "zyz", "123456");
		int ret = tmp_upload->FtpUploadFile("e:/zyz_tools/vc60.7z", "upload/test/aa.z");
		if ( FTP_OK == ret)
		{
			std::cout << "upload file success!" << std::endl;
		}
		delete tmp_upload;	
	
*********************************************************************/

#include "Net/libftp/IFtp.h"

class CFtpUploadBreakNew
{
public:
	CFtpUploadBreakNew(char * ServerIP, int ServerPort, char * username, char * password);
	~CFtpUploadBreakNew();

#define FTP_LOCAL_FILE_NOT_EXIST	-100
	/**
	*@description ftp
	*@param[in] local_file: 
	*@param[int] server_file: 
	*@reval FTP_OK: 
	*@reval FTP_ERROR: , 
	*@reval FTP_CONNECT_FAILED: 
	*@reval FTP_AUTH_FAILED: 
	*@reval FTP_LOCAL_FILE_NOT_EXIST: 
	*/
	int FtpUploadFile(const char * local_file, const char * server_file);
protected:
private:
	IFtp * m_ftp;
	char m_temp[4096];//
};

#endif