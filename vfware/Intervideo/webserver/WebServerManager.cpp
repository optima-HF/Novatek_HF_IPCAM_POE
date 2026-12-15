#include "Intervideo/webserver/WebServerManager.h"
#include "Intervideo/webserver/CGIHandler.h"
#ifdef _FUN_SD_RECORD
#include "Functions/SDRecord.h"
#endif

#include "Intervideo/webserver/appweb/appweb.h"
#include "Intervideo/webserver/appweb/mpr.h"
#include "Intervideo/webserver/appweb/http.h"
#include "Intervideo/Onvif/Onvif_Server_SDK.h"
#include <signal.h>
#include <pthread.h>
extern "C" {
#include "APIs/sysConfig.h"
}


static HttpEndpoint *httpEndpoint = 0;    // Current HTTP endpoint
static int          httpEnabled = 0;      // Current HTTP status

static HttpEndpoint *httpsEndpoint = 0;    // Current HTTPS endpoint
static MprSsl       *sslConfig = 0;        // SSL configuration
static int          httpsEnabled = 0;      // Current HTTPS status

static void updateHostSecureEndpoint(void)
{
    HttpHost *host = httpGetDefaultHost();

    if (!host) {
        return;
    }
    httpSetHostSecureEndpoint(host, httpsEndpoint);
    if (httpsEndpoint) {
        printf("Host secure endpoint updated for redirect, port %d\n", httpsEndpoint->port);
    } else {
        printf("Host secure endpoint cleared\n");
    }
}

PATTERN_SINGLETON_IMPLEMENT(CWebServerManager);
CWebServerManager::CWebServerManager():CThread("WebServerManager", TP_DEFAULT),
    mEndpointDispatcher(0), mEndpointConfigQueued(0)
{
    pthread_mutex_init(&mEndpointConfigMutex, NULL);
}

CWebServerManager::~CWebServerManager()
{
    pthread_mutex_destroy(&mEndpointConfigMutex);
	_printd("~CWebServerManager");
}

VD_INT32 CWebServerManager::Start()
{
	CreateThread();

	return 0;
}
VD_INT32 CWebServerManager::Stop()
{
	_printd("CWebServer :: Stop ");

	return 0;
}

int CWebServerManager::scheduleEndpointReconfigure(HttpConn *conn)
{
    if (!conn) {
        return -1;
    }
    return httpCreateEvent(conn->seqno, endpointRequestComplete, this);
}

void CWebServerManager::endpointRequestComplete(HttpConn *conn, void *data)
{
    CWebServerManager *manager = (CWebServerManager *) data;

    UNUSED(conn);
    if (manager && manager->queueEndpointReconfigure() < 0) {
        printf("Cannot queue deferred endpoint reconfiguration\n");
    }
}

int CWebServerManager::queueEndpointReconfigure(void)
{
    MprEvent *event;

    if (!mEndpointDispatcher) {
        printf("Endpoint configuration dispatcher is not ready\n");
        return -1;
    }
    pthread_mutex_lock(&mEndpointConfigMutex);
    if (mEndpointConfigQueued) {
        pthread_mutex_unlock(&mEndpointConfigMutex);
        return 0;
    }
    mEndpointConfigQueued = 1;
    /*
     * mprCreateEvent creates a one-shot event unless MPR_EVENT_CONTINUOUS is
     * requested. Do not use mprCreateTimerEvent here: it is continuous and a
     * stale callback would reapply an already completed port change.
     */
    event = mprCreateEvent(mEndpointDispatcher, "endpointReconfigure", 250,
        (void *) endpointReconfigureEvent, this, MPR_EVENT_STATIC_DATA);
    if (!event) {
        mEndpointConfigQueued = 0;
        pthread_mutex_unlock(&mEndpointConfigMutex);
        return -1;
    }
    pthread_mutex_unlock(&mEndpointConfigMutex);
    return 0;
}

void CWebServerManager::endpointReconfigureEvent(void *data, MprEvent *event)
{
    CWebServerManager *manager = (CWebServerManager *) data;
    CConfigNetCommon httpConfig;
    CConfigNetHttps httpsConfig;
    CONFIG_NET_COMMON &http = httpConfig.getConfig();
    CONFIG_NET_HTTPS &https = httpsConfig.getConfig();
    int oldHttpPort;
    int oldHttpsPort;
    int httpResult;
    int httpsResult;

    if (!manager || !event) {
        return;
    }
    pthread_mutex_lock(&manager->mEndpointConfigMutex);
    manager->mEndpointConfigQueued = 0;
    pthread_mutex_unlock(&manager->mEndpointConfigMutex);

    /*
     * Both front-end PUTs have completed by now. Read the latest committed
     * values once, then apply HTTP and HTTPS serially on this dispatcher.
     */
    httpConfig.update();
    httpsConfig.update();
    oldHttpPort = httpEndpoint ? httpEndpoint->port : -1;
    oldHttpsPort = httpsEndpoint ? httpsEndpoint->port : -1;

    httpResult = manager->applyHttpEndpointConfiguration(http.bHttpEnable, http.HttpPort);
    if (httpResult < 0) {
        printf("Deferred HTTP endpoint update failed for port %d\n", http.HttpPort);
    } else if (oldHttpPort != http.HttpPort) {
        g_onvif_server_init.OnUpdateNetInfo();
    }

    httpsResult = manager->applyHttpsEndpointConfiguration(https.enable, https.port);
    if (httpsResult < 0) {
        printf("Deferred HTTPS endpoint update failed for port %d\n", https.port);
    } else if (oldHttpsPort != https.port && httpsEndpoint) {
        updateHostSecureEndpoint();
    }
}

/*
*    HTTP (enable/disable and set port)
*/
int CWebServerManager::applyHttpEndpointConfiguration(int enable, int port)
{
   if (enable) {
        // Enable HTTP
        if (httpEnabled && httpEndpoint && httpEndpoint->port == port) {
            printf("HTTP already enabled on port %d \n", port);
            return 0;  // Already enabled on same port
        }

        /*  destroy+create / */
        if (httpEnabled && httpEndpoint && httpEndpoint->port != port) {
            if (httpSetEndpointAddress(httpEndpoint, "0.0.0.0", port) == 0) {
                printf("HTTP listen port changed to %d (httpSetEndpointAddress)\n", port);
                httpEnabled = 1;
                return 0;
            }
            printf("httpSetEndpointAddress failed for HTTP, recreating endpoint\n");
        }
       
        // Create or recreate endpoint
        if (createHttpEndpoint(port) < 0) {
            httpEnabled = 0;
            return -1;
        }
        
        httpEnabled = 1;
        printf("HTTP enabled on port %d \n", port);        
        
    } else {
        // Disable HTTP
        if (httpEnabled && httpEndpoint) {
            destroyHttpEndpoint();
            httpEnabled = 0;
            printf("HTTP disabled Success\n");
        }
    }
    
    return 0;
}

/*
*    HTTPS (enable/disable and set port)
*/
int CWebServerManager::applyHttpsEndpointConfiguration(int enable, int port)
{
    if (enable) {
        // Enable HTTPS
        if (httpsEnabled && httpsEndpoint && httpsEndpoint->port == port) {
            printf("HTTPS already enabled on port %d \n", port);
            return 0;  // Already enabled on same port
        }

        /*  destroy+create / */
        if (httpsEnabled && httpsEndpoint && httpsEndpoint->port != port) {
            if (httpSetEndpointAddress(httpsEndpoint, "0.0.0.0", port) == 0) {
                printf("HTTPs listen port changed to %d (httpSetEndpointAddress)\n", port);
                httpsEnabled = 1;
                updateHostSecureEndpoint();
                return 0;
            }
            printf("httpSetEndpointAddress failed for HTTPs, recreating endpoint\n");
        }

        HttpHost *host;
        HttpRoute *route;
        host = httpGetDefaultHost();
        if (host && host->defaultRoute) {
            route = host->defaultRoute;
            if (route->ssl && !sslConfig) {  // sslConfig
                // Clone the existing SSL configuration instead of creating new one
                sslConfig = mprCloneSsl(route->ssl);
                if (!sslConfig) {
                    printf("Failed to clone SSL configuration\n");
                    return -1;
                }
                printf("Reusing SSL configuration from config file\n");
                printf("Certificate: %s\n", route->ssl->certFile ? route->ssl->certFile : "none");
                printf("Key: %s\n", route->ssl->keyFile ? route->ssl->keyFile : "none");
            } else if (route->ssl && sslConfig) {
                printf("SSL configuration already exists, reusing existing one\n");
            } else {
                printf("No SSL configuration found in default host\n");
            }
        }
        if (createHttpsEndpoint(port) < 0) {
            httpsEnabled = 0;
            return -1;
        }
        
        httpsEnabled = 1;
        printf("HTTPS enabled on port %d \n", port);
        
    } else {
        // Disable HTTPS
        if (httpsEnabled && httpsEndpoint) {
            destroyHttpsEndpoint();
            httpsEnabled = 0;
            printf("HTTPS disabled Success\n");
        }
    }
    
    return 0;
}

int CWebServerManager::createHttpEndpoint(int port)
{
    HttpHost *host;
    
    if (httpEndpoint) {
        printf("HTTP endpoint already exists, destroying old one\n");
        destroyHttpEndpoint();
    }
    
    if ((httpEndpoint = httpCreateEndpoint("0.0.0.0", port, mEndpointDispatcher)) == 0) {
        printf("Cannot create HTTP endpoint on port %d \n", port);
        return -1;
    }
    
    // Add default host
    host = httpGetDefaultHost();
    if (!host) {
        httpDestroyEndpoint(httpEndpoint);
        httpEndpoint = 0;
        return -1;
    }
    httpAddHostToEndpoint(httpEndpoint, host);
    
    
    // Start endpoint
    if (httpStartEndpoint(httpEndpoint) < 0) {
        httpDestroyEndpoint(httpEndpoint);
        httpEndpoint = 0;
        return -1;
    }
    
    printf("HTTP endpoint started on port %d \n", port);
    return 0;
}

int CWebServerManager::createHttpsEndpoint(int port)
{
    HttpHost *host;
    
    if (httpsEndpoint) {
        printf("HTTPS endpoint already exists, destroying old one\n");
        destroyHttpsEndpoint();
    }
    
    if ((httpsEndpoint = httpCreateEndpoint("0.0.0.0", port, mEndpointDispatcher)) == 0) {
        printf("Cannot create HTTPS endpoint on port %d \n", port);
        return -1;
    }
    
    // Add default host
    host = httpGetDefaultHost();
    if (!host) {
        httpDestroyEndpoint(httpsEndpoint);
        httpsEndpoint = 0;
        return -1;
    }
    httpAddHostToEndpoint(httpsEndpoint, host);
    
    // Secure with SSL
    if (!sslConfig) {
        printf("SSL configuration is NULL, cannot secure HTTPS endpoint\n");
        httpDestroyEndpoint(httpsEndpoint);
        httpsEndpoint = 0;
        return -1;
    }
    
    if (httpSecureEndpoint(httpsEndpoint, sslConfig) < 0) {
        printf("Failed to secure HTTPS endpoint\n");
        httpDestroyEndpoint(httpsEndpoint);
        httpsEndpoint = 0;
        return -1;
    }
    
    // Start endpoint
    if (httpStartEndpoint(httpsEndpoint) < 0) {
        printf("Cannot start HTTPS endpoint\n");
        httpDestroyEndpoint(httpsEndpoint);
        httpsEndpoint = 0;
        return -1;
    }
    
    updateHostSecureEndpoint();
    printf("HTTPS endpoint started on port %d \n", port);
    return 0;
}

int CWebServerManager::destroyHttpEndpoint(void)
{
    if (!httpEndpoint) {
        return 0;
    }
    
    printf("Stopping HTTP endpoint on port %d \n", httpEndpoint->port);  
    
    httpStopEndpoint(httpEndpoint);
    httpDestroyEndpoint(httpEndpoint);
    httpEndpoint = 0;
    
    return 0;
}

int CWebServerManager::destroyHttpsEndpoint(void)
{
    if (!httpsEndpoint) {
        return 0;
    }
    
    printf("Stopping HTTPS endpoint on port %d \n", httpsEndpoint->port);

    httpStopEndpoint(httpsEndpoint);
    httpDestroyEndpoint(httpsEndpoint);
    httpsEndpoint = 0;
    updateHostSecureEndpoint();
    
    return 0;
}

void CWebServerManager::ThreadProc()
{
    Mpr         *mpr;
    //int         rc;

    //rc = MPR_ERR_CANT_CREATE;
    if ((mpr = mprCreate(0, NULL, MPR_USER_EVENTS_THREAD)) == 0) {
        mprError("Cannot create runtime");
        return;
    }
    if (httpCreate(HTTP_CLIENT_SIDE | HTTP_SERVER_SIDE) == 0) {
        mprError("Cannot create the HTTP services");
        return;
    }
    mprStart();

    if ((mEndpointDispatcher = mprCreateDispatcher("endpointReconfigure",
            MPR_DISPATCHER_IMMEDIATE)) == 0) {
        mprError("Cannot create endpoint configuration dispatcher");
        return;
    }
	
    if (maParseConfig(ME_CONFIG_FILE) < 0) {
        mprError("Cannot parse the config file %s", ME_CONFIG_FILE);
        return;
    }

    signal(SIGPIPE, SIG_IGN);

    HttpHost *host;
    HttpRoute *route;
    // Try to reuse SSL configuration from config file
    host = httpGetDefaultHost();
    if (host && host->defaultRoute) {
        route = host->defaultRoute;
        if (route->ssl && !sslConfig) {  // sslConfig
            // Clone the existing SSL configuration instead of creating new one
            sslConfig = mprCloneSsl(route->ssl);
            printf("Reusing SSL configuration from config file\n");
            printf("Certificate: %s\n", route->ssl->certFile ? route->ssl->certFile : "none");
            printf("Key: %s\n", route->ssl->keyFile ? route->ssl->keyFile : "none");
        }
    }

    CConfigNetCommon pNetCfg;
	pNetCfg.update();
	CONFIG_NET_COMMON& cfgnet = pNetCfg.getConfig();

	if(cfgnet.bHttpEnable)
	{
	    printf(" create endpoint\n");
	    // httpDestroyEndpoint(httpLookupEndpoint(0, -1));
	    httpEndpoint = httpCreateEndpoint(0, cfgnet.HttpPort, mEndpointDispatcher);
	    // httpEndpoint = httpCreateEndpoint(0, 80, NULL);
	    if (!httpEndpoint) {
	        printf("HTTP Cannot Create Endpoint, port:%d", cfgnet.HttpPort);
	    } else {
	        // HTTP
	        httpAddHostToEndpoint(httpEndpoint, host);
	        printf("HTTP endpoint created successfully on port %d, endpoint: %p\n", cfgnet.HttpPort, httpEndpoint);
	    }
	}

	CConfigNetHttps httpsconfig;
	httpsconfig.update();
	CONFIG_NET_HTTPS &cfghttps = httpsconfig.getConfig();
    if(cfghttps.enable)
    {
        // if(strcmp(get_support_product_module(),"HIPC-T4114-DLSG-R1")!=0)
        {
            printf("Creating HTTPS endpoint on port %d\n", cfghttps.port);
            printf("SSL config: %p\n", sslConfig);
            if (sslConfig) {
                printf("Certificate: %s\n", sslConfig->certFile ? sslConfig->certFile : "none");
                printf("Key: %s\n", sslConfig->keyFile ? sslConfig->keyFile : "none");
            }
            
            httpsEndpoint = httpCreateEndpoint(0, cfghttps.port, mEndpointDispatcher);
            printf("httpCreateEndpoint returned: %p\n", httpsEndpoint);
            
            if (!httpsEndpoint) {
                printf("HTTPS Cannot Create Endpoint, port:%d, error: %s\n", cfghttps.port, strerror(errno));
            }

            //  HTTPS 
            // 1. 
            httpAddHostToEndpoint(httpsEndpoint, host);

            // 2.  SSL
            if (httpSecureEndpoint(httpsEndpoint, sslConfig) < 0) {
                printf("Cannot secure HTTPS endpoint");
                return;
            }
            updateHostSecureEndpoint();

            // if ((wssEndpoint = httpCreateEndpoint(0, 8443, NULL)) == 0) {
            //     printf("Cannot create WSS endpoint on port 8443 !!!\n");
            // }
            // //  WSS 
            // // 1. 
            // httpAddHostToEndpoint(wssEndpoint, host);
            // // 2.  SSL
            // if (httpSecureEndpoint(wssEndpoint, sslConfig) < 0) {
            //     mprError("error wss", 0, "Cannot secure WSS endpoint on port 8443");
            //     return;
            // }
        }
    }

	InitAction();

    VD_HANDLE   m_Thread;   
    if (ThreadCreate(&m_Thread, sessionIdThreadBody, this, TP_WEB, 0, "sessionId") != 0){
        tracef("create thread failed. \n");
    }

    printf("About to start all endpoints, HTTP endpoint: %p, HTTPS endpoint: %p\n", httpEndpoint, httpsEndpoint);
    printf("HTTP endpoint port: %d, HTTPS endpoint port: %d\n", 
           httpEndpoint ? httpEndpoint->port : -1, 
           httpsEndpoint ? httpsEndpoint->port : -1);
    
    if (httpStartEndpoints() < 0) {
        printf("Cannot start the web server");
        return;
    }
    printf("All endpoints started successfully\n");

    httpEnabled = httpEndpoint ? 1 : 0;
    httpsEnabled = httpsEndpoint ? 1 : 0;

    mprServiceEvents(-1, 0);
    mprDestroy();
    

}
/*
 * Wildcard action lookup (replaces the hard-coded prefix table of the previous libhttp's startAction).
 * httpDefineAction() keys such as "/CGI/Preview/prevcover/channels/*" are exact hash keys; the request
 * path (".../channels/0") is mapped to its key here. Called only after the exact lookup failed.
 * Order matters and matches the previous library.
 */
static const char *WebActionMap(const char *path)
{
    static const struct { const char *prefix; const char *key; } tbl[] = {
        { "/CGI/PTZ/rs485/channels/",            "/CGI/PTZ/rs485/channels/*" },
        { "/CGI/Encode/encode/channels/",        "/CGI/Encode/encode/channels/*" },
        { "/CGI/Alarm/motion/channels/",         "/CGI/Alarm/motion/channels/*" },
        { "/CGI/Alarm/blind/channels/",          "/CGI/Alarm/blind/channels/*" },
        { "/CGI/Alarm/alarmin/channels/",        "/CGI/Alarm/alarmin/channels/*" },
        { "/CGI/Alarm/region/channels/",         "/CGI/Alarm/region/channels/*" },
        { "/CGI/Alarm/crossline/channels/",      "/CGI/Alarm/crossline/channels/*" },
        { "/CGI/Preview/prevcover/channels/",    "/CGI/Preview/prevcover/channels/*" },
        { "/CGI/Preview/colorset/channels/",     "/CGI/Preview/colorset/channels/*" },
        { "/CGI/Preview/texttitle/channels/",    "/CGI/Preview/texttitle/channels/*" },
        { "/CGI/Record/record/channels/",        "/CGI/Record/record/channels/*" },
        { "/CGI/Record/snapshot/channels/",      "/CGI/Record/snapshot/channels/*" },
    };
    if (!path) return path;
    for (unsigned i = 0; i < sizeof(tbl) / sizeof(tbl[0]); i++) {
        if (!strncmp(path, tbl[i].prefix, strnlen(tbl[i].prefix, 128))) return tbl[i].key;
    }
    if (!strncmp(path, "/CGI/", 5) && strstr(path, "/channels/")) return "/CGI/*/channels/*";
    if (!strncmp(path, "/CGI/UserManager/users/", 23))          return "/CGI/UserManager/users/*";
    if (!strncmp(path, "/CGI/UserManager/groups/", 24))         return "/CGI/UserManager/groups/*";
    if (!strncmp(path, "/CGI/UserManager/user_autority/", 31))  return "/CGI/UserManager/user_autority/*";
    if (!strncmp(path, "/CGI/Log/dellog/", 16))                 return "/CGI/Log/dellog/*";
    if (!strncmp(path, "/ISAPI/", 7))                           return "/ISAPI/*";
    if (!strncmp(path, "/onvif/", 7))                           return "/onvif/*";
    return path;
}

void CWebServerManager::InitAction()
{
    httpSetActionMap(WebActionMap);
    /*
    CGIHandler.cppemAuthorityList,!!!!!
    */
    //Security
	httpDefineAction("/CGI/Security/sessionLogin", sessionLogin);
	httpDefineAction("/CGI/Security/SelfExt/userCheck", userCheck);
	httpDefineAction("/CGI/Security/sessionHeartbeat", sessionHeartbeat);
	httpDefineAction("/CGI/Security/DeviceInitCheck", DeviceInitCheck);
    httpDefineAction("/CGI/Security/DeviceInitOption", DeviceInitOption);
    httpDefineAction("/CGI/Security/Lougout", Lougout);
    httpDefineAction("/CGI/Security/sessionForget", sessionForget);
	httpDefineAction("/CGI/Security/SelfExt/forgetCheck", forgetCheck);
	//Ability
	httpDefineAction("/CGI/Ability/abilitysystemfunction", abilitysystemfunction);
	httpDefineAction("/CGI/Ability/abilitycomm", abilitycomm);
    httpDefineAction("/CGI/Ability/abilityptz", abilityptz);
	httpDefineAction("/CGI/Ability/abilityuart", abilityuart);
	httpDefineAction("/CGI/Ability/abilitycamera", abilitycamera);
	httpDefineAction("/CGI/Ability/devdesc", devdesc);
	httpDefineAction("/CGI/Ability/abilityencode", abilityencode);
	httpDefineAction("/CGI/Ability/abilityencodefps", abilityencodefps);
	//General
	httpDefineAction("/CGI/General/initgeneral", initgeneral);
	httpDefineAction("/CGI/General/supportlanguage", supportlanguage);
	httpDefineAction("/CGI/General/general", GeneralConfig);
	httpDefineAction("/CGI/General/location", LocationConfig);
	httpDefineAction("/CGI/General/coordinate", CoordinateConfig);
	httpDefineAction("/CGI/General/ntp", NtpConfig);
    httpDefineAction("/CGI/General/ntpserver", ntpserver);
	httpDefineAction("/CGI/General/time", Gettime);
    httpDefineAction("/CGI/General/timezone", TimeZoneConfig);
	httpDefineAction("/CGI/General/autoMaintainConfig", AutoMaintainConfig);
	httpDefineAction("/CGI/General/guiset", guiset);
	httpDefineAction("/CGI/General/videoout", videoout);
	httpDefineAction("/CGI/General/week", Week);
    httpDefineAction("/CGI/General/security", Security);
	httpDefineAction("/CGI/General/reboot", Reboot);
	httpDefineAction("/CGI/General/restore", Restore);
	httpDefineAction("/CGI/General/OneClickrestore", OneClickRestore);
	httpDefineAction("/CGI/General/default", DefaultCfg);
	httpDefineAction("/CGI/General/FacereCognition", FacereCognition);
    httpDefineAction("/CGI/General/FaceMetaData", FaceMetaData);
    httpDefineAction("/CGI/General/PromptMusic", PromptMusic);
    httpDefineAction("/CGI/General/audioinout", AudioInOutput);
	httpDefineAction("/CGI/General/basicinfo",BasicInfo);
    //Encode
	httpDefineAction("/CGI/Encode/encode/channels/*", EncodeConfig);
    //Net Service API Functions
	httpDefineAction("/CGI/NetService/ipfilter", IpfilterConfig);
	httpDefineAction("/CGI/NetService/ddns", DdnsConfig);//
	httpDefineAction("/CGI/NetService/ddnsstatus", DdnsStatus);
	httpDefineAction("/CGI/NetService/email", EmailConfig);//
	httpDefineAction("/CGI/NetService/emailtest", Emailtest);//
	httpDefineAction("/CGI/NetService/upnp", UpnpConfig);
	httpDefineAction("/CGI/NetService/cloud", CloudConfig);
	httpDefineAction("/CGI/NetService/ftp", FtpConfig);//
	httpDefineAction("/CGI/NetService/ftptest", ftptest);
	httpDefineAction("/CGI/NetService/ftpPath", ftpPath);
	httpDefineAction("/CGI/NetService/pppoe", PppoeConfig);
	httpDefineAction("/CGI/NetService/librtmp", LibRtmpConfig);
	httpDefineAction("/CGI/NetService/rtsp", RtspConfig);
	httpDefineAction("/CGI/NetService/https", HttpsConfig);
    httpDefineAction("/CGI/NetService/httpsport", HttpsPort);
    httpDefineAction("/CGI/NetService/onvif", OnvifConfig);    
	httpDefineAction("/CGI/NetService/certmanager/svrcertinfo", Svrcertinfo);
    httpDefineAction("/CGI/NetService/certmanager/removesvrcert", Removesvrcert);
    httpDefineAction("/CGI/NetService/certmanager/exportrootcert", Exportrootcert);
    httpDefineAction("/CGI/NetService/certmanager/importsvrcert", Importsvrcert);
    httpDefineAction("/CGI/NetService/certmanager/exporsvrtcert", Exporsvrtcert);
	httpDefineAction("/CGI/NetService/otaupgrade", Otaupgrade);
	httpDefineAction("/CGI/NetService/upgradestate", Upgradestate);
	httpDefineAction("/CGI/NetService/httpupgrade", Httpupgrade);
#ifdef SUPPORT_SSH
	httpDefineAction("/CGI/NetService/debug", DebugConfig);
#endif
#ifdef HIFOCUS
	httpDefineAction("/CGI/NetService/webSocket",WebSocketConfig);
	httpDefineAction("/CGI/NetService/infopush", NetPushConfig);
#endif
#ifdef SUPPORT_SNMP
	httpDefineAction("/CGI/NetService/snmp", NetSnmpConfig);
#endif
	httpDefineAction("/CGI/NetService/factory", FactoryConfig);
    //Network
	httpDefineAction("/CGI/Network/netcommon", NetcommonConfig);
    httpDefineAction("/CGI/Network/netcommontest", NetcommonTest);
	httpDefineAction("/CGI/Network/dhcp", DhcpConfig);
	httpDefineAction("/CGI/Network/mtu", MtuConfig);
	httpDefineAction("/CGI/Network/dns", DnsConfig);
    httpDefineAction("/CGI/Network/dahuatcp", DahuaTcp);
    httpDefineAction("/CGI/Network/ipversion", IpversionConfig);
	httpDefineAction("/CGI/Network/ipv6", IPv6Config);
    //NetPlatform
    httpDefineAction("/CGI/NetPlatform/ltcloud", Ltcloud);
    httpDefineAction("/CGI/NetPlatform/umcloud", Umcloud);
    httpDefineAction("/CGI/NetPlatform/cloudstate", Cloudstate);
    httpDefineAction("/CGI/NetPlatform/quickresponsecode", QuickResponseCode);
	httpDefineAction("/CGI/NetPlatform/gb28181", GB28181Config);
	httpDefineAction("/CGI/NetPlatform/rtmp", RTMPConfig);
	httpDefineAction("/CGI/NetPlatform/mobilenetwork", MobileNetwork);
	httpDefineAction("/CGI/NetPlatform/accumsmart", AccumSmartPost);
    httpDefineAction("/CGI/NetPlatform/net4g", Net4gConfig);
    //Alarm
	httpDefineAction("/CGI/Alarm/motion/channels/*", MotionAlarm);
	httpDefineAction("/CGI/Alarm/blind/channels/*", BlindAlarm);
	httpDefineAction("/CGI/Alarm/human/channels/0", HumanAlarm);
	httpDefineAction("/CGI/Alarm/face/channels/0", FaceAlarm);
	httpDefineAction("/CGI/Alarm/alarmin/channels/*", AlarmIn);
	httpDefineAction("/CGI/Alarm/alarmout", AlarmOut);
	httpDefineAction("/CGI/Alarm/abnormal/nodisk", Nodisk);
	httpDefineAction("/CGI/Alarm/abnormal/diskerr", Diskerr);
	httpDefineAction("/CGI/Alarm/abnormal/disknospace", Disknospace);
	httpDefineAction("/CGI/Alarm/abnormal/netdisconn", Netdisconn);
	httpDefineAction("/CGI/Alarm/abnormal/ipconflict", Ipconflict);
	httpDefineAction("/CGI/Alarm/region/channels/*", RegionAlarm);
	httpDefineAction("/CGI/Alarm/crossline/channels/*", TripWireAlarm);
	httpDefineAction("/CGI/Alarm/onekeydisarm", OneKeyDisarm);
	
	//UserManager
	httpDefineAction("/CGI/UserManager/grouplist", Grouplist);
    httpDefineAction("/CGI/UserManager/userlist", Userlist);
    httpDefineAction("/CGI/UserManager/groups/*", GroupConfig);
    httpDefineAction("/CGI/UserManager/users/*", UserConfig);
    httpDefineAction("/CGI/UserManager/user_autority/*", UserAuthority);
	//CameraParam
	httpDefineAction("/CGI/Preview/prevcover/channels/*", Prevcover);
	httpDefineAction("/CGI/Preview/colorset/channels/*", Colorset);
    httpDefineAction("/CGI/Preview/texttitle/channels/0", Texttitle);
    httpDefineAction("/CGI/Preview/roimap/channels/0", RoimapConfig);
    //Custom
	httpDefineAction("/CGI/Custom/comm", CommConfig);
	httpDefineAction("/CGI/Custom/cameraparam", Cameraparam);
	httpDefineAction("/CGI/Custom/cameraispparam", Cameraispparam);
    httpDefineAction("/CGI/Custom/cameraiwhitebalance", CameraWBparam);
	httpDefineAction("/CGI/Custom/cameraprofile", Cameraprofile);
	httpDefineAction("/CGI/Custom/supplyLight", SupplyLight);
	httpDefineAction("/CGI/Custom/CustomSnap", CustomSnap);
	
    httpDefineAction("/CGI/Custom/version", Version);
    // Upgrade
    httpDefineAction("/CGI/Upgrade/init", UpgradeInit);
    #if WEB_UPGRADE_HISTORY
    httpDefineAction("/CGI/Upgrade/Download", UpgradeDownload);
    httpDefineAction("/CGI/Upgrade/finalize", UpgradeFinalize);
    httpDefineAction("/CGI/Upgrade/cancel", UpgradeCancel);
    #endif

	//Video Manager
	httpDefineAction("/CGI/Record/record/channels/*", RecordConfig);
	httpDefineAction("/CGI/Record/filelist", Recordfilelist);
	httpDefineAction("/CGI/Record/schedulelist", RecordScheduleList);
	httpDefineAction("/CGI/Record/snapshot/channels/*", SnapshotConfig);
	httpDefineAction("/CGI/Record/storageinfo", Storageinfo);
	httpDefineAction("/CGI/Record/storageopt", Storageopt);
    httpDefineAction("/CGI/Record/formatstate", Formatstate);
    httpDefineAction("/CGI/Record/diskfull", Diskfull);
    httpDefineAction("/CGI/Record/autodelfile", AutoDelFile);
    //Log
	httpDefineAction("/CGI/Log/loglist", LogList);
	httpDefineAction("/CGI/Log/dellog/*", DelLogList);
    //PTZ fuction
    httpDefineAction("/CGI/PTZ/rs485/channels/0", Rs485Config);
    httpDefineAction("/CGI/PTZ/ptzcfg/channels/0", PtzConfig);
	httpDefineAction("/CGI/PTZ/AFAbility", AFAbility);
	httpDefineAction("/CGI/PTZ/AFControl", AFControl);
    httpDefineAction("/CGI/PTZ/PTZControl", PTZControl);

#ifdef HIFOCUS
    httpDefineAction("/ISAPI/System/time", ISAPI_LocalTime);
	httpDefineAction("/ISAPI/ContentMgmt/InputProxy/channels", ISAPI_ChannelInfo);
    httpDefineAction("/ISAPI/ContentMgmt/Storage/hdd", ISAPI_DiskManagInfo);
    httpDefineAction("/ISAPI/System/deviceInfo", ISAPI_DeviceInfo);
    httpDefineAction("/ISAPI/Snapshot/channels", ISAPI_Snapshot);
    httpDefineAction("/ISAPI/Record/recordinginfo", ISAPI_RecordingInfo);
    httpDefineAction("/ISAPI/Record/storageinfo", ISAPI_StorageInfo);
    httpDefineAction("/ISAPI/Record/sdcardinfo", ISAPI_SdcardInfo);
    httpDefineAction("/ISAPI/System/ntpserver", ISAPI_NtpServer);
    httpDefineAction("/ISAPI/Preview/camname", ISAPI_CamName);
    httpDefineAction("/ISAPI/Preview/camosd", ISAPI_CamOsd);
#endif

#ifdef ONVIFAPPWEB
	httpDefineAction("/onvif/*", OnvifManage);
#endif
	/*
    CGIHandler.cppemAuthorityList,!!!!!
    */
}


