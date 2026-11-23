/*!*******************************************************************
**                  Debug Module for General Network
*********************************************************************
**
**		(c)Copyright 2010,Visiondigi Technology Stock Co.Ltd.
**						  All Rights Reserved
**
**File Name:              TPAckManager.h
**Version:	              Version 0.01
**Author:	              
**Created:                
**Modified:               ,2010-4-28   9:29
**Modify Reason:         
**Description:            rtspTPlayer
*********************************************************************/

#ifndef __TPLAYER_ACK_MANAGER_H__
#define __TPLAYER_ACK_MANAGER_H__

#include "BaseFunc/HashTable.h"
#include "BaseFunc/VDDelete.h"
#include "BaseFunc/VDDebug.h"
#include <pthread.h>

template <class T> class CTPAckManager
{
public:
	enum
	{
		ACK_MAX_CONN_NUM = 160,
		ACK_MAX_TNUM = 128
	};
	
public:
    CTPAckManager()
    {
		m_ConnId = NULL;
		m_ConnPending = NULL;
		m_HashSvrAck = NULL;
		m_ConnIdNum = 0;
		m_TNum = 0;
		pthread_mutex_init(&m_Mutex, NULL);
		SetPara(ACK_MAX_CONN_NUM, ACK_MAX_TNUM);
		m_HashSvrAck = HashTable::create(ONE_WORD_HASH_KEYS);
		VFASSERT(m_HashSvrAck);
        Clear();
    }
	
	~CTPAckManager()
	{
		pthread_mutex_lock(&m_Mutex);
	    ClearUnlocked();
		//zsliu add
		if(m_ConnId)
		{
		    VD_DELETE_ARRAY(m_ConnId);
			m_ConnId = NULL;
		}
		if(m_ConnPending)
		{
		    VD_DELETE_ARRAY(m_ConnPending);
			m_ConnPending = NULL;
		}
		if(m_HashSvrAck)		//zsliu add
		{
			VD_DELETE(m_HashSvrAck);
		}
		pthread_mutex_unlock(&m_Mutex);
		pthread_mutex_destroy(&m_Mutex);
	}
	
	int SetPara(int connIdNum, int TNum)
	{
		pthread_mutex_lock(&m_Mutex);
	    int iRet = -1;
	    if(connIdNum > 0 && connIdNum <= ACK_MAX_CONN_NUM && TNum > 0 && TNum <= ACK_MAX_TNUM)
	    {
	        m_ConnIdNum = connIdNum;
		    m_TNum = TNum;
			iRet = 0;
	    }
		if(m_ConnId)
		{
		    ClearUnlocked();
		    VD_DELETE_ARRAY(m_ConnId);
			m_ConnId = NULL;
		}
		if(m_ConnPending)
		{
		    VD_DELETE_ARRAY(m_ConnPending);
			m_ConnPending = NULL;
		}
			
	    m_ConnId = new int[m_ConnIdNum];
	    m_ConnPending = new unsigned int[m_ConnIdNum];
		for(int i = 0; i < m_ConnIdNum; i++)
		{
		    m_ConnId[i] = -1;
		    m_ConnPending[i] = 0;
		}
		pthread_mutex_unlock(&m_Mutex);
		return iRet;
	}
	
	int GetPara(int &connIdNum, int &TNum)
	{
		pthread_mutex_lock(&m_Mutex);
	    connIdNum = m_ConnIdNum;
		TNum = m_TNum;
		pthread_mutex_unlock(&m_Mutex);
		return 0;
	}
	
	int Add(int connId,int seq, T* Node)
	{
		pthread_mutex_lock(&m_Mutex);
		unsigned key = GetKeyUnlocked(connId,seq);
		if (!m_HashSvrAck || key == (unsigned)-1)
		{
			pthread_mutex_unlock(&m_Mutex);
			return -1;
		}
	    void *oldNode = m_HashSvrAck->Add((char const*)key,(void*)Node);
		if (oldNode)
		{
			/*  sequence  */
			m_HashSvrAck->Add((char const*)key, oldNode);
			pthread_mutex_unlock(&m_Mutex);
			return -1;
		}
		int index = GetIndex(connId);
		if (index >= 0)
		{
			++m_ConnPending[index];
		}
		pthread_mutex_unlock(&m_Mutex);
		return 0;
	}
	int Delete(int connId,int seq)
	{
		pthread_mutex_lock(&m_Mutex);
		int index = GetIndex(connId);
		if (index < 0 || !m_HashSvrAck)
		{
			pthread_mutex_unlock(&m_Mutex);
		    return -1;
		}
	    unsigned key = BuildKey(index, seq);
		
		T* pHashNode = (T*) m_HashSvrAck->Lookup((char const*)key);
		VD_BOOL bRet = m_HashSvrAck->Remove((char const*)key);
		if (bRet == VD_TRUE)
		{
			VD_DELETE(pHashNode);
			if (m_ConnPending[index] > 0)
			{
				--m_ConnPending[index];
			}
			if (m_ConnPending[index] == 0)
			{
				m_ConnId[index] = -1;
			}
		}
		pthread_mutex_unlock(&m_Mutex);
		return bRet == VD_TRUE ? 0 : -1 ;
	}
	
	void Clear(void)
	{
		pthread_mutex_lock(&m_Mutex);
		ClearUnlocked();
		pthread_mutex_unlock(&m_Mutex);
	}

private:
	void ClearUnlocked(void)
	{
		if (!m_HashSvrAck)
		{
			return;
		}
	    T* pHashNode = (T*) (m_HashSvrAck->RemoveNext());
		while(NULL != pHashNode)
		{
		    VD_DELETE(pHashNode);
			pHashNode = (T*) (m_HashSvrAck->RemoveNext());
		}
		for (int i = 0; i < m_ConnIdNum; ++i)
		{
			m_ConnId[i] = -1;
			m_ConnPending[i] = 0;
		}
	}
private:
	int AddIndex(int connId)
	{
	    for(int i = 0; i <m_ConnIdNum; i++)
	    {
	        if(-1 == m_ConnId[i])
	        {
	            m_ConnId[i] = connId;
	            return i;
	        }
	    }
		return -1;
	}
	int GetIndex(int connId)
	{
	    for(int i = 0; i <m_ConnIdNum; i++)
	    {
	        if(connId == m_ConnId[i])
	        {
	            return i;
	        }
	    }
		return -1;
	}

	//seq65535
	unsigned GetKeyUnlocked(int connId,int seq)
	{
	    unsigned key = 0;
		int index = GetIndex(connId);

		if(-1 == index)
		{
		    index =  AddIndex(connId);
		    if(-1 == index)
		    {
		        return -1;
		    }
		}
		
		key = BuildKey(index, seq);
		return key;
	}

	unsigned BuildKey(int index, int seq)
	{
		return ((unsigned)index << 16) | ((unsigned)seq & 0xffff);
	}
	
private:
	//MapTPSvrAck m_MapSvrAck;
	HashTable* m_HashSvrAck;
	int *m_ConnId;
	unsigned int *m_ConnPending;
	pthread_mutex_t m_Mutex;
	
	int m_ConnIdNum;//
	int m_TNum;     //T
};

#endif

