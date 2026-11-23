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