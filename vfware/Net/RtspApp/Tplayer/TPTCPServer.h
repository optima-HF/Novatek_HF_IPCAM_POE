/*
* Copyright (c) 2007, 
* All rights reserved.
*
* TPTCPServer.h
* 
* TCP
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
#ifndef TPTCPSERVER
#define TPTCPSERVER

#include "ITPObject.h"

namespace CommonLib
{
    class ITPListener;

    class TPTCPServer : public ITPObject
    {
    public:
        TPTCPServer(ITPListener* tcpserverapp, int engineId = 0);
        virtual ~TPTCPServer();

        /** IP, */
        bool GetPeerAddr(int clientId, unsigned long& ip, unsigned short& port);

    public: 
        /** ,id */ 
        virtual int CloseClient(int id);
        int CloseClientChecked(int id, unsigned long long generation);

        /**  */
        virtual int Close();

        /**  */
        virtual int Listen(char* ip, int port);

        /** id */
        virtual int Send(int id, const char *pBuf, size_t iBufLen);
        int ReserveSendSequence();
        int SendWithSequence(int id, const char *pBuf, size_t iBufLen,
            int sequence, unsigned long long generation = 0);
		virtual int SendRawStream(int id, const char *pBuf, size_t iBufLen);
        int SendRawStreamChecked(int id, const char *pBuf, size_t iBufLen,
            unsigned long long generation);

        /**  */
        virtual int Heartbeat();

        ///implementation
        virtual size_t GetBufferDataLen();
        virtual void DumpBufferdData();

	public: 
		//SSL/TLS
		void *m_Sslv23Handle;
		
    private:
        int sendInside(int id, const char* pBuf, size_t iBufLen);
        int closeClientInside(int id);
        int closeInside();

        DataQueue    _queue;       /**std::map<int, DataList><  */

		//serverclientconnection
		virtual int ConnectPeer(int iSocket, unsigned int iIp, unsigned short usPort){return -1;}
    };

}

#endif

