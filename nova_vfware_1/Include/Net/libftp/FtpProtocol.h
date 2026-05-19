#ifndef _FTPPROTOCOL_H
#define _FTPPROTOCOL_H

#define TLS 0 //0:FTP 1:FTPS
#ifdef USEOPENSSL
#define USE_OPENSSL 1 
#undef TLS
#define TLS 1 //0:FTP 1:FTPS
#endif 

#ifdef USEMBDETLS
#define USE_MEDTLS 1  
#undef TLS
#define TLS 1 //0:FTP 1:FTPS
#endif 

#ifdef WIN32
#pragma warning(disable : 4996)
#endif

#include <iostream>
#include "System/DVRDEF.H"
#include "ez_libs/ez_socket/ez_socket.h"


#include "Net/libftp/IFtp.h"
#if USE_OPENSSL
#include <openssl/ssl.h>
#include <openssl/err.h>
#endif

#if  USE_MEDTLS
#include "mbedtls/net_sockets.h"
#include "mbedtls/ssl.h"
#include "mbedtls/entropy.h"
#include "mbedtls/ctr_drbg.h"
#include "mbedtls/debug.h"
#include "mbedtls/error.h"
#endif 


/****/
#define FTP_SEND_NOT_OVER	1	//
#define FTP_OK				0
#define FTP_ERROR			-1
#define FTP_CONNECT_FAILED	-2
#define FTP_AUTH_FAILED		-3
#define FTP_RECV_TIMEOUT	-4
#define FTP_SEND_TIMEOUT	-5
#define FTP_EXIST			-6	//, ,


/****/
#define FTP_SOCKET ez_socket_t
#define FTP_Printf printf
#define FTP_Close ez_close

#define FTP_MAX_LEN 		1500
#define FTP_RECV_TIME 		5000
#define FTP_SEND_TIME		2000


/****/
//#define FTP_DBG_PROTOCOL
#ifdef FTP_DBG_PROTOCOL
#define FTP_ASSERT_RETURN(x, y)	\
	do							\
	{							\
		if( !(x) )				\
			{					\
				printf("assert :%s:%d, error code :%d\n", __FILE__, __LINE__, y);	\
				exit(-1);		\
			}					\
	} while(0);
#else
#define FTP_ASSERT_RETURN(x, y)	\
	do							\
	{							\
	if( !(x) )				\
			{					\
			return y;		\
			}					\
	} while(0);
#endif

typedef enum
{
	FTT_BINEARY,	//
	FTT_ANSC	//ansc 
}FTP_TRAN_TYPE_E;

class CFtpProtocol
{
public:
	CFtpProtocol(char * ServerIP, int ServerPort, char * username, char * password);
	virtual ~CFtpProtocol();

	int FtpLogin();
	int FtpQuit();
	int FtpSendCommand(const char* cmd);

	
	/*
	*@description 
	*@param[out] buf: 
	*@param[in][out]: buflen: in -- buf, out--
	*@return: FTP_OK: , 
	*/
	int FtpRecvData(char * buf, int& buflen);
	int FtpSendData(const char * buf, int& buflen);
	/*
	*@description: 
	*@return: FTP_OK: , 
	*/
	int FtpCloseData();

	int FtpChangePath(const char * szPath);
	int FtpMkDir(char * szDir);
	int FtpMkDirRecursion(char * szDir);//

	int FtpList();//ftp, 

	int FtpReturnRoot();//
	int FtpDataState();	//ftp

	int FtpSize(const char *filename);// 
	int FtpRename(const char * sourc, const char * dst);
	int FtpRest(int offset);
	
	int FtpAppend(const char *filename);/**/
	int FtpStor(const char *filename);/**/
	int FtpRetr(const char *filename);//
	int FtpType(const FTP_TRAN_TYPE_E type_in);
	int FtpPassive();
	int FtpPwd( char * cur_dir );

protected:
	std::string m_ServerIP;
	int m_ServerPort;
	std::string m_username;
	std::string m_password;

	std::string m_filename;
	//std::string m_filename_tmp;
	//int m_ServerFileSize;	//
	//int m_SendFileSize; //

	std::string Initial_dir;

	FTP_SOCKET m_Ctrlsocket;
	FTP_SOCKET m_Datasocket;
	bool login_success;	//

	int m_UseTLS;
	int m_tranType; //bit1:ftp bit2:fpts
	#if USE_OPENSSL
	SSL_CTX *m_ssl_ctx;
	SSL *m_ssl_ctrl;
	SSL *m_ssl_data;
	#endif
	#if USE_MEDTLS
	mbedtls_ssl_context *m_ssl;
	mbedtls_ssl_context *m_ssl_data;
    mbedtls_ssl_config *m_conf;
    mbedtls_net_context m_server_fd;
    mbedtls_entropy_context *m_entropy;
    mbedtls_ctr_drbg_context *m_ctr_drbg;
	mbedtls_ssl_session* m_saved_session;
	mbedtls_ssl_session m_save_session;
	#endif

	int OpenSSLConnect();
	int CleanupSSL();
	
	
	int FtpConnect();
	int FtpSend(char * buf, int buflen);
	int FtpRecv(char * buf, int &buflen, int timeout);//timeout:
	int FtpRecv(FTP_SOCKET ftp_sock, char * buf, int &buflen, int timeout);//timeout:

	int FtpSendAndGet( const char * strCommand, const char * param, char * Response, int &ReponseState );
private:
};

/************************************************************************/
/*    ftp,                  */
/************************************************************************/
class IFtpApp : public IFtp
{
public:
	IFtpApp(char * ServerIP, int ServerPort, char * username, char * password);
	virtual ~IFtpApp();

	int FtpLogin();
	int FtpQuit();

	int FtpSendFileStart(char * filename, bool cover = true) = 0;//
	int FtpSendFileData(char * buf, int buflen) = 0;
	int FtpSendFileStop() =0;

	int FtpChangePath(char * szPath);
	int FtpMkDir(char * szDir);
	int FtpMkDirRecursion(char * szDir);//

	int FtpList();//ftp, 

	int FtpReturnRoot();//
	int FtpDataState();	//ftp

	int FtpSize(const char *filename);// 
	int FtpRename(const char * sourc, const char * dst);
	
	int SetRest(const int offset);
	int FtpFileStart(const char * file_name, const bool cover = true) = 0;
	int FtpFileData(char * buf, int& buflen) = 0;
	int FtpFileStop() = 0;
protected:
	CFtpProtocol * m_ftp_protocol;
	int m_offset;
#define FTP_FILE_NAME_MAXLEN	256
	char m_file_name[FTP_FILE_NAME_MAXLEN];//ftp
private:
};

class CFtpUpLoad : public IFtpApp
{
public:
	CFtpUpLoad(char * ServerIP, int ServerPort, char * username, char * password);
	virtual ~CFtpUpLoad();

	int FtpSendFileStart( char * filename, bool cover = true) ;//
	int FtpSendFileData(char * buf, int buflen) ;
	int FtpSendFileStop() ;

	int FtpFileStart(const char * file_name, const bool cover = true) ;
	int FtpFileData(char * buf, int& buflen) ;
	int FtpFileStop() ;
protected:
private:
};


class CFtpUpLoadBreak : public CFtpUpLoad
{
public:
	CFtpUpLoadBreak(char * ServerIP, int ServerPort, char * username, char * password);
	virtual ~CFtpUpLoadBreak();
	int FtpSendFileStart( char * filename, bool cover = true);//
	int FtpSendFileData(char * buf, int buflen);
	int FtpSendFileStop();
private:
	int m_ServerFileSize;	//ftp,
	int m_SendFileSize;	// 
};

class CFtpDownload : public IFtpApp
{
public:
	CFtpDownload(char * ServerIP, int ServerPort, char * username, char * password);
	virtual ~CFtpDownload();

	int FtpSendFileStart(char * filename, bool cover = true)
	{FTP_Printf("CFtpDownload don't support this function\n");return FTP_ERROR;}//
	int FtpSendFileAppend( char * filename )
	{FTP_Printf("CFtpDownload don't support this function\n");return FTP_ERROR;}
	int FtpSendFileData(char * buf, int buflen)
	{FTP_Printf("CFtpDownload don't support this function\n");return FTP_ERROR;}
	int FtpSendFileStop()
	{FTP_Printf("CFtpDownload don't support this function\n");return FTP_ERROR;}
	
	int FtpPwd( char * cur_dir );
	int FtpFileStart(const char * file_name, const bool cover = true);
	int FtpFileData(char * buf, int& buflen);
	int FtpFileStop();
protected:
private:
};

#endif
