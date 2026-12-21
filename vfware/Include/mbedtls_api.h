/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: mbedtls_api.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __MBEDTLS_API_H__
#define __MBEDTLS_API_H__

#ifdef __cplusplus
extern "C"
{
#endif

	void* MbedtlsStart(const char* cert, const char* key);
	void MbedtlsStop(void* handle);
	void MbedtlsFree(void* handle, int socket);
	int MbedtlsRead(void* handle, int socket, const char* pData, int len);
	int MbedtlsWrite(void* handle, int socket, const char* pData, int len);

#ifdef __cplusplus
};
#endif


#endif