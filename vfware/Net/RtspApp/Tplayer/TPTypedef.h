/*
* Copyright (c) 2007, 
* All rights reserved.
*
* TPTypedef.h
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
#ifndef _TPETYPEDEF_H_
#define _TPETYPEDEF_H_

#include <vector>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <sys/types.h>

#ifndef WIN32
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <netinet/tcp.h>		/* TCP_NODELAY */
#include <pthread.h>
#include	<arpa/inet.h>	/* inet(3) functions */
#define closesocket(S) close(S)
#endif

#include	<errno.h>
#include	<fcntl.h>		/* for nonblocking */

namespace CommonLib
{
    #define REVBUF_LEN  1024
    #define KEEP_ALIVE_TIME     180  //3 Min

    #ifndef WIN32
    #define INVALID_SOCKET -1
    #endif

    #define MAX_ACCEPT_DLGS  20

    typedef enum
    {
        TP_ERROR_UNSUPPORT = -128,

        //...
        TP_INVALID_PARAM,    /**<  */
        TP_OUTOF_RANGE,      /**<  */
        TP_MEM_ERROR,        /**<  */

        TP_INVALID_ADDRESS = -10,
        TP_SELF = -11,      //for backward compliance

        //
        TP_ERROR_BASE = -1,
		TP_NODATA_TRANS = -2,
        TP_NORMAL_RET = 0
    }ERR_TYPE;

    typedef struct _client_info
    {
        unsigned int ip;        /**< Peer ip */
        unsigned short port;    /**< Peer port */
        int socket;             /**< corresponding socket *//*Clientsocket*/
        int online;             /**< 1:online 0:offline */
        unsigned int timemark;  /**< Timemarks */
        unsigned long long generation; /**< fd lifetime token */
    }ClientInfo;

    /*
    * .sendDataRow
    * data,onSendDataAck.
    */
    class DataRow
    {
    public:
        const char* data;       /**<  */
        size_t      len;        /**<  */

        int id;                 /**< id */
        int sequence;           /**<  */
    };

    /** ITPObject.h */
    typedef enum
    {
        TP_SEND = 1,
        TP_RECEIVE
    } TPType;
}


#endif
