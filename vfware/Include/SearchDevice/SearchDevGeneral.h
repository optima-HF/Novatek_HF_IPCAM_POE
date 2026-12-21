/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: SearchDevGeneral.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef _SEARCHDEVGENERAL_H_
#define _SEARCHDEVGENERAL_H_

#include <map>
#include <MultiTask/Mutex.h>
#include "System/Object.h"
#include "SearchDevice/ParseData.h"

typedef unsigned char u_char;
typedef unsigned int u_int;

class CBroadcastSocket;

class CSearchDevGeneral : public CObject
{
public:
	//!
	virtual int SendSearch( ) = 0;
	//!
	virtual void DoRecvData( unsigned char* pData , int nBuflen ) = 0;

public:
	CSearchDevGeneral(int send_port, int recv_port);
	virtual ~CSearchDevGeneral();

	int Clear();
	//!ip
	int GetRcvNum();
	//!index 0
	int GetDevInfo( ASIClient &client ,int index );

protected:
	typedef std::map<std::string, ASIClient> MAP_Client;
	MAP_Client::iterator GetIteratorFromIndex( int nIndex );
	// !
	void DoWithData( unsigned char* pData , int nBuflen  );

	CBroadcastSocket* m_Broadcast;
	MAP_Client m_CliMap;
	CMutex m_mutex;
};

#endif