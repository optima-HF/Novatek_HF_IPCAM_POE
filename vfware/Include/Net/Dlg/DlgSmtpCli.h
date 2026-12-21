/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: DlgSmtpCli.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __SMTP_CLIENT_H__
#define __SMTP_CLIENT_H__

#ifdef _USE_SMTP_MODULE

#include "System/Packet.h"
#include "Configs/ConfigNet.h"
#include "Net/INet/GMsgQueue.h"

#define SMTP_MAIL_SIZE 				(4 * 1024) 


#include "ez_libs/ez_socket/ez_socket.h"
#include "MultiTask/Thread.h"

/*!
	\class CDlgSmtpCli
	\brief Esmtp,smtp
*/


#include "Configs/ConfigEvents.h"
#include "System/AppEvent.h"			/**/

#include "Configs/ConfigNet.h"		/**/

typedef struct _SMTP_SNAP_T
{
	CPacket *pBuffer;
	char strName[VD_MAX_PATH];
	unsigned int iLen;
}SMTP_SNAP_T;

typedef CGMsgQueue< SMTP_SNAP_T > CSmtpQueue;

/*!
	\class CDlgSmtpCli
	\brief Esmtp,smtp
*/
class CDlgSmtpCli : public CThread
{
public:
//! 	
    PATTERN_SINGLETON_DECLARE(CDlgSmtpCli);


//! 	
    CDlgSmtpCli();

//! 	
    virtual ~CDlgSmtpCli();

	//! 	
    VD_BOOL Start(void);
	//! 
	VD_BOOL Stop(void);

	/*!
	\b Description  : \n
	\b param[in]    : Packet *pBuffer
	\b param[in]    : har *strName
	\b param[in]    : int iLen,,packet
     	\return    
	\b Revisions  : 
  	- 2008-01-21  yangbin  Create
   	 */
    //   void	OnSnap(CPacket *pBuffer,char *strName, int iLen);

//! 	Smtp config
//    void SetUpdateSmtpConfig() { m_bUpdateSmtpConfig = TRUE; }

	int ParseString(const char *data, int iSize, CONFIG_NET_EMAIL *cfg);
	int ToString(char *data, int iSize,CONFIG_NET_EMAIL *cfg);
	
//! 	
    int  TestSendMail(CONFIG_NET_EMAIL *pConfig);

	/**/
	void onAppEvent(appEventCode code, int index, appEventAction action, EVENT_HANDLER *param, const CConfigTable* data = NULL);
	void OnNetConfigMail(CConfigNetEmail* pNetConfigMail, int &ret);
    int OnTestSendMail(CONFIG_NET_EMAIL *pConfig);		
    void HealthEmailProc();
private:

//! 	
    void ThreadProc(void);							

//! 	, 
	void Process();				

//! 	
    void OnTestSendMail();							

//! 	
    void OnHandleAlarm();							
  
    int SendMailAttach(CONFIG_NET_EMAIL *pConfigSmtp,int iChannel, unsigned int iAlarmType,appEventAction action,
							VD_BOOL bHaveAttach,const char *strAttachname,const char *AttachBuffer,int BufferLen);

	
	int GetMailText( int iChannel, uint action, unsigned int iAlarmType, char * m_szMail ,int buflen, char *matter=NULL);
//! 	smtp.xxx.xxx.xxxip
    int SmtpGetHostByName();

    std::string m_strHostIp;/*!< gethostbynameip */
    VD_BOOL 				m_bUpdateSmtpConfig; 		/*!< SMTP */ 

    CMutex 	m_Mutex;					/*!< m_bTest */
    VD_BOOL 				m_bTest; 					/*!<  */ 
    //CONFIG_SMTP 		m_TestConfig; 				/*!< smtp */ 

	
	/**/
	time_t m_iLastSendTime[4]; 
	/**/
	unsigned int m_HaveSendMask[4];
	/**/
	unsigned int m_OldSendMask[4];		
	

    	//
	CConfigNetEmail m_CCfgNetServers;
	CONFIG_NET_EMAIL m_Config;
	CONFIG_NET_EMAIL m_TestConfig; 

	CSmtpQueue	* p_m_snap_smtp_queue;
	// int DoSnap( const SMTP_SNAP_T * tmp_in );
	// int DoSnap(int iChn );
	// int SendSnap(const char * strName);

	// 
	CMutex m_SnapMutex;
	int    m_pPictureFlag; //0-,1-
	int    m_PicWriteLength; //
    bool StartSnapShot();
    bool StopSnapShot();
    void JpegOnSnap(int iChannel, uint dwStreamType, CPacket *pPacket);

	CPacket * pSnapBuffer;
	char m_SnapName[32];
    VD_HANDLE   m_healthEmailThread;
    SYSTEM_TIME m_healthEmailLastSendtime;
    SYSTEM_TIME m_alarmEmailLastSendtime;
};

/*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/

#define g_SmtpClient (*CDlgSmtpCli::instance())
/*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/

#endif // _USE_SMTP_MODULE 

#endif //__SMTP_CLIENT_H__

