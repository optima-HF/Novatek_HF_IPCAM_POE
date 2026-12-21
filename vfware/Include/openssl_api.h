/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: openssl_api.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __OPENSSL_API_H__
#define __OPENSSL_API_H__

#ifdef __cplusplus
extern "C"
{
#endif

void* OpensslStart(const char *cert, const char *key);
void OpensslStop(void *handle);
void OpensslFree(void *handle, int socket);
int OpensslRead(void *handle, int socket, const char* pData,int len);
int OpensslWrite(void *handle, int socket, const char* pData,int len);

#ifdef __cplusplus
};
#endif


#endif
