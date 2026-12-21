/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: FilterHelper.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#pragma once

#include "System/Object.h"
#include "System/Function.h"
#include "MultiTask/Timer.h"
#include "System/User.h"
#include "System/AppEvent.h"
#include <map>
#include <vector>
class CIVnPdu;
class CVNUser;
class CVNControl;
class CVNConfig;
class CVNSystemUp;
class CVNLogState;
class CVNAlmState;

class IVNSysConfig;


class CVNFactory;

struct conn;
class CUser;

#include "Net/NetCore.h"

typedef struct __ip_list_node
{
    IPDEF ipIP;
    time_t    ttLastValid;
    uint    iValidity;
}IP_LIST_NODE;

typedef std::vector<IP_LIST_NODE> IP_LIST;

class CFilterHelper:public CObject
{
public:
    PATTERN_SINGLETON_DECLARE(CFilterHelper);

    CFilterHelper();
    virtual ~CFilterHelper();

    int MsgProcess(struct conn *pConnect, char *buf, int len);

    struct conn *GetNetConn(int iDlgNo);
    int SetBlockPeer(IPDEF ipPeer, uint iPeriod, time_t LastValid);
    int  RegisterConn(struct conn *c);
    void UnRegisterConn(struct conn *c);
	static std::string m_userName;

private:
    /// 
    typedef TFunction2<int, CIVnPdu*&, CIVnPdu*&> FileterProc;

    CVNUser*      m_VapUser;/**  */
    CVNControl*      m_VapControl;
    CVNConfig*      m_VapConfig;
    CVNSystemUp*      m_VapSystemUp;
    CVNLogState*      m_VapLogState;
    CVNAlmState*      m_VapAlmState;
	CVNFactory*		  m_VapFactory;
    IVNSysConfig*     m_VapSysConfig;

    //
    typedef std::map<int, std::string> AuthStringList;
    typedef std::map<int, std::string>::iterator Authiter;
    AuthStringList m_AuthStringList;

    /// 
    bool registerFilter(FileterProc proc, int enmCommand);    

    /// 
    bool unregisterFilter(int enmCommand);

    /// 
    typedef std::map<int, FileterProc> FileterTable;
    FileterTable    m_sFilterTable;

    CTimer *m_pExpireTimer;
    IP_LIST m_NetBlockIp;/*!<ip*/
    struct conn *m_NetConnList[C_MAX_TCP_CONN_NUM];/*!<*/
    int CheckPeerIP(in_addr in);

    void onConnTimer(uint arg);    

    int m_iAlarmState[appEventAll]; /**/    
    void onAppEvent(appEventCode code, int index,    appEventAction action, 
                    EVENT_HANDLER *param, const CConfigTable* data);

    int OprSubConn(struct conn *pConnect , CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
    int RegQuest(struct conn *pConnect , CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
    int ReqBookAlm(struct conn *pConnect , CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
    int ReqBookPic(struct conn *pConnect , CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);	

    int FilterCompat(int enmCommand, CIVnPdu*& pReq, CIVnPdu*& pResp);
    void AckNomoral(struct conn *pConnect , uchar iLastOpr, uchar iRetCode);

};

#define g_NetMsgProcesser (*CFilterHelper::instance())

