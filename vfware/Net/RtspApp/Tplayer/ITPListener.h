/*
* Copyright (c) 2007, 
* All rights reserved.
*
* ITPListener.h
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
#ifndef _ITPLISTENER_H_
#define _ITPLISTENER_H_

#include <stdlib.h>

namespace CommonLib
{
    class ITPListener
    {
    public: 
        /** dummy virtual destructor */
        virtual ~ITPListener(){};

        /** 
        * 
        * 
        * @c len
        *
        * @warning @c connId,id,id
        * ()
        * ID
        * connId
        */
        virtual int onData(int engineId, int connId, const char* data, size_t len) = 0;

        /**  */
        virtual int onClose(int engineId, int connId) = 0;

        /** 01 */
        virtual int onConnect(int engineId, int connId, const char* ip, int port) = 0;

        /** 
        * ,heartbeat,
        * ID,..
        *
        * idITPObjectSend.
        * ITPObject()
        * ()
        *
        * @remarks 
        *          
        */
        virtual int onSendDataAck(int engineId, int connId, int id) = 0;

        /** 
        * @brief 
        *
        * @c onSendDataAck
        * 
        *
        * @remarks 
        *  
        */
        virtual int onSendDataFail(int engineId, int connId, int id) = 0;
    };
}

#endif	//_ITPLISTENER_H_

