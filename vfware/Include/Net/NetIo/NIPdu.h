/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: NIPdu.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef NIPDU_H__
#define NIPDU_H__

#include <list>
#include <System/Packet.h>

class CNIPdu
{
public:
	typedef struct 
	{
	    char *info;
		int len;
	}NIPduInfo;
	
public:
	CNIPdu(void);
	virtual ~CNIPdu(void);
    
	/* */
	virtual bool parseBody(char* pBuff, int iLen, int &outLen);

	/* pdu */
	virtual bool packetBody(char* &pBuff, int &iLen);

    /* pdu */
    bool GetPduInfo(char *& info, int &len);
	bool SetPduInfo(char *info, int len);

	void *GetPdu();
	void SetPdu(void *hdr);
	
private:
	NIPduInfo m_Info;
	void * m_Hdr;
};

#endif

