/************************************************************************
**SMTP Modularization
*************************************************************************
**		(C)Copyright 2008, Shenzhen Sworix Technology Co., Ltd
**							All Rights Reserved
**File Name:	DHSmtpApi.h
**Version:		Version 1.00
**Purpose:		SMTPSMTP
**Author:		
**Created:		2008-3-13	15:15
**Modified:		
**Modify Reason:1
				2MatchVersion:
								 TestSetting:SMTP
*************************************************************************/
#ifndef __DHSMTPAPI_H__
#define __DHSMTPAPI_H__

#include <stdio.h>
#include "SMTPErrorTable.h"
#include "../GNetDataType.h"
#include "MultiTask/Mutex.h"

#if 1
/////////////////////////////////////////////////
///////////////// ()
#define PATTERN_SINGLETON_DECLARE(classname)	\
static CMutex singMutex;                        \
static classname * instance();

#define PATTERN_SINGLETON_IMPLEMENT(classname)	\
CMutex classname::singMutex;					\
classname * classname::instance()				\
{												\
	static classname * _instance = NULL;		\
	if( NULL == _instance)						\
	{											\
		singMutex.Enter();						\
		if(NULL == _instance)					\
		{										\
			_instance = new classname;			\
		}										\
		singMutex.Leave();						\
	}											\
	return _instance;							\
}
/////////////////////////////////////////////////
#else
/////////////////////////////////////////////////
///////////////// 
#define PATTERN_SINGLETON_DECLARE(classname)	\
static classname * instance();

#define PATTERN_SINGLETON_IMPLEMENT(classname)	\
classname * classname::instance()		\
{												\
	static classname * _instance = NULL;		\
	if( NULL == _instance)						\
	{											\
		_instance = new classname;				\
	}											\
	return _instance;							\
}												
/////////////////////////////////////////////////
#endif

/** SMTP*/
#define	DH_SMTP_VER						"DH_SMTP Version: 1.0.0"

//typedef enum
//{
//	STATE_init = 0,	//!, smtp
//	STATE_connect,
//	STATE_login,
//	STATE_Send,
//	STATE_NUM,
//}SMTP_STATE_E;		//SMTP

typedef enum
{
	SMTP_STATE_INIT = 0,
	SMTP_CREATE_SOCKET,	//!, smtp
	SMTP_CREATE_TCP,
	SMTP_TCP_FAILED,
	SMTP_TCP_OK,
	SMTP_HELLO_TO_SERVER,
	SMTP_SERVER_IS_READY,
	SMTP_SERVER_IS_BUSY,
	SMTP_LOGIN_SERVER,
	SMTP_LOGIN_OK,
	SMTP_LOGIN_FAILED,
	SMTP_LOGIN_AGAIN,
	SMTP_SEND_SENDER_INFO,
	SMTP_WAIT_ACK,
	SMTP_SEND_1RECEIVER_INFO,
	SMTP_SEND_RECEIVER_OK,
	SMTP_SEND_DATA,
	SMTP_SEND_MAIL_HEADER,
	SMTP_SEND_MAIL,
	SMTP_SEND_MAIL_END,
	SMTP_QUIT_SERVER,
	SMTP_DEAL_FAILED,
	STATE_NUM,
}SMTP_STATE_E;		//SMTP

typedef enum
{
	SET_SERVER_ADDR = STATE_NUM,
	SET_SERVER_PORT,
	SET_USER_NAME,
	SET_PASSWORD,
	SET_SEND_ADDR,
	START_TEST_SETTING,
	SET_MAIL_SUB,
	CHECK_RECEIVER,
	ADD_RECEIVER,
	ADD_ATECHMENT,
	WRITE_MAIL,
	GET_MAX_RECEVER_NUM,
	START_SEND_MAIL,
	SEND_MAIL_OK,
	SET_MAIL_SSL,
	SET_MAIL_NOMAL,
	GET_VERSION,
	MATCH_VERSION,
	SMTP_IF_STATE_NUM,
}SMTP_IF_STATE;

class ISMTP
{
public:
	virtual ~ISMTP(){};

	/************************************************* 
	* Function:       GetVersion
	* Description:    
	* Calls:          
	* Input:          [const GNET_DWORD]buf_len:
	* Output:         [GNET_PSTR]smtp_version:
	* Return:         GNET_OK = ;SMTP_FAILED = 
	* Author:         
	* Created:        2008-3-13  15:28
	*************************************************/ 
	virtual GNET_DWORD GetVersion(GNET_PSTR smtp_version, const GNET_DWORD buf_len) = 0;

	/************************************************* 
	* Function:       MatchVersion
	* Description:    
	* Calls:          
	* Input:          [GNET_PSTR]smtp_version:
	* Output:         
	* Return:         GNET_OK = ;SMTP_FAILED = 
	* Author:         
	* Created:        2008-3-19  09:28
	*************************************************/ 
	virtual GNET_DWORD MatchVersion(GNET_PSTR smtp_version) = 0;

	/************************************************* 
	* Function:       SetMailSsl
	* Description:    , , 
	* Calls:          
	* Input:          [const GNET_BOOL]flag_in:
	*								--false:()
	*								--true: ssl
	* Output:         
	* Return:         GNET_OK = 
	*				  SMTP_FAILED = 
	* Author:         
	* Created:        2008-3-13  15:28
	*************************************************/ 
	virtual GNET_DWORD SetMailSsl(const GNET_BOOL flag_in) = 0;

	/************************************************* 
	* Function:       SetSmtpServer
	* Description:    smtp
	* Calls:          
	* Input:          [GNET_PCSTR]domain_server:IP
	*				  [const GNET_PORT16]port_in:
	* Output:         
	* Return:         GNET_OK = SMTP_STR_BIG = 
	* Author:         
	* Created:        2008-3-13  15:28
	*************************************************/ 
	virtual GNET_DWORD SetSmtpServer(GNET_PCSTR domain_server, const GNET_PORT16 port_in) = 0;

	/************************************************* 
	* Function:       SetUserPasswd
	* Description:    
	* Calls:          
	* Input:          [GNET_PCSTR]username_in:
	*				  [GNET_PCSTR]password_in:
	* Output:         
	* Return:         GNET_OK = SMTP_STR_BIG = 
	* Author:         
	* Created:        2008-3-13  15:28
	*************************************************/ 
	virtual GNET_DWORD SetUserPasswd(GNET_PCSTR username_in, GNET_PCSTR password_in) = 0;

	/************************************************* 
	* Function:       SetSenderAddr
	* Description:    
	* Calls:          
	* Input:          [GNET_PCSTR]sender_addr_in:
	* Output:         
	* Return:         GNET_OK = SMTP_STR_BIG = 
	* Author:         
	* Created:        2008-3-13  15:28
	*************************************************/ 
	virtual GNET_DWORD SetSenderAddr(GNET_PCSTR sender_addr_in ) = 0;

	/************************************************* 
	* Function:       TestSmtpSet
	* Description:    SMTP
	* Calls:          
	* Input:          
	* Output:         
	* Return:         GNET_OK = ;SMTP_FAILED = 
	* Author:         
	* Created:        2008-3-19  09:28
	*************************************************/ 
	virtual GNET_DWORD TestSmtpSet(void) = 0;

	/************************************************* 
	* Function:       GetMaxReceiver
	* Description:    ,
	*				  , 
	* Calls:          
	* Input:          
	* Output:         [GNET_DWORD*]receiver_max:
	* Return:         GNET_OK = ;SMTP_FAILED = 
	* Author:         
	* Created:        2008-3-13  15:28
	*************************************************/ 
	virtual GNET_DWORD GetMaxReceiver(GNET_DWORD* receiver_max) = 0;

	/************************************************* 
	* Function:       AddReceiver
	* Description:    
	* Calls:          
	* Input:          [GNET_PCSTR]recv_addr_in:
	* Output:         
	* Return:         GNET_OK = SMTP_STR_BIG = 
	* Author:         
	* Created:        2008-3-13  15:28
	*************************************************/ 
	virtual GNET_DWORD AddReceiver(GNET_PCSTR recv_addr_in ) = 0;

	/************************************************* 
	* Function:       SetSubject
	* Description:    
	* Calls:          
	* Input:          [GNET_PCSTR]subject_in:
	* Output:         
	* Return:         GNET_OK = SMTP_STR_BIG = 
	* Author:         
	* Created:        2008-3-13  15:28
	*************************************************/ 
	virtual GNET_DWORD SetSubject(GNET_PCSTR subject_in) = 0;

	/************************************************* 
	* Function:       AddContentMimeText
	* Description:    
	* Calls:          
	* Input:          [GNET_PCSTR]text_in:
	* Output:         
	* Return:         GNET_OK = SMTP_STR_BIG = 
	* Author:         
	* Created:        2008-3-13  15:28
	*************************************************/ 
	virtual GNET_DWORD AddContentMimeText(GNET_PCSTR text_in) = 0;

	/************************************************* 
	* Function:       AddContentAttachment
	* Description:    
	* Calls:          
	* Input:          [GNET_PCSTR]file_name_in:
	*				  [GNET_PCSTR]attachment_in:
	*				  [const GNET_DWORD]attachment_len:
	* Output:         
	* Return:         GNET_OK = SMTP_STR_BIG = 
	* Author:         
	* Created:        2008-3-13  15:28
	*************************************************/ 
	virtual GNET_DWORD AddContentAttachment(GNET_PCSTR file_name_in, 
											GNET_PCSTR attachment_in, 
											const GNET_DWORD attachment_len) = 0;

	/************************************************* 
	* Function:       ClearContent
	* Description:    
	* Calls:          
	* Input:          
	* Output:         
	* Return:         GNET_OK = 
	* Author:         
	* Created:        2008-3-13  15:28
	*************************************************/ 
//	virtual GNET_DWORD ClearContent(void) = 0;

	/************************************************* 
	* Function:       SendMail
	* Description:    
	* Calls:          
	* Input:          
	* Output:         
	* Return:         GNET_OK =   
	*				  SMTP_FAILED =  
	*				  SMTP_CONNECT_FAILED = 
	*				  SMTP_USER_INVALID = 
	*				  SMTP_PASSWORD_INVALID = 
	* Author:         
	* Created:        2008-3-13  15:28
	*************************************************/ 
	virtual GNET_DWORD SendMail(void) = 0;

	/************************************************* 
	* Function:       GetSmtpState
	* Description:    , 
	* Calls:          
	* Input:          
	* Output:         [SMTP_STATE_E*]smtp_state:
	* Return:         GNET_OK = ;SMTP_FAILED = 
	* Author:         
	* Created:        2008-3-13  15:28
	*************************************************/ 
	virtual GNET_DWORD GetSmtpState(SMTP_STATE_E* smtp_state ) = 0;

	virtual GNET_DWORD StartSmtpStatusTrace(void) = 0;

	virtual GNET_DWORD StopSmtpStatusTrace(void) = 0;

	virtual GNET_DWORD PrintSmtpStatusTrace(FILE* pWriteFile) = 0;

protected:
private:
};

class CSmtpFactory
{
public:
	CSmtpFactory(void);
	~CSmtpFactory(void);
	PATTERN_SINGLETON_DECLARE(CSmtpFactory);
	
	/**ssl*/
	/************************************************* 
	* Function:       CreateSmtp
	* Description:    
	* Calls:          
	* Input:          
	* Output:         [ISMTP**]pISMTP:
	* Return:         GNET_OK = ;
	*				  SMTP_FAILED = 
	* Author:         
	* Created:        2008-3-13  15:28
	*************************************************/ 
	GNET_DWORD CreateSmtp(ISMTP** pISMTP);

	GNET_DWORD DestroySmtp(void);
protected:
private:
	ISMTP* m_pISMTP;
};

#define g_SMTPFactory (*CSmtpFactory::instance())

#endif
