#ifndef __WEBSERVERMANAGER_H___
#define __WEBSERVERMANAGER_H___

#include "MultiTask/Thread.h"
#include <pthread.h>

struct HttpConn;
struct MprDispatcher;
struct MprEvent;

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

	int scheduleEndpointReconfigure(HttpConn *conn);

private:
	void ThreadProc();
	void InitAction();
	int queueEndpointReconfigure(void);
	int applyHttpEndpointConfiguration(int enable, int port);
	int applyHttpsEndpointConfiguration(int enable, int port);
	static void endpointRequestComplete(HttpConn *conn, void *data);
	static void endpointReconfigureEvent(void *data, MprEvent *event);

	//https
	int createHttpsEndpoint(int port);
	//https
	int destroyHttpsEndpoint(void);

	//http
	int createHttpEndpoint(int port);
	//http
	int destroyHttpEndpoint(void);

	MprDispatcher *mEndpointDispatcher;
	pthread_mutex_t mEndpointConfigMutex;
	int mEndpointConfigQueued;
};

#define g_WebServer (*CWebServerManager::instance())

#endif

