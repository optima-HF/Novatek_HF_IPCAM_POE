#ifndef __CURL_HTTP_H__
#define __CURL_HTTP_H__

#include "Configs/ConfigBase.h"

using std::string;

typedef size_t (*pDowdloadFileCB)(void *ptr, size_t size, size_t nmemb, FILE *stream);


class LibCurlHttp
{
public:
    LibCurlHttp();
	static bool Get(const string &url, string &jsonRlt, string &contentType, string &retMsg);
	static bool Post(const string &url, const string &requestJson, string &jsonRlt, string &contentType, string &retMsg);
	static bool Put(const string &url, const string &requestJson, string &jsonRlt, string &contentType, string &retMsg);
	static bool CurlHttpDownLoadFile(const string& url, const string &fileName);
	static bool CurlHttpDownLoadFileWithCallBack(const string& url, const string &fileName, pDowdloadFileCB cb, int timeout);

	static bool HttpApi_GetRoutePublicIP(string &ip);

};


#endif