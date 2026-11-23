/*
* Copyright (c) 2007, 
* All rights reserved.
*
* TPUDPClient.h
* 
* UDP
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
#ifndef TPUDPCLIENT
#define TPUDPCLIENT

#include "ITPObject.h"

namespace CommonLib
{
    class ITPListener;

    class TPUDPClient : public ITPObject
    {
    public:
        TPUDPClient(ITPListener *callback, int engineId = 0);
        virtual ~TPUDPClient();

    public:
        virtual int Close();

        virtual int Connect(const char* ip, int port);

        virtual int Connect(const char* localIp, int localPort, const char* remoteIp, int remotePort);

        virtual int Send(int id, const char *pBuf, size_t iBufLen);
	virtual int SendRawStream(int id, const char *pBuf, size_t iBufLen);

        virtual int Heartbeat();

        ///implementation
        virtual size_t GetBufferDataLen();
        virtual void DumpBufferdData();
    private:
        int sendInside(int id, const char *pBuf, size_t iBufLen);
        int closeInside();

        DataDeque    _dataList;    /**<  */

		//serverclientconnection
		virtual int ConnectPeer(int iSocket, unsigned int iIp, unsigned short usPort){return -1;}

    };
}

#endif

