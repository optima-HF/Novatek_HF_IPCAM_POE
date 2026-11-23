/*
* Copyright (c) 2007, 
* All rights reserved.
*
* TPTCPClient.h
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
#ifndef _TPTCPClient_H_
#define _TPTCPClient_H_

#include "ITPObject.h"

namespace CommonLib
{
    class ITPListener;

    class TPTCPClient : public ITPObject
    {
    public:
        TPTCPClient(ITPListener *tcpclientapp, int engineId = 0);
        virtual ~TPTCPClient();

    public:
        /**  */
        virtual int Close(void);

        /** 
        * socket
        * 50ms
        * socketINVALID_SOCKET
        */
        virtual int Connect(const char* ip, int port);    

        /**  */
        virtual int Connect(const char* localIp, int localPort, const char* remoteIp, int remotePort);

		//tcpserverclientconnection
		virtual int ConnectPeer(int iSocket, unsigned int iIp, unsigned short usPort);

        /**  */
        virtual int Send(int id, const char *pBuf, size_t iBufLen);

        /** select */
        virtual int Heartbeat(void);

        ///implementation
        virtual size_t GetBufferDataLen();
        virtual void DumpBufferdData();

		virtual int SendRawStream(int id, const char *pBuf, size_t iBufLen);
    private:

        int sendInside(int id, const char *pBuf, size_t iBufLen);
        int closeInside();

        DataDeque    _dataList;    /**<  */
    };

}

#endif

