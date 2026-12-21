/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: SearchDev.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef _SEARCHEDV_H
#define  _SEARCHEDV_H

#include <time.h>
#include <MultiTask/Mutex.h>
#include <MultiTask/Semaphore.h>
#include <System/Object.h>
#include "SearchDevice/ParseData.h"

class CBroadcastSocket;

class CSearchDev : public CObject
{
public:	
	PATTERN_SINGLETON_DECLARE(CSearchDev);
	CSearchDev();
	virtual ~CSearchDev();
	
	long		m_lLoginId;
	
	int Clear();
	//!
	int SendSearch( );
	//void SetTimeOut(int time_seconds);
	//void WaitTime();

	//!
	int SendLogin( const char* szUserName , const char* szPsw , int nIndex );

	//!
	void ModifyIp(const char * dwHostIp , const char * dwSubmask ,const char * dwGateWayIP, int nIndex );
	
        void ModifyIpExt( NET_INFO* pClient, int index);
		
	//!ip
	int GetRcvNum();

	//!index 0
	int GetDevInfo( ASIClient &client ,int index );
	int GetDevInfoExt( NET_INFO & client ,int index );
	
protected:

	MAP_NETINFO			m_mapNetInfo;
	// !m_mapNetInfo,uuid
	// !netinfo
	void Insert2List(const UUID_DATA& uuid, const NET_INFO& netinfo);
	MAP_NETINFO::iterator GetIteratorFromIndex( int nIndex );

	CParseData m_parseData;
	CMutex m_mutex;

	void Search();

	// !
	void DoWithData( unsigned char* pData , int nBuflen  );
	
	//!
	//void DecodeCString(CString source,  CStringArray& dest, char division[3]);
	
	//!
	void SendModifyIP( CONFIG_NET_AUTOSEARCH configNet , const char* pUUId, int nLength );  //ip
	
private:
	CSemaphore m_Sem;
	CBroadcastSocket* m_Broadcast;
	//VD_UINT32 m_bTimeOut;

};
 #define g_Search (*CSearchDev::instance())
#endif //
