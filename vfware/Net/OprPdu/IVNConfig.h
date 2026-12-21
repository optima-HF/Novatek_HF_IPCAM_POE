/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: IVNConfig.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#pragma once
#include "System/Object.h"
#include "System/Types.h"
#include "Configs/ConfigWorksheet.h"

//
enum _worksheet_type_
{
    WORKSHEET_TYPE_RECORD = 1,    //
    WORKSHEET_TYPE_ALARM,        //
    WORKSHEET_TYPE_NETALARM,    //
    WORKSHEET_TYPE_MOTION,        //
    WORKSHEET_TYPE_BLIND,        //
    WORKSHEET_TYPE_LOSS,        //
    WORKSHEET_TYPE_NOHDD,        //
    WORKSHEET_TYPE_ERRHDD,        //
    WORKSHEET_TYPE_NOSPACEHDD,    //
    WORKSHEET_TYPE_NETABORT,    //
    WORKSHEET_TYPE_DECALARM,    //
#ifdef FUNCTION_SAVIA_INTELLIGENT
	WORKSHEET_TYPE_INTELLIGENT,  	/* ilena zhou */
#endif
    WORKSHEET_TYPE_SNAP,
    WORKSHEET_TYPE_ALL,            //
};

enum _event_type_
{
    EVENT_ALARM = 1,    //
    EVENT_NETALARM,        //
    EVENT_DECALARM,        //
    EVENT_MOTION,        //
    EVENT_BLIND = 5,        //
    EVENT_LOSS,            //
    EVENT_NOHDD,        //
    EVENT_ERRHDD,        //
    EVENT_NOSPACEHDD,    //
    EVENT_NETABORT = 10,     //
    EVENT_CODER_ALARM,    //
    EVENT_INFRARED_ALARM = 12,//
#ifdef FUNCTION_SAVIA_INTELLIGENT
	EVENT_INTELLIGENT,  /* ilena zhou */
#endif
    EVENT_IP_CONFLICT = 14,//IPadded by wyf on 20100310    
    EVNET_ALL,            //
};

class CIVnPdu;
class CPacket;
class ICaptureManager;

class CVNConfig
{
public:

	CVNConfig();
	~CVNConfig();

	int SetConfig(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int GetConfig(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int ModMac(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int ImportCfg(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int ExportCfg(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
private:
	int ModGeneralCfg(CIVnPdu*& pReqPDU);
	int ModCommCfg(CIVnPdu*& pReqPDU);
	int ModNetCfg(CIVnPdu*& pReqPDU);	
	int ModTitleCfg(CIVnPdu*& pReqPDU);
	int ModMailCfg(CIVnPdu*& pReqPDU);
	int ModAutoMaintain(CIVnPdu*& pReqPDU);
	int ModPTZCfg(CIVnPdu*& pReqPDU);
	int ModExCapture(CIVnPdu*& pReqPDU);
	
	
	int ModPPPOECfg(CIVnPdu*& pReqPDU);
	int ModIPFilterCfg(CIVnPdu*& pReqPDU);
	int ModDDNSCfg(CIVnPdu*& pReqPDU);
	int ModUpnpCfg(CIVnPdu*& pReqPDU);
	int ModFTPCfg(CIVnPdu*& pReqPDU);
	int ModNtpCfg(CIVnPdu*& pReqPDU);
	int ModRegServer(CIVnPdu*& pReqPDU);
	int ModDHCPCfg(CIVnPdu*& pReqPDU);
	int ModDNSCfg(CIVnPdu*& pReqPDU);
	int ModVSPCfg(CIVnPdu*& pReqPDU);
	int ModDspBitRate(CIVnPdu*& pReqPDU);
	
	int ModTransferPolicy(CIVnPdu*& pReqPDU);
	int ModHighDownload(CIVnPdu*& pReqPDU);

	int ModRecordCfg(CIVnPdu*& pReqPDU);
	int ModEncodeCfg(CIVnPdu*& pReqPDU);
	int ModColorCfg(CIVnPdu*& pReqPDU);
	int ModEventCfg(CIVnPdu*& pReqPDU);
	int ModWorkSheet(CIVnPdu*& pReqPDU);

	int ModVideCover(CIVnPdu*& pReqPDU);
	int ModVideoMatrix(CIVnPdu*& pReqPDU);
	int ModAudioFormat(CIVnPdu*& pReqPDU);

	int ModGooLink(CIVnPdu*& pReqPDU);

//////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////
	int QueryGeneralCfg(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int QueryCommCfg(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int QueryNetCfg(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int QueryPTZCfg(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int QueryTitleCfg(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int QueryExCapture(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int QueryMailCfg(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	
	int QueryPPPOE(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int QueryIPFilter(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);	
	int QueryDDNS(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int QueryVspCfg(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int QueryUpnpCfg(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int QueryFTPCfg(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int QureyNtpCfg(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int QueryDHCPCfg(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int QueryDNSCfg(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int QueryTransferPolicy(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int QueryRegServer(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);

	int QueryAudioFormat(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);

	int QueryDSPInfo(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int QueryAutoMaintain(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int QueryRecord(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int QueryEncode(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int QueryColor(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);

	int QueryHighDownload(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int QueryVideoCover(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int QueryWorkSheet(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
	int QueryEvent(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);

	int QueryGooLink(CIVnPdu*& pReqPDU, CIVnPdu*& pRespPDU);
private:
	int		m_InportRevPacketNum;		///< 
	int		m_InportRevCfgTotalBytes;	///< 
	CPacket	*m_pPacket;					///< 
    int     PacketWorkSheet(CIVnPdu*& pRespPDU,const CONFIG_WORKSHEET *stWS);
    ICaptureManager* m_pCaptureM;
protected:
	typedef struct
	{
	   int channel;//!, 0
	   ushort device_type;//!, 0—
	   ushort device_port;//
	   uint device_ip;//, ip
	   uint device_channel;//!
	   uint enable;//!
	   uint stream_type; //!,0-
	   char username[128]; //!
	   char password[128]; //!
	}CFG_DECODE_T;

};





