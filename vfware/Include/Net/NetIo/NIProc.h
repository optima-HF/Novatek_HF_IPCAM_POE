/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: NIProc.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef _NI_CMD_PROC_H_
#define _NI_CMD_PROC_H_

#include <System/Object.h>
#include <Net/NetIo/NIPdu.h>
#include <map>

using namespace std;

class CNIMsg
{
public:
	CNIMsg()
	{
	    iCmd = 0; 
        iSessionId = 0;
        iDataLen = 0;
        pData = NULL;
	}
	virtual ~CNIMsg(){}
	
	virtual void *GetInfo(){ return NULL; }
	
public:
    int           iCmd; 
    unsigned int  iSessionId;
    unsigned int  iDataLen;
    void          *pData;
};

typedef int (CObject::*SigProc)(CNIPdu*, CNIPdu*&);

class CNIProc
{	
public:
    CNIProc(void);
    virtual ~CNIProc(void);

    int Processor(CNIMsg *msg, CNIPdu *pReq, CNIPdu *& pRsp);
	
	/*  */
	bool RegCmd(SigProc pProc, CObject *pObj, int iCmd);

	/*  */
	bool UnRegCmd(int iCmd);

	/* Processor,0, Processor,Processor.
	 */
	virtual int CheckProcessor(void *para, CNIPdu* pReq, void *retInfo) = 0;
	
private:
	/**  */
    int Process(int iCmd, CNIPdu* pReq, CNIPdu *& pResp);
    
private:
	/// 
	typedef struct
	{
		SigProc proc;
		CObject *obj;
	}NICmdProc;	
	typedef std::map<int, NICmdProc> NICmdTable;
	NICmdTable	m_NICmdTable;
};

#endif

