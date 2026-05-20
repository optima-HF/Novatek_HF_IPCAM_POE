#ifndef __WEBSERVERMANAGER_H___
#define __WEBSERVERMANAGER_H___

#include "MultiTask/Thread.h"

#define APP_LANGUAGE  100
#define HTTPD_HOME_PAGE_NAME	"login.htm" /**/
#define HTTPD_DOCUMENT_ROOT		"/mnt/web/tzm" /**/
#define WEB_LANGUAGE_DIR		"/mnt/custom" /**/

class CWebServerManager : public CThread
{
public:
	PATTERN_SINGLETON_DECLARE(CWebServerManager);
	CWebServerManager();
	~CWebServerManager();
public:
	int Start();
	int Stop();

	//  HTTPS
	int httpsManagerConfigure(int enable, int port);
	//  HTTP
	int httpManagerConfigure(int enable, int port);

private:
	void ThreadProc();
	void InitAction();

	//https
	int createHttpsEndpoint(int port);
	//https
	int destroyHttpsEndpoint(void);

	//http
	int createHttpEndpoint(int port);
	//http
	int destroyHttpEndpoint(void);

};

#define g_WebServer (*CWebServerManager::instance())

#endif

