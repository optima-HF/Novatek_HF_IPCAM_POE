/***************************************************************************************
  *
  * FtpUpgrade.h - Ftp
  *
  * Copyright (C) 1992-2006, Shanghai VisionDigi Technology Co.,Ltd. All Rights Reserved.
  *
  * Description:
  *     FTP
  *
  * Create:    2010-01-05
  *
****************************************************************************************/
#ifndef __FTP_UPGRADE_H__
#define __FTP_UPGRADE_H__

#include "MultiTask/Timer.h"
#include "System/Packet.h"
#include "System/Function.h"
#include "MultiTask/Thread.h"
#include "System/AppEvent.h"

#include "Net/libftp/IFtp.h"
#include "System/BaseTypedef.h"

#define FTP_READ_BUF_SIZE	2048	///< 

#define NAMELEN			32
#define PASSWDLEN		32
#define SERVERIPLEN		16
#ifndef MAX_PATH_LEN
#define MAX_PATH_LEN	256
#endif

typedef struct _ftp_upgrade_info_
{
    uchar   FtpServerIp[SERVERIPLEN];
    uint    FtpServerPort;
    char    UserName[NAMELEN];
    char    PassWd[PASSWDLEN];
    char    Path[MAX_PATH_LEN];
    char    File[MAX_PATH_LEN];
}FtpInfo;

class CFtpUpgrade : public CThread
{
public:
	enum enum_type
	{
		enum_bell = 0,
		enum_mega = 1,
		enum_all
	};

	enum 
	{
		ENUM_FTPUPGRADE_SUCCESS = 0,
		ENUM_FTPUPGRADE_TIMEOUT = 1,
		ENUM_FTPUPGRADE_LANGNOTMATCH = 2,
		ENUM_FTPUPGRADE_GETFILEERR = 3,
		ENUM_FTPUPGRADE_UNKNOWN = 4,
		ENUM_FTPUPGRADE_SEND_REBOOT = 100,
	};

	/// 
	/// int
	/// int
	/// int0
	/// CConfigTable0
	typedef TFunction3<int, int, int, const CConfigTable*> Proc;

private:
	/// 
	/// \param int ,enum_type
	typedef std::map<int, Proc> CallBackTable;

public:
    PATTERN_SINGLETON_DECLARE(CFtpUpgrade);
    
	///
    CFtpUpgrade();

	/// 
    ~CFtpUpgrade();

	/// 
	/// \return true--,false--
	bool isUpgrade(void);

	/// FTP
	/// \param[in] pInfo FTP
	/// \return true, false
	bool SetFtpInfo(FtpInfo *pInfo);
	
	/// FTP
	/// \return true, false
	bool Start(void);

	/// 
	/// \return true, false
	bool Stop(void);

	/// FTP
	/// \return _BELL_FTPUPGRADE_CODE
	int getFailedState(void);

	/// 
	/// \param proc		
	/// \param type		
	/// \return true ,false 
	bool registerFun(Proc proc, enum_type type);

	/// 
	/// \param type		
	/// \return true ,false 
	bool unregisterFun(enum_type type);

private:
	/// FTP
	void ThreadProc();

	/// FTP
	/// \return true, false
	bool checkFtpInfo(void);

	/// FTP
	bool prepareFtpUpgrade(void);

	/// 
	bool notifytoAllUser(void);

	/// 
	void onAppEvent(appEventCode code, int index, appEventAction action, EVENT_HANDLER *param, const CConfigTable* data);

private:
	FtpInfo			m_strFtpInfo;		///< FTP
	bool			m_bState;			///< 
	int				m_iFailedState;		///< FTP
	CConfigTable	m_info;				///< 
    CMutex			m_mutex;			///< FTP
	IFtp			*m_pIFtpFunction;	///< FTP
	CallBackTable	m_table;			///< 
};

#define g_FtpUpgrade (*CFtpUpgrade::instance())

#endif	///< __FTP_UPGRADE_H__
