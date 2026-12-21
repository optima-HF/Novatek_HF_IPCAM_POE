/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: FtpServerWQ.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef _FTPSERVERWQ_H
#define _FTPSERVERWQ_H

#if defined(_WQ_FTP_SERVER)

#include "System/Object.h"
#include "Net/FtpServer/CFtpServer.h"
#include "System/DHFile.h"

class CFtpFileWq : public CFtpServer::IFtpFile
{
public:
	CFtpFileWq();
	 virtual ~CFtpFileWq();
	 /// 0
	 /// \param [in] pFileName 
	 /// \retval true  
	 /// \retval false  
	 virtual bool Open(const char* pFileName, int iflags);
	 /// 
	 virtual void Close();
	 /// 
	 /// \param [out] pBuffer 
	 /// \param [in] dwCount 
	 /// \retval >0  
	 /// \retval <=0 
	 virtual unsigned int Write(char *pBuffer, unsigned int dwCount);

	 virtual unsigned int Seek(long lOff, unsigned int nFrom);
private:
	 CDHFile			m_DHFile;			/*!< */
};

class CFtpFactoryWq : public CFtpServer::IFtpFactory
{
public:
	static IFtpFactory* instance();
	 virtual CFtpServer::IFtpFile* CreateFtpFile() {return new CFtpFileWq();}
	 virtual void DestoryFtpFile(CFtpServer::IFtpFile* pFtpFile) {delete pFtpFile;}

	 virtual CFtpServer::IEnumFileInfo* CreateFtpEnumFile() {return NULL;}
	 virtual void DestoryFtpEnumFile(CFtpServer::IEnumFileInfo* pFtpEnumFile) {}

	 virtual int Stat(const char *path, struct stat *buffer);
private:
	 CFtpFactoryWq() {}
	 virtual ~CFtpFactoryWq() {}
};

/*
 * @brief ftp server app 
 */
class CFtpServerAppWq : public CObject
{
public:
	static CFtpServerAppWq* instance();
public:
	int Start();
	int Stop();

private:
	CFtpServerAppWq();
	CFtpServer* pFtpServer;
};

#endif

#endif
