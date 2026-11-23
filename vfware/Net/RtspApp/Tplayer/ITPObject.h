/*
* Copyright (c) 2007, 
* All rights reserved.
*
* ITPObject.h
* 
* 
*
* 1.0
* 
* 2007428

*
* 1.0
* 
* 
* 
*/

/* 
* GP
* 
* Modified by yanf,10811;070906
*/

#ifndef _ITPOBJECT_H_
#define _ITPOBJECT_H_

#include <assert.h>
#include <deque>
#include <map>
#include <vector>

#include "TPTypedef.h"
#include "MultiTask/Mutex.h"
#include "MultiTask/Guard.h"

namespace CommonLib
{
    class ITPListener;

    class ITPObject
    {
    public:
        ITPObject(ITPListener* instance, int engineId = 0);

        /**  */
        virtual ~ITPObject();

        virtual int CloseClient(int id);

        /**  @c ip  @c port */ 
        virtual int Listen(char* ip, int port);
                            
        /**  */
        virtual int Connect(const char* ip, int port);

        /**  @see Connect */
        virtual int Connect(const char* localIp, int localPort, const char* remoteIp, int remotePort);

        /**  */
        void SetListener(ITPListener* listener);

        /** 
        * idServerClient
        * @param id ClientServerid
        * @return
        *  - >=0  
        *  - -1   
        *  - -2   
        */
        virtual int Send(int id, const char *pBuf, size_t iBufLen) = 0;

		/** 
		* idServerClient
		* @param id ClientServerid
		* @return
		*  - >=0  
		*  - -1   
		*  - -2   
		*/
		virtual int SendRawStream(int id, const char *pBuf, size_t iBufLen) = 0;

        /**  */
        virtual int Close(void);

        /**  */
        virtual int Heartbeat() = 0;

        /** 
        * 
        */
        virtual size_t GetBufferDataLen() = 0;

        /**  */
        size_t GetSelectTimer()const{return _selectTimer;}
        /**
        * ,[0, 75000],50
        * ,false
        */
        bool SetSelectTimer(size_t milliSec);

        ///
        /** type */
        ERR_TYPE SetSocketBufferSize(TPType type, size_t size);

        /** type */
        size_t GetSocketBufferSize(TPType type)const;

        /** 
        * selectsec=0;usec=10;
        *  0;sec5
        */
        ERR_TYPE SetSelectTimeout(unsigned long sec, unsigned long usec);

        /** 
        * 
        * 64K
        */
        ERR_TYPE SetRecvTPBuffSize(size_t size);			

        
        /**
        * 
        * 
        * 
        */
        virtual void DumpBufferdData() = 0;
        
        ///////////////////////////////////////////////////////////////////////////////////
        ////
        /** 
        * 
        * 
        * new
        */
        ERR_TYPE SetTPRecvBuffer(char* buff, int size);

		//serverclientconnection
		virtual int ConnectPeer(int iSocket, unsigned int iIp, unsigned short usPort) = 0;

    public:
        //enum{BUF_SIZE = 32*1024};
        enum{BUF_SIZE = 128*1024}; //2022.05.26 liuxq  buff128k,bolide POE NVR
        typedef std::vector<DataRow>       DataList; //DataRowvector
        typedef std::deque<DataRow>        DataDeque;//DataRow
        typedef DataDeque::iterator         DataDequeIt;////DataRow

        /// Map socket->DataList
        typedef std::map<int, DataList>     DataQueue;//map<=socketId=DataListDataRowvector>
        typedef DataQueue::iterator         DataQueueIt;//DataQueue
        typedef DataQueue::const_iterator   DataQueueCIt;//DataQueue

        /// Map id->clientInfo;TCP use socke as its id;UDP use internal id
        typedef std::map<int, ClientInfo>   ClientQueue;//map<=socketId=ClientInfo>
        typedef ClientQueue::iterator       ClientQueueIt;//ClientQueue
        typedef ClientQueue::const_iterator ClientQueueCIt;//ClientQueue

    protected:
        unsigned int _ip;		   /**< IP,PORT  */
        unsigned short _port;
        int	_socket;               /**< socket *//*socket*/

        unsigned int _localIp;     /**<  */
        unsigned short _localPort; /**<  */

        ITPListener* _listener;    /**<  */
        ClientQueue  _clients;     /**< std::map<int, ClientInfo>ClientServer */

        int          _engineId;
        char*        _buffer;      /**< socket */

        /** IDITPListenonSendDataAck */
        int _sequence;
        int getSequence(void);

        /**  */
        CMutex    _mutex;

        /**  */
        size_t         _recvBuffSize;
        size_t         _sendBufferSize;

    private:
        /** select timeout param */
        size_t         _selectTimer;       
        size_t         _tpRcvBufSize;
    };

    /**  */
    size_t GetDataQueueLen(const ITPObject::DataQueue& queue);
    /**  */
    size_t GetDataListLen(const ITPObject::DataDeque& list);

    /**  */
    void DumpDataQueue(const ITPObject::DataQueue& queue);
    void DumpDataList(const ITPObject::DataDeque& list);

    /**  */
    void PurgeData(ITPObject::DataDeque& list);
}

#endif

