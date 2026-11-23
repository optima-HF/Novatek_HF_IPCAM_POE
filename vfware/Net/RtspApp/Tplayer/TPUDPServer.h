/*
* Copyright (c) 2007, 
* All rights reserved.
*
* TPUDPServer.h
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
#ifndef TPUDPSERVER
#define TPUDPSERVER

#include "ITPObject.h"
/*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/
namespace CommonLib
{

    class ITPListener;

    class TPUDPServer : public ITPObject
    {
    public:
        TPUDPServer(ITPListener* callback, int engineId = 0);

        virtual ~TPUDPServer();

        //<Methods>
    public:        
        /** ,id */ 
        virtual int CloseClient(int id);

        /**  */
        virtual int Close();

        /**  */
        virtual int Listen(char* ip, int port);

        /** id */
        virtual int Send(int id, const char * pBuf, size_t iBufLen);
		virtual int SendRawStream(int id, const char *pBuf, size_t iBufLen) {return 0;}

        /**  */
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

