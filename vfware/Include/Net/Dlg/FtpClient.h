/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: FtpClient.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef    __FTP_CLIENT_H__
#define __FTP_CLIENT_H__

/*********************************************
question: 1.  ----
          2. ftp----
          3.  ) ----

          4. 
************************************************/

#if defined(FUNC_FTP_UPLOAD)

#include "MultiTask/Thread.h"
#include "System/Packet.h"
#include "Devices/DevHDiskReader.h"
#include "Net/NetConfig.h"

#include "Net/AMessage.h"

#include "Functions/Record.h"
#include "Net/libftp/IFtp.h"


#define FTP_SEND_RECORD_FILE 0
#define FTP_SEND_IMAGE_FILE 1
#define FTP_SEND_ON_RECORD_FILE 2

#define FTP_QUEUE_SIZE 512

#define MAX_QUEUE_FTP_CMD 256*2


#define FTP_SEND_DATA_START    0
#define FTP_SEND_DATA_STOP    1
#define FTP_SEND_DATA_DATA    2

#define FTP_ERROR_TIME    10    //ftp, 

#define PACKET_SIZE_ONCE 4*1024

#define FTP_ANONYMOUS_NAME_PASS "anonymous"


//! FTP 
enum FTP_THREAD_TYPE
{
    FTP_THREAD_TYPE_IMG = 1,//
    FTP_THREAD_TYPE_REC = 2 //
};

//
#define    DDBG(flag, code)        \
if(flag)                        \
{                                \
    code;                        \
}

#define W_DELETE(p) if(NULL != (p)) {delete(p); (p)=NULL; }
#define PRINT_SYSTEM_TIME(x) trace("year[%d], month[%d], day[%d], wday[%d], hour[%d], minute[%d], second[%d], isdist[%d]\n", \
                                    (x)->year, (x)->month, (x)->day, (x)->wday, (x)->hour, (x)->minute, (x)->second, (x)->isdst)

//! FTP 
typedef struct _FILEINFO_FTP_
{
    uchar m_AlarmType;
    SYSTEM_TIME m_st;
}FTP_FILE_INFO;

//! FTP 
typedef struct _REC_FILEINFO_FTP_
{
    char strname[64];
    CPacket *pszBuff;
    /***************************************************
    
    0
    1
    2
    *******************************************************/
    int RecOver;
}FTP_REC_FILE_INFO;


enum
{
    IMG_START,
    IMG_DATA,
    IMG_OVER,
};
//! FTP 
typedef struct _IMGINFO_FTP_
{
    char strname[64];
    CPacket *pszBuff;

    /***************************************************
    
    
    
    
    *******************************************************/
    int ImgOver;    
}FTP_IMG_INFO;

/*  */
typedef struct __dlg_msg_ftp
{
    int iDlgNo;
    int iCmd;
    int iSubCmd;
    int iChannel;
    int iCodeType;//

    int iDataLen;
    char pData[128];
}DLG_MSG_FTP;


typedef std::list<DLG_MSG_FTP, pool_allocator<DLG_MSG_FTP> > DLGMSGQUEUE;

class CDlgMsgQueue
{
public:
    CDlgMsgQueue(int size = 1024);
    ~CDlgMsgQueue();

    VD_BOOL VD_SendMessage( DLG_MSG_FTP * msg_tmp );
    VD_BOOL VD_RecvMessage( DLG_MSG_FTP * msg_tmp, VD_BOOL wait = TRUE);
    VD_BOOL ClearMessage();
    int GetMessageCount();    //
    int GetMessageSize();        //
protected:
private:
    int m_nMsg;
    int m_nMaxMsg;
    CSemaphore m_Semaphore;
    CMutex m_Mutex;
    DLGMSGQUEUE m_msg_queue;
};

/*!
    \class CFtpClient
    \brief FTP
*/
class CFtpClient : public CThread
{
public:
    //! FTP 
    //PATTERN_SINGLETON_DECLARE(CFtpClient);

    static CFtpClient* instance(const char* name);
    
#define ProcessorImgExit(chn) pFtpImgUpLoad[chn]->FtpQuit();W_DELETE(pFtpImgUpLoad[chn]);    \
if(m_pPicBuffer != NULL)    \
{    \
    m_pPicBuffer->Release();    \
    m_pPicBuffer = NULL;    \
}    \
return 1;

#define ProcessorOnRecExit(chn) pFtpOnRecUpLoad[chn]->FtpQuit();W_DELETE(pFtpOnRecUpLoad[chn]);    \
memset(m_cRecordDirPath[chn], 0, sizeof(m_cRecordDirPath[chn]));    \
if(pOnRecPacket != NULL)    \
{    \
    pOnRecPacket->Release();    \
    pOnRecPacket = NULL;    \
}    \
return iRet;

#define ProcessorExit(ret) tracepoint();pFtpUpLoad->FtpQuit();W_DELETE(pFtpUpLoad);return ret;    //CFtpClient

    //! 
    CFtpClient(const char * thread_name );

    //! 
    virtual ~CFtpClient();

    //! 
    VD_BOOL Start();

     //! FTP
    void ThreadProc(void);
    
    //! FTP()
    int FtpCheckUPP(DLG_MSG_FTP *MsgQueue, int ServerNo = 0);

    //! 
    int FtpCheckFileInfo(DLG_MSG_FTP * MsgQueue,char cAlarmType);

     //! FTP
    int Processor(DLG_MSG_FTP *MsgQueue);
     //! FTP
    int ProcessorFile(DLG_MSG_FTP *MsgQueue);
     //! FTP
    int ProcessorImg(DLG_MSG_FTP *MsgQueue);    
    //! FTPFTP
    int ProcessorOnRecord(DLG_MSG_FTP *MsgQueue);
    //! FTP, 00
    int ftpTest(bool needSendText = true);

     //! FTPRECORD
    int FtpSend(int iChannel, SYSTEM_TIME st, uchar alarmType);

#ifdef FTP_TRAN_SNAPSHOT
     //! FTPSNAP
    void OnSnap(CPacket *pBuffer,char *strName, int iCh,uchar ucType,int ImgOver);
#endif
    //! FTPRECORD
    void OnRecord(CPacket *pPacket, STM_ATT *pAttr, int RecFlag);
    
     //! FTP
    bool CheckValid(int iChannel, SYSTEM_TIME &time, uchar alarmType);
	
    //! 
    bool getFtpEmergency();
    //!  FTPS 
    bool isEnabled();
	//! FTP
    void CheckFtpConnectStatus();
    //! Read by the FtpNetCheck thread instead of touching the upload objects owned by this thread.
    bool IsTransferBusy() const;

    IFtp* pFtpUpLoad;
    IFtp* pFtpImgUpLoad[N_SYS_CH];
    IFtp* pFtpOnRecUpLoad[N_SYS_CH];
//ftp debug function
    void PrintFtpConfig(CONFIG_FTP_PROTO_SET *pFtpProtoSet);

    bool m_DebugFlag;
    //ftp
    void OnCfgFtpServer(CConfigFTPServer& configFtpServer, int &ret);  
    void OnCfgFtpApplication(CConfigFTPApplication &configFtpApp, int &ret);  

    static int img_node_count;
private:
    int thread_type;//-1, 1, 2
    CONFIG_FTP_PROTO_SET m_stFtpConfig;/*!< FTP */

    char m_acFtpServerName[NAME_PASSWORD_LEN];

    /* Guards m_acFtpServerName and the string fields of m_stFtpConfig. The config thread rewrites them
     * while the FTP / IMG / FtpNetCheck threads and the web test read them. Leaf lock: never call into
     * the config manager or libftp while holding it. */
    CMutex m_cfgMutex;
    struct FtpServerSnap
    {
        char name[NAME_PASSWORD_LEN];
        int  port;
        char user[MAX_FTP_USERNAME_LEN];
        char pass[MAX_FTP_PASSWORD_LEN];
        char dir[VD_MAX_PATH];
    };
    void GetServerSnapshot(FtpServerSnap& snap);
    
    CConfigFTPServer m_ftpServer;    /*ftp*/
    CConfigFTPApplication m_ftpApplication;    /*ftp*/

    CDHFile    * m_ftp_dhfile;

    char m_szFileToUpload[128];/*!< FTP*/

    int m_iLastAcessTime[N_SYS_CH];/*!< FTP*/
    SYSTEM_TIME m_iLastSendTime[N_SYS_CH];/*!< FTP*/
    uchar m_iLastType[N_SYS_CH];/*!< FTP*/
    
    int m_iFileLen ;/*!< FTP*/
    char m_FtpTranPath[260];//FTP

    char m_strPicName[64];
    CPacket *m_pPicBuffer;
    
    CDlgMsgQueue * m_FtpMsgQueue;/*!< FTP*/
    DLG_MSG_FTP* m_pProcNode;/*!< FTP*/

    std::string m_thread_name;

    void onTimer(uint arg);    
    CTimer m_Timer;
    int m_push_snap;
    int m_send_snap;

    VD_HANDLE m_ftpConnectThread;    
    int m_iTransferBusy;
    int m_iFtpConnectStatus;//FTP0-FTP_OK() , 255-FTP
   
    char m_FtpVideoTranPath[260];//FTP
    char m_cRecordDirPath[N_SYS_CH][260];//FTP
    char m_cRecordFileName[N_SYS_CH][128];//FTP
    char m_cRecordStreamName[N_SYS_CH][128];//
    DHTIME m_lastIFrameTime[N_SYS_CH]; //I
    uint m_push_OnRec;
    uint m_send_OnRec;
    int m_OnRec_Status;//0-()1-,2-3-
    int m_recLastFlag;
    int m_recOverLast;
    uint64 m_iRecordFileLen[N_SYS_CH] ;
     
    int UploadFileBreak(char* buf);

    VD_BOOL FtpLocate(CDHFile * pFile, int chan, SYSTEM_TIME *start_time);
    int FinalizeOnRecordUpload(int channel, bool clearDirPath, bool closeSession);

    static CFtpClient* _instance[2]; //ftp, img
    
    VD_BOOL m_bRECRestarted;
    VD_BOOL m_bIMGRestarted;
    VD_BOOL m_bOnRecRestarted;
    VD_BOOL m_bOnRecDirSwitchPending[N_SYS_CH];
    VD_BOOL m_bOnRecClipFailed[N_SYS_CH];
    VD_BOOL m_bOnRecDirFailed;
    char m_cOnRecFailedDir[VD_MAX_PATH];
};

#define g_FtpClient (*CFtpClient::instance("FTP"))
#define g_FtpCli_Snap (*CFtpClient::instance("IMG"))

#endif


#endif


