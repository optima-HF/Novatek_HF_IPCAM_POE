/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: IVnPdu.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#pragma once

#include <list>
#include "System/Packet.h"

struct dvrip;

typedef struct _IE_HEADER
{
	int IeType; //IE 
	int IeLengh; //IEIE 
}IE_HEADER;

typedef struct _tagTlvPtr
{
	IE_HEADER stHdr;
	char* pData;
} IVN_TLV_NODE;

#define IVN_TLV_HEADER 8
/* 
1
	new CIVnPdu(); parseBody(char* pBuff = NULL, int iLen = 0)m_pIpHdr,GetPacket
2pdu
   new CIVnPdu(); packetBody(char* pBuff = NULL, int iLen = 0);  m_pIpHdrGetPacketGetPacketLen

--------------------------------------------------------------------------------------------
3TLV 
    new CIVnPdu(); parseBody(char* pBuff = NULL, int iLen = 0)
   TLV 
       GetPacket
       bool parseTlv(char* pBuff, int iLen, bool bMainType = true);
       IVN_TLV_NODE* getTlvNode(int ieType, bool bMainType = true)

   TLV
      TLV
	  GetPacket
	  bool parseTlv(char* pBuff, int iLen, bool bMainType = true);

	  TLV  IVN_TLV_NODE* getTlvNode(int ieType, bool bMainType = true)
	         bool parseTlv(char* pBuff, int iLen, bool bMainType = false);
			 TLV IVN_TLV_NODE* getTlvNode(int ieType, bool bMainType = false)


4TLV
	new CIVnPdu(); packetBody(char* pBuff = NULL, int iLen > 0)

	TLV 
	      addTlvNode(int ieType, int ieLength, char* pValue)changeLength(bool bMainType = true)

	TLV 
		   TLV addTlvNode(int ieType)
		      TLV addTlvNode(int ieType, int ieLength, char* pValue),TLVchangeLength()

		 changeLength(bool bMainType = true)
*/
class CIVnPdu
{
public:
	CIVnPdu(void);
	~CIVnPdu(void);

	/* */
	bool parseBody(char* pBuff, int iLen);

	/* pdu */
	int packetBody(char* pBuff = NULL, int iLen = 0);

	/* 
	  
	GetPacketm_iTotalLen-32
		
	packetbody
	*/
	char* GetPacket(){return m_pBuffer;}
	int GetPacketLen(){return m_iTotalLen;}

	struct dvrip* m_pIpHdr;
	void* m_pConn;

	/* TLV */
	IVN_TLV_NODE* getTlvNode(int ieType, bool bMainType = true); //bMainType tlv
	bool parseTlv(char* pBuff, int iLen, bool bMainType = true);

	/* TLV */
	bool addTlvNode(int ieType, int ieLength = 0, char* pValue = NULL); //pValue TLV
    void changeLength(bool bMainType = false); //, true 32falseTLVMainType 

protected:
	char* m_pBuffer;/* */
	int m_iTotalLen;
	CPacket* m_pPacker;
	char m_stDVRIPHdr[32];

	std::list<IVN_TLV_NODE> m_MainTlvList;
	std::list<IVN_TLV_NODE> m_SubTlvList;

	unsigned int m_MainTypeLen;
	char* m_strMainTypePtr;
};


