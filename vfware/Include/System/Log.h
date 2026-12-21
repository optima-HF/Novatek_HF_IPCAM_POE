/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Log.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __LOG_H__
#define __LOG_H__

#include "APIs/System.h"
#include "MultiTask/Mutex.h"
#include "MultiTask/Guard.h"
#include "Object.h"
#include "System/File.h"
#include "CMOS.h"
#include <string>
#include <map>

enum vd_shutdown_t {
SHUT_NORM =0,
SHUT_ERROR,//
SHUT_ONFIF,
SHUT_NODATA,//
};

enum dh_log_t {
    //system logs
    LOG_REBOOT     = 0x0000,
    LOG_SHUT,

    //config logs
    LOG_CONFSAVE = 0x0100,
    LOG_CONFLOAD,
    
    //fs logs
    LOG_FSERROR     = 0x0200,    //
    LOG_HDD_WERR,            //
    LOG_HDD_RERR,            //    
    LOG_HDD_TYPE,            //
    LOG_HDD_FORMAT,            //
    LOG_HDD_NOSPACE,        //
    LOG_HDD_TYPE_RW,        //
    LOG_HDD_TYPE_RO,        //    
    LOG_HDD_TYPE_RE,        //
    LOG_HDD_NODISK,       //
    LOG_HDD_ERROR,        //

    //alarm logs
    LOG_ALM_IN     = 0x0300,
    LOG_NETALM_IN,
    LOG_ALM_END,
    LOG_LOSS_IN,
    LOG_LOSS_END,    
    LOG_MOTION_IN,
    LOG_MOTION_END,
    LOG_ALM_BOSHI,
    LOG_NET_ABORT,                 //
    LOG_NET_ABORT_RESUME,         //
    LOG_CODER_BREAKDOWN,        //
    LOG_CODER_BREAKDOWN_RESUME,    //
    LOG_NET_IP_CONFLICT,          //IP
    LOG_BLIND_IN,				//
    LOG_BLIND_END,	
#ifdef FUNCTION_SAVIA_INTELLIGENT  //add langzi 2009-12-17 savia	
	LOG_INTELLIGENT_IN,          //add langzi 2009-12-14
	LOG_INTELLIGENT_END,         //add langzi 2009-12-14
#endif //end langzi  
	LOG_NET_IP_CONFLICT_END,          //IP


	LOG_HUMAN_DETECT,
	LOG_INTRUSION_IN,
	LOG_INTRUSION_END,
	LOG_TRIPWIRE_IN,
	LOG_TRIPWIRE_END,
	LOG_FACE_DETECT,
	LOG_HUMAN_END,
	LOG_FACE_END,

    //record
    LOG_AUTOMATIC_RECORD = 0x0400,
    LOG_MANUAL_RECORD,
    LOG_CLOSED_RECORD,

    //user manager
    LOG_LOGIN    = 0x0500,
    LOG_LOGOUT,
    LOG_ADD_USER,
    LOG_DELETE_USER,
    LOG_MODIFY_USER,
    LOG_ADD_GROUP,
    LOG_DELETE_GROUP,
    LOG_MODIFY_GROUP,
    LOG_MODIFY_PASSWORD,//add by wyf on 090730
    LOG_LOCK_USER,//added by wyf on 090813
    LOG_ILLEGAL_ACCESS,//added by wyf on 090814

    //clear
    LOG_CLEAR    = 0x0600,
    LOG_SEARCHLOG,            //    

    //record operation
    LOG_SEARCH     = 0x0700,    //
    LOG_DOWNLOAD,            //
    LOG_PLAYBACK,            //
    LOG_BACKUP,                /*!<  */
    LOG_BACKUPERROR,        /*!<  */

    LOG_TYPE_NR = 8,
};

#define MAX_LOG_LOOP    250

#define LOG_MAX            1024   //modified by nike.xie //2048 //
#define LOG_BUFFER        1024    // 

#define LOG_TYPE_MAX    16        //
#define LOG_LINE_MAX    80        //
#define LF_NORMAL        0x00    //
#define LF_EXTERN        0x01    //
#define LF_CONTXT        0x02    //

struct LOG_HEADER
{
    char    lable[56];    //
    uint    head;        //
    uint    tail;        //
};

struct LOG_ITEM
{
    DHTIME    time;        //
    ushort    type;        //
    uchar    flag;        //, 0x00 0x01 0x02 
    uchar    data;        //
    uchar    context[8]; //
};

//
typedef struct _LOG_Item_Record
{
    DHTIME    time;        //
    uchar    chan;        //
    uchar    type;        //
    uchar    reserved[2];
}LOG_ITEM_RECORD, *pLOG_ITEM_RECORD;

class CLog {
public:
    PATTERN_SINGLETON_DECLARE(CLog);
    CLog();
    virtual ~CLog();

public:
    void    Init();
    void    Append(ushort Type, uchar Data = 0, void* pContext = NULL, uint Length = 8);
    void    Clear(const char *pUserName);
    uint    GetCount();
    uint    GetItem(uint Offset, LOG_ITEM *pBuffer, uint Count = 1);
    void    SetRange(SYSTEM_TIME* pStartTime, SYSTEM_TIME* pEndTime);

    /* bFlag,01 */
    int     GetContext(ushort Type, uint *pPos, char *Str, int bufsize = 0, LOG_ITEM *pLogItem = NULL,bool bFlag = 0);

    void    GetPos(uint *pHead, uint *pTail);

    void    DumpInfo();
    void    DumpStat();
    void    SetLogFilter(int *Type);
    void    GetLogFilter(int *Type);
    void	setLogDisable();

private:
    uint    _GetItem(uint Pos, LOG_ITEM *pBuffer, uint Count = 1);
    void    Translate(LOG_ITEM *pItem, uint Language);

private:

    LOG_HEADER    m_Header;
    LOG_ITEM    m_BufferItem[LOG_BUFFER];
    uint        m_BufferPos;
    CMutex        m_Mutex;
    CFile        *m_File;
    CCMOS        m_CMOS;

    CFile        *m_FileLogSet;
    int            m_SavedLogType[LOG_TYPE_MAX + 1]; //

    DHTIME        m_StartTime;    //
    DHTIME        m_EndTime;        //

    VD_BOOL m_bLogDisable;	
};

#define g_Log (*CLog::instance())

#endif //__LOG_H__
