/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: NetComm.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef _NetCommSocket_H
#define _NetCommSocket_H

#include "ez_libs/ez_socket/ez_socket.h"

#define SOCK_SUCCESS  0
#define SOCK_FAIL   -1

#define TIMEOUT    0

#ifndef SOCKET
#define SOCKET int
#endif

SOCKET UdpSocketCreate(int port,int nAllowBroadcast);   //UDP SOCKET
SOCKET TcpSocketCreate(int nBindPort,int nIsReusePort);   //TCP SOCKET

void CloseSocket(SOCKET socket);                          //SOCKET

int UdpSocketSend(SOCKET socket,char* strRemoteIP,int nRemotePort,char* sendData,long nDataLen);         //UDP
int UdpSocketRecv(SOCKET socket,char* recvBuf,long nBufSize,struct sockaddr_in* sourceAddr,int nTimeout);  //UDP

int TcpSocketConnect(SOCKET socket,char* strRemoteIP,int nRemotePort,int nTimeout);     //TCP
int TcpSocketSend(SOCKET socket,char* sendData,long nDataLen);                         //TCP
int TcpSocketRecv(SOCKET socket,char* recvBuf,long nBufSize,int nTimeout);             //TCP



#endif

