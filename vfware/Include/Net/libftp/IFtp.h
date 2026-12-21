/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: IFtp.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

/********************************************************************
	created:	2008/01/11
	created:	11:1:2008   10:24
	filename: 	evolution\Net\libftp\IFtp.h
	file path:	evolution\Net\libftp
	file base:	IFtp
	file ext:	h
	author:		
	
	purpose:	ftp
*********************************************************************/
#ifndef _IFTP_H
#define _IFTP_H

#include "System/Object.h"

/****/
#define FTP_SEND_NOT_OVER	1	//
#define FTP_OK	0
#define FTP_ERROR -1
#define FTP_CONNECT_FAILED -2
#define FTP_AUTH_FAILED	-3
#define FTP_RECV_TIMEOUT	-4
#define FTP_SEND_TIMEOUT	-5
#define FTP_STR_NULL		-6

class IFtp
{
public:
	IFtp(){}
	virtual ~IFtp(){}
	//************************************
	// Method:    FtpLogin
	// FullName:  IFtp::FtpLogin
	// Access:    virtual public 
	// Returns:   int
	//				FTP_OK --
	//				FTP_ERROR --
	//				FTP_CONNECT_FAILED --
	//				FTP_AUTH_FAILED	--
	// Qualifier: /*= 0 ftp
	//************************************
	virtual int FtpLogin() = 0;
	//************************************
	// Method:    FtpQuit
	// FullName:  IFtp::FtpQuit
	// Access:    virtual public 
	// Returns:   int
	//				FTP_OK --
	//				FTP_ERROR --
	// Qualifier: /*= 0 ftp
	//************************************
	virtual int FtpQuit() = 0;
	
	//************************************
	// Method:    FtpSendFileStart
	// FullName:  IFtp::FtpSendFileStart
	// Access:    virtual public 
	// param:	  filename: 
	//			  cover: --true: 
	//					 --false: 
	// Returns:   int
	//				FTP_OK --
	//				FTP_ERROR --, 
	// Qualifier: /*= 0 
	//
	//************************************
	virtual int FtpSendFileStart(char * filename, bool cover = true) = 0;
	//FtpSendFileStart, FtpSendFileStart
	virtual int FtpSendFileData(char * buf, int buflen) = 0;
	//FtpSendFileStart
	virtual int FtpSendFileStop() = 0;
	
	//
	virtual int FtpChangePath(char * szPath) = 0;

	//, 
	virtual int FtpMkDir(char * szDir) = 0;
	
    virtual int FtpPwd( char * cur_dir ){ return 0; };
	//, aa/bb/cc/dd aaaa, bb, cc, dd 
	virtual int FtpMkDirRecursion(char * szDir) = 0;

	//virtual int FtpList() = 0;//ftp, 
	
	//
	virtual int FtpReturnRoot() = 0;//
	
	//ftp, 
	virtual int FtpDataState() = 0;
	/**
	*@description: 
	*/
	virtual int FtpSize(const char *filename) = 0;
    /**
	*@description: 
	*/
    virtual int FtpRename(const char * sourc, const char * dst) = 0;
	
	/**, offset, FtpFileStart,
	*@param[in] offset:
	*			< 0: , 
	*			= 0: ,
	*			> 0: 
	*@return : 
	*@reval : FTP_OK : 
	*/
	virtual int SetRest(const int offset=-1) = 0;

	/**
	*	
	*	
	*@param[in] file_name:,
	*/
	virtual int FtpFileStart(const char * file_name, const bool cover = true) = 0;
	virtual int FtpFileData(char * buf, int& buflen) = 0;
	virtual int FtpFileStop() = 0;
protected:
private:
};

//ftpftp
int FtpDeleteRemoteFile(IFtp* ftp, const char* filename);
class CFtpFactory
{
public:
	PATTERN_SINGLETON_DECLARE(CFtpFactory);
	//ftp
	IFtp* CreateFtp( char * ServerIP, int ServerPort, char * username, char * password );
	IFtp* CreateFtpUploadBreak( char * ServerIP, int ServerPort, char * username, char * password );
	IFtp* CreateFtpDown( char * ServerIP, int ServerPort, char * username, char * password );
protected:
private:
};

#define g_FtpFactory (*CFtpFactory::instance())

#endif
