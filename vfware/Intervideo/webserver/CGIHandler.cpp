#include "Intervideo/webserver/WebServerManager.h"
#include "Intervideo/webserver/CGIHandler.h"
#include "Configs/ConfigManager.h"
#include "System/UserManager.h"

#include "Intervideo/webserver/CGISetConfigHandler.h"
#include "Intervideo/webserver/appweb/appweb.h"
#include "Intervideo/webserver/WebUtil.h"
#include "System/Version.h"
#include "System/Video.h"
#include "Functions/Alarm.h"
#include "Devices/DevAlarm.h"
#include "APIs/Camera.h"
#include "APIs/Ptz.h"
#include "Functions/Upgrader.h"
#include "Functions/AudioManager.h"
#include "APIs/WatchDog.h"

#include "Main.h"
#include <sys/prctl.h>
#include "Net/Dlg/upnp/UpnpClient.h"
int UpnpClientChangeFlag = 0;

#if defined(FUNC_FTP_UPLOAD)
    #include "Net/Dlg/FtpClient.h"
#endif
#ifdef _USE_SMTP_MODULE
    #include "Net/Dlg/DlgSmtpCli.h"
#endif
#include "System/DevSearch.h"
#include "System/System.h"
#include "Functions/FaceMetaData.h"
#include "Functions/VoicePrompts.h"
#include "Devices/DevAudioIn.h"

//#if defined(_FUN_DDNS_NEW)
#include "Net/Dlg/DlgDDNSCli.h"
//#endif

#include "Net/NetWorkService.h"

#include "Functions/RtsOpensslTool.h"
#include "Configs/ConfigSupport.h"

#ifdef ONVIFNEW

    #include "../onvif/http/http.h"
    #include "../onvif/http/http_parse.h"
    #include "../onvif/onvif/onvif_api.h"
#endif

#ifdef RTMP_CLIENT
#include "RtmpClientThread.h"
#endif

#include "Functions/base64.h"

#ifdef CONNECT_NETWORK_MOBILE
#include "Functions/JiMiMobileNetworkManageThread.h"
#endif

#include "Configs/ConfigOnvif.h"

// #define IPC_APP_UPGRADE_FILE     "/mnt/SDdir/WEB_Upgrade.bin" 	// 16MSD
#define IPC_APP_UPGRADE_FILE     "/var/WEB_Upgrade.bin" 	// 16MSD
#define WEB_PIPE_PATH "/var/Cloud/webfifo" //daemon

static Upgrade_t g_upgrade;

static int g_productCode = -1;
static int g_customCode = -1;

typedef struct CgiLockUser_S
{
    int isLock;
    char userName[64];
    int leftLockTime; //
    int leftTryTimes; //
}CgiLockUser;
std::vector<CgiLockUser> CgiLockUserVec;

typedef struct CgiLogin_S
{
    int  enable; //
    char userName[64]; //
    char userPass[128]; //SHA-256CGI8DES
    char salt[64]; //32byte,
    char sessionID[32]; //16byte,ID
    char realSessionID[32]; //16byte,ID
    char latestLoginTime[32]; //
    int  timeOutCount; //
}CgiLogin;

std::vector<CgiLogin> CgiLoginVec;

/*
sessionsessionsessionsession
Session,; Session,0;
Session30
*/
void sessionIdThreadBody(void *)
{
    prctl(PR_SET_NAME, "CGISessionId"); 
    SYSTEM_TIME timeNow;
    SYSTEM_TIME loginTime;

    while (1)
    {
        sleep(1);

        if (CgiLockUserVec.size() > 0)
        {
            for (int i = 0; i < CgiLockUserVec.size(); i++)
            {
                CgiLockUserVec[i].leftLockTime--;
                if (CgiLockUserVec[i].leftLockTime <= 0)
                {
                    CgiLockUserVec.erase(CgiLockUserVec.begin() + i);
                }
            }
        }

        if (CgiLoginVec.size() <= 0) continue;

        memset(&timeNow, 0, sizeof(SYSTEM_TIME));
        SystemGetCurrentTime(&timeNow);

        for (unsigned int i = 0; i < CgiLoginVec.size(); i++)
        {
            memset(&loginTime, 0, sizeof(SYSTEM_TIME));
            sscanf(CgiLoginVec[i].latestLoginTime,
                   "%04d-%02d-%02d %02d:%02d:%02d",
                   &loginTime.year,
                   &loginTime.month,
                   &loginTime.day,
                   &loginTime.hour,
                   &loginTime.minute,
                   &loginTime.second
                  );
            if (ABS(time2second(&loginTime, &timeNow)) > 30 * 60)
            {
                //
                if (CgiLoginVec[i].timeOutCount < 60)
                {
                    CgiLoginVec[i].timeOutCount++;
                    continue;
                }
                tracef("login timeout, remove login info. sessionID[%s]. latestLoginTime[%s]\n", CgiLoginVec[i].sessionID, CgiLoginVec[i].latestLoginTime);
                CgiLoginVec.erase(CgiLoginVec.begin() + i);
                i--;
                g_Encode.StartMonitorColor();
            }
        }
    }

    ThreadExit();
}

/*
    auth:      
    writeAuth: NULLauth
    "*""A|B"
    handlerGET
    WEBCGI
*/
typedef struct tagCGI_AUTH_RULE
{
    const char *uri;
    const char *auth;
    const char *writeAuth;
}
CGI_AUTH_RULE;

static void refreshSessionActivity(CgiLogin &loginInfo)
{
    SYSTEM_TIME NetTime;
    memset(&NetTime, 0, sizeof(SYSTEM_TIME));
    SystemGetCurrentTime(&NetTime);
    strlcpy(loginInfo.latestLoginTime, sfmt("%d-%02d-%02d %02d:%02d:%02d",
                                           NetTime.year, NetTime.month, NetTime.day,
                                           NetTime.hour, NetTime.minute, NetTime.second),
            sizeof(loginInfo.latestLoginTime));
    loginInfo.timeOutCount = 0;
}

static CGI_AUTH_RULE emAuthorityList[] =
{
    //Security
    { "/CGI/Security/sessionLogin", "*" },
    { "/CGI/Security/SelfExt/userCheck", "*" },
    { "/CGI/Security/sessionHeartbeat", "*" },
    { "/CGI/Security/DeviceInitCheck", "*" },
    { "/CGI/Security/DeviceInitOption", "*" },
    { "/CGI/Security/Lougout", "*" },
    { "/CGI/Security/sessionForget", "*" },
    { "/CGI/Security/SelfExt/forgetCheck", "*" },
    //Ability
    { "/CGI/Ability/abilitysystemfunction", "*" },
    { "/CGI/Ability/abilitycomm", "*" },
    { "/CGI/Ability/abilityptz", "*" },
    { "/CGI/Ability/abilityuart", "*" },
    { "/CGI/Ability/abilitycamera", "*" },
    { "/CGI/Ability/devdesc", "*" },
    { "/CGI/Ability/abilityencode", "*" },
    { "/CGI/Ability/abilityencodefps", "*" },
    //General
    { "/CGI/General/initgeneral", "SysInfo" },
    { "/CGI/General/supportlanguage", "*", "SysInfo" },
    { "/CGI/General/general", "*", "StorageManager" },
    { "/CGI/General/location", "SysInfo" },
    { "/CGI/General/coordinate", "SysInfo" },
    { "/CGI/General/ntp", "SysInfo" },
    { "/CGI/General/ntpserver", "SysInfo" },
    { "/CGI/General/time", "*", "SysInfo" },
    { "/CGI/General/timezone", "SysInfo" },
    { "/CGI/General/autoMaintainConfig", "SysUpgrade" },
    { "/CGI/General/guiset", "SysInfo" },
    { "/CGI/General/videoout", "EncodeConfig" },
    { "/CGI/General/week", "*", "EncodeConfig" },
    { "/CGI/General/security", "SysInfo" },
    { "/CGI/General/reboot", "SysUpgrade" },
    { "/CGI/General/restore", "SysUpgrade" },
    { "/CGI/General/OneClickrestore", "SysUpgrade" },
    { "/CGI/General/default", "EncodeConfig" },
    { "/CGI/General/FacereCognition", "AlarmIO" },
    { "/CGI/General/FaceMetaData", "AlarmIO" },
    { "/CGI/General/PromptMusic", "AlarmIO" },
    { "/CGI/General/audioinout", "EncodeConfig" },
    { "/CGI/General/basicinfo", "SysInfo" },
    //Encode
    { "/CGI/Encode/encode/channels/*", "EncodeConfig" },
    //Net Service API Functions
    { "/CGI/NetService/ipfilter", "NetConfig" },
    { "/CGI/NetService/ddns", "NetConfig" },
    { "/CGI/NetService/ddnsstatus", "NetConfig" },
    { "/CGI/NetService/email", "NetConfig" },
    { "/CGI/NetService/emailtest", "NetConfig" },
    { "/CGI/NetService/upnp", "NetConfig" },
    { "/CGI/NetService/cloud", "NetConfig" },
    { "/CGI/NetService/ftp", "StorageManager|NetConfig" },
    { "/CGI/NetService/ftptest", "StorageManager|NetConfig" },
    { "/CGI/NetService/ftpPath", "StorageManager|NetConfig" },
    { "/CGI/NetService/pppoe", "NetConfig" },
    { "/CGI/NetService/librtmp", "NetConfig" },
    { "/CGI/NetService/rtsp", "NetConfig" },
    { "/CGI/NetService/https", "NetConfig" },
    { "/CGI/NetService/httpsport", "NetConfig" },
    { "/CGI/NetService/onvif", "NetConfig" },    
    { "/CGI/NetService/certmanager/svrcertinfo", "NetConfig" },
    { "/CGI/NetService/certmanager/removesvrcert", "NetConfig" },
    { "/CGI/NetService/certmanager/exportrootcert", "NetConfig" },
    { "/CGI/NetService/certmanager/importsvrcert", "NetConfig" },
    { "/CGI/NetService/certmanager/exporsvrtcert", "NetConfig" },
    { "/CGI/NetService/otaupgrade", "SysUpgrade" },
    { "/CGI/NetService/upgradestate", "SysUpgrade" },
    { "/CGI/NetService/httpupgrade", "SysUpgrade" },
#ifdef SUPPORT_SSH
    { "/CGI/NetService/debug", "NetConfig" },
#endif
#ifdef HIFOCUS
    { "/CGI/NetService/webSocket", "NetConfig"},
	{ "/CGI/NetService/infopush", "NetConfig"},
#endif
#ifdef SUPPORT_SNMP
    { "/CGI/NetService/snmp", "NetConfig"},
#endif
    { "/CGI/NetService/factory", "NetConfig", "Account" },
//Network
    { "/CGI/Network/netcommon", "SysInfo|NetConfig", "NetConfig" },
    { "/CGI/Network/netcommontest", "NetConfig" },
    { "/CGI/Network/dhcp", "NetConfig" },
    { "/CGI/Network/mtu", "NetConfig" },
    { "/CGI/Network/dns", "NetConfig" },
    { "/CGI/Network/dahuatcp", "NetConfig" },
    { "/CGI/Network/ipversion", "NetConfig" },
    { "/CGI/Network/ipv6", "NetConfig" },
    //NetPlatform
    { "/CGI/NetPlatform/ltcloud", "NetConfig" },
    { "/CGI/NetPlatform/umcloud", "NetConfig" },
    { "/CGI/NetPlatform/cloudstate", "NetConfig" },
    { "/CGI/NetPlatform/quickresponsecode", "NetConfig" },
    { "/CGI/NetPlatform/gb28181", "NetConfig" },
    { "/CGI/NetPlatform/rtmp", "NetConfig" },
    { "/CGI/NetPlatform/mobilenetwork", "NetConfig" },
    { "/CGI/NetPlatform/accumsmart", "NetConfig" },
    { "/CGI/NetPlatform/net4g", "NetConfig" },
    //Alarm
    { "/CGI/Alarm/motion/channels/*", "AlarmIO" },
    { "/CGI/Alarm/blind/channels/*", "AlarmIO" },
    { "/CGI/Alarm/human/channels/0", "AlarmIO" },
    { "/CGI/Alarm/face/channels/0", "AlarmIO" },
    { "/CGI/Alarm/alarmin/channels/*", "AlarmIO" },
    { "/CGI/Alarm/alarmout", "AlarmIO" },
    { "/CGI/Alarm/abnormal/nodisk", "AlarmIO" },
    { "/CGI/Alarm/abnormal/diskerr", "AlarmIO" },
    { "/CGI/Alarm/abnormal/disknospace", "AlarmIO" },
    { "/CGI/Alarm/abnormal/netdisconn", "AlarmIO" },
    { "/CGI/Alarm/abnormal/ipconflict", "AlarmIO" },
    { "/CGI/Alarm/region/channels/*", "AlarmIO" },
    { "/CGI/Alarm/crossline/channels/*", "AlarmIO" },
    { "/CGI/Alarm/onekeydisarm", "AlarmIO" },
    //UserManager
    { "/CGI/UserManager/grouplist", "Account" },
    { "/CGI/UserManager/userlist", "Account" },
    { "/CGI/UserManager/groups/*", "Account" },
    { "/CGI/UserManager/users/*", "Account" },
    // Any authenticated user may read their own authorities. UserAuthority()
    // still requires Account authority when the requested user is someone else.
    { "/CGI/UserManager/user_autority/*", "*" },
    //CameraParam
    { "/CGI/Preview/prevcover/channels/*", "EncodeConfig" },
    { "/CGI/Preview/colorset/channels/*", "EncodeConfig" },
    { "/CGI/Preview/texttitle/channels/0", "EncodeConfig" },
    { "/CGI/Preview/roimap/channels/0", "EncodeConfig" },
    //Custom
    { "/CGI/Custom/comm", "*", "NetConfig" },
    { "/CGI/Custom/cameraparam", "EncodeConfig" },
    { "/CGI/Custom/cameraispparam", "EncodeConfig" },
    { "/CGI/Custom/cameraiwhitebalance", "EncodeConfig" },
    { "/CGI/Custom/cameraprofile", "EncodeConfig" },
    { "/CGI/Custom/supplyLight", "EncodeConfig" },
    { "/CGI/Custom/version", "SysInfo" },
    { "/CGI/Custom/CustomSnap", "EncodeConfig" },
    //Upgrade
    { "/CGI/Upgrade/init", "SysUpgrade" },
    { "/CGI/Upgrade/Download", "SysUpgrade" },
    { "/CGI/Upgrade/finalize", "SysUpgrade" },
    { "/CGI/Upgrade/cancel", "SysUpgrade" },
    
    //Video Manager
    { "/CGI/Record/record/channels/*", "StorageManager" },
    { "/CGI/Record/filelist", "Replay_01" },
    { "/CGI/Record/schedulelist", "Replay_01" },
    { "/CGI/Record/snapshot/channels/*", "EncodeConfig" },
    { "/CGI/Record/storageinfo", "StorageManager" },
    { "/CGI/Record/storageopt", "StorageManager" },
    { "/CGI/Record/formatstate", "StorageManager" },
    { "/CGI/Record/diskfull", "StorageManager" },
    { "/CGI/Record/autodelfile", "StorageManager" },
    //Log
    { "/CGI/Log/loglist", "QueryLog" },
    { "/CGI/Log/dellog/*", "DelLog" },
    //PTZ fuction
    { "/CGI/PTZ/rs485/channels/0", "*", "NetConfig" },
    { "/CGI/PTZ/ptzcfg/channels/0", "*", "NetConfig" },
    { "/CGI/PTZ/AFAbility", "*" },
    { "/CGI/PTZ/AFControl", "Monitor_01" },
    { "/CGI/PTZ/PTZControl", "Monitor_01" },
    { "/onvif/*", "*" },

	//hifocus
    {"/ISAPI/System/time", "*"},
	{"/ISAPI/ContentMgmt/InputProxy/channels", "*"},
    {"/ISAPI/ContentMgmt/Storage/hdd", "*"},
    {"/ISAPI/System/deviceInfo", "*"},
    {"/ISAPI/Snapshot/channels", "*"},
    {"/ISAPI/Record/recordinginfo", "*"},
    {"/ISAPI/Record/storageinfo", "*"},
    {"/ISAPI/Record/sdcardinfo", "*"},
    {"/ISAPI/System/ntpserver", "*"},
    {"/ISAPI/Preview/camname", "*"},
    {"/ISAPI/Preview/camosd", "*"},
	{ NULL, }
};

static bool hasAnyAuthority(const char *userName, const char *authList)
{
    if (!strcmp(authList, "*"))
    {
        return true;
    }

    const char *p = authList;
    while (*p)
    {
        const char *sep = strchr(p, '|');
        size_t len = sep ? (size_t)(sep - p) : strlen(p);
        char auth[32];
        if (len > 0 && len < sizeof(auth))
        {
            memcpy(auth, p, len);
            auth[len] = '\0';
            if (g_userManager.hasAuthorityOf(userName, auth))
            {
                return true;
            }
        }
        if (!sep)
        {
            break;
        }
        p = sep + 1;
    }
    return false;
}

static bool isWriteRequest(HttpConn *conn)
{
    if (strcmp(conn->rx->method, "GET"))
    {
        return true;
    }
    MprJson *params = httpGetParams(conn);
    return params && params->length > 0;
}

#ifdef HIFOCUS
static bool isDateFormatRequest(HttpConn *conn)
{
    MprJson *params = httpGetParams(conn);
    return params && (mprReadJson(params, "iDateFormat") || mprReadJson(params, "iDateSeparator"));
}
#endif

/*
    URL
    true
    false
*/
bool CheckAuth(HttpConn *conn, char *userName)
{

    CGI_AUTH_RULE *map = emAuthorityList;
    while (map->uri)
    {
        const char *star = strstr(map->uri, "*");
        bool uriMatch;
        if (star)
        {
            size_t prefixLen = (size_t)(star - map->uri);
            uriMatch = (strncmp(map->uri, conn->rx->uri, prefixLen) == 0);
        }
        else
        {
            uriMatch = (strcmp(map->uri, conn->rx->uri) == 0);
        }

        if (uriMatch)
        {
            bool isWrite = isWriteRequest(conn);
            const char *requiredAuth = map->auth;
            if (map->writeAuth && isWrite)
            {
                requiredAuth = map->writeAuth;
            }
#ifdef HIFOCUS
            //OSDOSD
            if (isWrite && !strcmp(conn->rx->uri, "/CGI/General/time") && isDateFormatRequest(conn))
            {
                requiredAuth = "EncodeConfig";
            }
#endif

            if (hasAnyAuthority(userName ? userName : "", requiredAuth))
            {
                return true;
            }

            tracef("CheckAuth deny user[%s] %s %s need[%s]\n",
                   userName ? userName : "", conn->rx->method, conn->rx->uri, requiredAuth);
            return false;
        }
        map++;
    }
    return false;
}

/*
    ID,id
    true,MD5userPass
    falserespone
    userPass, NULL
    respone, true():json fale:
*/
bool checkWebSessionIdValid(const char *sessionId)
{
    if (!sessionId || sessionId[0] == '\0')
    {
        return false;
    }

    for (unsigned int i = 0; i < CgiLoginVec.size(); i++)
    {
        if (!CgiLoginVec[i].enable)
        {
            continue;
        }
        if (!strcmp(sessionId, CgiLoginVec[i].realSessionID)
            || !strcmp(sessionId, CgiLoginVec[i].sessionID))
        {
            return true;
        }
    }
    return false;
}

bool getWebSessionUserInfo(const char *sessionId, char *userName, int userNameSize)
{
    if (!sessionId || !sessionId[0] || !userName || userNameSize <= 0)
    {
        return false;
    }

    userName[0] = '\0';
    for (unsigned int i = 0; i < CgiLoginVec.size(); i++)
    {
        if (!CgiLoginVec[i].enable)
        {
            continue;
        }
        if (!strcmp(sessionId, CgiLoginVec[i].realSessionID))
        {
            strlcpy(userName, CgiLoginVec[i].userName, userNameSize);
            return true;
        }
    }

    return false;
}

bool checkSessionIdValid(HttpConn *conn, char *userPass, bool respone)
{
    if (!conn)
    {
        return false;
    }
        char *cookieStr = (conn->rx->cookie);

        char realsessionId[64];
        memset(realsessionId, 0, sizeof(realsessionId));

        char *ptr = NULL;
        if (cookieStr)
        {
            ptr = strstr(cookieStr, "webSessionID=");
        }
        if (ptr)
        {
            strlcpy(realsessionId, ptr + strnlen("webSessionID=",16), sizeof(realsessionId));
        }
        if (cookieStr && strstr(cookieStr, "image.html"))
        {
            g_Encode.StopMonitorColor();
        }
        else
        {
            g_Encode.StartMonitorColor();
        }

        for (unsigned int i = 0; i < CgiLoginVec.size(); i++)
        {
            if (!strcmp(realsessionId, CgiLoginVec[i].realSessionID))
            {
                if (userPass) strlcpy(userPass, CgiLoginVec[i].userPass,sizeof(CgiLoginVec[i].userPass));

                if (!CheckAuth(conn, CgiLoginVec[i].userName))
                {
                    if (respone)
                    {
                        httpSetStatus(conn, 400);
                        httpAddHeaderString(conn, "Content-Type", "application/json");
                        httpAddHeaderString(conn, "Connection", "close");
                        httpAddHeaderString(conn, "Access-Control-Allow-Origin", "http://localhost");
                        httpAddHeaderString(conn, "Access-Control-Allow-Headers", "*");
                        httpAddHeaderString(conn, "Access-Control-Allow-Methods", "GET,PUT,POST,DELETE");
                        MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
                        mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
                        mprWriteJson(jsonResp, "statusCode", "4", MPR_JSON_NUMBER);
                        mprWriteJson(jsonResp, "statusString", LoadWEBMap("Insufficient permissions"), MPR_JSON_STRING);
                        httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
                        httpFinalize(conn);
                    }
                    return false;
                }
                refreshSessionActivity(CgiLoginVec[i]);
                return true;
            }
        }

    if (respone)
    {
        httpSetStatus(conn, 401);
        httpAddHeaderString(conn, "Content-Type", "application/json");
        MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
        mprWriteJson(jsonResp, "StatusCode", "3", MPR_JSON_NUMBER);
        mprWriteJson(jsonResp, "statusString", "Invalid Operation", MPR_JSON_STRING);
        httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
        httpFinalize(conn);
    }

    return false;
}

/*
    
    true,false
    userName, 
*/
bool getCurUserInfo(HttpConn *conn, char *userName)
{
    if (conn)
    {
        char *cookieStr = (conn->rx->cookie);

        char realsessionId[64];
        memset(realsessionId, 0, sizeof(realsessionId));

        char *ptr = NULL;
        if (cookieStr)
        {
            ptr = strstr(cookieStr, "webSessionID=");
        }
        if (ptr)
        {
            strlcpy(realsessionId, ptr + strnlen("webSessionID=",16), 16);
        }

        for (unsigned int i = 0; i < CgiLoginVec.size(); i++)
        {
            if (!strcmp(realsessionId, CgiLoginVec[i].realSessionID))
            {
                if (userName) strlcpy(userName, CgiLoginVec[i].userName,sizeof(CgiLoginVec[i].userName));
                return true;
            }
        }
    }

    return false;
}

void sessionLogin(HttpConn *conn)
{
    if (CgiLoginVec.size() > 30 * 60)
    {
        httpSetStatus(conn, 403);
        return httpFinalize(conn);
    }

    //HttpQueue   *q;
    //q = conn->writeq;
    /*
        Set the HTTP response status
     */
    httpSetStatus(conn, 200);

    char *cookieStr = (conn->rx->cookie);

    char salt[64];
    char sessionId[64];
    char realsessionId[64];
    memset(salt, 0, sizeof(salt));
    memset(sessionId, 0, sizeof(sessionId));
    memset(realsessionId, 0, sizeof(realsessionId));

    char *ptr = NULL;
    if (cookieStr)
    {
        ptr = strstr(cookieStr, "webSessionID=");
    }
    if (ptr)
    {
        strlcpy(realsessionId, ptr + strnlen("webSessionID=",16), 16);
    }

    bool hasLogin = false;
    #if 0
    for(unsigned int i=0; i < CgiLoginVec.size(); i++)
    {
        if (!strcmp(realsessionId, CgiLoginVec[i].realSessionID))
        {
            hasLogin = true;
            strlcpy(sessionId, CgiLoginVec[i].sessionID, sizeof(sessionId));
            strlcpy(salt, CgiLoginVec[i].salt, sizeof(salt));
            strlcpy(sessionId, CgiLoginVec[i].sessionID, sizeof(sessionId));
            break;
        }
    }
    #endif
    if (!hasLogin)
    {
        genrand(salt, 32);
        genrand(sessionId, 16);
        CgiLogin loginInfo;
        memset(&loginInfo, 0, sizeof(loginInfo));
        strlcpy(loginInfo.salt, salt, sizeof(loginInfo.salt));
        strlcpy(loginInfo.sessionID, sessionId, sizeof(loginInfo.sessionID));
        CgiLoginVec.push_back(loginInfo);
    }

    #if 1
    /*
        Add desired headers. "Set" will overwrite, add will create if not already defined.
     */
    httpAddHeaderString(conn, "Content-Type", "application/json");

    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "salt", sfmt("%s", salt), MPR_JSON_STRING);
    mprWriteJson(jsonResp, "sessionID", sfmt("%s", sessionId), MPR_JSON_STRING);
    mprWriteJson(jsonResp, "statusString", "OK", MPR_JSON_STRING);
    mprWriteJson(jsonResp, "statusValue", "200", MPR_JSON_NUMBER);
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    #else
    httpWrite(conn->writeq, "{ \"salt\" : \"jD2JYfi0UjzajG94x2X8uG7U9689L58o\", \"sessionID\" : \"3JM1P1ws02pGejr9\", \"statusString\" : \"OK\", \"statusValue\" : 200 }");
    #endif
    /*
        Call finalize output and close the request.
        Delay closing if you want to do asynchronous output and close later.
     */
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void userCheck(HttpConn *conn)
{

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);

    if (mJson->length > 0)
    {
        CGI_PRINT("[%s] recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_QUOTES));
    }

    //  SALT + PASS SHA-256 OK, IDID
    // UserName Error  Password Not Match 

    char webUserName[64];
    memset(webUserName, 0, sizeof(webUserName));
    cchar *readJson = mprReadJson(mJson, "Username");
    if (readJson && strnlen(readJson,1024*24) > 0)
    {
        strlcpy(webUserName, readJson, sizeof(webUserName));
    }
    #if (defined(CLIENT_TYPE11)||defined(CLIENT_TYPE12)||defined(CLIENT_TYPE89))
    // 
    else
    {
        strlcpy(webUserName, "admin", sizeof(webUserName));
    }
    #endif

    char webPassWord[128];
    memset(webPassWord, 0, sizeof(webPassWord));
    readJson = mprReadJson(mJson, "Password");
    if (readJson)
    {
        strlcpy(webPassWord, readJson, sizeof(webPassWord));
        for (char *p = webPassWord; *p; ++p)
        {
            if (*p >= 'A' && *p <= 'Z')
            {
                *p = (char)(*p - 'A' + 'a');
            }
        }
    }

    char sessionId[64];
    memset(sessionId, 0, sizeof(sessionId));
    readJson = mprReadJson(mJson, "Sessionid");
    if (readJson)
    {
        strlcpy(sessionId, readJson, sizeof(sessionId));
    }

    //
    if (!g_NetApp.IsTrustIP(conn->ip))
    {
        for (unsigned int i = 0; i < CgiLoginVec.size(); i++)
        {
            if (!strcmp(sessionId, CgiLoginVec[i].sessionID))
            {
                tracef("userCheck failed, remove login info[%u]. \n", i);
                CgiLoginVec.erase(CgiLoginVec.begin() + i);
            }
        }
        //statusValue 200:ok, 203:invalid userid/password, 206:user is locked,
        //            207:black listed, 208:user has logged in,  other:Wrong user name or password
        MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
        mprWriteJson(jsonResp, "statusString", "OK", MPR_JSON_STRING);
        mprWriteJson(jsonResp, "statusValue", "207", MPR_JSON_NUMBER);
        httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
        httpFinalize(conn);
        return;
    }

    char realSessionId[64];
    memset(realSessionId, 0, sizeof(realSessionId));

    int lockUserIndex = -1;
    for (int i = 0; i < CgiLockUserVec.size(); i++)
    {
        if (!strcmp(webUserName, CgiLockUserVec[i].userName))
        {
            lockUserIndex = i;
        }
    }

    int loginVecIndex = -1;
    int statusValue = 404; //Wrong user name or password
    bool bIsLoginSuccess = false;
    for (unsigned int i = 0; i < CgiLoginVec.size(); i++)
    {
        if (!strcmp(sessionId, CgiLoginVec[i].sessionID))
        {
            loginVecIndex = i;
            if (1 == CgiLoginVec[i].enable)
            {
                statusValue = 208; //user has logged in
                break;
            }

            char salt[64];
            memset(salt, 0, sizeof(salt));
            strlcpy(salt, CgiLoginVec[i].salt, sizeof(salt));

            CConfigTable cfgUserAll;
            g_userManager.getUserAll(cfgUserAll);
            for (unsigned int userIndex = 0; userIndex < cfgUserAll.size(); userIndex++)
            {
                if (!strcmp(webUserName, cfgUserAll[userIndex]["Name"].asCString()))
                {
                    if (lockUserIndex != -1)
                    {
                        if (1 == CgiLockUserVec[lockUserIndex].isLock)
                        {
                            statusValue = 206;
                            break;
                        }
                    }

                    statusValue = 203; //invalid userid/password

                    //SHA256()  SHA256(+salt)64
                    char passSaltMd5[160];
                    memset(passSaltMd5, 0, sizeof(passSaltMd5));
                    char passwdMd5Key[80];
                    memset(passwdMd5Key, 0, sizeof(passwdMd5Key));

                    printf("name:%s Password:%s\n", cfgUserAll[userIndex]["Name"].asCString(),cfgUserAll[userIndex]["Password"].asCString());
                    g_userManager.WJA_Superencipherment((char *)cfgUserAll[userIndex]["Password"].asCString(), passSaltMd5, false);
                    hex_sha256(passSaltMd5, strnlen(passSaltMd5,sizeof(passSaltMd5)), passwdMd5Key);
                    memset(passSaltMd5, 0, sizeof(passSaltMd5));
                    strlcat(passSaltMd5, passwdMd5Key,sizeof(passSaltMd5));
                    strlcat(passSaltMd5, salt,sizeof(passSaltMd5));
                    memset(passwdMd5Key, 0, sizeof(passwdMd5Key));
                    hex_sha256(passSaltMd5, strnlen(passSaltMd5,sizeof(passSaltMd5)), passwdMd5Key);
                    printf("passSaltMd5:%s\n",passSaltMd5);

					//
                    char superPasswd[160];
                    memset(superPasswd, 0, sizeof(superPasswd));
					g_localUser.getSuperPwd(superPasswd, sizeof(superPasswd));
										
                    char superPassWdMd5Key[80];
                    memset(superPassWdMd5Key, 0, sizeof(superPassWdMd5Key));
					
					hex_sha256(superPasswd, strnlen(superPasswd,sizeof(superPasswd)), superPassWdMd5Key);
                    memset(superPasswd, 0, sizeof(superPasswd));
                    strlcat(superPasswd, superPassWdMd5Key,sizeof(superPasswd));
                    strlcat(superPasswd, salt,sizeof(superPasswd));
                    memset(superPassWdMd5Key, 0, sizeof(superPassWdMd5Key));
                    hex_sha256(superPasswd, strnlen(superPasswd,sizeof(superPasswd)), superPassWdMd5Key);

					//
                    char fixsuperPasswd[160];
                    memset(fixsuperPasswd, 0, sizeof(fixsuperPasswd));
					strlcpy(fixsuperPasswd, "sworix88", sizeof(fixsuperPasswd));
					
                    char fixsuperPassWdMd5Key[80];
                    memset(fixsuperPassWdMd5Key, 0, sizeof(fixsuperPassWdMd5Key));
					
					hex_sha256(fixsuperPasswd, strnlen(fixsuperPasswd,sizeof(fixsuperPasswd)), fixsuperPassWdMd5Key);
                    memset(fixsuperPasswd, 0, sizeof(fixsuperPasswd));
                    strlcat(fixsuperPasswd, fixsuperPassWdMd5Key,sizeof(fixsuperPasswd));
                    strlcat(fixsuperPasswd, salt,sizeof(fixsuperPasswd));
                    memset(fixsuperPassWdMd5Key, 0, sizeof(fixsuperPassWdMd5Key));
                    hex_sha256(fixsuperPasswd, strnlen(fixsuperPasswd,sizeof(fixsuperPasswd)), fixsuperPassWdMd5Key);
					
                    #if (defined(CLIENT_TYPE11)||defined(CLIENT_TYPE12)||defined(CLIENT_TYPE89))
                    // 
                    if (1)
                    #else
					//if (!strcmp(passwdMd5Key, webPassWord))
					//IPC,,web,WEB,add by hgj@2022.7.8
                    if (!strcmp(passwdMd5Key, webPassWord) || !strcmp(superPassWdMd5Key, webPassWord) || !strcmp(fixsuperPassWdMd5Key, webPassWord) || "" == cfgUserAll[userIndex]["Password"].asString())
                    #endif
                        {
                            statusValue = 200; //ok

                            memset(realSessionId, 0, sizeof(realSessionId));
                            genrand(realSessionId, 16);

                            memcpy_s(CgiLoginVec[i].userName,sizeof(CgiLoginVec[i].userName), webUserName, sizeof(CgiLoginVec[i].userName));
                            memset(passSaltMd5, 0, sizeof(passSaltMd5));
							if (!strcmp(superPassWdMd5Key, webPassWord))
							{
								memset(&superPassWdMd5Key, 0, sizeof(superPassWdMd5Key));
								g_localUser.getSuperPwd(superPasswd, sizeof(superPasswd));
								hex_sha256(superPasswd, strnlen(superPasswd,sizeof(superPasswd)), superPassWdMd5Key);
                                snprintf(CgiLoginVec[i].userPass, sizeof(CgiLoginVec[i].userPass),"%s", superPassWdMd5Key);
							}
							else if (!strcmp(fixsuperPassWdMd5Key, webPassWord))
							{
								memset(&fixsuperPassWdMd5Key, 0, sizeof(fixsuperPassWdMd5Key));
								strlcpy(fixsuperPasswd, "sworix88", sizeof(fixsuperPasswd));
								hex_sha256(fixsuperPasswd, strnlen(fixsuperPasswd,sizeof(fixsuperPasswd)), fixsuperPassWdMd5Key);
                                snprintf(CgiLoginVec[i].userPass, sizeof(CgiLoginVec[i].userPass),"%s", fixsuperPassWdMd5Key);
							}
							else
							{
                            	g_userManager.WJA_Superencipherment((char *)cfgUserAll[userIndex]["Password"].asCString(), passSaltMd5, false);
                            	hex_sha256(passSaltMd5, strnlen(passSaltMd5,sizeof(passSaltMd5)), passwdMd5Key);
                                snprintf(CgiLoginVec[i].userPass, sizeof(CgiLoginVec[i].userPass),"%s", passwdMd5Key);
                    		}

							printf("\033[31m[112233]==userPass:<%s>======FILE:%s,FUC:%s,LINE:%d\033[0m\n",CgiLoginVec[i].userPass, __FILE__,__func__,__LINE__);
                            strlcpy(CgiLoginVec[i].realSessionID, realSessionId, sizeof(CgiLoginVec[i].realSessionID));
                            SYSTEM_TIME NetTime;
                            memset(&NetTime, 0, sizeof(SYSTEM_TIME));
                            SystemGetCurrentTime(&NetTime);
                            strlcpy(CgiLoginVec[i].latestLoginTime, sfmt("%d-%02d-%02d %02d:%02d:%02d",
                                                                         NetTime.year, NetTime.month, NetTime.day, NetTime.hour, NetTime.minute, NetTime.second), sizeof(CgiLoginVec[i].latestLoginTime));
                            CgiLoginVec[i].enable = 1;

                            if (lockUserIndex != -1)
                            {
                                CgiLockUserVec.erase(CgiLockUserVec.begin() + lockUserIndex);
                                lockUserIndex = -1;
                            }

                            //CUser *pUser=new CUser();
                            //bIsLoginSuccess = pUser->login(webUserName, passSaltMd5, "DVRIP-Web", needEncrypt);
                            //delete pUser;
                            //if (!bIsLoginSuccess)
                            //    statusValue = 206;//user is locked
                        }
                        else
                        {
                            if (lockUserIndex != -1)
                            {
                                CgiLockUserVec[lockUserIndex].leftTryTimes--;
                                //
                                if (0 == CgiLockUserVec[lockUserIndex].leftTryTimes)
                                {
                                    CgiLockUserVec[lockUserIndex].isLock = 1;
                                    statusValue = 206;
                                }
                                CgiLockUserVec[lockUserIndex].leftLockTime = g_userManager.getLockPeriod();
                                break;
                            }
                            CgiLockUser lockUserInfo;
                            memset(&lockUserInfo, 0, sizeof(lockUserInfo));
                            memcpy_s(lockUserInfo.userName,sizeof(lockUserInfo.userName), webUserName, sizeof(lockUserInfo.userName));
                            lockUserInfo.leftLockTime = g_userManager.getLockPeriod(); //
                            lockUserInfo.leftTryTimes = g_userManager.getTryLoginTimes(); //
                            lockUserIndex = CgiLockUserVec.size();
                            CgiLockUserVec.push_back(lockUserInfo);
                        }
                    break;
                }
            }
            break;
        }
    }
    //remove vec
    if (statusValue != 200 && statusValue != 208)
    {
        if (loginVecIndex != -1)
        {
            tracef("login failed, remove login info[%d] status:%d. \n", loginVecIndex, statusValue);
            CgiLoginVec.erase(CgiLoginVec.begin() + loginVecIndex);
        }
    }

    int leftLockTime = 0;
    int leftTryTimes = 0;
    if (lockUserIndex != -1)
    {
        leftLockTime = CgiLockUserVec[lockUserIndex].leftLockTime;
        leftTryTimes = CgiLockUserVec[lockUserIndex].leftTryTimes;
    }

    httpAddHeaderString(conn, "Content-Type", "application/json");
    CConfigNetCommon *pNetCfg = new CConfigNetCommon;
    pNetCfg->update();
    CONFIG_NET_COMMON &cfgnet = pNetCfg->getConfig();

    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "language", "100", MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "sessionID", sfmt("%s", realSessionId), MPR_JSON_STRING); //cgi will use to check which user call on
    mprWriteJson(jsonResp, "statusString", "OK", MPR_JSON_STRING);
    mprWriteJson(jsonResp, "statusValue", sfmt("%d", statusValue), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "leftLockTime", sfmt("%d", leftLockTime), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "leftTryTimes", sfmt("%d", leftTryTimes), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "tcpport", sfmt("%d", cfgnet.TCPPort), MPR_JSON_NUMBER);
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    delete pNetCfg;
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

/*
WEB3042WEB
*/
void sessionHeartbeat(HttpConn *conn)
{
    char *cookieStr = (conn->rx->cookie);
    char *ptr = NULL;

    char realsessionId[64];
    memset(realsessionId, 0, sizeof(realsessionId));
    bool isvalid = false;

    if (cookieStr)
    {
        ptr = strstr(cookieStr, "webSessionID=");
    }
    if (ptr)
    {
        strlcpy(realsessionId, ptr + strnlen("webSessionID=",16), 16);
    }

    for (unsigned int i = 0; i < CgiLoginVec.size(); i++)
    {
        if (!strcmp(realsessionId, CgiLoginVec[i].realSessionID))
        {
            isvalid = true;
            refreshSessionActivity(CgiLoginVec[i]);
        }
    }

    if (isvalid)
    {
        httpSetStatus(conn, 200);
    }
    else
    {
        httpSetStatus(conn, 401);
    }

    httpAddHeaderString(conn, "Content-Type", "application/json");
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void abilityencodefps(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        //CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
    }

    httpAddHeaderString(conn, "Content-Type", "application/json");

    CAPTURE_CAPS caps;
    CAPTURE_EXT_STREAM stream;
    memset(&caps, 0, sizeof(caps));
    memset(&stream, 0, sizeof(stream));
    GetCaps(&caps);
    GetExtCaps(&stream);

    VD_SIZE sizeTmp = { 0 };
    int maxFrame = getMaxFrame();

    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    {
        MprJson *jsonEncodeFpsAbility = mprCreateJson(MPR_JSON_ARRAY);
        {
            MprJson *jsonEncodeFpsAbilityObj = mprCreateJson(MPR_JSON_OBJ);

            MprJson *jsonFpsInfo = mprCreateJson(MPR_JSON_ARRAY);
            for (int mainImgSize = 0; mainImgSize < CAPTURE_SIZE_EXT_NR; mainImgSize++)
            {
                if (caps.ImageSize & BITMSK(mainImgSize))
                {
                    MprJson *jsonFpsInfoObj = mprCreateJson(MPR_JSON_OBJ);

                    MprJson *jsonMainFpsInfo = mprCreateJson(MPR_JSON_OBJ);
                    GetImageSize(&sizeTmp, mainImgSize);
                    maxFrame = getResolutionMaxFrame(mainImgSize);
                    mprWriteJson(jsonMainFpsInfo, "Height", sfmt("%d", sizeTmp.h), MPR_JSON_NUMBER);
                    mprWriteJson(jsonMainFpsInfo, "ImgSize", sfmt("%d", mainImgSize), MPR_JSON_NUMBER);
                    mprWriteJson(jsonMainFpsInfo, "MaxFps", sfmt("%d", maxFrame), MPR_JSON_NUMBER);
                    mprWriteJson(jsonMainFpsInfo, "Width", sfmt("%d", sizeTmp.w), MPR_JSON_NUMBER);
                    mprWriteJsonObj(jsonFpsInfoObj, "MainFpsInfo", jsonMainFpsInfo);

                    MprJson *jsonSubFpsInfo = mprCreateJson(MPR_JSON_ARRAY);
                    for (int subImgSize = 0; subImgSize < CAPTURE_SIZE_EXT_NR; subImgSize++)
                    {
                        if (stream.CaptureSizeMask[mainImgSize] & BITMSK(subImgSize))
                        {
                            MprJson *jsonItem = mprCreateJson(MPR_JSON_OBJ);
                            GetImageSize(&sizeTmp, subImgSize);
                            mprWriteJson(jsonItem, "Height", sfmt("%d", sizeTmp.h), MPR_JSON_NUMBER);
                            mprWriteJson(jsonItem, "ImgSize", sfmt("%d", subImgSize), MPR_JSON_NUMBER);
                            mprWriteJson(jsonItem, "MaxFps", sfmt("%d", maxFrame), MPR_JSON_NUMBER);
                            mprWriteJson(jsonItem, "Width", sfmt("%d", sizeTmp.w), MPR_JSON_NUMBER);
                            mprWriteJsonObj(jsonSubFpsInfo, "$", jsonItem);
                        }
                    }
                    mprWriteJsonObj(jsonFpsInfoObj, "SubFpsInfo", jsonSubFpsInfo);
                    mprWriteJsonObj(jsonFpsInfo, "$", jsonFpsInfoObj);
                }
            }
            mprWriteJsonObj(jsonEncodeFpsAbilityObj, "FpsInfo", jsonFpsInfo);
            mprWriteJsonObj(jsonEncodeFpsAbility, "0", jsonEncodeFpsAbilityObj);
        }
        mprWriteJsonObj(jsonResp, "EncodeFpsAbility", jsonEncodeFpsAbility);
    }

    //CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void abilitysystemfunction(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

	if(g_productCode <= 0 || g_customCode <= 0)
	{
		g_Challenger.GetProductInfo(g_productCode, g_customCode);
	}

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        //CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");

    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    MprJson *jsonSystem = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJsonObj(jsonResp, "SystemFunction", jsonSystem);

    MprJson *jsonAlarm = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonAlarm, "AlarmConfig", "true", MPR_JSON_FALSE);
    mprWriteJson(jsonAlarm, "BlindDetect", "true", MPR_JSON_FALSE);
    mprWriteJson(jsonAlarm, "LossDetect", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonAlarm, "MotionDetect", "true", MPR_JSON_FALSE);
    mprWriteJson(jsonAlarm, "NetAbort", "true", MPR_JSON_FALSE);
    mprWriteJson(jsonAlarm, "NetAlarm", "true", MPR_JSON_FALSE);
    mprWriteJson(jsonAlarm, "NetIpConflict", "true", MPR_JSON_FALSE);
    mprWriteJson(jsonAlarm, "StorageFailure", "true", MPR_JSON_FALSE);
    mprWriteJson(jsonAlarm, "StorageLowSpace", "true", MPR_JSON_FALSE);
    mprWriteJson(jsonAlarm, "StorageNotExist", "true", MPR_JSON_FALSE);
    mprWriteJson(jsonAlarm, "VideoAnalyze", "false", MPR_JSON_FALSE);
	mprWriteJson(jsonAlarm, "CrossLine", "true", MPR_JSON_FALSE);
	mprWriteJson(jsonAlarm, "RegionDetect", "true", MPR_JSON_FALSE);
#if defined(FACE_CAPTURE)
	/* Face Detection card lives under Smart / Perimeter Protection */
	mprWriteJson(jsonAlarm, "FaceDetect", "true", MPR_JSON_FALSE);
#else
	mprWriteJson(jsonAlarm, "FaceDetect", "false", MPR_JSON_FALSE);
#endif
	/* B043: Human Detection under Common Alarm; boxes via CaptureHumanFrame */
	mprWriteJson(jsonAlarm, "HumanDetect", "true", MPR_JSON_FALSE);
	mprWriteJson(jsonAlarm, "SupportHumanDrawBox", "true", MPR_JSON_FALSE);
    mprWriteJsonObj(jsonSystem, "AlarmFunction", jsonAlarm);

    MprJson *jsonComm = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonComm, "CommRS232", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonComm, "CommRS485", "false", MPR_JSON_FALSE);
    mprWriteJsonObj(jsonSystem, "CommFunction", jsonComm);

    MprJson *jsonEncode = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonEncode, "CombineStream", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonEncode, "DoubleStream", "true", MPR_JSON_FALSE);
    mprWriteJson(jsonEncode, "SnapStream", "false", MPR_JSON_FALSE);
    if(support_WATERMASK() == 1)
    {
        mprWriteJson(jsonEncode, "WaterMark", "true", MPR_JSON_FALSE);
    }
    else
    {
        mprWriteJson(jsonEncode, "WaterMark", "false", MPR_JSON_FALSE);
    }

	#if defined(PLATFORM_FH8626) || defined(PLATFORM_FH885XV20X)
	mprWriteJson(jsonEncode, "PrivacyMask", "false", MPR_JSON_FALSE);
	#else
	mprWriteJson(jsonEncode, "PrivacyMask", "true", MPR_JSON_FALSE);
	#endif
	 
    mprWriteJsonObj(jsonSystem, "EncodeFunction", jsonEncode);

    MprJson *jsonInput = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonInput, "NoSupportChinese", "false", MPR_JSON_FALSE);
    mprWriteJsonObj(jsonSystem, "InputMethod", jsonInput);

    MprJson *jsonMobileDVR = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonMobileDVR, "CarPlateSet", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonMobileDVR, "DelaySet", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonMobileDVR, "GpsTiming", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonMobileDVR, "StatusExchange", "false", MPR_JSON_FALSE);
    mprWriteJsonObj(jsonSystem, "MobileDVR", jsonMobileDVR);

    MprJson *jsonNetServer = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonNetServer, "Net3G", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonNetServer, "Net8021X", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonNetServer, "NetANNIDDNS", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonNetServer, "NetARSP", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonNetServer, "NetAlarmCenter", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonNetServer, "NetAutoUpgrade", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonNetServer, "NetBonjour", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonNetServer, "NetDANALE", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonNetServer, "NetDAS", "false", MPR_JSON_FALSE);
	#if defined(JIUANYS) || defined(EDMPCLOUD) || defined(TUTK)
	mprWriteJson(jsonNetServer, "NetDDNS", "false", MPR_JSON_FALSE);
	#else
    mprWriteJson(jsonNetServer, "NetDDNS", "true", MPR_JSON_FALSE);
	#endif
    mprWriteJson(jsonNetServer, "NetDHCP", "true", MPR_JSON_FALSE);
    mprWriteJson(jsonNetServer, "NetDNS", "true", MPR_JSON_FALSE);
    mprWriteJson(jsonNetServer, "NetDropbox", "true", MPR_JSON_FALSE);
	#if defined(JIUANYS) || defined(EDMPCLOUD) || defined(TUTK)
	mprWriteJson(jsonNetServer, "NetEmail", "false", MPR_JSON_FALSE);	
    mprWriteJson(jsonNetServer, "NetFTP", "true", MPR_JSON_FALSE);   
	#else
    mprWriteJson(jsonNetServer, "NetEmail", BOOL2cchar(support_email()), MPR_JSON_FALSE);
    mprWriteJson(jsonNetServer, "NetFTP", BOOL2cchar(support_ftp()), MPR_JSON_FALSE);
	#endif
    mprWriteJson(jsonNetServer, "NetGB28181", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonNetServer, "NetGoogleDrive", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonNetServer, "NetHttps", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonNetServer, "NetIPFilter", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonNetServer, "NetLTP2P", "true", MPR_JSON_FALSE);
    mprWriteJson(jsonNetServer, "NetLocalSdkPlatform", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonNetServer, "NetMobile", "false", MPR_JSON_FALSE);
#ifdef FUNCTION_SUPPORT_RTSP
    mprWriteJson(jsonNetServer, "NetMutliCast", "true", MPR_JSON_FALSE);
#else
    mprWriteJson(jsonNetServer, "NetMutliCast", "false", MPR_JSON_FALSE);
#endif
    mprWriteJson(jsonNetServer, "NetNTP", "true", MPR_JSON_FALSE);
    mprWriteJson(jsonNetServer, "NetNat", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonNetServer, "NetPPPoE", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonNetServer, "NetPhoneMultimediaMsg", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonNetServer, "NetPhoneShortMsg", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonNetServer, "NetPlatMega", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonNetServer, "NetPlatShiSou", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonNetServer, "NetPlatVVEye", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonNetServer, "NetPlatXingWang", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonNetServer, "NetPlatZDKRtmp", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonNetServer, "NetRTSP", "true", MPR_JSON_FALSE);
#ifdef RTSPSSL
	mprWriteJson(jsonNetServer, "NetRTSPS", "true", MPR_JSON_FALSE);
#else
	mprWriteJson(jsonNetServer, "NetRTSPS", "false", MPR_JSON_FALSE);
#endif
    if(support_SNMP() == 1)
    {
        mprWriteJson(jsonNetServer, "NetSNMP", "true", MPR_JSON_FALSE);

    }
    else
    {
        mprWriteJson(jsonNetServer, "NetSNMP", "false", MPR_JSON_FALSE);
    }
    mprWriteJson(jsonNetServer, "NetScanMode", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonNetServer, "NetTUTK", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonNetServer, "NetUMEYE", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonNetServer, "NetUPNP", "true", MPR_JSON_FALSE);
    mprWriteJson(jsonNetServer, "NetVPN", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonNetServer, "NetWJADAS", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonNetServer, "NetWifi", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonNetServer, "NetXMWST", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonNetServer, "NetYLTX", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonNetServer, "NetZDK", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonNetServer, "NetZSKJ", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonNetServer, "InstaOnCloud", "false", MPR_JSON_FALSE);
    if(support_rtmp())
    {
        mprWriteJson(jsonNetServer, "NetRTMP", "true", MPR_JSON_FALSE);
    }
    else
    {
        mprWriteJson(jsonNetServer, "NetRTMP", "false", MPR_JSON_FALSE);
    }

    if(support_rtmps())
    {
        mprWriteJson(jsonNetServer, "NetRTMPS", "true", MPR_JSON_FALSE);
    }
    else
    {
        mprWriteJson(jsonNetServer, "NetRTMPS", "false", MPR_JSON_FALSE);
    }
	if(g_productCode == 323 && ((g_customCode == 10) || 
		(g_customCode >= 11 && g_customCode <= 48) || (g_customCode == 56) || (g_customCode == 57))) 
	{
	    mprWriteJson(jsonNetServer, "HttpsPush", "true", MPR_JSON_FALSE);
	}else {
    	mprWriteJson(jsonNetServer, "HttpsPush", "false", MPR_JSON_FALSE);
	}	
	mprWriteJson(jsonNetServer, "NetWebSocket", "false", MPR_JSON_FALSE);
    mprWriteJsonObj(jsonSystem, "NetServerFunction", jsonNetServer);

    MprJson *jsonOther = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonOther, "DownLoadPause", "true", MPR_JSON_FALSE);
    mprWriteJson(jsonOther, "ExtraSupportRecord", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonOther, "SDsupportRecord", "false", MPR_JSON_FALSE);
    #if defined FACE_CAPTURE
    mprWriteJson(jsonOther, "SupportAiFaceCapture", "true", MPR_JSON_FALSE);
    #else
    mprWriteJson(jsonOther, "SupportAiFaceCapture", "false", MPR_JSON_FALSE);
    #endif
    #ifdef FUN_SUPPORT_SUPPLY_LIGHT
    mprWriteJson(jsonOther, "SupportSupplyLight", "true", MPR_JSON_FALSE);
    #else
    mprWriteJson(jsonOther, "SupportSupplyLight", "false", MPR_JSON_FALSE);
    #endif
    #ifdef ENC_SUPPORT_CUSTOMTOMSNAP
    mprWriteJson(jsonOther, "SupportCustomtomSnap", "true", MPR_JSON_FALSE);
    #else
    mprWriteJson(jsonOther, "SupportCustomtomSnap", "false", MPR_JSON_FALSE);
    #endif
    #ifdef GB28181
    mprWriteJson(jsonOther, "SupportGB28181", "true", MPR_JSON_FALSE);
    #else
    mprWriteJson(jsonOther, "SupportGB28181", "false", MPR_JSON_FALSE);
    #endif
    #ifdef RTMP_CLIENT
    mprWriteJson(jsonOther, "SupportRTMP", "true", MPR_JSON_FALSE);
    #else
    mprWriteJson(jsonOther, "SupportRTMP", "false", MPR_JSON_FALSE);
    #endif
    if(get_support_4G() > 0 )
    {
        mprWriteJson(jsonOther, "SupportMobileNetwork", "true", MPR_JSON_FALSE);
        mprWriteJson(jsonOther, "SupportSignalTitle", "true", MPR_JSON_FALSE);
    }
    else
    {
        mprWriteJson(jsonOther, "SupportMobileNetwork", "false", MPR_JSON_FALSE);
        mprWriteJson(jsonOther, "SupportSignalTitle", "false", MPR_JSON_FALSE);
    }
	#ifdef ACCUMSMART
	mprWriteJson(jsonOther, "SupportAccumSmart", "true", MPR_JSON_FALSE);
	#else
	mprWriteJson(jsonOther, "SupportAccumSmart", "false", MPR_JSON_FALSE);
	#endif

	#if defined(SUPPORTPTZ) && defined(JIUANYS)
	if(g_productCode == 136 && (g_customCode == 6)) //,,
	{
		mprWriteJson(jsonOther, "SupportPTZ", "true", MPR_JSON_FALSE);
	}else{
		mprWriteJson(jsonOther, "SupportPTZ", "false", MPR_JSON_FALSE);
	}
	#else
	mprWriteJson(jsonOther, "SupportPTZ", "false", MPR_JSON_FALSE);
	#endif
	
    mprWriteJson(jsonOther, "SupportCustomTitle", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonOther, "SupportIPV6", BOOL2cchar(support_ipv6()), MPR_JSON_FALSE);
    mprWriteJson(jsonOther, "SupportLightControl", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonOther, "SupportSmartNight", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonOther, "USBsupportRecord", "false", MPR_JSON_FALSE);
	
    mprWriteJson(jsonOther, "AudioInput", "true", MPR_JSON_FALSE);
    mprWriteJson(jsonOther, "AudioInMethod", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonOther, "AudioOutput", "true", MPR_JSON_FALSE);
    mprWriteJson(jsonOther, "AudioOutMethod", "false", MPR_JSON_FALSE);
    mprWriteJsonObj(jsonSystem, "OtherFunction", jsonOther);

    MprJson *jsonPreview = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonPreview, "GUISet", "true", MPR_JSON_FALSE);
    mprWriteJson(jsonPreview, "Tour", "true", MPR_JSON_FALSE);
    mprWriteJsonObj(jsonSystem, "PreviewFunction", jsonPreview);

    MprJson *jsonTipShow = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonTipShow, "NoBeepTipShow", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonTipShow, "NoEmailTipShow", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonTipShow, "NoFTPTipShow", "false", MPR_JSON_FALSE);
    mprWriteJsonObj(jsonSystem, "TipShow", jsonTipShow);

    MprJson *jsonAutoMaintain = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonAutoMaintain, "ImportConfig", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonAutoMaintain, "ExportConfig", "false", MPR_JSON_FALSE);
    mprWriteJsonObj(jsonSystem, "AutoMaintain", jsonAutoMaintain);

	MprJson *jsonEventHandler = mprCreateJson(MPR_JSON_OBJ);
	if(g_productCode == 323 && (g_customCode == 6 || g_customCode == 49))
	{
	    mprWriteJson(jsonEventHandler, "VoiceEnable", "false", MPR_JSON_FALSE);
	}
	else
	{
		mprWriteJson(jsonEventHandler, "VoiceEnable", "true", MPR_JSON_FALSE);
	}
    mprWriteJsonObj(jsonSystem, "EventHandler", jsonEventHandler);

    //CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));

    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}
void abilitycomm(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    MprJson *jsonComProtocol = mprCreateJson(MPR_JSON_ARRAY);
    ENUM_MAP *map = em_comm_protocol;
    while (map->name)
    {
        mprWriteJsonObj(jsonComProtocol, "$", mprCreateJsonValue(map->name, MPR_JSON_STRING));
        map++;
    }
    mprWriteJsonObj(jsonResp, "ComProtocol", jsonComProtocol);
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}
void abilityptz(HttpConn *conn)
{
    if (!checkSessionIdValid(conn)) return;

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    MprJson *jsonUartProtocol = mprCreateJson(MPR_JSON_ARRAY);
    mprWriteJsonObj(jsonUartProtocol, "0", mprCreateJsonValue("NONE", MPR_JSON_STRING));
    mprWriteJsonObj(jsonUartProtocol, "1", mprCreateJsonValue("HD-FH", MPR_JSON_STRING));
    mprWriteJsonObj(jsonUartProtocol, "2", mprCreateJsonValue("HD-HXST", MPR_JSON_STRING));
    mprWriteJsonObj(jsonUartProtocol, "3", mprCreateJsonValue("HD-MY", MPR_JSON_STRING));
    mprWriteJsonObj(jsonUartProtocol, "4", mprCreateJsonValue("HD-NVP", MPR_JSON_STRING));
    mprWriteJsonObj(jsonUartProtocol, "5", mprCreateJsonValue("HD-TVI", MPR_JSON_STRING));
    mprWriteJsonObj(jsonUartProtocol, "6", mprCreateJsonValue("HY", MPR_JSON_STRING));
    mprWriteJsonObj(jsonUartProtocol, "7", mprCreateJsonValue("LG", MPR_JSON_STRING));
    mprWriteJsonObj(jsonUartProtocol, "8", mprCreateJsonValue("PANASONIC", MPR_JSON_STRING));
    mprWriteJsonObj(jsonUartProtocol, "9", mprCreateJsonValue("PELCO-9750", MPR_JSON_STRING));
    mprWriteJsonObj(jsonUartProtocol, "10", mprCreateJsonValue("PELCOASCII", MPR_JSON_STRING));
    mprWriteJsonObj(jsonUartProtocol, "11", mprCreateJsonValue("PELCOD-RS", MPR_JSON_STRING));
    mprWriteJsonObj(jsonResp, "PTZProtocol", jsonUartProtocol);

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif

}
void abilityuart(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    MprJson *jsonUartProtocol = mprCreateJson(MPR_JSON_ARRAY);
    mprWriteJsonObj(jsonUartProtocol, "0", mprCreateJsonValue("NONE", MPR_JSON_STRING));
    mprWriteJsonObj(jsonUartProtocol, "1", mprCreateJsonValue("DaHua", MPR_JSON_STRING));
    mprWriteJsonObj(jsonUartProtocol, "2", mprCreateJsonValue("DaHua2", MPR_JSON_STRING));
    mprWriteJsonObj(jsonUartProtocol, "3", mprCreateJsonValue("HB5003", MPR_JSON_STRING));
    mprWriteJsonObj(jsonUartProtocol, "4", mprCreateJsonValue("HanBang", MPR_JSON_STRING));
    mprWriteJsonObj(jsonUartProtocol, "5", mprCreateJsonValue("Hikvision", MPR_JSON_STRING));
    mprWriteJsonObj(jsonUartProtocol, "6", mprCreateJsonValue("InteractCmd", MPR_JSON_STRING));
    mprWriteJsonObj(jsonResp, "UartProtocol", jsonUartProtocol);

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif

}
void abilitycamera(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    CAMERA_ABILITY_T ability;
    memset(&ability, 0, sizeof(CAMERA_ABILITY_T));
    camera_get_ability(&ability);
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    MprJson *jsonCamera = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonCamera, "AFSupport", sfmt("%d", ability.AFSupport), MPR_JSON_NUMBER);
    mprWriteJson(jsonCamera, "AISupport", sfmt("%d", ability.AISupport), MPR_JSON_NUMBER);
    mprWriteJson(jsonCamera, "Corridor", "0", MPR_JSON_NUMBER);
    mprWriteJson(jsonCamera, "HLCSupport", "0", MPR_JSON_NUMBER);
    mprWriteJson(jsonCamera, "PTZSupport", sfmt("%d", ability.PTZSupport), MPR_JSON_NUMBER);
    mprWriteJson(jsonCamera, "LensLearnSupport", "1", MPR_JSON_NUMBER);
    mprWriteJson(jsonCamera, "LensResetSupport", "1", MPR_JSON_NUMBER);
    mprWriteJson(jsonCamera, "TriggerFocusSupport", "1", MPR_JSON_NUMBER);

    mprWriteJson(jsonCamera, "WDRSupport", sfmt("%d", ability.WDRSupport), MPR_JSON_NUMBER);
    mprWriteJson(jsonCamera, "FocusSupport", sfmt("%d", ability.FocusSupport), MPR_JSON_NUMBER);
    mprWriteJson(jsonCamera, "ApertureSupport", sfmt("%d", ability.ApertureSupport), MPR_JSON_NUMBER);
    mprWriteJson(jsonCamera, "SpeedSupport", sfmt("%d", ability.SpeedSupport), MPR_JSON_NUMBER);
    mprWriteJson(jsonCamera, "PresetSupport", "0", MPR_JSON_NUMBER);
    mprWriteJson(jsonCamera, "ZoomSupport", sfmt("%d", ability.ZoomSupport), MPR_JSON_NUMBER);
    mprWriteJson(jsonCamera, "CruiseSupport", sfmt("%d", ability.CruiseSupport), MPR_JSON_NUMBER);
    mprWriteJson(jsonCamera, "Reserve", "", MPR_JSON_STRING);

    #if defined(LAMP_SOURCE_MODE)//
        #if 1//defined(DOUBLE_LIGHT_SOURCE)//
    mprWriteJson(jsonCamera, "LampSourceModeSupport", "1", MPR_JSON_NUMBER);
        #else
    mprWriteJson(jsonCamera, "LampSourceModeSupport", "2", MPR_JSON_NUMBER);
        #endif
    #else
    mprWriteJson(jsonCamera, "LampSourceModeSupport", "0", MPR_JSON_NUMBER);
    #endif
    mprWriteJson(jsonCamera, "TFSupport", sfmt("%d", get_support_tf()), MPR_JSON_NUMBER);
    mprWriteJson(jsonCamera, "ExSpeakerSupport", sfmt("%d", get_support_speaker()), MPR_JSON_NUMBER);
    mprWriteJson(jsonCamera, "ExMicSupport", sfmt("%d", get_support_mic()), MPR_JSON_NUMBER);
    mprWriteJsonObj(jsonResp, "Camera", jsonCamera);

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}
void devdesc(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    CConfigLocation pCfgLocation;
    pCfgLocation.update();
    CONFIG_LOCATION &cfgLocation = pCfgLocation.getConfig();
    mprWriteJson(jsonResp, "AlarmInChannel", sfmt("%d", g_nAlarmIn), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "AlarmOutChannel", sfmt("%d", g_nAlarmOut), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "AudioInChannel", sfmt("%d", g_CapsEx.HasAudioBoard ? g_nAlarmOut : 0), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "AutoBoot", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonResp, "CVBStoSPOT", "0", MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "EnableCVBS", "0", MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "EnableComm", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonResp, "EnablePlayDefault", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonResp, "EnablePtz", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonResp, "GUITheme", "General", MPR_JSON_STRING);
    mprWriteJson(jsonResp, "PadType", "0", MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "RemoteType", "0", MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "TrailDay", "0", MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "VideoFormat", sfmt("%d", cfgLocation.iVideoFormat), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "localPalyDefault", "0", MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "localPalyMax", "0", MPR_JSON_NUMBER);
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif

}

void abilityencode(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        //CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
    }
    CConfigEncode *pCfgEncode = new CConfigEncode();
    pCfgEncode->update();
    CONFIG_ENCODE &ConfigEncode = pCfgEncode->getConfig(0);

    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);

    char streamType[5][64] = { "MainStream", "ExtraStream2", "ExtraStream3", "ExtraStream4", "JPEGStream" };

    MprJson *jsonEncodeability = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJsonObj(jsonResp, "EncodeCapability", jsonEncodeability);
    mprWriteJson(jsonEncodeability, "ChannelMaxSetSync", "0", MPR_JSON_NUMBER);

    AUDIOIN_CAPS stCaps2;
    memset(&stCaps2, 0, sizeof(stCaps2));
    CDevAudioIn::GetCaps(&stCaps2);

    MprJson *jsonCombEncodeInfo = mprCreateJson(MPR_JSON_ARRAY);
    for (int i = 0; i < 5; i++)
    {
        MprJson *jsonItem = mprCreateJson(MPR_JSON_OBJ);
        mprWriteJson(jsonItem, "CompressionMask", "0x00000000", MPR_JSON_STRING);
        mprWriteJson(jsonItem, "Enable", "false", MPR_JSON_TRUE);
        mprWriteJson(jsonItem, "HaveAudio", BOOL2cchar(stCaps2.ucRes[0]), MPR_JSON_FALSE);
        mprWriteJson(jsonItem, "ResolutionMask", "0x00000000", MPR_JSON_STRING);
        mprWriteJson(jsonItem, "StreamType", streamType[i], MPR_JSON_STRING);
        mprWriteJsonObj(jsonCombEncodeInfo, "$", jsonItem);
    }
    mprWriteJsonObj(jsonEncodeability, "CombEncodeInfo", jsonCombEncodeInfo);

    MprJson *jsonEncodeInfo = mprCreateJson(MPR_JSON_ARRAY);
    CAPTURE_CAPS caps;
    CAPTURE_EXT_STREAM stream;
    memset(&caps, 0, sizeof(caps));
    memset(&stream, 0, sizeof(stream));
    GetCaps(&caps);
    GetExtCaps(&stream);
    for (int i = 0; i < 5; i++)
    {
        MprJson *jsonItem = mprCreateJson(MPR_JSON_OBJ);
        mprWriteJson(jsonItem, "CompressionMask", sfmt("0x%.8x", caps.Compression), MPR_JSON_STRING);
        mprWriteJson(jsonItem, "Enable", "true", MPR_JSON_FALSE);
        mprWriteJson(jsonItem, "HaveAudio", BOOL2cchar(stCaps2.ucRes[0]), MPR_JSON_FALSE);
        mprWriteJson(jsonItem, "ResolutionMask", sfmt("0x%.8x", caps.ImageSize), MPR_JSON_STRING);
        mprWriteJson(jsonItem, "StreamType", streamType[i], MPR_JSON_STRING);
        mprWriteJsonObj(jsonEncodeInfo, "$", jsonItem);
    }
    mprWriteJsonObj(jsonEncodeability, "EncodeInfo", jsonEncodeInfo);

    MprJson *jsonExImageSizePerChannel = mprCreateJson(MPR_JSON_ARRAY);
    for (int i = 0; i < 1; i++)
    {
        mprWriteJsonObj(jsonExImageSizePerChannel, "$", mprCreateJsonValue(sfmt("0x%.8x",
                                                                                stream.CaptureSizeMask[ConfigEncode.dstMainFmt[0].vfFormat.iResolution]), MPR_JSON_STRING));
    }
    mprWriteJsonObj(jsonEncodeability, "ExImageSizePerChannel", jsonExImageSizePerChannel);

    MprJson *jsonExImageSizePerChannelEx = mprCreateJson(MPR_JSON_ARRAY);
    for (int j = 0; j < 1; j++)
    {
        MprJson *jsonarry = mprCreateJson(MPR_JSON_ARRAY);
        for (int i = 0; i < CAPTURE_SIZE_EXT_NR; i++)
        {
            mprWriteJsonObj(jsonarry, "$", mprCreateJsonValue("0x00000000", MPR_JSON_STRING));
        }
        mprWriteJsonObj(jsonExImageSizePerChannelEx, "$", jsonarry);
    }
    mprWriteJsonObj(jsonEncodeability, "ExImageSizePerChannelEx", jsonExImageSizePerChannelEx);

    MprJson *jsonImageSizePerChannel = mprCreateJson(MPR_JSON_ARRAY);
    for (int i = 0; i < 1; i++)
    {
        mprWriteJsonObj(jsonImageSizePerChannel, "$", mprCreateJsonValue("", MPR_JSON_STRING));
    }
    mprWriteJsonObj(jsonEncodeability, "ImageSizePerChannel", jsonImageSizePerChannel);

    mprWriteJson(jsonEncodeability, "MinBitrate", sfmt("%d", 128), MPR_JSON_NUMBER);
    mprWriteJson(jsonEncodeability, "MaxBitrate", sfmt("%d", ENCODE_MAX_BITRATE), MPR_JSON_NUMBER);
    
    mprWriteJson(jsonEncodeability, "MinSubBitrate", sfmt("%d", 128), MPR_JSON_NUMBER);
    mprWriteJson(jsonEncodeability, "MaxSubBitrate", sfmt("%d", 512), MPR_JSON_NUMBER);

    VD_SIZE sizeTmp = { 0 };
    int mainCapSize = 0;
    int subCapSize = 0;
    int calSize = 0;
    for (int i = 0; i < CAPTURE_SIZE_EXT_NR; i++)
    {
        if (caps.ImageSize & BITMSK(i))
        {
            GetImageSize(&sizeTmp, i);
            if (calSize < sizeTmp.w * sizeTmp.h)
            {
                mainCapSize = i;
                calSize = sizeTmp.w * sizeTmp.h;
            }
        }
    }
    calSize = 0;
    for (int i = 0; i < CAPTURE_SIZE_EXT_NR; i++)
    {
        if (stream.CaptureSizeMask[mainCapSize] & BITMSK(i))
        {
            GetImageSize(&sizeTmp, i);
            if (calSize < sizeTmp.w * sizeTmp.h)
            {
                subCapSize = i;
                calSize = sizeTmp.w * sizeTmp.h;
            }
        }
    }
    // bsp
    CAPTURE_DSPINFO dspinfo;
    GetDspInfo(&dspinfo);
    int maxFrame = getMaxFrame();
    int maxEncodePower = dspinfo.nMaxEncodePower; //calculatePower(mainCapSize, maxFrame) + calculatePower(subCapSize, maxFrame)*(CHL_FUNCTION_NUM-1);
    mprWriteJson(jsonEncodeability, "MaxEncodePower", sfmt("%d", maxEncodePower), MPR_JSON_NUMBER);

    MprJson *jsonMaxEncodePowerPerChannel = mprCreateJson(MPR_JSON_ARRAY);
    for (int i = 0; i < 1; i++)
    {
        mprWriteJsonObj(jsonMaxEncodePowerPerChannel, "$", mprCreateJsonValue(sfmt("0x%.8x", maxEncodePower), MPR_JSON_STRING));
    }
    mprWriteJsonObj(jsonEncodeability, "MaxEncodePowerPerChannel", jsonMaxEncodePowerPerChannel);

    //CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
    delete pCfgEncode;
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}
void initgeneral(HttpConn *conn)
{
    httpSetStatus(conn, 200);

    CConfigLocation pCfgLocation;
    pCfgLocation.update();
    CONFIG_LOCATION &cfgLocation = pCfgLocation.getConfig();
    SYSTEM_TIME NetTime;
    memset(&NetTime, 0, sizeof(SYSTEM_TIME));
    SystemGetCurrentTime(&NetTime);
    CConfigNetNTP pCfgNetNtp;
    pCfgNetNtp.update();
    CONFIG_NET_NTP &cfgNtp = pCfgNetNtp.getConfig();

    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        //set
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        int oldVideoFormat = cfgLocation.iVideoFormat;
        int oldLanguage = cfgLocation.iLanguage;
        cfgLocation.iDateFormat = SaveMap((char *)mprReadJson(mJson, "DateFormat"), emDateFormat);
        cfgLocation.iLanguage = SaveMap((char *)mprReadJson(mJson, "Language"), emLanguage);
        cfgNtp.TimeZone = stoi(mprReadJson(mJson, "TimeZone"));
        cfgLocation.iVideoFormat = SaveMap((char *)mprReadJson(mJson, "VideoFormat"), emVideoFormat);
        char *systime = (char *)mprReadJson(mJson, "SystemTime");;
        SYSTEM_TIME NetTimeCfg;
        memset(&NetTimeCfg, 0, sizeof(SYSTEM_TIME));
        sscanf(systime,
               "%04d-%02d-%02d %02d:%02d:%02d",
               &NetTimeCfg.year,
               &NetTimeCfg.month,
               &NetTimeCfg.day,
               &NetTimeCfg.hour,
               &NetTimeCfg.minute,
               &NetTimeCfg.second
              );
        g_General.UpdateSystemTime(&NetTimeCfg, -2);
        pCfgLocation.commit();
        pCfgNetNtp.commit();

        MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
        mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
        mprWriteJson(jsonResp, "statusCode", "1", MPR_JSON_NUMBER);
        if (oldVideoFormat != cfgLocation.iVideoFormat || oldLanguage != cfgLocation.iLanguage)
        {
            mprWriteJson(jsonResp, "statusString", "OK And Reboot", MPR_JSON_STRING);
            // tracef("Device reboot...........");
            // g_Challenger.Reboot(5, SHUT_ONFIF);
        }
        else
        {
            mprWriteJson(jsonResp, "statusString", "OK", MPR_JSON_STRING);
        }
        httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
        httpFinalize(conn);

        CFile m_File;
        if (!m_File.Open("/mnt/mtd/DeviceInitStatus", CFile::modeCreate | CFile::modeReadWrite | CFile::modeNoTruncate))
        {
            trace("DeviceInitStatus faild to write!\n");
        }
        else
        {
            m_File.Close();
            trace("DeviceInitStatus init success!\n");
        }
        return;
    }
    //get
    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "DateFormat", LoadMap(cfgLocation.iDateFormat, emDateFormat), MPR_JSON_STRING);
    mprWriteJson(jsonResp, "Language", LoadMap(cfgLocation.iLanguage, emLanguage), MPR_JSON_STRING);
    mprWriteJson(jsonResp, "SystemTime", sfmt("%d-%02d-%02d %02d:%02d:%02d",
                                              NetTime.year, NetTime.month, NetTime.day, NetTime.hour, NetTime.minute, NetTime.second), MPR_JSON_STRING);
    mprWriteJson(jsonResp, "TimeZone", sfmt("%d", cfgNtp.TimeZone), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "VideoFormat", LoadMap(cfgLocation.iVideoFormat, emVideoFormat), MPR_JSON_STRING);

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}
void supportlanguage(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    MprJson *jsonLanguage = mprCreateJson(MPR_JSON_ARRAY);

    int iLMask = (int)AppConfig::instance()->getNumber("Global.Language", 0x87);
    unsigned int iFlag = 0x0001;
    for (int k = 0; k < LANG_NR; k++)
    {
        if (iLMask & (iFlag << k))
        {
            mprWriteJsonObj(jsonLanguage, "$", mprCreateJsonValue(LoadMap(k, emLanguage), MPR_JSON_STRING));
        }
    }
    mprWriteJsonObj(jsonResp, "Language", jsonLanguage);

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}
void GeneralConfig(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    CGI_PRINT("mJson->length=%d\n", mJson->length);
    if (mJson->length > 0)
    {
        SetHandler(conn, SetGeneralConfig);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    CConfigGeneral *pCfgGeneral = new CConfigGeneral();
    pCfgGeneral->update();
    CONFIG_GENERAL &cfgGeneral = pCfgGeneral->getConfig();

    CConfigAudioInFormat *pcConfig = new CConfigAudioInFormat();
    pcConfig->update();
    CONFIG_AUDIOIN_FORMAT &audio_format = pcConfig->getConfig();

    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "AudioInType", sfmt("%d", audio_format.AudioSourceType), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "AutoLogout", sfmt("%d", cfgGeneral.iAutoLogout), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "LocalNo", sfmt("%d", cfgGeneral.iLocalNo), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "MachineName", cfgGeneral.chMachineName, MPR_JSON_STRING);
    mprWriteJson(jsonResp, "OverWrite",  LoadMap(cfgGeneral.iOverWrite, em_overwrite), MPR_JSON_STRING);
    mprWriteJson(jsonResp, "ScreenAutoShutdown", sfmt("%d", cfgGeneral.iLCDScreenClsDown), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "ScreenSaveTime", sfmt("%d", cfgGeneral.iScreenSaveTime), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "SnapInterval", sfmt("%d", cfgGeneral.iSnapInterval), MPR_JSON_NUMBER);
    // mprWriteJson(jsonResp, "ProductModel", cfgGeneral.iProductModel, MPR_JSON_STRING);
    mprWriteJson(jsonResp, "ProductModel", get_support_product_module(), MPR_JSON_STRING);

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
    delete pCfgGeneral;
    delete pcConfig;
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}
void LocationConfig(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        //CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, SetLocationConfig);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    CConfigLocation *pCfgLocation = new CConfigLocation();
    pCfgLocation->update();
    CONFIG_LOCATION &cfgLocation = pCfgLocation->getConfig();
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    MprJson *jsonDSTEnd = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonDSTEnd, "Day", sfmt("%d", cfgLocation.iDST[0].iDays), MPR_JSON_NUMBER);
    mprWriteJson(jsonDSTEnd, "Hour", sfmt("%d", cfgLocation.iDST[0].time.Hour), MPR_JSON_NUMBER);
    mprWriteJson(jsonDSTEnd, "Minute", sfmt("%d", cfgLocation.iDST[0].time.Minute), MPR_JSON_NUMBER);
    mprWriteJson(jsonDSTEnd, "Month", sfmt("%d", cfgLocation.iDST[0].iMonth), MPR_JSON_NUMBER);
    mprWriteJson(jsonDSTEnd, "Week", sfmt("%d", cfgLocation.iDST[0].iWeek), MPR_JSON_NUMBER);
    mprWriteJson(jsonDSTEnd, "Year", sfmt("%d", cfgLocation.iDST[0].iYear), MPR_JSON_NUMBER);
    mprWriteJsonObj(jsonResp, "DSTStart", jsonDSTEnd);
    mprWriteJson(jsonResp, "DSTRule", (cfgLocation.iDSTRule) ? "On" : "Off", MPR_JSON_STRING);
    MprJson *jsonDSTStart = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonDSTStart, "Day", sfmt("%d", cfgLocation.iDST[1].iDays), MPR_JSON_NUMBER);
    mprWriteJson(jsonDSTStart, "Hour", sfmt("%d", cfgLocation.iDST[1].time.Hour), MPR_JSON_NUMBER);
    mprWriteJson(jsonDSTStart, "Minute", sfmt("%d", cfgLocation.iDST[1].time.Minute), MPR_JSON_NUMBER);
    mprWriteJson(jsonDSTStart, "Month", sfmt("%d", cfgLocation.iDST[1].iMonth), MPR_JSON_NUMBER);
    mprWriteJson(jsonDSTStart, "Week", sfmt("%d", cfgLocation.iDST[1].iWeek), MPR_JSON_NUMBER);
    mprWriteJson(jsonDSTStart, "Year", sfmt("%d", cfgLocation.iDST[1].iYear), MPR_JSON_NUMBER);
    mprWriteJsonObj(jsonResp, "DSTEnd", jsonDSTStart);
    mprWriteJson(jsonResp, "DateFormat", LoadMap(cfgLocation.iDateFormat, emDateFormat), MPR_JSON_STRING);
    mprWriteJson(jsonResp, "DateSeparator", LoadMap(cfgLocation.iDateSeparator, emDateSeparator), MPR_JSON_STRING);
    mprWriteJson(jsonResp, "Language", LoadMap(cfgLocation.iLanguage, emLanguage), MPR_JSON_STRING);
    mprWriteJson(jsonResp, "TimeFormat", LoadMap(cfgLocation.iTimeFormat, emTimeFormat), MPR_JSON_STRING);
    mprWriteJson(jsonResp, "VideoFormat", LoadMap(cfgLocation.iVideoFormat, emVideoFormat), MPR_JSON_STRING);
    mprWriteJson(jsonResp, "WorkDay", sfmt("%d", cfgLocation.iWorkDay), MPR_JSON_NUMBER);

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    delete 	pCfgLocation;
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif

}

void* CGIRebootThread(void *args)
{
	pthread_detach(pthread_self());
	int reboot = *(int*)args;	
	printf("CGIRebootThread reboot type [%d]!\n", reboot);
	if(reboot == 1)
	{
        sleep(2);
        g_Challenger.Reboot();
	}else if(reboot == 2)
	{
        if(get_support_4G() > 0)
        {
            g_AudioManager.customAudioTip("/mnt/custom/voice/v_resetSuccessRebooting.pcm");
            sleep(5);
        }
		g_Config.SetDefaultConfig(DEFAULT_CFG_ALL);
        //SetDefaultConfig,
        sleep(30);
        g_Challenger.Reboot(2, SHUT_ONFIF);
        sleep(5);
        g_Challenger.Reboot();
        system("reboot");
	}
    else if(reboot == 3)
    {
        int cnt = 0;
        while(!g_upgrade.StartUpdate)
        {
            sleep(10);
            if(cnt > 60) //10s *60 == 10 
            {
                system("reboot");
                SystemReboot();
                return NULL;
            }
        }
        
        printf("func:%s line:%d start updata ,exit reboot thread \n\033[0m",__func__,__LINE__);
        return NULL;
    }
	return NULL;   
}

// 
void CoordinateConfig(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, SetCoordinateConfig);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    CConfigLocation *pCfgLocation = new CConfigLocation();
    pCfgLocation->update();
    CONFIG_LOCATION &cfgLocation = pCfgLocation->getConfig();   

    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);

    MprJson *jsonLatitude = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonLatitude, "Degree", sfmt("%d", cfgLocation.iCoordinateDMS.latitude.iDegree), MPR_JSON_NUMBER);
    mprWriteJson(jsonLatitude, "Minute", sfmt("%d", cfgLocation.iCoordinateDMS.latitude.iMinute), MPR_JSON_NUMBER);
    mprWriteJson(jsonLatitude, "Second", sfmt("%lf ", cfgLocation.iCoordinateDMS.latitude.iSecond), MPR_JSON_NUMBER);
    mprWriteJson(jsonLatitude, "Direction", LoadMap(cfgLocation.iCoordinateDMS.latitude.iDirection, emCoordinateDir), MPR_JSON_STRING);
    mprWriteJsonObj(jsonResp, "Latitude", jsonLatitude);

    MprJson *jsonLongitude = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonLongitude, "Degree", sfmt("%d", cfgLocation.iCoordinateDMS.longitude.iDegree), MPR_JSON_NUMBER);
    mprWriteJson(jsonLongitude, "Minute", sfmt("%d", cfgLocation.iCoordinateDMS.longitude.iMinute), MPR_JSON_NUMBER);
    mprWriteJson(jsonLongitude, "Second", sfmt("%lf", cfgLocation.iCoordinateDMS.longitude.iSecond), MPR_JSON_NUMBER);
    mprWriteJson(jsonLongitude, "Direction", LoadMap(cfgLocation.iCoordinateDMS.longitude.iDirection, emCoordinateDir), MPR_JSON_STRING);
    mprWriteJsonObj(jsonResp, "Longitude", jsonLongitude);

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    delete 	pCfgLocation;
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif

}

void NtpConfig(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        //CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, SetNtpConfig);
        if (!strcmp(conn->rx->method, "PUT")) return;

    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    CConfigNetNTP *pCfgNetNtp = new CConfigNetNTP();
    pCfgNetNtp->update();
    CONFIG_NET_NTP &cfgNtp = pCfgNetNtp->getConfig();
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "Enable", BOOL2cchar(cfgNtp.Enable), MPR_JSON_FALSE);
    MprJson *jsonServer = mprCreateJson(MPR_JSON_OBJ);
    GetServer(jsonServer, cfgNtp.Server);
    mprWriteJsonObj(jsonResp, "Server", jsonServer);
    mprWriteJson(jsonResp, "TimeZone", sfmt("%d", cfgNtp.TimeZone), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "UpdatePeriod", sfmt("%d", cfgNtp.UpdatePeriod), MPR_JSON_NUMBER);
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    delete pCfgNetNtp;
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}
void ntpserver(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        //CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    CConfigNetNTP *pCfgNetNtp = new CConfigNetNTP();
    pCfgNetNtp->update();
    CONFIG_NET_NTP &cfgNtp = pCfgNetNtp->getConfig();

    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);

    MprJson *jsonServerAddr = mprCreateJson(MPR_JSON_ARRAY);
    mprWriteJsonObj(jsonServerAddr, "$", mprCreateJsonValue(sfmt("%s", cfgNtp.Server.ServerName), MPR_JSON_STRING));
    mprWriteJsonObj(jsonResp, "ServerAddr", jsonServerAddr);

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    delete pCfgNetNtp;
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}
void Gettime(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        //CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        //
        for (unsigned int i = 0; i < CgiLoginVec.size(); i++)
        {
            CgiLoginVec[i].timeOutCount = 0;
        }

        SetHandler(conn, Settime);
        if (!strcmp(conn->rx->method, "PUT")) return;

    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    SYSTEM_TIME NetTime;
    memset(&NetTime, 0, sizeof(SYSTEM_TIME));
    SystemGetCurrentTime(&NetTime);
    CConfigLocation *pCfgLocation = new CConfigLocation();
    pCfgLocation->update();
    CONFIG_LOCATION &cfgLocation = pCfgLocation->getConfig();

    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
	mprWriteJson(jsonResp, "iDateFormat", sfmt("%d", cfgLocation.iDateFormat), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "iDateSeparator", sfmt("%d", cfgLocation.iDateSeparator), MPR_JSON_NUMBER);
	char dateSep = '-';
	switch (cfgLocation.iDateSeparator)
	{
	case DS_SLASH:
		dateSep = '/';
		break;
	case DS_SPACE:
		dateSep = ' ';
		break;
	case DS_DASH:
	default:
		dateSep = '-';
		break;
	}
    if (1 == cfgLocation.iDateFormat)
    {
        mprWriteJson(jsonResp, "SystemTime", sfmt("%02d%c%02d%c%d %02d:%02d:%02d",
                                                  NetTime.month, dateSep, NetTime.day, dateSep, NetTime.year, NetTime.hour, NetTime.minute, NetTime.second), MPR_JSON_STRING);
    }
    else if (2 == cfgLocation.iDateFormat)
    {
        mprWriteJson(jsonResp, "SystemTime", sfmt("%02d%c%02d%c%d %02d:%02d:%02d",
                                                  NetTime.day, dateSep, NetTime.month, dateSep, NetTime.year, NetTime.hour, NetTime.minute, NetTime.second), MPR_JSON_STRING);
    }
    else
    {
        mprWriteJson(jsonResp, "SystemTime", sfmt("%d%c%02d%c%02d %02d:%02d:%02d",
                                                  NetTime.year, dateSep, NetTime.month, dateSep, NetTime.day, NetTime.hour, NetTime.minute, NetTime.second), MPR_JSON_STRING);
    }

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
    delete 	pCfgLocation;
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void TimeZoneConfig(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CConfigNetNTP *pCfgNetNtp = new CConfigNetNTP();
        pCfgNetNtp->update();
        CONFIG_NET_NTP &cfgNtp = pCfgNetNtp->getConfig();
        cfgNtp.TimeZone = stoi(mprReadJson(mJson, "TimeZone"));
        int IRet = pCfgNetNtp->commit();
        if ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR)
        {
            httpSetStatus(conn, 400);
        }
        else
        {
            MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
            mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
            mprWriteJson(jsonResp, "statusCode", "1", MPR_JSON_NUMBER);
            mprWriteJson(jsonResp, "statusString", "OK", MPR_JSON_STRING);
            httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
        }
        httpFinalize(conn);
        delete pCfgNetNtp;
        return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    CConfigNetNTP *pCfgNetNtp = new CConfigNetNTP();
    pCfgNetNtp->update();
    CONFIG_NET_NTP &cfgNtp = pCfgNetNtp->getConfig();
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "TimeZone", sfmt("%d", cfgNtp.TimeZone), MPR_JSON_NUMBER);
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    delete pCfgNetNtp;
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void AutoMaintainConfig(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        //CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, SetAutoMaintainConfig);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    CConfigAutoMaintain *pCfgAutoMain = new CConfigAutoMaintain();
    pCfgAutoMain->update();
    CONFIG_AUTOMAINTAIN &cfgAutomain = pCfgAutoMain->getConfig();
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "AutoDeleteFilesDays", sfmt("%d", cfgAutomain.iAutoDeleteFilesDays), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "AutoRebootDay", LoadMap(cfgAutomain.iAutoRebootDay, em_autorebootday), MPR_JSON_STRING);
    mprWriteJson(jsonResp, "AutoRebootHour", sfmt("%d", cfgAutomain.iAutoRebootHour), MPR_JSON_NUMBER);
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    delete pCfgAutoMain;
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}


void DeviceInitCheck(HttpConn *conn)
{
    httpSetStatus(conn, 200);

    // 
    if (!g_NetApp.IsTrustIP(conn->ip))
    {
        httpAddHeaderString(conn, "Content-Type", "application/json");
        MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
        mprWriteJson(jsonResp, "statusString", "OK", MPR_JSON_STRING);
        mprWriteJson(jsonResp, "statusValue", "207", MPR_JSON_NUMBER);
        httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
        httpFinalize(conn);
        return;
    }

    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
    }

    httpAddHeaderString(conn, "Content-Type", "application/json");

    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    {
        /*Init: 0-IE 
                          1- 
          initgeneral(), Init1,
        */
        int deviceInitStatus = 1;
        #if defined(JIUANYS) || defined(EDMPCLOUD) || defined(TUTK)
		deviceInitStatus = 1;
		#else
        CFile m_File;
        if (!m_File.Open("/mnt/mtd/DeviceInitStatus", CFile::modeRead))
        {
            trace("DeviceInitStatus don't exist!\n");
            deviceInitStatus = 0;
        }
        else
        {
            deviceInitStatus = 1;
            m_File.Close();
        }
		#endif
		
        mprWriteJson(jsonResp, "Init", sfmt("%d", deviceInitStatus), MPR_JSON_NUMBER);
        mprWriteJson(jsonResp, "OEMID", "0", MPR_JSON_NUMBER);

        CConfigLocation pCfgLocation;
        pCfgLocation.update();
        CONFIG_LOCATION &cfgLocation = pCfgLocation.getConfig();
        mprWriteJson(jsonResp, "Language", LoadMap(cfgLocation.iLanguage, emLanguage), MPR_JSON_STRING);
        int logotype = AppConfig::instance()->getNumber("Global.ShowLogo", 0);
        if (0 == logotype)
        {
            mprWriteJson(jsonResp, "Custom", "normal", MPR_JSON_STRING); //normal:LOGO:cpplus
        }
        else 
        {
            mprWriteJson(jsonResp, "Custom", "cpplus", MPR_JSON_STRING); //normal:LOGO:cpplus
        }
		mprWriteJson(jsonResp, "ProductModel", get_support_product_module(), MPR_JSON_STRING);
        mprWriteJson(jsonResp, "PasswordType", sfmt("%d", get_support_password_type()), MPR_JSON_NUMBER);

        // rtsp
        #if defined(FUNCTION_SUPPORT_RTSP)
        mprWriteJson(jsonResp, "SupportRtsp", "true", MPR_JSON_FALSE);
        CConfigNetRtspSet cRtspConfig;
        cRtspConfig.update();
        RTSP_SET &stRtspSet = cRtspConfig.getConfig(0);
        mprWriteJson(jsonResp, "RtspEnable", BOOL2cchar(stRtspSet.usEnable), MPR_JSON_FALSE);
        #else
        mprWriteJson(jsonResp, "SupportRtsp", "false", MPR_JSON_FALSE);
        #endif

        // onvif
        #if defined(ONVIFNEW)
        mprWriteJson(jsonResp, "SupportOnvif", "true", MPR_JSON_FALSE);
        CConfigOnvifServer CfgOnvif;
        CfgOnvif.update();
        CONFIG_ONVIF_SERVER& cfgOnvif = CfgOnvif.getConfig(); 
        mprWriteJson(jsonResp, "OnvifEnable", BOOL2cchar(cfgOnvif.enable), MPR_JSON_FALSE);
        #else
        mprWriteJson(jsonResp, "SupportOnvif", "false", MPR_JSON_FALSE);
        #endif
		
		int productCode = -1, customCode = -1;
		g_Challenger.GetProductInfo(productCode, customCode);	
		
		if((productCode == 323 && (customCode == 10 || customCode == 56 || customCode == 57 || customCode == 6 || customCode == 49)) || productCode == 153)
		{
			mprWriteJson(jsonResp, "LiveView", "false", MPR_JSON_FALSE);
		} else {
			mprWriteJson(jsonResp, "LiveView", "true", MPR_JSON_FALSE);
		}

        mprWriteJson(jsonResp, "LiveViewEnable", "true", MPR_JSON_FALSE);

        mprWriteJson(jsonResp, "statusString", "OK", MPR_JSON_STRING);
        mprWriteJson(jsonResp, "statusValue", "200", MPR_JSON_NUMBER);
    }

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));

    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);

    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void DeviceInitOption(HttpConn *conn)
{
    httpSetStatus(conn, 200);

    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        //CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
    }

    httpAddHeaderString(conn, "Content-Type", "application/json");

    char userPass[128];
    memset(userPass, 0, sizeof(userPass));
    hex_md5(userPass, strnlen(userPass,sizeof(userPass)), userPass);

    char desDecsrc[4096];
    char strDecdes[4096];
    memset(desDecsrc, 0, sizeof(desDecsrc));
    memset(strDecdes, 0, sizeof(strDecdes));

    cchar *readJson = mprReadJson(mJson, "Content");
    if (readJson)
    {
        strlcpy(desDecsrc, readJson, sizeof(desDecsrc));
    }
    str_Des_base64(desDecsrc, strDecdes, userPass, false);

    CGI_PRINT("%s recv:\n%s\n", __func__, strDecdes);
    mJson = mprParseJson(strDecdes);

    CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_QUOTES));

    char token[64];
    memset(token, 0, sizeof(token));
    readJson = mprReadJson(mJson, "Token");
    if (readJson)
    {
        strlcpy(token, readJson, sizeof(token));
    }

    int statusValue = 400;
    if (!strcmp(token, "InitPassword"))
    {
        statusValue = 200;
    }
    else
    {
        for (unsigned int i = 0; i < CgiLoginVec.size(); i++)
        {
            if (!strcmp(token, CgiLoginVec[i].userPass))
            {
                statusValue = 200;
            }
        }
    }

    if (200 == statusValue)
    {
        if (g_userManager.modPassword(mprReadJson(mJson, "UserName"), mprReadJson(mJson, "Password")))
        {
            if (!g_userManager.saveFile())
            {
                tracef("can not save user\n");
                return;
            }
        }
        else
        {
            tracef("mod passwd failed\n");
            return;
        }
        // WebONVIFONVIF
        #ifdef ONVIFNEW
        {
            const char *userName = mprReadJson(mJson, "UserName");
            const char *newPwd = mprReadJson(mJson, "Password");
            if (userName && userName[0] && newPwd && newPwd[0])
            {
                CConfigOnvifServer cfgOnvif;
                cfgOnvif.update();
                CONFIG_ONVIF_SERVER &onvif = cfgOnvif.getConfig();
                for (int i = 0; i < onvif.UserList.UserNum && i < ONVIF_USER_MAX_NUM; i++)
                {
                    if (strcmp(onvif.UserList.UserInfo[i].Username, userName) == 0)
                    {
                        strlcpy(onvif.UserList.UserInfo[i].Password, newPwd, sizeof(onvif.UserList.UserInfo[i].Password));
                        cfgOnvif.commit();
                        break;
                    }
                }
            }
            g_onvif_server_init.OnvifSreverUpdateUser();
        }
        #endif
    }

    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    {
        mprWriteJson(jsonResp, "statusString", "OK", MPR_JSON_STRING);
        mprWriteJson(jsonResp, "statusValue", sfmt("%d", statusValue), MPR_JSON_NUMBER);
    }

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));

    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);

    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void Lougout(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }
    // weblogout
    sleep(1);

    httpSetStatus(conn, 200);

    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
    }
    #if 0
    char *cookieStr = (conn->rx->cookie);

    char realsessionId[64];
    memset(realsessionId, 0, sizeof(realsessionId));

    char *ptr = NULL;

    if (cookieStr)
    ptr = strstr(cookieStr, "webSessionID=");

    if(ptr)
    strlcpy(realsessionId, ptr+strnlen("webSessionID=",16), 16);

    for(unsigned int i = 0; i < CgiLoginVec.size(); i++)
    {
        if (!strcmp(realsessionId, CgiLoginVec[i].realSessionID))
        {
            tracef("Lougout, remove login info. userName[%s]. latestLoginTime[%s]\n", CgiLoginVec[i].userName, CgiLoginVec[i].latestLoginTime);
            CgiLoginVec.erase(CgiLoginVec.begin()+i);
        }
    }
    #endif
    httpAddHeaderString(conn, "Content-Type", "application/json");
    httpFinalize(conn);

    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void sessionForget(HttpConn *conn)
{
    httpSetStatus(conn, 200);

    char salt[64];
    char sessionId[64];
    memset(salt, 0, sizeof(salt));
    memset(sessionId, 0, sizeof(sessionId));

    genrand(salt, 32);
    genrand(sessionId, 16);

    CgiLogin loginInfo;
    memset(&loginInfo, 0, sizeof(loginInfo));
    strlcpy(loginInfo.salt, salt, sizeof(loginInfo.salt));
    strlcpy(loginInfo.sessionID, sessionId, sizeof(loginInfo.sessionID));
    CgiLoginVec.push_back(loginInfo);

    httpAddHeaderString(conn, "Content-Type", "application/json");

    cJSON *jsonResp = cJSON_CreateObject();
    cJSON_AddStringToObject(jsonResp, "salt", salt);
    cJSON_AddStringToObject(jsonResp, "sessionID", sessionId);
    cJSON_AddStringToObject(jsonResp, "statusString", "OK");
    cJSON_AddNumberToObject(jsonResp, "statusValue", 200);

    cJson_httpWrite(conn, jsonResp);
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void forgetCheck(HttpConn *conn)
{
    MprJson *mJson = httpGetParams(conn);

    if (mJson->length > 0)
    {
        CGI_PRINT("[%s] recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_QUOTES));
        //{"SuperPassword":"tGVdQlfu","Sessionid":"GDJgowyJqarfQhNv","Time":"20191225"}
    }

    char sessionId[64];
    memset(sessionId, 0, sizeof(sessionId));
    cchar *readJson = mprReadJson(mJson, "Sessionid");
    if (readJson)
    {
        strlcpy(sessionId, readJson, sizeof(sessionId));
    }

    char superPassword[128];
    memset(superPassword, 0, sizeof(superPassword));
    readJson = mprReadJson(mJson, "SuperPassword");
    if (readJson)
    {
        strlcpy(superPassword, readJson, sizeof(superPassword));
        for (char *p = superPassword; *p; ++p)
        {
            if (*p >= 'A' && *p <= 'Z')
            {
                *p = (char)(*p - 'A' + 'a');
            }
        }
    }

    int statusValue = 400;
    httpSetStatus(conn, 400);

    char token[64];
    memset(token, 0, sizeof(token));
    for (unsigned int i = 0; i < CgiLoginVec.size(); i++)
    {
        if (!strcmp(sessionId, CgiLoginVec[i].sessionID))
        {
            char superPasswd[64];
            memset(superPasswd, 0, sizeof(superPasswd));
            g_localUser.getSuperPwd(superPasswd, sizeof(superPasswd));
    
            char passSaltMd5[80];
            char passSalt[160];
            memset(passSaltMd5, 0, sizeof(passSaltMd5));
            memset(passSalt, 0, sizeof(passSalt));

            strlcat(passSalt, superPasswd,sizeof(passSalt));
            strlcat(passSalt, CgiLoginVec[i].salt,sizeof(passSalt));
            hex_sha256(passSalt, strnlen(passSalt,sizeof(passSalt)), passSaltMd5);

            if (strcmp(passSaltMd5, superPassword)) break;

            httpSetStatus(conn, 200);
            statusValue = 200;
            genrand(token, 48);
            strlcpy(CgiLoginVec[i].userPass, token, sizeof(token));
        }
    }

    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);

    mprWriteJson(jsonResp, "Token", sfmt("%s", token), MPR_JSON_STRING);
    mprWriteJson(jsonResp, "statusValue", sfmt("%d", statusValue), MPR_JSON_NUMBER);
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void CommConfig(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        SetHandler(conn, SetCommConfig);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    CConfigComm *pCfgCom = new CConfigComm();
    pCfgCom->update();
    CONFIG_COMM_X &cfgCom = pCfgCom->getConfig();
    MprJson *jsonResp = mprCreateJson(MPR_JSON_ARRAY);
    for (int i = 0; i < 1; i++)
    {
        MprJson *jsonOBJ = mprCreateJson(MPR_JSON_OBJ);
        MprJson *jsonAttribute = mprCreateJson(MPR_JSON_ARRAY);
        mprWriteJsonObj(jsonAttribute, "$", mprCreateJsonValue(sfmt("%d", cfgCom.iCommAttri.nBaudBase), MPR_JSON_NUMBER));
        mprWriteJsonObj(jsonAttribute, "$", mprCreateJsonValue(LoadMap(cfgCom.iCommAttri.iParity, em_comm_parity), MPR_JSON_STRING));
        mprWriteJsonObj(jsonAttribute, "$", mprCreateJsonValue(sfmt("%d", cfgCom.iCommAttri.nDataBits), MPR_JSON_NUMBER));
        mprWriteJsonObj(jsonAttribute, "$", mprCreateJsonValue(sfmt("%d", cfgCom.iCommAttri.iStopBits), MPR_JSON_NUMBER));
        mprWriteJsonObj(jsonOBJ, "Attribute", jsonAttribute);
        mprWriteJson(jsonOBJ, "PortNo", sfmt("%d", cfgCom.iPortNo), MPR_JSON_NUMBER);
        mprWriteJson(jsonOBJ, "ProtocolName", LoadMap(cfgCom.iProtocolName, em_comm_protocol), MPR_JSON_STRING);
        mprWriteJsonObj(jsonResp, "$", jsonOBJ);
    }
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    delete pCfgCom;
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}
void guiset(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "AlarmStateEnable", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonResp, "ChanStateBitRateEnable", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonResp, "ChanStateLckEnable", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonResp, "ChanStateMtdEnable", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonResp, "ChanStateVlsEnable", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonResp, "ChannelTitleEnable", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonResp, "RecordStateEnable", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonResp, "TimeTitleEnable", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonResp, "WindowAlpha", "0", MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "RemoteEnable", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonResp, "Deflick", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonResp, "CarInfo", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonResp, "GPSInfo", "false", MPR_JSON_FALSE);
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}
void videoout(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
    mprWriteJson(jsonResp, "statusCode", "2", MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "statusString", "failed", MPR_JSON_STRING);
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));

    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void Week(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, SetOsdWeek);
        return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    CConfigOsdWeek *pOsdWeek = new CConfigOsdWeek();
    pOsdWeek->update();
    CONFIG_OSDWEEK &cfgOsdWee = pOsdWeek->getConfig();
    mprWriteJson(jsonResp, "IsShow", sfmt("%d", cfgOsdWee.IsShow), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "Reserve", "0", MPR_JSON_STRING);

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));

    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    delete pOsdWeek;
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void Security(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, SetSecurity);
        return;
    }
    CConfigAUTH *pcfgauth = new CConfigAUTH();
    pcfgauth->update();
    CONFIG_AUTH  &cfgauth = pcfgauth->getConfig();
    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "OnvifAuth", sfmt("%d", cfgauth.onvifAuth), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "RtspAuth", sfmt("%d", cfgauth.rtspAuth), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "HttpAuth", sfmt("%d", cfgauth.httpAuth), MPR_JSON_NUMBER);

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));

    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    delete pcfgauth;
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void Reboot(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
    }

    char *cookieStr = (conn->rx->cookie);

    char realsessionId[64];
    memset(realsessionId, 0, sizeof(realsessionId));

    char *ptr = NULL;

    if (cookieStr) ptr = strstr(cookieStr, "webSessionID=");

    if (ptr) strlcpy(realsessionId, ptr + strnlen("webSessionID=",16), 16);

    bool bNeedReboot = false;
    CConfigTable cfgUserAll;
    g_userManager.getUserAll(cfgUserAll);
    for (unsigned int i = 0; i < CgiLoginVec.size(); i++)
    {
        if (!strcmp(realsessionId, CgiLoginVec[i].realSessionID))
        {
            for (unsigned int userIndex = 0; userIndex < cfgUserAll.size(); userIndex++)
            {
                if (!strcmp(CgiLoginVec[i].userName, cfgUserAll[userIndex]["Name"].asCString()))
                {
                    for (unsigned int j = 0; j < cfgUserAll[userIndex]["AuthorityList"].size(); j++)
                    {
                        if (!strcmp("SysUpgrade", cfgUserAll[userIndex]["AuthorityList"][j].asCString()))
                        {
                            bNeedReboot = true;
                            tracef("Reboot! The requested user is <%s>. \n", CgiLoginVec[i].userName);
                        }
                    }
                }
            }
        }
    }
    std::string statusStr;
    if (bNeedReboot)
    {
        tracef("Device reboot...........");
        g_Challenger.Reboot(2, SHUT_ONFIF);
        //cmdpopen("reboot");
        //SystemReboot();
        statusStr = "OK And Reboot";
    }
    else
    {
        statusStr = LoadWEBMap("NoAuthority");
    }

    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "statusCode", "1", MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "statusString", sfmt("%s", statusStr.c_str()), MPR_JSON_STRING);
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));

    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void EncodeConfig(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        //CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, SetEncodeConfig, 0);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    CConfigEncode *pCfgEncode = new CConfigEncode();
    pCfgEncode->update();
    CONFIG_ENCODE &ConfigEncode = pCfgEncode->getConfig(0);
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    int num = 0;
    MEDIA_FORMAT t_foramt;
    memset(&t_foramt, 0, sizeof(t_foramt));
    for (int i = 0; i < 3; i++)
    {
        MprJson *jsonArry = mprCreateJson(MPR_JSON_ARRAY);
        if (i == 0)
        {
            mprWriteJsonObj(jsonResp, "ExtraFormat", jsonArry);
            num = EXTRATYPES;
        }
        if (i == 1)
        {
            mprWriteJsonObj(jsonResp, "MainFormat", jsonArry);
            num = ENCODE_TYPE_NUM;
        }
        if (i == 2)
        {
            mprWriteJsonObj(jsonResp, "SnapFormat", jsonArry);
            num = ENCODE_TYPE_NUM;
        }
        for (int j = 0; j < num; j++)
        {
            if (i == 0) t_foramt = ConfigEncode.dstExtraFmt[j];
            if (i == 1) t_foramt = ConfigEncode.dstMainFmt[j];
            if (i == 2) t_foramt = ConfigEncode.dstSnapFmt[j];
            MprJson *jsonTtem = mprCreateJson(MPR_JSON_OBJ);
            MprJson *jsonAudio = mprCreateJson(MPR_JSON_OBJ);
            mprWriteJson(jsonAudio, "BitRate", sfmt("%d", t_foramt.afFormat.nBitRate), MPR_JSON_NUMBER);
            mprWriteJson(jsonAudio, "MaxVolume", "0", MPR_JSON_NUMBER); //
            mprWriteJson(jsonAudio, "SampleRate", sfmt("%d", t_foramt.afFormat.nFrequency), MPR_JSON_NUMBER);
            mprWriteJsonObj(jsonTtem, "Audio", jsonAudio);
            mprWriteJson(jsonTtem, "AudioEnable", BOOL2cchar(t_foramt.bAudioEnable), MPR_JSON_VALUE);
            MprJson *jsonVideo = mprCreateJson(MPR_JSON_OBJ);
            mprWriteJson(jsonVideo, "BitRate", sfmt("%d", t_foramt.vfFormat.nBitRate), MPR_JSON_NUMBER);
            mprWriteJson(jsonVideo, "BitRateControl", LoadMap(t_foramt.vfFormat.iBitRateControl, emVideoBitRateControl), MPR_JSON_STRING);
            mprWriteJson(jsonVideo, "Compression", LoadMap(t_foramt.vfFormat.iCompression, emVideoCompression), MPR_JSON_STRING);
            mprWriteJson(jsonVideo, "FPS", sfmt("%d", t_foramt.vfFormat.nFPS), MPR_JSON_NUMBER);
            mprWriteJson(jsonVideo, "GOP", sfmt("%d", t_foramt.vfFormat.iGOP / t_foramt.vfFormat.nFPS), MPR_JSON_NUMBER);
            mprWriteJson(jsonVideo, "Quality", sfmt("%d", t_foramt.vfFormat.iQuality), MPR_JSON_NUMBER);
            mprWriteJson(jsonVideo, "Resolution", LoadMap(t_foramt.vfFormat.iResolution, emVideoResolution), MPR_JSON_STRING);
            mprWriteJsonObj(jsonTtem, "Video", jsonVideo);
            mprWriteJson(jsonTtem, "VideoEnable", BOOL2cchar(t_foramt.bVideoEnable), MPR_JSON_VALUE);
            mprWriteJsonObj(jsonArry, "$", jsonTtem);

        }

    }

    //CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    delete pCfgEncode;
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}
void IpfilterConfig(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        //CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, SetIpfilterConfig);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    CConfigNetIPFilter *pConfigNetIPFilter = new CConfigNetIPFilter();
    pConfigNetIPFilter->update();
    CONFIG_NET_IPFILTER &cfgNetIPFilter = pConfigNetIPFilter->getConfig();
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    MprJson *jsonBanned = mprCreateJson(MPR_JSON_ARRAY);
    for (int i = 0; i < MAX_FILTERIP_NUM; i++)
    {
        if (cfgNetIPFilter.BannedList[i].l != 0)
        {
            mprWriteJsonObj(jsonBanned, "$", mprCreateJsonValue(sfmt("0x%.8X", cfgNetIPFilter.BannedList[i].l), MPR_JSON_STRING));
        }
    }
    mprWriteJsonObj(jsonResp, "Banned", jsonBanned);
    mprWriteJson(jsonResp, "Enable", BOOL2cchar(cfgNetIPFilter.Enable), MPR_JSON_FALSE);

    MprJson *jsonTrusted = mprCreateJson(MPR_JSON_ARRAY);
    for (int i = 0; i < MAX_FILTERIP_NUM; i++)
    {
        if (cfgNetIPFilter.TrustList[i].l != 0)
        {
            mprWriteJsonObj(jsonTrusted, "$", mprCreateJsonValue(sfmt("0x%.8X", cfgNetIPFilter.TrustList[i].l), MPR_JSON_STRING));
        }
    }
    mprWriteJsonObj(jsonResp, "Trusted", jsonTrusted);
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
    delete pConfigNetIPFilter;
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif

}
void DdnsConfig(HttpConn *conn)
{
    char userPass[128];
    memset(userPass, 0, sizeof(userPass));
    if (!checkSessionIdValid(conn, userPass))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        SetHandler(conn, SetDdnsConfig);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }

    httpAddHeaderString(conn, "Content-Type", "application/json");
    CConfigNetDDNS *pCfgDdns = new CConfigNetDDNS();
    pCfgDdns->update();
    MprJson *jsonResp = mprCreateJson(MPR_JSON_ARRAY);
#ifdef HIFOCUS
	CONFIG_NET_DDNS &cfgDdns = pCfgDdns->getConfig(DDNS_TYPE_DYNDNS_ID);
	MprJson *jsonOBJ = mprCreateJson(MPR_JSON_OBJ);
	mprWriteJson(jsonOBJ, "DDNSKey", GetDdnsstrByID(cfgDdns.DDNSKey), MPR_JSON_STRING);
	mprWriteJson(jsonOBJ, "Enable", BOOL2cchar(cfgDdns.Enable), MPR_JSON_FALSE);
	mprWriteJson(jsonOBJ, "HostName", sfmt("%s", cfgDdns.Server.ServerName), MPR_JSON_STRING);
	MprJson *jsonServer = mprCreateJson(MPR_JSON_OBJ);
	GetServer(jsonServer, cfgDdns.Server);
	mprWriteJsonObj(jsonOBJ, "Server", jsonServer);
	mprWriteJsonObj(jsonResp, "$", jsonOBJ);
#else
    for (int i = 0; i < DDNS_MAX_NUM; i++)
    {
        CONFIG_NET_DDNS &cfgDdns = pCfgDdns->getConfig(i);
        MprJson *jsonOBJ = mprCreateJson(MPR_JSON_OBJ);
        mprWriteJson(jsonOBJ, "DDNSKey", GetDdnsstrByID(cfgDdns.DDNSKey), MPR_JSON_STRING);
        mprWriteJson(jsonOBJ, "Enable", BOOL2cchar(cfgDdns.Enable), MPR_JSON_FALSE);
        mprWriteJson(jsonOBJ, "HostName", sfmt("%s", cfgDdns.Server.ServerName), MPR_JSON_STRING);
        MprJson *jsonServer = mprCreateJson(MPR_JSON_OBJ);
        GetServer(jsonServer, cfgDdns.Server);
        mprWriteJsonObj(jsonOBJ, "Server", jsonServer);
        mprWriteJsonObj(jsonResp, "$", jsonOBJ);
    }
#endif
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));

    delete pCfgDdns;
    char base64Encdes[4096];
    memset(base64Encdes, 0, sizeof(base64Encdes));
    int retval = str_Des_base64(mprJsonToString(jsonResp, MPR_JSON_QUOTES), base64Encdes, userPass, true);
    if (retval <= 0) return;

    MprJson *jsonContent = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonContent, "Content", sfmt("%s", base64Encdes), MPR_JSON_STRING);
    mprWriteJson(jsonContent, "Length", sfmt("%d", retval), MPR_JSON_NUMBER);

    httpWrite(conn->writeq, mprJsonToString(jsonContent, MPR_JSON_QUOTES));
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void DdnsStatus(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
#ifdef _FUN_DDNS_NEW	
    if (!strcmp(conn->rx->method, "GET"))
    {
        mprWriteJson(jsonResp, "Online", "false", MPR_JSON_FALSE);
        mprWriteJson(jsonResp, "StatusCode", "0", MPR_JSON_NUMBER);
    }
    else
    {
        MprJson *mJson = httpGetParams(conn);
        int ddnsid = 0; //mJson->length = 0ddnsid=0
        if (mJson->length > 0)
        {
            ddnsid = GetIDbyDdnss(mprReadJson(mJson, "DDNSKey"));
        }
        mprWriteJson(jsonResp, "DdnsType", mprReadJson(mJson, "DDNSKey"), MPR_JSON_STRING);
        CConfigNetDDNS tcfgDdns;;
        tcfgDdns.update();
        CONFIG_NET_DDNS &cfgDdns = tcfgDdns.getConfig(ddnsid);
        if (0 == cfgDdns.Enable)
        {
            mprWriteJson(jsonResp, "Online", "false", MPR_JSON_FALSE);
            mprWriteJson(jsonResp, "StatusCode", "0", MPR_JSON_NUMBER);
        }
        else
        {
            if (g_DdnsClient.GetStatus(ddnsid))
            {
                mprWriteJson(jsonResp, "Online", "false", MPR_JSON_FALSE);
                mprWriteJson(jsonResp, "StatusCode", "-1", MPR_JSON_NUMBER);
            }
            else
            {
                mprWriteJson(jsonResp, "Online", "true", MPR_JSON_FALSE);
            }
        }
    }
#endif		
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));

    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void EmailConfig(HttpConn *conn)
{
    char userPass[128];
    memset(userPass, 0, sizeof(userPass));
    if (!checkSessionIdValid(conn, userPass))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        SetHandler(conn, SetEmailConfig);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    int i;
    CConfigNetEmail ConfigNetserver;
    ConfigNetserver.update();
    CONFIG_NET_EMAIL &configNetserver = ConfigNetserver.getConfig();
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "Attachment", sfmt("%d", configNetserver.dwAccePic), MPR_JSON_NUMBER); 
    mprWriteJson(jsonResp, "Enable", BOOL2cchar(configNetserver.Enable), MPR_JSON_FALSE);
    mprWriteJson(jsonResp, "HealthEnable", sfmt("%d", configNetserver.HealthEnable), MPR_JSON_FALSE);
    mprWriteJson(jsonResp, "UpdateInterval", sfmt("%d", configNetserver.Interval), MPR_JSON_NUMBER);
    MprJson *jsonMailServer = mprCreateJson(MPR_JSON_OBJ);
    configNetserver.Server.ip.l = 0; //webIP
    GetServer(jsonMailServer, configNetserver.Server);
    mprWriteJsonObj(jsonResp, "MailServer", jsonMailServer);
    mprWriteJson(jsonResp, "Port", sfmt("%d", configNetserver.Server.Port), MPR_JSON_NUMBER);
    MprJson *jsonRecievers = mprCreateJson(MPR_JSON_ARRAY);
    for (i = 0; i < MAX_EMAIL_RECIEVERS; i++)
    {
        mprWriteJsonObj(jsonRecievers, "$", mprCreateJsonValue(configNetserver.Recievers[i], MPR_JSON_STRING));
    }
    mprWriteJsonObj(jsonResp, "Recievers", jsonRecievers);
    MprJson *jsonSchedule = mprCreateJson(MPR_JSON_ARRAY);
    char buf[50];
    for (i = 0; i < N_MIN_TSECT; i++)
    {
        mprWriteJsonObj(jsonSchedule, "$", mprCreateJsonValue(ChangeTimeSection(buf,sizeof(buf), configNetserver.Schedule[i]), MPR_JSON_STRING));
    }
    mprWriteJsonObj(jsonResp, "Schedule", jsonSchedule);
    mprWriteJson(jsonResp, "SendAddr",  configNetserver.SendAddr, MPR_JSON_STRING);
    mprWriteJson(jsonResp, "EmailAddrMaxLen", sfmt("%d", EMAIL_ADDR_LEN - 1), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "Title",  configNetserver.Title, MPR_JSON_STRING); //WEB,cpp plus
    mprWriteJson(jsonResp, "UseSSL", BOOL2cchar(configNetserver.bUseSSL), MPR_JSON_FALSE);

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));

    char base64Encdes[4096];
    memset(base64Encdes, 0, sizeof(base64Encdes));
    int retval = str_Des_base64(mprJsonToString(jsonResp, MPR_JSON_QUOTES), base64Encdes, userPass, true);
    if (retval <= 0) return;

    MprJson *jsonContent = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonContent, "Content", sfmt("%s", base64Encdes), MPR_JSON_STRING);
    mprWriteJson(jsonContent, "Length", sfmt("%d", retval), MPR_JSON_NUMBER);
    mprWriteJson(jsonContent, "Title",  configNetserver.Title, MPR_JSON_STRING);

    CGI_PRINT("resp\n%s\n", mprJsonToString(jsonContent, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonContent, MPR_JSON_QUOTES));

    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void Emailtest(HttpConn *conn)
{
    char userPass[128];
    memset(userPass, 0, sizeof(userPass));
    if (!checkSessionIdValid(conn, userPass))
    {
        return;
    }

    httpSetStatus(conn, 200);

    /*  0:Successful mail delivery
    *   -1:Faile
    *   -2:Error in mailbox login username
    *   -3:Error password for mailbox login
    *   -4:Unable to connect to the server
    */
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    int ret = -1;
    #ifdef _USE_SMTP_MODULE
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        char userPass[128];
        memset(userPass, 0, sizeof(userPass));
        checkSessionIdValid(conn, userPass, false);

        CConfigNetEmail ConfigNetserver;
        ConfigNetserver.update();
        CONFIG_NET_EMAIL &configNetserver = ConfigNetserver.getConfig();

        char desDecsrc[4096];
        char strDecdes[4096];
        memset(desDecsrc, 0, sizeof(desDecsrc));
        memset(strDecdes, 0, sizeof(strDecdes));

        cchar *readJson = mprReadJson(mJson, "Content");
        if (readJson)
        {
            strlcpy(desDecsrc, readJson, sizeof(desDecsrc));
        }
        bool hasPlaintext = false;
        readJson = mprReadJson(mJson, "Title");
        if (readJson)
        {
            strlcpy(configNetserver.Title, readJson, sizeof(configNetserver.Title));
        }

        int retval = str_Des_base64(desDecsrc, strDecdes, userPass, false);
        if (retval <= 0) return httpFinalize(conn);

        mJson = mprParseJson(strDecdes);
        if (!mJson) return httpFinalize(conn);

        CGI_PRINT("[%s] mJson\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));

        configNetserver.dwAccePic = stoiradix(mprReadJson(mJson, "Attachment"), 16, NULL);
        configNetserver.Enable = cchar2BOOL(mprReadJson(mJson, "Enable"));
        configNetserver.HealthEnable = stoi(mprReadJson(mJson, "HealthEnable"));
        configNetserver.Interval = stoi(mprReadJson(mJson, "UpdateInterval"));
        MprJson *JsonMailServer = mprReadJsonObj(mJson, "MailServer");
        SetServer(JsonMailServer, configNetserver.Server);
        //configNetserver.Server.Port=stoi(mprReadJson(mJson,"Port"));
        cchar *mailPort = mprReadJson(JsonMailServer, "Port");
        if (mailPort) configNetserver.Server.Port = stoi(mailPort); //WEB
        MprJson *JsonRecievers = mprReadJsonObj(mJson, "Recievers");
        /* test only the receivers sent by the page; saved ones must not leak into the test */
        memset(configNetserver.Recievers, 0, sizeof(configNetserver.Recievers));
        MprJson *child;
        int item = 0;
        for (ITERATE_JSON(JsonRecievers, child, item))
        {
            if (item < MAX_EMAIL_RECIEVERS && child && child->value) strlcpy(configNetserver.Recievers[item], child->value, sizeof(configNetserver.Recievers[item]));
        }
        MprJson *JsonSchedule = mprReadJsonObj(mJson, "Schedule");
        for (int i = 0; i < N_MIN_TSECT; i++)
        {
            cchar *slot = json_named_value(JsonSchedule, sfmt("%d", i));
            if (slot) configNetserver.Schedule[i] = LoadingTimeSection(slot);
        }
        readJson = mprReadJson(mJson, "SendAddr");
        if (readJson)
        {
            strlcpy(configNetserver.SendAddr, readJson,sizeof(configNetserver.SendAddr));
        }
        if (!hasPlaintext)
        {
            readJson = mprReadJson(mJson, "Title");
            if (readJson)
            {
                strlcpy(configNetserver.Title, readJson, sizeof(configNetserver.Title));
            }
        }
        configNetserver.bUseSSL = cchar2BOOL(mprReadJson(mJson, "UseSSL"));

        ret = g_SmtpClient.OnTestSendMail(&configNetserver);
        ConfigNetserver.update();
    }
    #endif
    mprWriteJson(jsonResp, "StatusCode", sfmt("%d", ret), MPR_JSON_NUMBER);
	if(ret == 0){
    	mprWriteJson(jsonResp, "statusString", "OK", MPR_JSON_STRING);
	}
	else if(ret == -2){
    	mprWriteJson(jsonResp, "statusString", "Error in mailbox login username", MPR_JSON_STRING);
	}
	else if(ret == -3){
    	mprWriteJson(jsonResp, "statusString", "Error password for mailbox login", MPR_JSON_STRING);
	}
	else if(ret == -4){
    	mprWriteJson(jsonResp, "statusString", "Unable to connect to the server", MPR_JSON_STRING);
	}
	else {
    	mprWriteJson(jsonResp, "statusString", "failed", MPR_JSON_STRING);
	}
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);

    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void UpnpConfig(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }
    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        //CGI_PRINT("userCheck recv body:\n%s\n", mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, SetUpnpConfig);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    CConfigNetUPNP ConfigUpnp;
    ConfigUpnp.update();
    CONFIG_NET_UPNP &cfgnetupnp = ConfigUpnp.getConfig();

    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "Enable", BOOL2cchar(cfgnetupnp.Enable), MPR_JSON_FALSE);
    mprWriteJson(jsonResp, "HTTPPort", sfmt("%d", cfgnetupnp.WebPort), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "MediaPort", sfmt("%d", cfgnetupnp.TCPPort), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "MobilePort", sfmt("%d", cfgnetupnp.MobPort), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "RTSPPort", sfmt("%d", cfgnetupnp.RTSPPort), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "State", "false", MPR_JSON_FALSE); //
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);

    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}
void CloudConfig(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "Enable", "1", MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "Port", "34600", MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "Server", "www.topslink.net", MPR_JSON_STRING);
    mprWriteJson(jsonResp, "UID", "rjksi8h0e6ut", MPR_JSON_STRING);
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void FtpConfig(HttpConn *conn)
{
    char userPass[128];
    memset(userPass, 0, sizeof(userPass));
    if (!checkSessionIdValid(conn, userPass))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        SetHandler(conn, SetFtpConfig);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    CConfigFTPServer *pCfgFTPServer = new CConfigFTPServer();
    pCfgFTPServer->update();
    CONFIG_FTP_SERVER &cfgFtp = pCfgFTPServer->getConfig(0);
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "Directory", cfgFtp.RemotePathName, MPR_JSON_STRING);
    mprWriteJson(jsonResp, "Enable", BOOL2cchar(cfgFtp.Enable), MPR_JSON_FALSE);
    mprWriteJson(jsonResp, "MaxFileLen", sfmt("%d", cfgFtp.FileMaxLen), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "Emergency", BOOL2cchar(cfgFtp.Emergency), MPR_JSON_FALSE);
    MprJson *jsonServer = mprCreateJson(MPR_JSON_OBJ);
    GetServer(jsonServer, cfgFtp.Server);
    mprWriteJsonObj(jsonResp, "Server", jsonServer);
    MprJson *jsonTimeSection = mprCreateJson(MPR_JSON_ARRAY);
    char buf[50];
    for (int i = 0; i < N_MIN_TSECT; i++)
    {
        mprWriteJsonObj(jsonTimeSection, "$", mprCreateJsonValue(ChangeTimeSection(buf,sizeof(buf), cfgFtp.UpLoadPeriod[i]), MPR_JSON_STRING));
    }
    mprWriteJsonObj(jsonResp, "TimeSection", jsonTimeSection);
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));

    delete pCfgFTPServer;
    char base64Encdes[4096];
    memset(base64Encdes, 0, sizeof(base64Encdes));
    int retval = str_Des_base64(mprJsonToString(jsonResp, MPR_JSON_QUOTES), base64Encdes, userPass, true);
    if (retval <= 0) return;

    MprJson *jsonContent = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonContent, "Content", sfmt("%s", base64Encdes), MPR_JSON_STRING);
    mprWriteJson(jsonContent, "Length", sfmt("%d", retval), MPR_JSON_NUMBER);

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonContent, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonContent, MPR_JSON_QUOTES));

    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}
void ftpPath(HttpConn *conn) //
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    ///
    //FTP/FTP
    CConfigStoragePath *configStoragePath = new CConfigStoragePath();
    configStoragePath->update();
    //set
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));

        MprJson *JsonPath = mprReadJsonObj(mJson, "FtpPath");
        for (int i = 0; i < 2; i++)
        {
            STORAGE_PATH_CFG &cfgStoragePath = configStoragePath->getConfig(i);
            MprJson *JsonArray = mprReadJsonObj(JsonPath, sfmt("%d", i));
            cfgStoragePath.localPath = stoiradix(mprReadJson(JsonArray, "dwloacl"), 16, NULL);
            int oldFtpPath = cfgStoragePath.ftpPath;
            cfgStoragePath.ftpPath = stoiradix(mprReadJson(JsonArray, "dwFTP"), 16, NULL);
            //FTPFTP
            if (oldFtpPath != cfgStoragePath.ftpPath && 0x0 == cfgStoragePath.ftpPath)
            {
                CConfigFTPServer *pCfgFTPServer = new CConfigFTPServer();
                pCfgFTPServer->update();
                for (int j = 0; j < N_FTP_SERVICE; j++)
                {
                    CONFIG_FTP_SERVER &cfgFtp = pCfgFTPServer->getConfig(j);
                    cfgFtp.Enable = FALSE;
                    cfgFtp.Emergency = FALSE;
                }
                pCfgFTPServer->commit();
                delete pCfgFTPServer;
            }
            cfgStoragePath.nasPath = stoiradix(mprReadJson(JsonArray, "dwNAS"), 16, NULL);
        }
        int IRet = configStoragePath->commit();
        if ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR)
        {
            httpSetStatus(conn, 400);
        }
        else
        {
            httpAddHeaderString(conn, "Content-Type", "application/json");
            MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
            mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
            mprWriteJson(jsonResp, "statusCode", "1", MPR_JSON_NUMBER);
            mprWriteJson(jsonResp, "statusString", "OK", MPR_JSON_STRING);
            httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
        }
        delete configStoragePath;
        return httpFinalize(conn);
    }
    //get
    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "Emergency", "0", MPR_JSON_NUMBER);
    MprJson *jsonFtpPath = mprCreateJson(MPR_JSON_ARRAY);
    for (int i = 0; i < 2; i++) //WEB
    {
        MprJson *jsonItem = mprCreateJson(MPR_JSON_OBJ);
        STORAGE_PATH_CFG &cfgStoragePath = configStoragePath->getConfig(i);

        mprWriteJson(jsonItem, "dwloacl", sfmt("0x%x", cfgStoragePath.localPath), MPR_JSON_STRING);
        mprWriteJson(jsonItem, "dwFTP", sfmt("0x%x", cfgStoragePath.ftpPath), MPR_JSON_STRING);
        mprWriteJson(jsonItem, "dwNAS", sfmt("0x%x", cfgStoragePath.nasPath), MPR_JSON_STRING); //
        mprWriteJsonObj(jsonFtpPath, "$", jsonItem);
    }
    mprWriteJsonObj(jsonResp, "FtpPath", jsonFtpPath);
    mprWriteJson(jsonResp, "Reserve", "", MPR_JSON_STRING);

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
    delete configStoragePath;
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void ftptest(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    //404:Test failed, 200:Test succeeded.
    httpSetStatus(conn, 404);

    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
    mprWriteJson(jsonResp, "statusCode", "1", MPR_JSON_NUMBER);

    #if defined(FUNC_FTP_UPLOAD)
    if (0 == g_FtpClient.ftpTest())
    {
        httpSetStatus(conn, 200);
        mprWriteJson(jsonResp, "statusString", "OK", MPR_JSON_STRING);
    }
    else
    {
        mprWriteJson(jsonResp, "statusString", "OPT Failed", MPR_JSON_STRING);
    }
    #else
    mprWriteJson(jsonResp, "statusString", "OK", MPR_JSON_STRING);
    #endif
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));

    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}
extern void PppoeConfig(HttpConn *conn)
{
    char userPass[128];
    memset(userPass, 0, sizeof(userPass));
    if (!checkSessionIdValid(conn, userPass))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
    }

    NET_PPPOE_CONFIG pppoeCfg;
    memset(&pppoeCfg, 0, sizeof(NET_PPPOE_CONFIG));
    NetGetPPPoEConfig(&pppoeCfg);

    char hostIP[32];
    memset(hostIP, 0, sizeof(hostIP));
    NetGetDialIpAddress(hostIP);

    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "Enable", BOOL2cchar(pppoeCfg.enable), MPR_JSON_FALSE);
    mprWriteJson(jsonResp, "HostIP", "0x2901A8C0", MPR_JSON_STRING);
    MprJson *jsonServer = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonServer, "Address", "0x00000000", MPR_JSON_STRING);
    mprWriteJson(jsonServer, "Anonymity", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonServer, "Name", "PPPoE", MPR_JSON_STRING);
    mprWriteJson(jsonServer, "Password", sfmt("%s", pppoeCfg.password), MPR_JSON_STRING);
    mprWriteJson(jsonServer, "Port", "1900", MPR_JSON_NUMBER);
    mprWriteJson(jsonServer, "UserName", sfmt("%s", pppoeCfg.username), MPR_JSON_STRING);
    mprWriteJsonObj(jsonResp, "Server", jsonServer);
    //CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    char base64Encdes[4096];
    memset(base64Encdes, 0, sizeof(base64Encdes));
    int retval = str_Des_base64(mprJsonToString(jsonResp, MPR_JSON_QUOTES), base64Encdes, userPass, true);
    if (retval <= 0) return;

    MprJson *jsonContent = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonContent, "Content", sfmt("%s", base64Encdes), MPR_JSON_STRING);
    mprWriteJson(jsonContent, "Length", sfmt("%d", retval), MPR_JSON_NUMBER);

    httpWrite(conn->writeq, mprJsonToString(jsonContent, MPR_JSON_QUOTES));
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif

}

void LibRtmpConfig(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {		
		SetHandler(conn, SetLibRtmpConfig);		
		if (!strcmp(conn->rx->method, "PUT")) return;
	}
	
    httpAddHeaderString(conn, "Content-Type", "application/json");
	#if defined(LIBRTMP) || defined(LIBRTMPS)
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    char encode_data[512] = {0};
    int ret = 0;
    for (int i = 0; i < 1; i++)
    {
		mprWriteJson(jsonResp, "maxSrvSize", sfmt("%d", 1), MPR_JSON_NUMBER);
		MprJson *MediaStream = mprCreateJson(MPR_JSON_ARRAY);
		for (int j = 0; j < 1; j++){
			CConfigLIBRTMP cRtmpConfig;
			cRtmpConfig.update();
			CONFIG_LIBRTMP &stRtmpSet = cRtmpConfig.getConfig(0);
			MprJson *jsonCfg = mprCreateJson(MPR_JSON_OBJ);
			mprWriteJson(jsonCfg, "rtmpEnable", BOOL2cchar(stRtmpSet.rtmpEnable), MPR_JSON_FALSE);	
			mprWriteJson(jsonCfg, "rtmpMainStream", sfmt("%d", stRtmpSet.rtmpMainStream), MPR_JSON_NUMBER);	
            memset(encode_data, 0, sizeof(encode_data));
            ret = base64_encode_64((uchar*)stRtmpSet.rtmpServerUrl,(strnlen(stRtmpSet.rtmpServerUrl,sizeof(stRtmpSet.rtmpServerUrl))),encode_data,512-1);
            if(ret > 0)
            {
                mprWriteJson(jsonCfg, "rtmpServerUrl", (const char*)encode_data, MPR_JSON_STRING);
            }
			mprWriteJson(jsonCfg, "rtmpsEnable", BOOL2cchar(stRtmpSet.rtmpsEnable), MPR_JSON_FALSE);
            memset(encode_data, 0, sizeof(encode_data));
            ret = base64_encode_64((uchar*)stRtmpSet.rtmpsServerUrl,(strnlen(stRtmpSet.rtmpsServerUrl,sizeof(stRtmpSet.rtmpsServerUrl))),encode_data,512-1);
            if(ret > 0)
            {
                mprWriteJson(jsonCfg, "rtmpsServerUrl", (const char*)encode_data, MPR_JSON_STRING);
            }
			mprWriteJson(jsonCfg, "rtmpsMainStream", sfmt("%d", stRtmpSet.rtmpsMainStream), MPR_JSON_NUMBER);	
			mprWriteJsonObj(MediaStream, "$", jsonCfg);
		}
		mprWriteJsonObj(jsonResp, "MediaStream", MediaStream);
		CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
		httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
		httpFinalize(conn);
    }
	
	#endif
}

void RtspConfig(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        // CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, SetRtspConfig);
        CConfigNetUPNP ConfigUpnp;
        ConfigUpnp.update();
        CONFIG_NET_UPNP &cfgnetupnp = ConfigUpnp.getConfig();
        
         #ifdef FUNCTION_SUPPORT_RTSP
        CConfigNetRtspSet cRtspConfig;
        cRtspConfig.update();
        RTSP_SET &stRtspSet = cRtspConfig.getConfig();
        cfgnetupnp.RTSPPort = stRtspSet.usListernPort;
        #else
        cfgnetupnp.RTSPPort = 554;
        #endif
        ConfigUpnp.commit();
        #if defined(_FUNC_UPNP_MOUDLE)
        g_NetUpnp.OnConfigChanged();
        #endif
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    #ifdef FUNCTION_SUPPORT_RTSP
    CConfigNetRtspSet cRtspConfig;
    cRtspConfig.update();
    RTSP_SET &stRtspSet = cRtspConfig.getConfig(0);
    #endif
    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    MprJson *jsonClient = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonClient, "Address", "0x00000000", MPR_JSON_STRING);
    mprWriteJson(jsonClient, "Anonymity", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonClient, "Name", "", MPR_JSON_STRING);
    mprWriteJson(jsonClient, "Password", "", MPR_JSON_STRING);
    #ifdef FUNCTION_SUPPORT_RTSP
    mprWriteJson(jsonClient, "Port", sfmt("%d", stRtspSet.usListernPort), MPR_JSON_NUMBER);
    #else
    mprWriteJson(jsonClient, "Port", "554", MPR_JSON_NUMBER);
    #endif
    mprWriteJson(jsonClient, "UserName", "", MPR_JSON_STRING);
    mprWriteJsonObj(jsonResp, "Client", jsonClient);
    mprWriteJson(jsonResp, "IsClient", "false", MPR_JSON_FALSE);

    #ifdef FUNCTION_SUPPORT_RTSP
    mprWriteJson(jsonResp, "IsServer", BOOL2cchar(stRtspSet.usEnable), MPR_JSON_FALSE);
    #else
    mprWriteJson(jsonResp, "IsServer", "false", MPR_JSON_FALSE);
    #endif
    MprJson *jsonServer = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonServer, "Address", "0x00000000", MPR_JSON_STRING);
    mprWriteJson(jsonServer, "Anonymity", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonServer, "Name", "", MPR_JSON_STRING);
    mprWriteJson(jsonServer, "Password", "", MPR_JSON_STRING);
    #ifdef FUNCTION_SUPPORT_RTSP
    mprWriteJson(jsonServer, "Port", sfmt("%d", stRtspSet.usListernPort), MPR_JSON_NUMBER);
    #else
    mprWriteJson(jsonServer, "Port", "554", MPR_JSON_NUMBER);
    #endif
    mprWriteJson(jsonServer, "UserName", "", MPR_JSON_STRING);	
#ifdef RTSPSSL
	mprWriteJson(jsonServer, "RtspsEnable", BOOL2cchar(stRtspSet.usRtspsEnable), MPR_JSON_FALSE);
    mprWriteJson(jsonServer, "RTSPSPort", sfmt("%d", stRtspSet.usRTSPSPort), MPR_JSON_NUMBER);
#else
	mprWriteJson(jsonServer, "RtspsEnable", "false", MPR_JSON_FALSE);
	mprWriteJson(jsonServer, "RTSPSPort", "322", MPR_JSON_NUMBER);
#endif
    mprWriteJsonObj(jsonResp, "Server", jsonServer);
#ifdef FUNCTION_SUPPORT_RTSP
    writeJsonRtspMulticast(jsonResp, stRtspSet);
#endif
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}
void HttpsConfig(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        CertInfo_t CerInfo;
        CertInfo_t CaCerInfo;

        MprJson *certJson = mprReadJsonObj(mJson, "ServerCrt");
        if (certJson)
        {
            if(certJson->length > 0)
            {
                cchar *readJson = mprReadJson(certJson, "Country");
                if (readJson)
                {
                    CerInfo.country = readJson;
                }
                readJson = mprReadJson(certJson, "State");
                if (readJson)
                {
                    CerInfo.state = readJson;
                }
                readJson = mprReadJson(certJson, "Locality");
                if (readJson)
                {
                    CerInfo.city = readJson;
                }
                readJson = mprReadJson(certJson, "Organization");
                if (readJson)
                {
                    CerInfo.organization = readJson;
                }
                readJson = mprReadJson(certJson, "OrgUnit");
                if (readJson)
                {
                    CerInfo.organizationalUnit = readJson;
                }
                readJson = mprReadJson(certJson, "CommonName");
                if (readJson)
                {
                    CerInfo.commonName = readJson;
                }
                readJson = mprReadJson(certJson, "Emailaddress");
                if (readJson)
                {
                    if (strlen(readJson) > 0 && !is_valid_email_addr(readJson))
                    {
                        MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
                        mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
                        mprWriteJson(jsonResp, "statusCode", "4", MPR_JSON_NUMBER);
                        mprWriteJson(jsonResp, "statusString", LoadWEBMap("Invalid Email Address"), MPR_JSON_STRING);
                        httpAddHeaderString(conn, "Content-Type", "application/json");
                        httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
                        httpFinalize(conn);
                        return;
                    }
                    CerInfo.email = readJson;
                    CaCerInfo.email = readJson;
                }
                readJson = mprReadJson(certJson, "UsefulLife");
                if (readJson)
                {
                    CerInfo.validDays =stoi(readJson);
                }
                readJson = mprReadJson(certJson, "keySize");
                if (readJson)
                {
                    CerInfo.keySize =stoi(readJson);
                }else
                {
                    CerInfo.keySize = 2048;
                }

                CertInfo fileCa;
                CertInfo fileServer;
                if (!RtsGetCustomCertInfo(fileCa, fileServer))
                {
                    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
                    mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
                    mprWriteJson(jsonResp, "statusCode", "4", MPR_JSON_NUMBER);
                    mprWriteJson(jsonResp, "statusString", "Failed to get cert info from file", MPR_JSON_STRING);
                    httpAddHeaderString(conn, "Content-Type", "application/json");
                    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
                    httpFinalize(conn);
                    return;
                }
                CaCerInfo = fileCa;

                if(!CerInfo.country.empty() && !CerInfo.commonName.empty() && CerInfo.validDays > 0)
                {
                    std::string CaCertFile = "/var/ca.crt";
                    std::string CakeyFile = "/var/ca.key";	
                    std::string certFile = "/var/web.crt";
                    std::string keyFile = "/var/web.key";
                    std::string statusCode;
                    std::string statusString;
                    CGI_PRINT ("The certificate is being generated...\n");
                    if (g_RtsOpensslTool.generateSelfSignedCertificateV2(CaCerInfo, CerInfo, CaCertFile, CakeyFile, certFile, keyFile)) 
                    {
                        SystemShell("cp /var/web.crt /mnt/mtd/web.crt");
                        SystemShell("cp /var/web.key /mnt/mtd/web.key");
                        SystemShell("cp /var/ca.crt /mnt/mtd/ca.crt");
                    }
                }
                usleep(200*1000);
            }
        }
    }


	CConfigNetHttps httpsconfig;
	httpsconfig.update();
	CONFIG_NET_HTTPS &cfghttps = httpsconfig.getConfig();

    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "Enable", BOOL2cchar(cfghttps.enable), MPR_JSON_NUMBER);
    //mprWriteJson(jsonResp, "Port", "443", MPR_JSON_NUMBER); //HttpsPort()
    mprWriteJson(jsonResp, "RootCrtPath", "/mnt/custom/ca.crt", MPR_JSON_STRING);
    MprJson *jsonServerCrt = mprCreateJson(MPR_JSON_OBJ);
    CertInfo_t CerInfo;
    CerInfo = g_RtsOpensslTool.getCertificateSummary("/var/web.crt");
    mprWriteJson(jsonServerCrt, "CommonName", CerInfo.commonName.c_str(), MPR_JSON_STRING);
    mprWriteJson(jsonServerCrt, "Country", CerInfo.country.c_str(), MPR_JSON_STRING);
    mprWriteJson(jsonServerCrt, "State", CerInfo.state.c_str(), MPR_JSON_STRING);
    mprWriteJson(jsonServerCrt, "Locality", CerInfo.city.c_str(), MPR_JSON_STRING);
    mprWriteJson(jsonServerCrt, "Organization",  CerInfo.organization.c_str(), MPR_JSON_STRING);
    mprWriteJson(jsonServerCrt, "OrgUnit", CerInfo.organizationalUnit.c_str(), MPR_JSON_STRING);
    mprWriteJson(jsonServerCrt, "Emailaddress", CerInfo.email.c_str(), MPR_JSON_STRING);
    mprWriteJson(jsonServerCrt, "Path", "/mnt/mtd/Config/web.crt", MPR_JSON_STRING);
    mprWriteJson(jsonServerCrt, "UsefulLife", sfmt("%d", CerInfo.validDays), MPR_JSON_STRING);
    mprWriteJsonObj(jsonResp, "ServerCrt", jsonServerCrt);
    mprWriteJson(jsonResp, "Reserve", "", MPR_JSON_STRING);

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void HttpsPort(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, SetHttpsPortConfig);
        if (!strcmp(conn->rx->method, "PUT"))
        {
            return;
        }

    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);

    CConfigNetHttps httpsconfig;
    httpsconfig.update();
    CONFIG_NET_HTTPS &cfghttps = httpsconfig.getConfig();
    mprWriteJson(jsonResp, "Enable", BOOL2cchar(cfghttps.enable), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "Port", sfmt("%d", cfghttps.port), MPR_JSON_NUMBER);

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void OnvifConfig(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, SetOnvifConfig);
        if (!strcmp(conn->rx->method, "PUT"))
        {
            httpFinalize(conn);
            return;
        }

    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
#if defined(ONVIFNEW)
	CConfigOnvifServer CfgOnvif;
	CfgOnvif.update();
	CONFIG_ONVIF_SERVER& cfgOnvif = CfgOnvif.getConfig(); 
    mprWriteJson(jsonResp, "Enable", sfmt("%d", cfgOnvif.enable), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "UserNum", sfmt("%d", cfgOnvif.UserList.UserNum), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "DiscoveryMod", sfmt("%d", cfgOnvif.iDiscoveryMod), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "DhcpEnable", sfmt("%d", cfgOnvif.iDhcpEnable), MPR_JSON_NUMBER);

	MprJson *jsonOnvif = mprCreateJson(MPR_JSON_ARRAY);
    for (int i = 0; i < ONVIF_USER_MAX_NUM; i++)
    {
        MprJson *jsonItem = GetOnvifInfo(&cfgOnvif.UserList.UserInfo[i]);
        mprWriteJsonObj(jsonOnvif, "$", jsonItem);
    }
    mprWriteJsonObj(jsonResp, "OnvifConfig", jsonOnvif);
#endif
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

// void CreateSvrcert(HttpConn *conn)
// { 
//     if (!checkSessionIdValid(conn))
//     {
//         return;
//     }

//     httpSetStatus(conn, 200);
//     MprJson *mJson = httpGetParams(conn);
//     if (mJson->length > 0)
//     {
//         CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
//     }

//     CertInfo_t CerInfo;
//     cchar *readJson = mprReadJson(mJson, "country");
//     if (readJson)
//     {
//         CerInfo.country = readJson;
//     }
//     readJson = mprReadJson(mJson, "state");
//     if (readJson)
//     {
//         CerInfo.state = readJson;
//     }
//     readJson = mprReadJson(mJson, "city");
//     if (readJson)
//     {
//         CerInfo.city = readJson;
//     }
//     readJson = mprReadJson(mJson, "organization");
//     if (readJson)
//     {
//         CerInfo.organization = readJson;
//     }
//     readJson = mprReadJson(mJson, "organizationalUnit");
//     if (readJson)
//     {
//         CerInfo.organizationalUnit = readJson;
//     }
//     readJson = mprReadJson(mJson, "commonName");
//     if (readJson)
//     {
//         CerInfo.commonName = readJson;
//     }
//     readJson = mprReadJson(mJson, "email");
//     if (readJson)
//     {
//         CerInfo.email = readJson;
//     }
//     readJson = mprReadJson(mJson, "validDays");
//     if (readJson)
//     {
//         CerInfo.validDays =stoi(readJson);
//     }
//     readJson = mprReadJson(mJson, "keySize");
//     if (readJson)
//     {
//         CerInfo.keySize = stoi(readJson);
//     }

// 	// CerInfo.country = "CN";
// 	// CerInfo.state = "Guangdong";
// 	// CerInfo.city = "Shenzhen";
// 	// CerInfo.organization = "edmpcloud.com";
// 	// CerInfo.organizationalUnit = "edmpcloud.com";
// 	// CerInfo.commonName = "edmpcloud.com";
// 	// CerInfo.email = "edmpcloud@edmpcloud.com";
// 	// CerInfo.validDays = 3650;
// 	// CerInfo.keySize = 2048;

//     std::string certFile = "/mnt/mtd/web_cert.pem";
//     std::string keyFile = "/mnt/mtd/web_key.pem";
//     std::string statusCode;
//     std::string statusString;

// 	CGI_PRINT ("The certificate is being generated...\n");
//     if (g_RtsOpensslTool.generateSelfSignedCertificate(CerInfo, certFile, keyFile)) {
//         CGI_PRINT("Certificate generation success!\n");
//         // CGI_PRINT("certFile: %s\n",certFile.c_str());
//         // CGI_PRINT("keyFile: %s\n",keyFile.c_str());
//         statusCode = "1";
//         statusString = "OK";
//     } else {
//         CGI_PRINT("Certificate generation failed! \n");
//         statusCode = "2";
//         statusString = "failed";
//     }

//     httpAddHeaderString(conn, "Content-Type", "application/json");
//     MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
//     mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
//     mprWriteJson(jsonResp, "statusCode", statusCode.c_str(), MPR_JSON_NUMBER);
//     mprWriteJson(jsonResp, "statusString", statusString.c_str(), MPR_JSON_STRING);
//     CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));

//     httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
//     httpFinalize(conn);

//     #if POSSIBLE
//     /*
//         Useful things to do in actions
//      */
//     httpRedirect(conn, 302, "/other-uri");
//     httpError(conn, 409, "My message : %d", 5);
//     #endif

// }

void Svrcertinfo(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    MprJson *jsonissuer = mprCreateJson(MPR_JSON_OBJ);
#if 0
    mprWriteJson(jsonissuer, "CommonName", "General", MPR_JSON_STRING);
    mprWriteJson(jsonissuer, "Country", "CN", MPR_JSON_STRING);
    mprWriteJson(jsonissuer, "Email", "", MPR_JSON_STRING);
    mprWriteJson(jsonissuer, "Locality", "", MPR_JSON_STRING);
    mprWriteJson(jsonissuer, "Organization", "Wanjiaan", MPR_JSON_STRING);
    mprWriteJson(jsonissuer, "OrganizationUnit", "", MPR_JSON_STRING);
    mprWriteJson(jsonissuer, "State", "", MPR_JSON_STRING);
    mprWriteJsonObj(jsonResp, "issuer", jsonissuer);
    MprJson *jsonsubject = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonsubject, "CommonName", "192.168.1.24", MPR_JSON_STRING);
    mprWriteJson(jsonsubject, "Country", "con", MPR_JSON_STRING);
    mprWriteJson(jsonsubject, "Email", "", MPR_JSON_STRING);
    mprWriteJson(jsonsubject, "Locality", "", MPR_JSON_STRING);
    mprWriteJson(jsonsubject, "Organization", "Wanjiaan", MPR_JSON_STRING);
    mprWriteJson(jsonsubject, "OrganizationUnit", "", MPR_JSON_STRING);
    mprWriteJson(jsonsubject, "State", "", MPR_JSON_STRING);
    mprWriteJsonObj(jsonResp, "subject", jsonsubject);
    MprJson *jsonusefulLife = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonusefulLife, "End", "2020-08-02 00:00:00", MPR_JSON_STRING);
    mprWriteJson(jsonusefulLife, "Start", "2019-08-03 00:00:00", MPR_JSON_STRING);
    mprWriteJsonObj(jsonResp, "usefulLife", jsonusefulLife);
#endif
    if(access("/var/web.crt",F_OK) == 0)
    {
        CertInfo_t CerInfo;
        CerInfo = g_RtsOpensslTool.getCertificateSummary("/var/web.crt");
        mprWriteJson(jsonissuer, "CommonName", CerInfo.issuerCommonName.c_str(), MPR_JSON_STRING);
        mprWriteJson(jsonissuer, "Country", CerInfo.issuerCountry.c_str(), MPR_JSON_STRING);
        mprWriteJson(jsonissuer, "Email", CerInfo.issuerEmail.c_str(), MPR_JSON_STRING);
        mprWriteJson(jsonissuer, "Locality", CerInfo.issuerCity.c_str(), MPR_JSON_STRING);
        mprWriteJson(jsonissuer, "Organization", CerInfo.issuerOrganization.c_str(), MPR_JSON_STRING);
        mprWriteJson(jsonissuer, "OrganizationUnit", CerInfo.issuerOrganizationalUnit.c_str(), MPR_JSON_STRING);
        mprWriteJson(jsonissuer, "State", CerInfo.issuerState.c_str(), MPR_JSON_STRING);
        mprWriteJsonObj(jsonResp, "issuer", jsonissuer);
        MprJson *jsonsubject = mprCreateJson(MPR_JSON_OBJ);
        mprWriteJson(jsonsubject, "CommonName", CerInfo.commonName.c_str(), MPR_JSON_STRING);
        mprWriteJson(jsonsubject, "Country", CerInfo.country.c_str(), MPR_JSON_STRING);
        mprWriteJson(jsonsubject, "Email", CerInfo.email.c_str(), MPR_JSON_STRING);
        mprWriteJson(jsonsubject, "Locality", CerInfo.city.c_str(), MPR_JSON_STRING);
        mprWriteJson(jsonsubject, "Organization", CerInfo.organization.c_str(), MPR_JSON_STRING);
        mprWriteJson(jsonsubject, "OrganizationUnit", CerInfo.organizationalUnit.c_str(), MPR_JSON_STRING);
        mprWriteJson(jsonsubject, "State", CerInfo.state.c_str(), MPR_JSON_STRING);
        mprWriteJsonObj(jsonResp, "subject", jsonsubject);
        MprJson *jsonusefulLife = mprCreateJson(MPR_JSON_OBJ);
        mprWriteJson(jsonusefulLife, "End", CerInfo.endDate.c_str(), MPR_JSON_STRING);
        mprWriteJson(jsonusefulLife, "Start", CerInfo.startDate.c_str(), MPR_JSON_STRING);
        mprWriteJsonObj(jsonResp, "usefulLife", jsonusefulLife); 
    }
    else
    {
        mprWriteJson(jsonResp, "statusString", "OPT Failed",MPR_JSON_STRING); 

    }


    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}
void Removesvrcert(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
    }

    SystemShell("rm /mnt/mtd/web.key /mnt/mtd/web.crt -rf");
    SystemShell("rm /var/web.key /var/web.crt -rf");

    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
    if(access("/var/web.crt",F_OK) != 0 && access("/mnt/mtd/web.crt",F_OK) != 0)
    {
        mprWriteJson(jsonResp, "statusCode", "1", MPR_JSON_NUMBER);
        mprWriteJson(jsonResp, "statusString", "OK", MPR_JSON_STRING);
    }else
    {
        mprWriteJson(jsonResp, "statusCode", "0", MPR_JSON_NUMBER);
        mprWriteJson(jsonResp, "statusString", "Failed", MPR_JSON_STRING);
    }

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));

    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}
void Exportrootcert(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
    mprWriteJson(jsonResp, "statusCode", "1", MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "statusString", "OK", MPR_JSON_STRING);
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));

    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

// ssl
void Importsvrcert(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
    }
/*
{
    certificateData: {
        certificate: "-----BEGIN CERTIFICATE-----\nMIID/jCCAuagAwIBAgIGAJmZmRAAMA0GCSqGSIb3DQEBCwUAMIGaMQswCQYDVQQG\nEwJVUzETMBEGA1UECAwKV2FzaGluZ3RvbjEQMA4GA1UEBwwHU2VhdHRsZTEUMBIG\nA1UECgwLRXhhbXBsZS5jb20xEjAQBgNVBAsMCUxpY2Vuc2luZzEUMBIGA1UEAwwL\nZXhhbXBsZS5jb20xJDAiBgkqhkiG9w0BCQEWFWxpY2Vuc2luZ0BleGFtcGxlLmNv\nbTAeFw0xNTEwMjkwMDU3MTVaFw0yNTEwMjYwMDU3MTVaMIGIMQswCQYDVQQGEwJV\nUzETMBEGA1UECAwKV2FzaGluZ3RvbjEUMBIGA1UECgwLRXhhbXBsZS5jb20xEzAR\nBgNVBAsMClByb2R1Y3Rpb24xEjAQBgNVBAMMCWxvY2FsaG9zdDElMCMGCSqGSIb3\nDQEJARYWcHJvZHVjdGlvbkBleGFtcGxlLmNvbTCCASIwDQYJKoZIhvcNAQEBBQAD\nggEPADCCAQoCggEBAMsnebbQ8YQD0KsajXKFR5/wWyhtUDU14Oefaa9U4dxmvG8n\ncN20eSjtStgfLYE3UdM0DtoUtpiuPoO/4o22uwsOE3yf6d80EZqgl7UNaAwsnIkq\noY3y0n32jiSVKix/gvIjdGX2mie8sT1Q+/oJRY0pwdpUoMgzFHuAIp6BZ+p2rTY8\ncsRMHqaquUJG93LANY7tfVLMTGGQLaS/knahp0TJLOb8OxS1ahFwLdN3vCCw+Lkl\nONn6KGlf7eh3hQ1KFJ/541ZZVOKhuww9PQ3Vqjw602QtWnQ4XsdbIs78Asi+Q1VV\nR0XPo9EauXQ5E5BD5qHAH2q6kV5/fPmx5tACy+sCAwEAAaNaMFgwCQYDVR0TBAIw\nADAdBgNVHQ4EFgQUVIKy9kYUEKgzlxrzy2UiKjFARgQwHwYDVR0jBBgwFoAUStYL\nMguPr/g+md/g4HCzp6YGeSgwCwYDVR0PBAQDAgXgMA0GCSqGSIb3DQEBCwUAA4IB\nAQAtjZFgLn48+9Cvi5+0etzsKYLpJWKSIl5pl/bWvKKsgv6Rg5x8J0WgzoYIuTfg\nhcCnX/mb5bbam6dOC9kM3YX5EHe7d74sScfvpRZUkG/Qbsg11TLIGyRl1s2RlV6Y\naDMUU+pPsi3ncc+7zKzNZuYyatxVF7J23DlrcUNZBNXK/18K4c78Ub/+40AyEddt\nnen3lhhx912rjYlaNVteKbB15Y5x3CtD8UJYD/GNX0Azrdc5iESsjE4SYOIpWf6w\nrceC3DeDW24UG+zBCLJ8AZiyDM4gloBG40bdpq8TUKuVoRBxcNUI3StlQJ/8hHc/\nJRX5EeYN923b81EhcG99e+i/\n-----END CERTIFICATE-----\n",
        privateKey: "-----BEGIN RSA PRIVATE KEY-----\nMIIEpAIBAAKCAQEAyyd5ttDxhAPQqxqNcoVHn/BbKG1QNTXg559pr1Th3Ga8bydw\n3bR5KO1K2B8tgTdR0zQO2hS2mK4+g7/ijba7Cw4TfJ/p3zQRmqCXtQ1oDCyciSqh\njfLSffaOJJUqLH+C8iN0ZfaaJ7yxPVD7+glFjSnB2lSgyDMUe4AinoFn6natNjxy\nxEwepqq5Qkb3csA1ju19UsxMYZAtpL+SdqGnRMks5vw7FLVqEXAt03e8ILD4uSU4\n2fooaV/t6HeFDUoUn/njVllU4qG7DD09DdWqPDrTZC1adDhex1sizvwCyL5DVVVH\nRc+j0Rq5dDkTkEPmocAfarqRXn98+bHm0ALL6wIDAQABAoIBAHxLVbOdmPa9YtEc\n+MfFdbIMW6mbYAR+R3FPXljwpRO1I7saNXrf7XU14aHjSXMShpSi+CdDnwhBK2xu\nXU15LG0yGogYSv3OHKsvcEJMxokUTl254Ig5tcFttT/6p4f8KAC/4npz65M+Zm5u\newxa2dvpXXqYZpq2beS12/iAkjSnej0urz6Q6aIb5xqPWspC+lf2AD1VDEBrLgjA\n1iE8kjI3qTqAAWQEkwfXSQ6LfDGSRzxyK2b9lTfH2g2mvBSkP28bLYVkaNSx/HRX\nB3rXnXenAFWQCbAcM0ttFYCEHdb2tQpJRX2bzcuhIJIZZMLlQTveB7RudrNKcAdD\nUfYWBwECgYEA7aAfcOTt8dMX3aSnsbx0FZcquBjgVU/LGbncyrJ6mg6sHV5oxjcQ\n/CLzLsQlRaSoVvnS5ldcLemMVeO0Y87eHfqoiVvZDO+MKzljv8YKPTH7Na0y4caf\nKkUjJFGklJzOI1VUbIaR9esDMIlWFrAp6IM4fcOHBoX7mmQ+Q+Qq72sCgYEA2tz7\nYJkXrQ2PkYh/zqMMrZVL7X9nEVHPZ7ISJDUKAxY+L+VFdSJAJB+5QQndxK6E+/tD\nYi1DOKTWTuzpOLrmCPKrLxv2eehg6TLLAqxJTRV066WfdwLExT3eu4zttpc4TUxX\nTWG+gohKhTNGSX6AVey8Otcdtn3so+Vov9ctNYECgYEAvEn23+Pmz4mvDYedAW8M\npNcFmJ7Nk4wIqTfnRg4qq8wYgaT/bKDRqpifDV2LEyYn5dNLVA3BEvhOpPgrRjLz\nOdoWldDbqi5eaRmuepUYI+lo3t2Axfo2wK3L7Mlsmf2uMb05ik0Pd0djXaBVQOES\nNBVWPAElCvw7o9jupak0hEUCgYEAjh4IrYU7toejvmDgfRGrXdwgXavpBXoWL8OV\nvCUkxzReVUOPgqwm8k4XQYBinSCmAen6q3mwuMtwzfdQyiGy1gSd3A1QU4DtzP/K\ni4XMY12Xep0lm2YU1++A/lBY28P+L1NvLTRXPPO7UBsnfPnD5AfBgoPFK4dBbnu9\nNTVIigECgYBSRYVro0dgTx55VuVwLxxaYX/5jMVy+V8rK+NAVlpFEGN7zzSuvdGT\n3FAsdbTI3XnKFdAwosptipQGT05f1hiKHVoQoVgLMMKFfFnVPDAgyaDiDdnmMSgB\nNVysXjI95zTPZKSVacK7bFu1xE2NM+KjcgK0lSXzSN9XiD8qTi5W/Q==\n-----END RSA PRIVATE KEY-----\n"
    }
}
*/
    std::string certFile = "/var/web.crt";
    std::string keyFile = "/var/web.key";
    std::string certContent;
    std::string keyContent; 
    std::string statusCode = "2";
    std::string statusString = "failed";
    bool certSaved = false;
    bool keySaved = false;

    MprJson *certJson = mprReadJsonObj(mJson, "certificateData");
    if (certJson)
    {
        if(certJson->length > 0)
        {
            certContent = mprReadJson(certJson, "certificate");
            keyContent = mprReadJson(certJson, "privateKey");
            if(!certContent.empty() && !keyContent.empty())
            {
                certSaved  = g_RtsOpensslTool.saveCertificateContent(certContent, certFile);
                keySaved  = g_RtsOpensslTool.saveKeyContent(keyContent, keyFile);
            }
            if(certSaved && keySaved)
            {
                SystemShell("cp /var/web.crt /mnt/mtd/web.crt");
                SystemShell("cp /var/web.key /mnt/mtd/web.key");
                statusCode = "1";
                statusString = "OK";
            }
        }
    }

    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
    mprWriteJson(jsonResp, "statusCode", statusCode.c_str(), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "statusString", statusString.c_str(), MPR_JSON_STRING);
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));

    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void Exporsvrtcert(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
    }
    std::string certFile = "/var/web.crt";
    std::string certContent = g_RtsOpensslTool.getCertificateContent(certFile);
#if 0
        "-----BEGIN CERTIFICATE-----\n"
        "MIID/jCCAuagAwIBAgIGAJmZmRAAMA0GCSqGSIb3DQEBCwUAMIGaMQswCQYDVQQG\n"
        "EwJVUzETMBEGA1UECAwKV2FzaGluZ3RvbjEQMA4GA1UEBwwHU2VhdHRsZTEUMBIG\n"
        "A1UECgwLRXhhbXBsZS5jb20xEjAQBgNVBAsMCUxpY2Vuc2luZzEUMBIGA1UEAwwL\n"
        "ZXhhbXBsZS5jb20xJDAiBgkqhkiG9w0BCQEWFWxpY2Vuc2luZ0BleGFtcGxlLmNv\n"
        "bTAeFw0xNTEwMjkwMDU3MTVaFw0yNTEwMjYwMDU3MTVaMIGIMQswCQYDVQQGEwJV\n"
        "UzETMBEGA1UECAwKV2FzaGluZ3RvbjEUMBIGA1UECgwLRXhhbXBsZS5jb20xEzAR\n"
        "BgNVBAsMClByb2R1Y3Rpb24xEjAQBgNVBAMMCWxvY2FsaG9zdDElMCMGCSqGSIb3\n"
        "DQEJARYWcHJvZHVjdGlvbkBleGFtcGxlLmNvbTCCASIwDQYJKoZIhvcNAQEBBQAD\n"
        "ggEPADCCAQoCggEBAMsnebbQ8YQD0KsajXKFR5/wWyhtUDU14Oefaa9U4dxmvG8n\n"
        "cN20eSjtStgfLYE3UdM0DtoUtpiuPoO/4o22uwsOE3yf6d80EZqgl7UNaAwsnIkq\n"
        "oY3y0n32jiSVKix/gvIjdGX2mie8sT1Q+/oJRY0pwdpUoMgzFHuAIp6BZ+p2rTY8\n"
        "csRMHqaquUJG93LANY7tfVLMTGGQLaS/knahp0TJLOb8OxS1ahFwLdN3vCCw+Lkl\n"
        "ONn6KGlf7eh3hQ1KFJ/541ZZVOKhuww9PQ3Vqjw602QtWnQ4XsdbIs78Asi+Q1VV\n"
        "R0XPo9EauXQ5E5BD5qHAH2q6kV5/fPmx5tACy+sCAwEAAaNaMFgwCQYDVR0TBAIw\n"
        "ADAdBgNVHQ4EFgQUVIKy9kYUEKgzlxrzy2UiKjFARgQwHwYDVR0jBBgwFoAUStYL\n"
        "MguPr/g+md/g4HCzp6YGeSgwCwYDVR0PBAQDAgXgMA0GCSqGSIb3DQEBCwUAA4IB\n"
        "AQAtjZFgLn48+9Cvi5+0etzsKYLpJWKSIl5pl/bWvKKsgv6Rg5x8J0WgzoYIuTfg\n"
        "hcCnX/mb5bbam6dOC9kM3YX5EHe7d74sScfvpRZUkG/Qbsg11TLIGyRl1s2RlV6Y\n"
        "aDMUU+pPsi3ncc+7zKzNZuYyatxVF7J23DlrcUNZBNXK/18K4c78Ub/+40AyEddt\n"
        "nen3lhhx912rjYlaNVteKbB15Y5x3CtD8UJYD/GNX0Azrdc5iESsjE4SYOIpWf6w\n"
        "rceC3DeDW24UG+zBCLJ8AZiyDM4gloBG40bdpq8TUKuVoRBxcNUI3StlQJ/8hHc/\n"
        "JRX5EeYN923b81EhcG99e+i/\n"
        "-----END CERTIFICATE-----\n";
#endif
    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    if(!certContent.empty())
    {
        mprWriteJson(jsonResp, "certificateData", certContent.c_str(), MPR_JSON_STRING);
        mprWriteJson(jsonResp, "statusCode", "1", MPR_JSON_NUMBER);
        mprWriteJson(jsonResp, "statusString", "OK", MPR_JSON_STRING);
    }else
    {
        mprWriteJson(jsonResp, "certificateData", "", MPR_JSON_STRING);
        mprWriteJson(jsonResp, "statusCode", "2", MPR_JSON_NUMBER);
        mprWriteJson(jsonResp, "statusString", "failed", MPR_JSON_STRING);
    }

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));

    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif

/*
-----BEGIN CERTIFICATE-----\nMIID/jCCAuagAwIBAgIGAJmZmRAAMA0GCSqGSIb3DQEBCwUAMIGaMQswCQYDVQQG\nEwJVUzETMBEGA1UECAwKV2FzaGluZ3RvbjEQMA4GA1UEBwwHU2VhdHRsZTEUMBIG\nA1UECgwLRXhhbXBsZS5jb20xEjAQBgNVBAsMCUxpY2Vuc2luZzEUMBIGA1UEAwwL\nZXhhbXBsZS5jb20xJDAiBgkqhkiG9w0BCQEWFWxpY2Vuc2luZ0BleGFtcGxlLmNv\nbTAeFw0xNTEwMjkwMDU3MTVaFw0yNTEwMjYwMDU3MTVaMIGIMQswCQYDVQQGEwJV\nUzETMBEGA1UECAwKV2FzaGluZ3RvbjEUMBIGA1UECgwLRXhhbXBsZS5jb20xEzAR\nBgNVBAsMClByb2R1Y3Rpb24xEjAQBgNVBAMMCWxvY2FsaG9zdDElMCMGCSqGSIb3\nDQEJARYWcHJvZHVjdGlvbkBleGFtcGxlLmNvbTCCASIwDQYJKoZIhvcNAQEBBQAD\nggEPADCCAQoCggEBAMsnebbQ8YQD0KsajXKFR5/wWyhtUDU14Oefaa9U4dxmvG8n\ncN20eSjtStgfLYE3UdM0DtoUtpiuPoO/4o22uwsOE3yf6d80EZqgl7UNaAwsnIkq\noY3y0n32jiSVKix/gvIjdGX2mie8sT1Q+/oJRY0pwdpUoMgzFHuAIp6BZ+p2rTY8\ncsRMHqaquUJG93LANY7tfVLMTGGQLaS/knahp0TJLOb8OxS1ahFwLdN3vCCw+Lkl\nONn6KGlf7eh3hQ1KFJ/541ZZVOKhuww9PQ3Vqjw602QtWnQ4XsdbIs78Asi+Q1VV\nR0XPo9EauXQ5E5BD5qHAH2q6kV5/fPmx5tACy+sCAwEAAaNaMFgwCQYDVR0TBAIw\nADAdBgNVHQ4EFgQUVIKy9kYUEKgzlxrzy2UiKjFARgQwHwYDVR0jBBgwFoAUStYL\nMguPr/g+md/g4HCzp6YGeSgwCwYDVR0PBAQDAgXgMA0GCSqGSIb3DQEBCwUAA4IB\nAQAtjZFgLn48+9Cvi5+0etzsKYLpJWKSIl5pl/bWvKKsgv6Rg5x8J0WgzoYIuTfg\nhcCnX/mb5bbam6dOC9kM3YX5EHe7d74sScfvpRZUkG/Qbsg11TLIGyRl1s2RlV6Y\naDMUU+pPsi3ncc+7zKzNZuYyatxVF7J23DlrcUNZBNXK/18K4c78Ub/+40AyEddt\nnen3lhhx912rjYlaNVteKbB15Y5x3CtD8UJYD/GNX0Azrdc5iESsjE4SYOIpWf6w\nrceC3DeDW24UG+zBCLJ8AZiyDM4gloBG40bdpq8TUKuVoRBxcNUI3StlQJ/8hHc/\nJRX5EeYN923b81EhcG99e+i/\n-----END CERTIFICATE-----\n

{
  "statusString": "OK",
  "certificateData": "-----BEGIN CERTIFICATE-----\nMIIEpDCCA4ygAwIBAgIJAK8...\n-----END CERTIFICATE-----\n"
}

*/

}


void Otaupgrade(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "Check", "false", MPR_JSON_FALSE);
    mprWriteJson(jsonResp, "FileName", "", MPR_JSON_STRING);
    mprWriteJson(jsonResp, "Version", "", MPR_JSON_STRING);
    mprWriteJson(jsonResp, "BuildDate", "", MPR_JSON_STRING);
    mprWriteJson(jsonResp, "RelNotes", "", MPR_JSON_STRING);
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}
void Upgradestate(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    //DownloadProcess,DownloadFinish,UpgradeProcess,UpgradeFinish,UpgradeError
    mprWriteJson(jsonResp, "State", "UpgradeError", MPR_JSON_STRING);
    mprWriteJson(jsonResp, "Process", "0", MPR_JSON_NUMBER); //0-100
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}
void Httpupgrade(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "AutoCheck", "0", MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "AutoUpgrade", "0", MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "Enable", "0", MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "IgnoreDate", "0", MPR_JSON_STRING);
    mprWriteJson(jsonResp, "Port", "0", MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "ServerAddr", "ota.instaon.com", MPR_JSON_STRING);
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}
void GB28181Config(HttpConn *conn)
{
    #ifdef GB28181

    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, SetGB28181Config);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");

        #if 1
    CConifgGB28181 *pGB28181 = new CConifgGB28181();
    pGB28181->update();
    GB_28181 &cfgpGB28181 = pGB28181->getConfig();

    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);

    mprWriteJson(jsonResp, "Enable", sfmt("%d", cfgpGB28181.Enable), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "SIPServerNo", cfgpGB28181.SIPServerNo, MPR_JSON_STRING);
    mprWriteJson(jsonResp, "SIPDomain", cfgpGB28181.SIPDomain, MPR_JSON_STRING);
    mprWriteJson(jsonResp, "SIPServerIP", sfmt("0x%.8X", cfgpGB28181.SIPServerIP.l), MPR_JSON_STRING);
    mprWriteJson(jsonResp, "SIPServerPort", sfmt("%d", cfgpGB28181.SIPServerPort), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "DeviceNo", cfgpGB28181.DeviceNo, MPR_JSON_STRING);
    mprWriteJson(jsonResp, "RegistPassword", cfgpGB28181.RegistPassword, MPR_JSON_STRING);
    mprWriteJson(jsonResp, "LocalSIPServerPort", sfmt("%d", cfgpGB28181.LocalSIPServerPort), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "RegisterKeepTime", sfmt("%d", cfgpGB28181.RegisterKeepTime), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "HeartWeek", sfmt("%d", cfgpGB28181.HeartWeek), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "MaximumOutConnect", sfmt("%d", cfgpGB28181.MaximumOutConnect), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "CivilCode", cfgpGB28181.CivilCode, MPR_JSON_STRING);
    mprWriteJson(jsonResp, "IntervideoID", cfgpGB28181.IntervideoID, MPR_JSON_STRING);

    //
    MprJson *jsonChannelArry = mprCreateJson(MPR_JSON_ARRAY);
    mprWriteJsonObj(jsonResp, "ChannelInfo", jsonChannelArry);
    for (int i = 0; i < N_SYS_CH; i++)
    {
        MprJson *jsonTtem = mprCreateJson(MPR_JSON_OBJ);
        mprWriteJson(jsonTtem, "AlarmChannel", sfmt("%d", cfgpGB28181.ChannelInfo[i].AlarmChannel), MPR_JSON_NUMBER);
        mprWriteJson(jsonTtem, "ChannelNos", cfgpGB28181.ChannelInfo[i].ChannelNos, MPR_JSON_STRING);
        mprWriteJson(jsonTtem, "AlarmLevel", sfmt("%d", cfgpGB28181.ChannelInfo[i].AlarmLevel), MPR_JSON_NUMBER);
        mprWriteJsonObj(jsonChannelArry, "$", jsonTtem);
    }

    //
    MprJson *jsonAlarmArry = mprCreateJson(MPR_JSON_ARRAY);
    mprWriteJsonObj(jsonResp, "AlarmInfo", jsonAlarmArry);
    //for(int i = 0; i < N_ALM_IN; i++)
    for (int i = 0; i < 2; i++)
    {
        MprJson *jsonTtem = mprCreateJson(MPR_JSON_OBJ);
        mprWriteJson(jsonTtem, "AlarmChannel", sfmt("%d", cfgpGB28181.AlarmInfo[i].AlarmChannel), MPR_JSON_NUMBER);
        mprWriteJson(jsonTtem, "ChannelNos", cfgpGB28181.AlarmInfo[i].ChannelNos, MPR_JSON_STRING);
        mprWriteJson(jsonTtem, "AlarmLevel", sfmt("%d", cfgpGB28181.AlarmInfo[i].AlarmLevel), MPR_JSON_NUMBER);
        mprWriteJsonObj(jsonAlarmArry, "$", jsonTtem);
    }
            #if 0
    //
    MprJson *jsonAudioArry = mprCreateJson(MPR_JSON_ARRAY);
    mprWriteJsonObj(jsonResp, "AudioOutInfo", jsonAudioArry);
    for(int i = 0; i < N_AUDIO_IN; i++)
    {
        MprJson *jsonTtem = mprCreateJson(MPR_JSON_OBJ);
        mprWriteJson(jsonTtem, "AlarmChannel", sfmt("%d",cfgpGB28181.AudioOutInfo[i].AlarmChannel), MPR_JSON_NUMBER);
        mprWriteJson(jsonTtem, "ChannelNos", cfgpGB28181.AudioOutInfo[i].ChannelNos, MPR_JSON_STRING);
        mprWriteJson(jsonTtem, "AlarmLevel", sfmt("%d",cfgpGB28181.AudioOutInfo[i].AlarmLevel), MPR_JSON_NUMBER);
        mprWriteJsonObj(jsonAudioArry,"$",jsonTtem);
    }
            #endif

    delete pGB28181;
        #else
    CConifgGBParam cGbParam;
    cGbParam.update();
    GB_CONFIG_PARAM &stGbParam = cGbParam.getConfig();
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "Enable", sfmt("%d",stGbParam.iEnableType), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "acChannelID", sfmt("%d",stGbParam.acChannelID), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "AlarmLevel", sfmt("%d",1), MPR_JSON_NUMBER);
    CConifgGBCatalogSet cGbCatlogCfg;
    cGbCatlogCfg.update();
    GB_CATALOG_SET &stGbCatlogSet = cGbCatlogCfg.getConfig();
    mprWriteJson(jsonResp, "Longitude", sfmt("%f",stGbCatlogSet.Longitude), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "Latitude", sfmt("%f",stGbCatlogSet.Latitude), MPR_JSON_NUMBER);
    CConfigGBRegSet cGbRegConfig;
    cGbRegConfig.update();
    GB_REG_SET &stGbRegSet = cGbRegConfig.getConfig();

    mprWriteJson(jsonResp, "serverAddr", sfmt("0x%.8X",uint(Str2Ip("127.0.0.1"))), MPR_JSON_STRING);
    //mprWriteJson(jsonResp, "serverAddr", stGbRegSet.serverAddr, MPR_JSON_STRING);
    mprWriteJson(jsonResp, "serverID", stGbRegSet.serverID, MPR_JSON_STRING);
    mprWriteJson(jsonResp, "port", stGbRegSet.port, MPR_JSON_STRING);
    mprWriteJson(jsonResp, "LocalPort", stGbRegSet.port, MPR_JSON_STRING);
    mprWriteJson(jsonResp, "deviceID", stGbRegSet.deviceID, MPR_JSON_STRING);
    mprWriteJson(jsonResp, "usrname", stGbRegSet.usrname, MPR_JSON_STRING);
    mprWriteJson(jsonResp, "password", stGbRegSet.password, MPR_JSON_STRING);
    mprWriteJson(jsonResp, "RegisterKeepTime", sfmt("%d",stGbRegSet.RegisterKeepTime), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "KeepAliveTime", sfmt("%d",stGbRegSet.KeepAliveTime), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "KeepAliveMax", sfmt("%d",stGbRegSet.KeepAliveMax), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "SignalModel", sfmt("%d",stGbRegSet.SignalModel), MPR_JSON_NUMBER);

    mprWriteJson(jsonResp, "SIPDomain", "3402000000", MPR_JSON_STRING);
    mprWriteJson(jsonResp, "CivilCode", "340200", MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "IntervideoID", "00000101", MPR_JSON_NUMBER);

    //
    MprJson *jsonArry = mprCreateJson(MPR_JSON_ARRAY);
    mprWriteJsonObj(jsonResp,"AlarmInformation",jsonArry);
    for(int i=0;i<2;i++)
    {
        MprJson *jsonTtem = mprCreateJson(MPR_JSON_OBJ);
        mprWriteJson(jsonTtem, "Alarm", sfmt("Alarm%d",i), MPR_JSON_STRING);
        mprWriteJson(jsonTtem, "ChannelNos", sfmt("3402000000134000000%d",i), MPR_JSON_STRING);
        mprWriteJson(jsonTtem, "AlarmLevel", "2", MPR_JSON_NUMBER);
        mprWriteJsonObj(jsonArry,"$",jsonTtem);
    }
        #endif
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
        #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
        #endif
    #endif
}

void RTMPConfig(HttpConn *conn)
{
#ifdef RTMP_CLIENT
	if (!checkSessionIdValid(conn))
	{
		return;
	}

	httpSetStatus(conn, 200);
	MprJson *mJson = httpGetParams(conn);
	if (mJson->length > 0)
	{
		CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
		SetHandler(conn, SetRTMPConfig);
		if (!strcmp(conn->rx->method, "PUT")) return;
	}
	httpAddHeaderString(conn, "Content-Type", "application/json");

		
    CConfigRTMPClient *pRTMPConfig = new CConfigRTMPClient();
    pRTMPConfig->update();
    CONFIG_RTMP_CLIENT &cfgpRTMP = pRTMPConfig->getConfig();

    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);

    mprWriteJson(jsonResp, "Enable", sfmt("%d", cfgpRTMP.enable), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "RTMPUrl", cfgpRTMP.rtmpServerUrl, MPR_JSON_STRING);
    mprWriteJson(jsonResp, "Status", sfmt("%d", g_CRtmpClientThread.GetConnectStatus()), MPR_JSON_NUMBER);

	delete pRTMPConfig;
	
	CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
#endif
}

void MobileNetwork(HttpConn *conn)
{
    if(get_support_4G() > 0 )
    {
        if (!checkSessionIdValid(conn))
        {
            return;
        }

        int ipverison = 0;
        
        char ethMac[64] = {0};
        int macLen = sizeof(ethMac);
        int prelen = 0;
        char strHostIp[128] = {0};
        char strHostMask[128] = {0};
        char strGateWay[128] = {0};

        httpSetStatus(conn, 200);
        MprJson *mJson = httpGetParams(conn);
        if (mJson->length > 0)
        {
            CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));

            ipverison = stoi(mprReadJson(mJson, "IPVersion")); //0:ipv4  1:ipv6
            
            httpAddHeaderString(conn, "Content-Type", "application/json");

            
            MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
            
            NetGetMAC("eth1", ethMac, macLen);
            mprWriteJson(jsonResp, "Mac", ethMac,MPR_JSON_STRING);

            if(ipverison == 0)
            {
                NetGetHostIP("eth1", strHostIp, sizeof(strHostIp), strHostMask, sizeof(strHostMask));
                mprWriteJson(jsonResp, "IP", strHostIp, MPR_JSON_STRING);
                mprWriteJson(jsonResp, "Mask", strHostMask, MPR_JSON_STRING);

                NetGetGateway("eth1", strGateWay, sizeof(strGateWay));
                mprWriteJson(jsonResp, "GateWay", strGateWay, MPR_JSON_STRING);			
            }else if(ipverison == 1){
                NetGetHostIP6("eth1", &prelen,strHostIp,sizeof(strHostIp), 0x0);
                mprWriteJson(jsonResp, "IPAddress", strHostIp, MPR_JSON_STRING);

                memset(strHostIp, 0x0, sizeof(strHostIp));
                NetGetHostIP6("eth1", &prelen,strHostIp,sizeof(strHostIp), 0x20);
                mprWriteJson(jsonResp, "LinkAddress", strHostIp, MPR_JSON_STRING);

                NetGetGateway6("eth1", strGateWay, sizeof(strGateWay), 1);
                mprWriteJson(jsonResp, "GateWay", strGateWay, MPR_JSON_STRING);	
            }
        
            CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
            httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

            httpFinalize(conn);
            #if POSSIBLE
            /*
                Useful things to do in actions
            */
            httpRedirect(conn, 302, "/other-uri");
            httpError(conn, 409, "My message : %d", 5);
            #endif
        }
    }
}


void Net4gConfig(HttpConn *conn)
{
#if defined(CONNECT_NETWORK_MOBILE) && defined(_USB_JIMI_4G_MODULE)    
    if(get_support_4G() > 0 )
    {
        if (!checkSessionIdValid(conn))
        {
            return;
        }

        const char *pvalue =NULL;


        httpSetStatus(conn, 200);
        MprJson *mJson = httpGetParams(conn);
        if (mJson->length > 0)
        {
            // CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
            // SetHandler(conn, Set4gConfig);
            // if (!strcmp(conn->rx->method, "PUT")) return;
        }
        httpAddHeaderString(conn, "Content-Type", "application/json");

        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));

		const char *pValue = NULL;
		char tmpStr[32] = {0};
		FILE *fp = NULL;
		int SetOk = 0;
        int GetOk = 0;
		int ret;
		
		pValue = mprReadJson(mJson, "apn");
		if(pValue)
		{
            if(strnlen(pValue,32) > 0)
            {
                strlcpy(tmpStr, pValue, sizeof(tmpStr));
                if ((fp = fopen(AT_APN_FILE, "w")) != NULL)
                {
                    ret = fwrite(tmpStr, 1, strnlen(tmpStr,sizeof(tmpStr)), fp);
                    if (ret > 0)
                    {
                        printf("set custom apn:%s\n", tmpStr);
                        SetOk = 1;
                    }
                    fclose(fp);
                    fp = NULL;
                }
            }
		}

        MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
        memset(tmpStr, 0, sizeof(tmpStr));
        if ((fp = fopen(AT_APN_FILE, "r")) != NULL)
        {
            ret = fread(tmpStr, 1, sizeof(tmpStr), fp);
            if (ret > 0)
            {
                printf("get custom apn:%s\n", tmpStr);                
            }
            fclose(fp);
            fp = NULL;
        }
        GetOk = 1; 
        mprWriteJson(jsonResp, "apn", tmpStr, MPR_JSON_STRING);

        memset(tmpStr, 0, sizeof(tmpStr));
        g_JiMiMobileNetworkManage.Huasim_Query_AT_ICCID(tmpStr);
        mprWriteJson(jsonResp, "iccid", tmpStr, MPR_JSON_STRING);


        if(SetOk == 1 || GetOk == 1)
        {
            mprWriteJson(jsonResp, "statusCode", "1", MPR_JSON_NUMBER);
            mprWriteJson(jsonResp, "statusString", "OK", MPR_JSON_STRING);            
        }
        else
        {
            mprWriteJson(jsonResp, "statusCode", "2", MPR_JSON_NUMBER);
            mprWriteJson(jsonResp, "statusString", "failed", MPR_JSON_STRING);
        }

        CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
        httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

		if(SetOk)
		{
            pthread_t pid = 0;
            static int needReboot = 1;
            pthread_create(&pid, NULL, CGIRebootThread, &needReboot);		
		}

        httpFinalize(conn);
        #if POSSIBLE
        /*
            Useful things to do in actions
        */
        httpRedirect(conn, 302, "/other-uri");
        httpError(conn, 409, "My message : %d", 5);
        #endif
        
    }
#endif    
}

extern void AccumSmartPost(HttpConn *conn)
{
#ifdef ACCUMSMART
	if (!checkSessionIdValid(conn))
	{
		return;
	}

	httpSetStatus(conn, 200);
	MprJson *mJson = httpGetParams(conn);
	if (mJson->length > 0)
	{
		CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
		SetHandler(conn, SetAccumSmartPost);
		if (!strcmp(conn->rx->method, "PUT")) return;
	}
	httpAddHeaderString(conn, "Content-Type", "application/json");

		
	CConfigAccumSmartPost *pAccumSmartPost = new CConfigAccumSmartPost();
	pAccumSmartPost->update();
	CONFIG_ACCUMSMART_POST_ADDR &cfgpPost = pAccumSmartPost->getConfig();

	MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);

	mprWriteJson(jsonResp, "Enable", sfmt("%d", cfgpPost.enable), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "PostAddress", cfgpPost.postUrl, MPR_JSON_STRING);

	delete pAccumSmartPost;
	
	CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
	httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

	httpFinalize(conn);
#if POSSIBLE
	/*
		Useful things to do in actions
	 */
	httpRedirect(conn, 302, "/other-uri");
	httpError(conn, 409, "My message : %d", 5);
#endif
#endif

}

void NetcommonConfig(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        //CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, SetNetcommonConfig);
        CConfigNetUPNP ConfigUpnp;
        ConfigUpnp.update();
        CONFIG_NET_UPNP &cfgnetupnp = ConfigUpnp.getConfig();
        CConfigNetCommon pCfgNetCommon;
        pCfgNetCommon.update();
        CONFIG_NET_COMMON &cfgNetCommon = pCfgNetCommon.getConfig();
        cfgnetupnp.TCPPort = cfgNetCommon.TCPPort;
        cfgnetupnp.WebPort = cfgNetCommon.HttpPort;
        cfgnetupnp.MobPort = cfgNetCommon.MobPort;
        ConfigUpnp.commit();
        #if defined(_FUNC_UPNP_MOUDLE)
        g_NetUpnp.OnConfigChanged();
        #endif
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    CConfigNetCommon *pNetCfg = new CConfigNetCommon;
    pNetCfg->update();
    CONFIG_NET_COMMON &cfgnet = pNetCfg->getConfig();
    char value[32] = { 0 };
    NetGetMAC("eth0", value, 32);
    IPInfo info;
    g_NetApp.GetNetIPInfo("eth0", &info, TRUE);
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "GateWay", sfmt("0x%.8X", info.GateWay.l), MPR_JSON_STRING);
    mprWriteJson(jsonResp, "HostIP", sfmt("0x%.8X", info.HostIP.l), MPR_JSON_STRING);
    mprWriteJson(jsonResp, "HostName", cfgnet.HostName, MPR_JSON_STRING);
    mprWriteJson(jsonResp, "HttpPort", sfmt("%d", cfgnet.HttpPort), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "MAC", value, MPR_JSON_STRING);
    mprWriteJson(jsonResp, "MaxBps", sfmt("%d", cfgnet.MaxBps), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "MonMode", LoadMap(cfgnet.MonMode, em_net_protocol), MPR_JSON_STRING);
    mprWriteJson(jsonResp, "SSLPort", sfmt("%d", cfgnet.SSLPort), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "Submask", sfmt("0x%.8X", info.SubMask.l), MPR_JSON_STRING);
    mprWriteJson(jsonResp, "TCPMaxConn", sfmt("%d", cfgnet.MaxConn), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "TCPPort",  sfmt("%d", cfgnet.TCPPort), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "MobilePort",  sfmt("%d", cfgnet.MobPort), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "TransferPlan", "Quality", MPR_JSON_STRING);
    mprWriteJson(jsonResp, "UDPPort", sfmt("%d", cfgnet.UDPPort), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "UseHSDownLoad", BOOL2cchar(cfgnet.bUseHSDownLoad), MPR_JSON_FALSE);
    mprWriteJson(jsonResp, "bHttpEnable", BOOL2cchar(cfgnet.bHttpEnable), MPR_JSON_FALSE);

    // printf("[%s]:<%s> \n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
    delete pNetCfg;
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void NetcommonTest(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);

    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));

        IPInfo info;
        g_NetApp.GetNetIPInfo("eth0", &info, TRUE);
        u_int32_t srcIp = info.HostIP.l;

        u_int32_t desIp = 0;
        desIp = stoiradix(mprReadJson(mJson, "HostIP"), 16, NULL);

        int ret = g_NetApp.arpping(desIp, srcIp, NULL, (char *)"eth0", 1);

        httpAddHeaderString(conn, "Content-Type", "application/json");
        MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
        mprWriteJson(jsonResp, "statusCode", "1", MPR_JSON_NUMBER);
        mprWriteJson(jsonResp, "statusString", "OK", MPR_JSON_STRING);
        mprWriteJson(jsonResp, "ARPTestResult", sfmt("%d", ret), MPR_JSON_NUMBER);
        httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
        httpFinalize(conn);

        if (!strcmp(conn->rx->method, "PUT")) return;
    }
}

#ifdef SUPPORT_SSH
void DebugConfig(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }
    httpSetStatus(conn, 200);
	
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
		SetHandler(conn, SetDebugConfig);
		if (!strcmp(conn->rx->method, "PUT")) return;
	}
    httpAddHeaderString(conn, "Content-Type", "application/json");

    CConfigDeveloperDebug *pCfigDebug = new CConfigDeveloperDebug();
    pCfigDebug->update();
    CONFIG_DEVELOPER_DEBUG &cfgDebug = pCfigDebug->getConfig();

    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "sshDebug", BOOL2cchar(cfgDebug.bSshDebug), MPR_JSON_FALSE);

    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
	delete pCfigDebug;
}
#endif

#ifdef HIFOCUS
void WebSocketConfig(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }
    httpSetStatus(conn, 200);
	
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
		SetHandler(conn, SetWebSocketConfig);
		if (!strcmp(conn->rx->method, "PUT")) return;
	}
    httpAddHeaderString(conn, "Content-Type", "application/json");
	CConfigWebSocket *pCfigWebSocket = new CConfigWebSocket();
    pCfigWebSocket->update();
    CONFIG_WEB_SOCKET &cfgWebSocket = pCfigWebSocket->getConfig();
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "bEnable", sfmt("%d", cfgWebSocket.bEnable), MPR_JSON_NUMBER);
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
	delete pCfigWebSocket;
}

void NetPushConfig(HttpConn *conn)
{
    char userPass[128];
    memset(userPass, 0, sizeof(userPass));
    if (!checkSessionIdValid(conn, userPass))
    {
        return;
    }
    httpSetStatus(conn, 200);
	
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
		SetHandler(conn, SetNetPushConfig);
		if (!strcmp(conn->rx->method, "PUT")) return;
	}
    httpAddHeaderString(conn, "Content-Type", "application/json");
    CConfigNetPush *pCfgNetPush = new CConfigNetPush();
    pCfgNetPush->update();
    CONFIG_NET_PUSH &cfgNetPush = pCfgNetPush->getConfig();
	
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "Enable", BOOL2cchar(cfgNetPush.Enable), MPR_JSON_FALSE);
    mprWriteJson(jsonResp, "Interval", sfmt("%d", cfgNetPush.Interval), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "PushUrl", cfgNetPush.PushUrl, MPR_JSON_STRING);

	CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
	httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
	httpFinalize(conn);
	delete pCfgNetPush;
}

#endif

#ifdef SUPPORT_SNMP
#include "snmp_main.h"
void NetSnmpConfig(HttpConn *conn)
{
    int i;
    char userPass[128];
    memset(userPass, 0, sizeof(userPass));
    if (!checkSessionIdValid(conn, userPass))
    {
        return;
    }
    httpSetStatus(conn, 200);

    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));

        SetHandler(conn, SetNetSnmpConfig);
        if (!strcmp(conn->rx->method, "PUT"))
            return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    CConfigNetSnmp *pCfgNetSnmp = new CConfigNetSnmp();
    pCfgNetSnmp->update();
    CONFIG_NET_SNMP &cfgNetSnmp = pCfgNetSnmp->getConfig();

    int webType = 0;
    int webSecurityLevel = 0;
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);

    if (snmp_config_type_to_web(cfgNetSnmp.SnmpType, &webType) != 0)
    {
        webType = 0;
    }

    mprWriteJson(jsonResp, "bEnable", BOOL2cchar(cfgNetSnmp.bEnable), MPR_JSON_FALSE);
    mprWriteJson(jsonResp, "snmpType", sfmt("%d", webType), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "Type", sfmt("%d", webType), MPR_JSON_NUMBER);
    MprJson *TypeList = mprCreateJson(MPR_JSON_ARRAY);
    for (i = 0; i < snmp_web_type_count(); ++i)
    {
        const char *name = snmp_web_type_name(i);
        if (!name)
        {
            continue;
        }
        mprWriteJsonObj(TypeList, "$", mprCreateJsonValue(sfmt("%s", name), MPR_JSON_STRING));
    }
    mprWriteJsonObj(jsonResp, "TypeList", TypeList);
    mprWriteJson(jsonResp, "ReadCommunity", cfgNetSnmp.ReadCommunity, MPR_JSON_STRING);
    mprWriteJson(jsonResp, "WriteCommunity", cfgNetSnmp.WriteCommunity, MPR_JSON_STRING);
    mprWriteJson(jsonResp, "UserName", cfgNetSnmp.UserName, MPR_JSON_STRING);
    if (snmp_config_security_level_to_web(cfgNetSnmp.SecurityLevel, &webSecurityLevel) != 0)
    {
        webSecurityLevel = snmp_web_security_level_count() > 0 ?
                           (snmp_web_security_level_count() - 1) : 0;
    }
    mprWriteJson(jsonResp, "SecurityLevel", sfmt("%d", webSecurityLevel), MPR_JSON_NUMBER);
    MprJson *SecurityLevelList = mprCreateJson(MPR_JSON_ARRAY);
    for (i = 0; i < snmp_web_security_level_count(); ++i)
    {
        const char *name = snmp_web_security_level_name(i);
        if (!name)
        {
            continue;
        }
        mprWriteJsonObj(SecurityLevelList, "$", mprCreateJsonValue(sfmt("%s", name), MPR_JSON_STRING));
    }
    mprWriteJsonObj(jsonResp, "SecurityLevelList", SecurityLevelList);
    mprWriteJson(jsonResp, "AuthenMode", sfmt("%d", cfgNetSnmp.AuthenMode), MPR_JSON_NUMBER);
    MprJson *AuthenList = mprCreateJson(MPR_JSON_ARRAY);
    for (i = 0; i < snmp_web_auth_mode_count(); ++i)
    {
        const char *name = snmp_web_auth_mode_name(i);
        if (!name)
        {
            continue;
        }
        mprWriteJsonObj(AuthenList, "$", mprCreateJsonValue(sfmt("%s", name), MPR_JSON_STRING));
    }
    mprWriteJsonObj(jsonResp, "AuthenList", AuthenList);
    mprWriteJson(jsonResp, "AuthenPwd", cfgNetSnmp.AuthenPwd, MPR_JSON_STRING);
    mprWriteJson(jsonResp, "EncryptMode", sfmt("%d", cfgNetSnmp.EncryptMode), MPR_JSON_NUMBER);
    MprJson *EncryptList = mprCreateJson(MPR_JSON_ARRAY);
    for (i = 0; i < snmp_web_priv_mode_count(); ++i)
    {
        const char *name = snmp_web_priv_mode_name(i);
        if (!name)
        {
            continue;
        }
        mprWriteJsonObj(EncryptList, "$", mprCreateJsonValue(sfmt("%s", name), MPR_JSON_STRING));
    }
    mprWriteJsonObj(jsonResp, "EncryptList", EncryptList);
    mprWriteJson(jsonResp, "EncryptPwd", cfgNetSnmp.EncryptPwd, MPR_JSON_STRING);
    mprWriteJson(jsonResp, "TrapCmtyName", cfgNetSnmp.TrapCmtyName, MPR_JSON_STRING);
    mprWriteJson(jsonResp, "TrapSvrAddress", cfgNetSnmp.TrapSvrAddress, MPR_JSON_STRING);
    mprWriteJson(jsonResp, "TrapPort", sfmt("%d", cfgNetSnmp.TrapPort), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "SNMPPort", sfmt("%d", cfgNetSnmp.SNMPPort), MPR_JSON_NUMBER);

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
    delete pCfgNetSnmp;
}
#endif // SUPPORT_SNMP

// 
void FactoryConfig(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }
    httpSetStatus(conn, 200);
	
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
		SetHandler(conn, SetFactoryConfig);
		if (!strcmp(conn->rx->method, "PUT")) return;
	}
    httpAddHeaderString(conn, "Content-Type", "application/json");

    int value = g_Challenger.GetDevMode();

    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "factoryEnable", BOOL2cchar(!value), MPR_JSON_FALSE);

    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
}

void DhcpConfig(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        SetHandler(conn, SetDhcpConfig);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    CConfigDHCP configDHCP;
    configDHCP.update();
    CONFIG_DHCP_CFG &dhcpcfg = configDHCP.getConfig(0);
    MprJson *jsonResp = mprCreateJson(MPR_JSON_ARRAY);
    MprJson *jsonItem = mprCreateJson(MPR_JSON_OBJ);

    int enable = 0;
    NetGetDhcpEnable(&enable);
    mprWriteJson(jsonItem, "Enable", BOOL2cchar(enable), MPR_JSON_FALSE);
    mprWriteJson(jsonItem, "Interface", dhcpcfg.ifName, MPR_JSON_STRING);

    mprWriteJsonObj(jsonResp, "$", jsonItem);
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif

}

void MtuConfig(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        //CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, SetMtuConfig);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    int pMTUVal;
    NetGetMTUConfig(&pMTUVal);
    mprWriteJson(jsonResp, "MTU", sfmt("%d", pMTUVal), MPR_JSON_NUMBER);

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void DahuaTcp(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        //CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, SetDahuaTcp);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");

    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);

    #ifdef DAHUA_PRIVATE
    CConfigNetDahuaTCP cfgDahuaTCP;
    cfgDahuaTCP.update();
    NetDahuaTCPConfig &tcfgDahuaTCP = cfgDahuaTCP.getConfig();
    mprWriteJson(jsonResp, "TCPPort", sfmt("%d", tcfgDahuaTCP.TCPPort), MPR_JSON_NUMBER);
    #else
    mprWriteJson(jsonResp, "TCPPort", "25001", MPR_JSON_NUMBER);
    #endif
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));

    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void DnsConfig(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        //CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, SetDnsConfig);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    char pprimary[32] = "0";
    char psecondary[32] = "0";
    int ddnsVal[4];
    NetGetDNSAddress(pprimary, 16, psecondary, 16);

    //Dnsrev(ddnsVal,pprimary,4);
    mprWriteJson(jsonResp, "Address", sfmt("0x%.8X", Str2Ip(pprimary)), MPR_JSON_STRING);
    //Dnsrev(ddnsVal,psecondary,4);
    mprWriteJson(jsonResp, "SpareAddress", sfmt("0x%.8x", Str2Ip(psecondary)), MPR_JSON_STRING);
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void IpversionConfig(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);

    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    //0-IPv4, 1-IPv6
    mprWriteJson(jsonResp, "IPVersion", "1", MPR_JSON_NUMBER);
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));

    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void IPv6Config(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, SetIPv6Config);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
	
	CConfigNetIpv6 *pCfgIpv6 = new CConfigNetIpv6();
	pCfgIpv6->update();
	CONFIG_NET_IPV6 &cfgIpv6 = pCfgIpv6->getConfig();
	
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
	mprWriteJson(jsonResp, "LinkAddr", cfgIpv6.LinkAddr, MPR_JSON_STRING);
	mprWriteJson(jsonResp, "GateWay", cfgIpv6.GateWay, MPR_JSON_STRING);

    mprWriteJson(jsonResp, "IPNum", sfmt("%d", cfgIpv6.IPNum), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "NetDHCP", BOOL2cchar(cfgIpv6.NetDHCP), MPR_JSON_FALSE);
	
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));

    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
	delete pCfgIpv6;
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}
void Ltcloud(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    //set
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, SetCloudConfig);
        if (!strcmp(conn->rx->method, "PUT"))
        {
            return;
        }
    }
    //get
    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    CConfigNetCloudSet *pCloudConfig = new CConfigNetCloudSet();
    pCloudConfig->update();
    mprWriteJson(jsonResp, "Enable", sfmt("%d", pCloudConfig->getConfig().enable), MPR_JSON_NUMBER); //0,1

	delete pCloudConfig;
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}
void Umcloud(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    //set
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        ////{"Enable":0,"Server":"www.topscloud.net","UMID":"wjet7ic3e0xh","Port":5800}
        httpAddHeaderString(conn, "Content-Type", "application/json");
        MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
        mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
        mprWriteJson(jsonResp, "statusCode", "1", MPR_JSON_NUMBER);
        mprWriteJson(jsonResp, "statusString", "OK", MPR_JSON_STRING); //OK, OK And Reboot
        httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
        httpFinalize(conn);
        return;
    }
    //get
    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "Enable", "0", MPR_JSON_NUMBER);

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}
void Cloudstate(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);

    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));

        //{"Cloud":"NetLTP2P","ConnectState":-1} //Cloud:NetLTP2P,NetUMEYE,NetTUTK
        httpAddHeaderString(conn, "Content-Type", "application/json");
        MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);

        //-1:No Cloud, 0:Not Connected, 1:Connected, 2:Connecting
        CConfigNetCloudSet pCloudConfig;
        pCloudConfig.update();
        CLOUD &stCloudSet = pCloudConfig.getConfig();
        mprWriteJson(jsonResp, "ConnectState", sfmt("%d", pCloudConfig.getConfig().state), MPR_JSON_NUMBER);

        CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));

        httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
        httpFinalize(conn);
        return;
    }

    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void QuickResponseCode(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);

    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);

    SAVENANDINFO_T 	FacInfo;
    memset(&FacInfo, 0, sizeof(FacInfo));
    int iRet = NandRead(&FacInfo, sizeof(SAVENANDINFO_T));
    if (-1 == iRet)
    {
        tracef("Read FacInfo Err!!!!!!\n");
    }

    //mprWriteJson(jsonResp, "CellPhoneClient", "https://apps.apple.com/cn/app/id1151743540", MPR_JSON_STRING);
    #ifdef CLIENT_TYPE88
    mprWriteJson(jsonResp, "CellPhoneClient", "https://apps.apple.com/app/xvreye/id1560609469", MPR_JSON_STRING);
	#elif defined(JIUANYS)
	mprWriteJson(jsonResp, "CellPhoneClient", "https://apps.apple.com/in/app/ezyliv/id6476653245", MPR_JSON_STRING);
	mprWriteJson(jsonResp, "CellPhoneAndroidClient", "https://play.google.com/store/apps/details?id=com.cpplusworld.cpiotkam", MPR_JSON_STRING);
    #else
    mprWriteJson(jsonResp, "CellPhoneClient", "https://apps.apple.com/app/rview-pro/id1541297793", MPR_JSON_STRING);
    #endif
    #if 0//def TUYAP2P//

    #else
    char tmpInfo[100] = { 0 };
    Inifile cfgIniFile;
    if (0 == cfgIniFile.read_profile_string("DevConfig", "hsdDevId", (char *)tmpInfo, sizeof(tmpInfo), DEVINFO_INI))
    { // 
        _printd("debug hsd DevId: %s", tmpInfo);
        mprWriteJson(jsonResp, "CloudID", sfmt("%s", tmpInfo), MPR_JSON_STRING);
    }
    else
    {
        mprWriteJson(jsonResp, "CloudID", sfmt("%s", FacInfo.PTPUUID), MPR_JSON_STRING);
    }
    #endif

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void RegionAlarm(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }
    httpSetStatus(conn, 200);

    char *URL = conn->rx->uri;
    int channel = getChannel(URL);

    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, SetRegionAlarm, channel);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }

    httpAddHeaderString(conn, "Content-Type", "application/json");
    CConfigRIWorksheet *pWorksheet = new CConfigRIWorksheet();
    pWorksheet->update();

    CConfigRegionDetect *pRegion = new CConfigRegionDetect();
    pRegion->update();

    CONFIG_REGIONDETECT &cfgRegion = pRegion->getConfig(channel);
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "Enable", BOOL2cchar(cfgRegion.bEnable), MPR_JSON_FALSE);
    mprWriteJson(jsonResp, "EventSupport", sfmt("%d", 1), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "RegionMax", sfmt("%d", SMARTEV_REG_MAX_NUMS), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "PedestrianEnable", "true", MPR_JSON_FALSE);
	mprWriteJson(jsonResp, "MotorVehicleEnable", "true", MPR_JSON_FALSE);
	
	MprJson *RegionConfig = mprCreateJson(MPR_JSON_ARRAY);
	for(int i = 0; i < cfgRegion.rule_num; i++)
	{
		MprJson *jsonObject = mprCreateJson(MPR_JSON_OBJ);	
		mprWriteJson(jsonObject, "EventMask", sfmt("%d", cfgRegion.rule[i].event_mask), MPR_JSON_NUMBER);
		mprWriteJson(jsonObject, "Sensitivity", sfmt("%d", cfgRegion.rule[i].iSensitivity), MPR_JSON_NUMBER);
		mprWriteJson(jsonObject, "TimeCooldown", sfmt("%d", cfgRegion.rule[i].time_cooldown), MPR_JSON_NUMBER);
		mprWriteJson(jsonObject, "InvasionDuration", sfmt("%d", cfgRegion.rule[i].invasion_duration), MPR_JSON_NUMBER);

	    MprJson *jsonRegion = mprCreateJson(MPR_JSON_ARRAY);
        for(int pt_i = 0; pt_i < 4; pt_i++) {
            unsigned int x = cfgRegion.rule[i].pt[pt_i].x;
            unsigned int y = cfgRegion.rule[i].pt[pt_i].y;
            if (x > 8192) {
                x = 0;
            }
            if (y > 8192) {
                y = 0;
            }
            mprWriteJsonObj(jsonRegion, "$", mprCreateJsonValue(sfmt("%u", x), MPR_JSON_NUMBER));
            mprWriteJsonObj(jsonRegion, "$", mprCreateJsonValue(sfmt("%u", y), MPR_JSON_NUMBER));
        }
		mprWriteJsonObj(jsonObject, "Region", jsonRegion);
		mprWriteJsonObj(RegionConfig, "$", jsonObject);
	}
	mprWriteJsonObj(jsonResp, "RegionConfig", RegionConfig);

    MprJson *jsonEventHandler = GetEventHandler(cfgRegion.hEvent, &pWorksheet->getConfig());
    mprWriteJsonObj(jsonResp, "EventHandler", jsonEventHandler);
	
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
    delete pWorksheet;
    delete pRegion;
#if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
#endif

}

void TripWireAlarm(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);

    char *URL = conn->rx->uri;
    int channel = getChannel(URL);

    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        printf("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, SetCrossLineAlarm, channel);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    CConfigTWWorksheet *pWorksheet = new CConfigTWWorksheet();
    pWorksheet->update();
    CConfigTripWireDetect *pTripWire = new CConfigTripWireDetect();
    pTripWire->update();
    CONFIG_TRIPWIRE_DETECT &cfgTripWire = pTripWire->getConfig(channel);

    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "Enable", BOOL2cchar(cfgTripWire.bEnable), MPR_JSON_FALSE);

    MprJson *triggerConfig = mprCreateJson(MPR_JSON_ARRAY);
    for(int rule_id = 0; rule_id < cfgTripWire.rule_num; rule_id++) {
        MprJson *jsonObj = mprCreateJson(MPR_JSON_OBJ);
        mprWriteJson(jsonObj, "Sensitivity", sfmt("%d", cfgTripWire.rule[rule_id].iSensitivity), MPR_JSON_NUMBER);
        mprWriteJson(jsonObj, "TriggerMethod", sfmt("%d", cfgTripWire.rule[rule_id].TriggerMethod), MPR_JSON_NUMBER);

        MprJson *linesObj = mprCreateJson(MPR_JSON_ARRAY);
        for(int pt_i = 0; pt_i < 4; pt_i++) {
            mprWriteJsonObj(linesObj, "$", mprCreateJsonValue(sfmt("%d", cfgTripWire.rule[rule_id].pt[pt_i].x), MPR_JSON_NUMBER));
            mprWriteJsonObj(linesObj, "$", mprCreateJsonValue(sfmt("%d", cfgTripWire.rule[rule_id].pt[pt_i].y), MPR_JSON_NUMBER));
        }
        mprWriteJsonObj(jsonObj, "TriggerLine", linesObj);
        mprWriteJsonObj(triggerConfig, "$", jsonObj);
    }
    mprWriteJsonObj(jsonResp, "TriggerConfig", triggerConfig);
    mprWriteJson(jsonResp, "TriggerMax", sfmt("%d", SMARTEV_CRL_MAX_NUMS), MPR_JSON_NUMBER);

    MprJson *jsonEventHandler = GetEventHandler(cfgTripWire.hEvent, &pWorksheet->getConfig());
    mprWriteJsonObj(jsonResp, "EventHandler", jsonEventHandler);
    printf("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
    delete pWorksheet;
    delete pTripWire;
#if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
#endif
}

void MotionAlarm(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);

    char *URL = conn->rx->uri;
    int channel = getChannel(URL);

    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, SetMotionAlarm, channel);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    CConfigMTDWorksheet *pWorksheet = new CConfigMTDWorksheet();
    pWorksheet->update();
    CConfigMotionDetect *pMotion = new CConfigMotionDetect();
    pMotion->update();
    CONFIG_MOTIONDETECT &cfgMotion = pMotion->getConfig(channel);
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "Enable", BOOL2cchar(cfgMotion.bEnable), MPR_JSON_FALSE);
    MprJson *jsonEventHandler = GetEventHandler(cfgMotion.hEvent, &pWorksheet->getConfig());
    mprWriteJsonObj(jsonResp, "EventHandler", jsonEventHandler);
    mprWriteJson(jsonResp, "Level", sfmt("%d", cfgMotion.iLevel), MPR_JSON_NUMBER);
    MprJson *jsonRegion = mprCreateJson(MPR_JSON_ARRAY);
    for (int i = 0; i < MD_REGION_ROW; i++)
    {
        mprWriteJsonObj(jsonRegion, "$", mprCreateJsonValue(sfmt("0x%.8X", cfgMotion.mRegion[i]), MPR_JSON_STRING));
    }
    mprWriteJsonObj(jsonResp, "Region", jsonRegion);

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
    delete pWorksheet;
    delete pMotion;
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void BlindAlarm(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    char *URL = conn->rx->uri;
    int channel = getChannel(URL);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        //CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, SetBlindAlarm, channel);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    CConfigBLDWorksheet *pBlindsheet = new CConfigBLDWorksheet();
    pBlindsheet->update();
    CConfigBlindDetect *pBlind = new CConfigBlindDetect();
    pBlind->update();
    CONFIG_BLINDDETECT &cfgBlind = pBlind->getConfig(channel);
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "Enable", BOOL2cchar(cfgBlind.bEnable), MPR_JSON_FALSE);
    MprJson *jsonEventHandler = GetEventHandler(cfgBlind.hEvent, &pBlindsheet->getConfig(0));
    mprWriteJsonObj(jsonResp, "EventHandler", jsonEventHandler);
    mprWriteJson(jsonResp, "Level", sfmt("%d", cfgBlind.iLevel), MPR_JSON_NUMBER);

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
    delete pBlind;
    delete pBlindsheet;
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void HumanAlarm(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }
 	httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, SetHumanAlarm);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
	
	CConfigFaceSnap* pCfgFaceSnap = new CConfigFaceSnap();
	pCfgFaceSnap->update();
	CONFIG_FACE_SNAP &cfgFaceSnap = pCfgFaceSnap->getConfig();
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
	mprWriteJson(jsonResp, "bEnable", BOOL2cchar(cfgFaceSnap.humanoidFilter), MPR_JSON_FALSE);
	mprWriteJson(jsonResp, "Enable", BOOL2cchar(cfgFaceSnap.humanoidFilter), MPR_JSON_FALSE);
    mprWriteJson(jsonResp, "bDrawBox", BOOL2cchar(cfgFaceSnap.humanoidFrame), MPR_JSON_FALSE);
	mprWriteJson(jsonResp, "Level", sfmt("%d", cfgFaceSnap.humanLevel), MPR_JSON_NUMBER);
	MprJson *jsonRegion = mprCreateJson(MPR_JSON_ARRAY);
	for (int i = 0; i < MD_REGION_ROW; i++)
	{
		mprWriteJsonObj(jsonRegion, "$", mprCreateJsonValue(sfmt("0x%.8X", cfgFaceSnap.humanRegion[i]), MPR_JSON_STRING));
	}
	mprWriteJsonObj(jsonResp, "Region", jsonRegion);
	CConfigHumanWorksheet *pWorksheet = new CConfigHumanWorksheet();
	pWorksheet->update();
	MprJson *jsonEventHandler = GetEventHandler(cfgFaceSnap.hHumanEvent, &pWorksheet->getConfig());
	mprWriteJsonObj(jsonResp, "EventHandler", jsonEventHandler);
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
	delete pWorksheet;
	delete pCfgFaceSnap;
}

void FaceAlarm(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);

    char *URL = conn->rx->uri;
    int channel = getChannel(URL);

    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, SetFaceAlarm, channel);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");

    CConfigMTDWorksheet *pWorksheet = new CConfigMTDWorksheet();
    pWorksheet->update();
    CConfigFaceSnap *pCfgFaceSnap = new CConfigFaceSnap();
    pCfgFaceSnap->update();
    CONFIG_FACE_SNAP &cfgFaceSnap = pCfgFaceSnap->getConfig(channel);

    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "Enable", BOOL2cchar(cfgFaceSnap.isFaceSnap), MPR_JSON_FALSE);
    mprWriteJson(jsonResp, "bDrawBox", BOOL2cchar(cfgFaceSnap.isFaceFram), MPR_JSON_FALSE);

    MprJson *jsonRegion = mprCreateJson(MPR_JSON_ARRAY);
    for (int pt_i = 0; pt_i < 4; pt_i++) {
        unsigned int x = cfgFaceSnap.pt[pt_i].x;
        unsigned int y = cfgFaceSnap.pt[pt_i].y;
        if (x > 8192) {
            x = 0;
        }
        if (y > 8192) {
            y = 0;
        }
        mprWriteJsonObj(jsonRegion, "$", mprCreateJsonValue(sfmt("%u", x), MPR_JSON_NUMBER));
        mprWriteJsonObj(jsonRegion, "$", mprCreateJsonValue(sfmt("%u", y), MPR_JSON_NUMBER));
    }
    mprWriteJsonObj(jsonResp, "Region", jsonRegion);

    MprJson *jsonEventHandler = GetEventHandler(cfgFaceSnap.hEvent, &pWorksheet->getConfig(channel));
    mprWriteJsonObj(jsonResp, "EventHandler", jsonEventHandler);

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
    delete pWorksheet;
    delete pCfgFaceSnap;
}

void AlarmIn(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    char *URL = conn->rx->uri;
    int channel = getChannel(URL);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        //CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, SetAlarmIn, channel);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    CConfigALMWorksheet *pWorksheet = new CConfigALMWorksheet();
    pWorksheet->update();
    CConfigAlarm *pAlarm = new CConfigAlarm();
    pAlarm->update();
    CONFIG_ALARM &cfgAlarm = pAlarm->getConfig(channel);
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "Enable", BOOL2cchar(cfgAlarm.bEnable), MPR_JSON_NUMBER);
    MprJson *jsonEventHandler = GetEventHandler(cfgAlarm.hEvent, &pWorksheet->getConfig());
    mprWriteJsonObj(jsonResp, "EventHandler", jsonEventHandler);
    mprWriteJson(jsonResp, "SensorType", LoadMap(cfgAlarm.iSensorType, em_sensorType), MPR_JSON_STRING);

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
    delete pAlarm;
    delete pWorksheet;
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}
void AlarmOut(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, SetAlarmOut);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);

    int almOutType = g_Alarm.GetAlarmOutType();
    uint almOutState = CDevAlarm::instance()->GetOutState();
    mprWriteJson(jsonResp, "AlmOutType", sfmt("%d", almOutType), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "AlmOutState", sfmt("%d", almOutState), MPR_JSON_NUMBER);
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif

}
void Nodisk(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        SetHandler(conn, SetNodisk);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    CConfigStorageNotExist *pStNotExist = new CConfigStorageNotExist();
    pStNotExist->update();
    CONFIG_GENERIC_EVENT &cfgStNotExist = pStNotExist->getConfig();
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "Enable", BOOL2cchar(cfgStNotExist.enable), MPR_JSON_FALSE);
    MprJson *jsonEventHandler = GetEventHandler(cfgStNotExist.handler, NULL);
    mprWriteJsonObj(jsonResp, "EventHandler", jsonEventHandler);

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
    delete pStNotExist;
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}
void Diskerr(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        //CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, SetDiskerr);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    CConfigStorageFailure *pStFailure = new CConfigStorageFailure();
    pStFailure->update();
    CONFIG_GENERIC_EVENT &cfgStFailure = pStFailure->getConfig();

    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "Enable", BOOL2cchar(cfgStFailure.enable), MPR_JSON_NUMBER);
    MprJson *jsonEventHandler = GetEventHandler(cfgStFailure.handler, NULL);
    mprWriteJsonObj(jsonResp, "EventHandler", jsonEventHandler);

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
    delete pStFailure;
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}
void Disknospace(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        //CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, SetDisknospace);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    CConfigStorageLowSpace *pStNoSpace = new CConfigStorageLowSpace();
    pStNoSpace->update();
    CONFIG_STORAGE_SPACE_EVENT &cfgStNoSpace = pStNoSpace->getConfig();
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "Enable", BOOL2cchar(cfgStNoSpace.enable), MPR_JSON_NUMBER);
    MprJson *jsonEventHandler = GetEventHandler(cfgStNoSpace.handler, NULL);
    mprWriteJsonObj(jsonResp, "EventHandler", jsonEventHandler);
    mprWriteJson(jsonResp, "LowerLimit", sfmt("%d", cfgStNoSpace.lowerLimit), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "RecordTime", "0", MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "RecordTimeEnable", "false", MPR_JSON_FALSE);
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
    delete pStNoSpace;
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}
void Netdisconn(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        //CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, SetNetdisconn);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    CConfigNetAbort *pNetAbort = new CConfigNetAbort();
    pNetAbort->update();
    CONFIG_GENERIC_EVENT &cfgNetAbort = pNetAbort->getConfig();
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "Enable", BOOL2cchar(cfgNetAbort.enable), MPR_JSON_NUMBER);
    MprJson *jsonEventHandler = GetEventHandler(cfgNetAbort.handler, NULL);
    mprWriteJsonObj(jsonResp, "EventHandler", jsonEventHandler);

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
    delete pNetAbort;
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}
void Ipconflict(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        //CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, SetIpconflict);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    CConfigNetArp *pIPConflict = new CConfigNetArp();
    pIPConflict->update();
    CONFIG_GENERIC_EVENT &cfgIPConflict = pIPConflict->getConfig();
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "Enable", BOOL2cchar(cfgIPConflict.enable), MPR_JSON_NUMBER);
    MprJson *jsonEventHandler = GetEventHandler(cfgIPConflict.handler, NULL);
    mprWriteJsonObj(jsonResp, "EventHandler", jsonEventHandler);

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
    delete pIPConflict;
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}
void Grouplist(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        //CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");

    CConfigTable cfgGroupAll;
    g_userManager.getGroupAll(cfgGroupAll);

    cJSON *jsonResp = cJSON_CreateArray();
    cJSON *jsonItem = NULL;
    for (unsigned int groupIndex = 0; groupIndex < cfgGroupAll.size(); groupIndex++)
    {
        cJSON_AddItemToArray(jsonResp, jsonItem = cJSON_CreateObject());

        cJSON *jsonAuthorityList = cJSON_CreateArray();
        for (unsigned int j = 0; j < cfgGroupAll[groupIndex]["AuthorityList"].size(); j++)
        {
            if (!strcmp("DigitalConfig", cfgGroupAll[groupIndex]["AuthorityList"][j].asCString()))
            {
                cJSON_AddItemToArray(jsonAuthorityList, cJSON_CreateString("DigitalManager"));
            }
            else if (!strcmp("AlarmIO", cfgGroupAll[groupIndex]["AuthorityList"][j].asCString()))
            {
                cJSON_AddItemToArray(jsonAuthorityList, cJSON_CreateString("AlarmConfig"));
            }
            else
            {
                cJSON_AddItemToArray(jsonAuthorityList, cJSON_CreateString(cfgGroupAll[groupIndex]["AuthorityList"][j].asCString()));
            }
        }
        cJSON_AddItemToObject(jsonItem, "AuthorityList", jsonAuthorityList);
        cJSON_AddStringToObject(jsonItem, "Memo", cfgGroupAll[groupIndex]["Memo"].asCString());
        cJSON_AddStringToObject(jsonItem, "Name", cfgGroupAll[groupIndex]["Name"].asCString());
    }

    cJson_httpWrite(conn, jsonResp);
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void Userlist(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        //CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");

    CConfigTable cfgUserAll;
    g_userManager.getUserAll(cfgUserAll);

    cJSON *jsonResp = cJSON_CreateArray();
    cJSON *jsonItem = NULL;

    for (unsigned int userIndex = 0; userIndex < cfgUserAll.size(); userIndex++)
    {
        if (userIndex == 1) continue;
        cJSON_AddItemToArray(jsonResp, jsonItem = cJSON_CreateObject());
        cJSON *jsonAuthorityList = cJSON_CreateArray();
        for (unsigned int j = 0; j < cfgUserAll[userIndex]["AuthorityList"].size(); j++)
        {
            if (!strcmp("DigitalConfig", cfgUserAll[userIndex]["AuthorityList"][j].asCString()))
            {
                cJSON_AddItemToArray(jsonAuthorityList, cJSON_CreateString("DigitalManager"));
            }
            else if (!strcmp("AlarmIO", cfgUserAll[userIndex]["AuthorityList"][j].asCString()))
            {
                cJSON_AddItemToArray(jsonAuthorityList, cJSON_CreateString("AlarmConfig"));
            }
            else
            {
                cJSON_AddItemToArray(jsonAuthorityList, cJSON_CreateString(cfgUserAll[userIndex]["AuthorityList"][j].asCString()));
            }
        }
        cJSON_AddItemToObject(jsonItem, "AuthorityList", jsonAuthorityList);

        //cJSON_AddStringToObject(jsonItem, "EMail", "emali", MPR_JSON_STRING);
        cJSON_AddStringToObject(jsonItem, "Group", cfgUserAll[userIndex]["Group"].asCString());
        //cJSON_AddStringToObject(jsonItem, "Mac", "Mac", MPR_JSON_STRING);
        cJSON_AddStringToObject(jsonItem, "Memo", cfgUserAll[userIndex]["Memo"].asCString());
        //cJSON_AddStringToObject(jsonItem, "ModifyTime", "ModifyTime", MPR_JSON_STRING);
        cJSON_AddStringToObject(jsonItem, "Name", cfgUserAll[userIndex]["Name"].asCString());
        cJSON_AddStringToObject(jsonItem, "Password", cfgUserAll[userIndex]["Password"].asCString());
        //cJSON_AddStringToObject(jsonItem, "Plain", "Plain", MPR_JSON_STRING);
        cJSON_AddBoolToObject(jsonItem, "Reserved", cfgUserAll[userIndex]["Reserved"].asBool());
        cJSON_AddBoolToObject(jsonItem, "Sharable", cfgUserAll[userIndex]["Sharable"].asBool());
        //cJSON_AddStringToObject(jsonItem, "UnlockPattern", "UnlockPattern", MPR_JSON_STRING);
    }

    cJson_httpWrite(conn, jsonResp);
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void GroupConfig(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    SetHandler(conn, SetGroupConfig);

    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void UserConfig(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    SetHandler(conn, SetUserConfig);

    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void UserAuthority(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    char urlName[128];
    memset(urlName, 0, sizeof(urlName));
    strlcpy(urlName, strstr(conn->rx->uri, "/user_autority/") + strnlen("/user_autority/",32), sizeof(urlName));

    char currentUserName[64];
    memset(currentUserName, 0, sizeof(currentUserName));
    if (!getCurUserInfo(conn, currentUserName) ||
        (strcmp(urlName, currentUserName) &&
         !g_userManager.hasAuthorityOf(currentUserName, "Account")))
    {
        httpSetStatus(conn, 400);
        MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
        mprWriteJson(jsonResp, "statusCode", "4", MPR_JSON_NUMBER);
        mprWriteJson(jsonResp, "statusString", LoadWEBMap("Insufficient permissions"), MPR_JSON_STRING);
        httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
        httpFinalize(conn);
        return;
    }

    CConfigTable cfgUserAll;
    g_userManager.getUserAll(cfgUserAll);

    MprJson *jsonResp = mprCreateJson(MPR_JSON_ARRAY);
    for (int userIndex = 0; userIndex < cfgUserAll.size(); userIndex++)
    {
        if (!strcmp(urlName, cfgUserAll[userIndex]["Name"].asCString()))
        {
            for (unsigned int j = 0; j < cfgUserAll[userIndex]["AuthorityList"].size(); j++)
            {
                if (!strcmp("DigitalConfig", cfgUserAll[userIndex]["AuthorityList"][j].asCString())) mprWriteJsonObj(jsonResp, "$", mprCreateJsonValue("DigitalManager", MPR_JSON_STRING));
                else if (!strcmp("AlarmIO", cfgUserAll[userIndex]["AuthorityList"][j].asCString())) mprWriteJsonObj(jsonResp, "$", mprCreateJsonValue("AlarmConfig", MPR_JSON_STRING));
                else mprWriteJsonObj(jsonResp, "$", mprCreateJsonValue(cfgUserAll[userIndex]["AuthorityList"][j].asCString(), MPR_JSON_STRING));
            }
        }
    }

    httpSetStatus(conn, 200);
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void Prevcover(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    char *URL = conn->rx->uri;
    int channel = getChannel(URL);
    MprJson *mJson = httpGetParams(conn);
    CGI_PRINT("mJson->length=%d\n", mJson->length);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, SetPrevcover, channel);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    CConfigVideoWidget *pccfgVW = new CConfigVideoWidget();
    pccfgVW->update();
    CONFIG_VIDEOWIDGET &cfgvw_t = pccfgVW->getConfig(channel);
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    MprJson *jsonChannelTitle = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonChannelTitle, "Name", CConfigChannelTitle::getLatest(0).strName, MPR_JSON_STRING);
    mprWriteJsonObj(jsonResp, "ChannelTitle", jsonChannelTitle);
    MprJson *jsonChannelTitleAttribute = GetWidgetAttribute(&cfgvw_t.ChannelTitle);
    mprWriteJsonObj(jsonResp, "ChannelTitleAttribute", jsonChannelTitleAttribute);
	
    MprJson *jsonCustomTitle = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonCustomTitle, "strTitle", CConfigCustomTitle::getLatest(0).strTitle, MPR_JSON_STRING);
    /* Web OSD  customenable  Custom Name / Show Custom Title */
    mprWriteJson(jsonCustomTitle, "customenable", BOOL2cchar(1), MPR_JSON_FALSE);
    mprWriteJsonObj(jsonResp, "CustomTitle", jsonCustomTitle);
    
	MprJson *jsonCustomTitleAttribute = GetWidgetAttribute(&cfgvw_t.CustomTitle);
    mprWriteJsonObj(jsonResp, "CustomTitleAttribute", jsonCustomTitleAttribute);


	MprJson *jsonSignalTitleAttribute = GetWidgetAttribute(&cfgvw_t.SignalTitle);
    mprWriteJsonObj(jsonResp, "SignalTitleAttribute", jsonSignalTitleAttribute);

	MprJson *jsonCovers = mprCreateJson(MPR_JSON_ARRAY);
    for (int i = 0; i < COVERNUM; i++)
    {
        MprJson *jsonItem = GetWidgetAttribute(&cfgvw_t.dstCovers[i]);
        mprWriteJsonObj(jsonCovers, "$", jsonItem);
    }
    mprWriteJsonObj(jsonResp, "Covers", jsonCovers);
    mprWriteJson(jsonResp, "CoversNum", sfmt("%d", cfgvw_t.iCoverNum), MPR_JSON_NUMBER);
    MprJson *jsonTimeTitleAttribute = GetWidgetAttribute(&cfgvw_t.TimeTitle);
    mprWriteJsonObj(jsonResp, "TimeTitleAttribute", jsonTimeTitleAttribute);

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
    delete pccfgVW;
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}
void Colorset(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    char *URL = conn->rx->uri;
    int channel = getChannel(URL);

    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        SetHandler(conn, SetColorset, channel);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }

    char buf[50];
    httpAddHeaderString(conn, "Content-Type", "application/json");

    CConfigVideoColor *pCfgVideoColor = new CConfigVideoColor();
    pCfgVideoColor->update();
    CONFIG_VIDEOCOLOR &cfgVideoColor = pCfgVideoColor->getConfig(channel);
    CConfigVideoColor_EX *pCfgVideoColor_ex = new CConfigVideoColor_EX();
    pCfgVideoColor_ex->update();
    CONFIG_VIDEOCOLOR_EX &cfgVideoColor_ex = pCfgVideoColor_ex->getConfig(channel);

    MprJson *jsonResp = mprCreateJson(MPR_JSON_ARRAY);
    for (int i = 0; i < N_COLOR_SECTION; i++)
    {
        MprJson *jsonItem = mprCreateJson(MPR_JSON_OBJ);
        mprWriteJson(jsonItem, "Enable", BOOL2cchar(cfgVideoColor.dstVideoColor[i].iEnable), MPR_JSON_FALSE);
        mprWriteJson(jsonItem, "TimeSection", ChangeTimeSection(buf, sizeof(buf),cfgVideoColor.dstVideoColor[i].TimeSection), MPR_JSON_STRING);
        MprJson *jsonVideoColorParam = mprCreateJson(MPR_JSON_OBJ);
        mprWriteJson(jsonVideoColorParam, "3DNr", sfmt("%d", cfgVideoColor.dstVideoColor[i].dstColor.n3DNR), MPR_JSON_NUMBER); //
        mprWriteJson(jsonVideoColorParam, "SfStrength", sfmt("%d", cfgVideoColor.dstVideoColor[i].dstColor.nNrSfStrength), MPR_JSON_NUMBER); //
        mprWriteJson(jsonVideoColorParam, "TfStrength", sfmt("%d", cfgVideoColor.dstVideoColor[i].dstColor.nNrTfStrength), MPR_JSON_NUMBER); //
        mprWriteJson(jsonVideoColorParam, "Acutance", sfmt("%d", cfgVideoColor_ex.dstColorParam[i].iSharpness), MPR_JSON_NUMBER); //
        mprWriteJson(jsonVideoColorParam, "Brightness", sfmt("%d", cfgVideoColor.dstVideoColor[i].dstColor.nBrightness), MPR_JSON_NUMBER);
        mprWriteJson(jsonVideoColorParam, "Contrast", sfmt("%d", cfgVideoColor.dstVideoColor[i].dstColor.nContrast), MPR_JSON_NUMBER);
        mprWriteJson(jsonVideoColorParam, "Gain", sfmt("%d", cfgVideoColor.dstVideoColor[i].dstColor.mGain), MPR_JSON_NUMBER);
        mprWriteJson(jsonVideoColorParam, "Hue", sfmt("%d", cfgVideoColor.dstVideoColor[i].dstColor.nHue), MPR_JSON_NUMBER);
        mprWriteJson(jsonVideoColorParam, "Saturation", sfmt("%d", cfgVideoColor.dstVideoColor[i].dstColor.nSaturation), MPR_JSON_NUMBER);
        mprWriteJson(jsonVideoColorParam, "Whitebalance", sfmt("%d", cfgVideoColor.dstVideoColor[i].dstColor.mWhitebalance), MPR_JSON_NUMBER);
        mprWriteJsonObj(jsonItem, "VideoColorParam", jsonVideoColorParam);
        mprWriteJsonObj(jsonResp, "$", jsonItem);

    }
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
    delete pCfgVideoColor;
    delete pCfgVideoColor_ex;
    #if POSSIBLE
    /*
            Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}
void Texttitle(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    int channel = getChannel(conn->rx->uri);

    MprJson *mJson = httpGetParams(conn);

    if (mJson->length > 0)
    {

    }

    httpAddHeaderString(conn, "Content-Type", "application/json");
    CConfigVideoWidget *pccfgVW = new CConfigVideoWidget();
    pccfgVW->update();
    CONFIG_VIDEOWIDGET &cfgvw_t = pccfgVW->getConfig(channel);

    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    MprJson *jsonCustomTitle = GetWidgetAttribute(&cfgvw_t.TimeTitle);
    mprWriteJsonObj(jsonResp, "CustomTitle", jsonCustomTitle);
    #ifdef FUNC_MUTILINE_TITLE
    MprJson *jsonStrTextArray = mprCreateJson(MPR_JSON_ARRAY);
    for (int i = 0; i < 1; i++)
    {
        mprWriteJsonObj(jsonStrTextArray, "$", mprCreateJsonValue(sfmt("%s", CConfigMutlineTitle::getLatest(i).strName), MPR_JSON_STRING));
    }
    mprWriteJsonObj(jsonResp, "strText", jsonStrTextArray);
    #endif
    mprWriteJson(jsonResp, "textAlign", "0", MPR_JSON_NUMBER);

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
    delete pccfgVW;
    #if POSSIBLE
    /*
            Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void RoimapConfig(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        SetHandler(conn, SetRoimapConfig);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    CConfigVideoRoimap *pCfgRoi = new CConfigVideoRoimap();
    pCfgRoi->update();
    CONFIG_VIDEO_ROIMAP &cfgRoi = pCfgRoi->getConfig();
	
	MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
	mprWriteJson(jsonResp, "Enable", BOOL2cchar(cfgRoi.Enable), MPR_JSON_FALSE);
	mprWriteJson(jsonResp, "AreaNum", sfmt("%d", cfgRoi.AreaNum), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "QpLevel", sfmt("%d", cfgRoi.QpLevel), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "AreaMax", sfmt("%d", VIDEO_ROIMAP_MAX), MPR_JSON_NUMBER);
    MprJson *jsonAreaConfig = mprCreateJson(MPR_JSON_ARRAY);
	for (int i = 0; i < cfgRoi.AreaNum && i < VIDEO_ROIMAP_MAX; i++)
	{
		MprJson *jsonObject = mprCreateJson(MPR_JSON_OBJ);
		mprWriteJson(jsonObject, "TopLeftX", sfmt("%d", cfgRoi.Area[i].TopLeftX), MPR_JSON_NUMBER);
		mprWriteJson(jsonObject, "TopLeftY", sfmt("%d", cfgRoi.Area[i].TopLeftY), MPR_JSON_NUMBER);
		mprWriteJson(jsonObject, "BotRightX", sfmt("%d", cfgRoi.Area[i].BotRightX), MPR_JSON_NUMBER);
		mprWriteJson(jsonObject, "BotRightY", sfmt("%d", cfgRoi.Area[i].BotRightY), MPR_JSON_NUMBER);
		mprWriteJsonObj(jsonAreaConfig, "$", jsonObject);
	}

	mprWriteJsonObj(jsonResp, "AreaConfig", jsonAreaConfig);

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
	delete pCfgRoi;
}

void Cameraparam(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        SetHandler(conn, SetCameraparam);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    CConfigCameraADD pConfig;
    pConfig.update();
    CONFIG_CAMERA_ADD &cfgCamera = pConfig.getConfig();
    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_ARRAY);
    for (int i = 0; i < 1; i++)
    {
        MprJson *jsonOBJ = mprCreateJson(MPR_JSON_OBJ);
        mprWriteJson(jsonOBJ, "ApertureAuto", sfmt("%d", cfgCamera.ApertureAuto), MPR_JSON_NUMBER);
        mprWriteJson(jsonOBJ, "DNCThreshold", sfmt("%d", cfgCamera.DNCThreshold), MPR_JSON_NUMBER);
        mprWriteJson(jsonOBJ, "DayNightMode", sfmt("%d", cfgCamera.DayNightMode), MPR_JSON_NUMBER);
        mprWriteJson(jsonOBJ, "DNSensitivity", sfmt("%d", cfgCamera.DNSensitivity), MPR_JSON_NUMBER);
        mprWriteJson(jsonOBJ, "ElecShutter", sfmt("%d", cfgCamera.ElecShutter), MPR_JSON_NUMBER);
        mprWriteJson(jsonOBJ, "FocusMode", sfmt("%d", cfgCamera.FocusMode), MPR_JSON_NUMBER);
        mprWriteJson(jsonOBJ, "IRCutSwap", sfmt("%d", cfgCamera.IRCutSwap), MPR_JSON_NUMBER);
        mprWriteJson(jsonOBJ, "IREndTime", sfmt("%d-%02d-%02d %02d:%02d:%02d", cfgCamera.IREndTime.year, cfgCamera.IREndTime.month, cfgCamera.IREndTime.day,
                                                cfgCamera.IREndTime.hour, cfgCamera.IREndTime.minute, cfgCamera.IREndTime.second), MPR_JSON_STRING);
        mprWriteJson(jsonOBJ, "IRStartTime", sfmt("%d-%02d-%02d %02d:%02d:%02d", cfgCamera.IRStartTime.year, cfgCamera.IRStartTime.month, cfgCamera.IRStartTime.day,
                                                  cfgCamera.IRStartTime.hour, cfgCamera.IRStartTime.minute, cfgCamera.IRStartTime.second), MPR_JSON_STRING);
        (cfgCamera.IRSwitchMode) ? cfgCamera.IRSwitchMode = 0 : cfgCamera.IRSwitchMode = 1;
        mprWriteJson(jsonOBJ, "IRSwitchMode", sfmt("%d", cfgCamera.IRSwitchMode), MPR_JSON_NUMBER);
        mprWriteJson(jsonOBJ, "ImageFlip", sfmt("%d", cfgCamera.ImageFlip), MPR_JSON_NUMBER);
        mprWriteJson(jsonOBJ, "ImageMirror", sfmt("%d", cfgCamera.ImageMirror), MPR_JSON_NUMBER);
        mprWriteJson(jsonOBJ, "Reserve", "", MPR_JSON_STRING);
        mprWriteJson(jsonOBJ, "Reserve1", "", MPR_JSON_STRING);
        mprWriteJson(jsonOBJ, "WDRMode", sfmt("%d", cfgCamera.WDRMode), MPR_JSON_NUMBER);
        mprWriteJson(jsonOBJ, "WDRLevel", sfmt("%d", cfgCamera.WDRLevel), MPR_JSON_NUMBER);
        mprWriteJson(jsonOBJ, "LampSourceMode", em_lamp_source[cfgCamera.LampSourceMode].name, MPR_JSON_STRING);

		mprWriteJson(jsonOBJ, "LampSourceMax", sfmt("%d", 3), MPR_JSON_NUMBER);
		MprJson *LampSourceList = mprCreateJson(MPR_JSON_ARRAY);
        // IR
        if(get_support_white_led())
        {
            mprWriteJsonObj(LampSourceList, "$", mprCreateJsonValue(em_lamp_source[DUAL_LIGHT].name, MPR_JSON_STRING));
            mprWriteJsonObj(LampSourceList, "$", mprCreateJsonValue(em_lamp_source[IR_LIGHT].name, MPR_JSON_STRING));
            mprWriteJsonObj(LampSourceList, "$", mprCreateJsonValue(em_lamp_source[FULL_COLOR].name, MPR_JSON_STRING));
        }
        else
        {
            mprWriteJsonObj(LampSourceList, "$", mprCreateJsonValue(em_lamp_source[IR_LIGHT].name, MPR_JSON_STRING));            
        }
		//mprWriteJsonObj(LampSourceList, "$", mprCreateJsonValue(em_lamp_source[HARD_LIGHT].name, MPR_JSON_STRING));
		//mprWriteJsonObj(LampSourceList, "$", mprCreateJsonValue(em_lamp_source[WARM_LIGHT].name, MPR_JSON_STRING));
		mprWriteJsonObj(jsonOBJ, "LampSourceList", LampSourceList);

		mprWriteJsonObj(jsonResp, "$", jsonOBJ);
    }
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}
void Cameraispparam(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        SetHandler(conn, SetCameraispparam);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");

    CConfigCamerISP ispConfig;
    ispConfig.update();
    CONFIG_CAMERA_ISP &cfgCameraisp = ispConfig.getConfig();
    CConfigCameraADD cameraAdd;
    cameraAdd.update();
    CONFIG_CAMERA_ADD &cfgcamre = cameraAdd.getConfig();
    int DayNightMode = cfgcamre.DayNightMode;
    MprJson *jsonResp = mprCreateJson(MPR_JSON_ARRAY);
    for (int i = 0; i < 1; i++)
    {
        MprJson *jsonOBJ = mprCreateJson(MPR_JSON_OBJ);
        int item = 0;
        int state = camera_get_day_night_state();
        /*  Camera.cpp WDR  */
        if (2 == DayNightMode || (1 != DayNightMode && 0 == state)) {
            item = 1;
        } else {
            item = 0;
        }
        printf("%s,%d,mode: %d, state: %d, item: %d\n", __func__, __LINE__, DayNightMode, state, item);
        mprWriteJson(jsonOBJ, "DNState", sfmt("%d", item), MPR_JSON_NUMBER);
        //mprWriteJson(jsonOBJ, "DNState", sfmt("%d",cfgCameraisp.DNState), MPR_JSON_NUMBER);
        MprJson *jsonTotalParam = mprCreateJson(MPR_JSON_ARRAY);
        for (int j = 0; j < AllDNState; j++)
        {
            MprJson *jsonarryOBJ = mprCreateJson(MPR_JSON_OBJ);
            mprWriteJson(jsonarryOBJ, "AESensitive", sfmt("%d", cfgCameraisp.CAMERAISP[j].AESensitive), MPR_JSON_NUMBER);
            mprWriteJson(jsonarryOBJ, "AntiFlicker", sfmt("%d", cfgCameraisp.CAMERAISP[j].AntiFlicker), MPR_JSON_NUMBER);
            mprWriteJson(jsonarryOBJ, "AntiFlickerlevel", sfmt("%d", cfgCameraisp.CAMERAISP[j].AntiFlickerlevel), MPR_JSON_NUMBER);
            mprWriteJson(jsonarryOBJ, "BLCEnable", sfmt("%d", cfgCameraisp.CAMERAISP[j].BLCEnable), MPR_JSON_NUMBER);
            mprWriteJson(jsonarryOBJ, "BLCLevel", sfmt("%d", cfgCameraisp.CAMERAISP[j].BLCLevel), MPR_JSON_NUMBER);
            mprWriteJson(jsonarryOBJ, "DefogEnable", sfmt("%d", cfgCameraisp.CAMERAISP[j].DefogEnable), MPR_JSON_NUMBER);
            mprWriteJson(jsonarryOBJ, "DefogLevel", sfmt("%d", cfgCameraisp.CAMERAISP[j].DefogLevel), MPR_JSON_NUMBER);
            mprWriteJson(jsonarryOBJ, "ExpRefLevel", sfmt("%d", cfgCameraisp.CAMERAISP[j].ExpRefLevel), MPR_JSON_NUMBER);
            mprWriteJson(jsonarryOBJ, "Bias", sfmt("%d", cfgCameraisp.CAMERAISP[j].Exposure.bias), MPR_JSON_NUMBER);
            mprWriteJson(jsonarryOBJ, "Metering", sfmt("%d", cfgCameraisp.CAMERAISP[j].Exposure.metering), MPR_JSON_NUMBER);

            mprWriteJson(jsonarryOBJ, "ShutterSpeed", sfmt("%d", cfgCameraisp.CAMERAISP[j].Exposure.ShutterSpeed), MPR_JSON_NUMBER);
             MprJson *jsonSlowShutter = mprCreateJson(MPR_JSON_OBJ);
            mprWriteJson(jsonSlowShutter, "Enable", sfmt("%d", cfgCameraisp.CAMERAISP[j].Exposure.SlowShutterEn), MPR_JSON_NUMBER);
            mprWriteJson(jsonSlowShutter, "Speed", sfmt("%d", cfgCameraisp.CAMERAISP[j].Exposure.SlowShutterSpeed), MPR_JSON_NUMBER);
            mprWriteJsonObj(jsonarryOBJ, "SlowShutterParm", jsonSlowShutter);

            MprJson *jsonExposureParam = mprCreateJson(MPR_JSON_OBJ);
            mprWriteJson(jsonExposureParam, "LeastTime", sfmt("0x%x", cfgCameraisp.CAMERAISP[j].Exposure.LeastTime), MPR_JSON_STRING);
            mprWriteJson(jsonExposureParam, "Level", sfmt("%d", cfgCameraisp.CAMERAISP[j].Exposure.Level), MPR_JSON_NUMBER);
            mprWriteJson(jsonExposureParam, "MostTime", sfmt("0x%x", cfgCameraisp.CAMERAISP[j].Exposure.MostTime), MPR_JSON_STRING);
            mprWriteJsonObj(jsonarryOBJ, "ExposureParam", jsonExposureParam);
            MprJson *jsonGainParam = mprCreateJson(MPR_JSON_OBJ);
            mprWriteJson(jsonGainParam, "AutoGain", sfmt("%d", cfgCameraisp.CAMERAISP[j].Gain.AutoGain), MPR_JSON_NUMBER);
            mprWriteJson(jsonGainParam, "Gain", sfmt("%d", cfgCameraisp.CAMERAISP[j].Gain.Gain), MPR_JSON_NUMBER);
            mprWriteJsonObj(jsonarryOBJ, "GainParam", jsonGainParam);
            mprWriteJson(jsonarryOBJ, "NFLevel", sfmt("%d", cfgCameraisp.CAMERAISP[j].NFLevel), MPR_JSON_NUMBER);
            mprWriteJson(jsonarryOBJ, "Reserve", "", MPR_JSON_STRING);
            mprWriteJson(jsonarryOBJ, "UserModify", sfmt("%d", cfgCameraisp.CAMERAISP[j].UserModify), MPR_JSON_NUMBER);
            mprWriteJson(jsonarryOBJ, "WBMode", sfmt("%d", cfgCameraisp.CAMERAISP[j].WBMode), MPR_JSON_NUMBER);
            mprWriteJson(jsonarryOBJ, "HLCEnable", sfmt("%d", cfgCameraisp.CAMERAISP[j].HLCEnable), MPR_JSON_NUMBER);
            mprWriteJson(jsonarryOBJ, "HLCLevel", sfmt("%d", cfgCameraisp.CAMERAISP[j].HLCLevel), MPR_JSON_NUMBER);
            mprWriteJsonObj(jsonTotalParam, "$", jsonarryOBJ);

        }
        mprWriteJsonObj(jsonOBJ, "TotalParam", jsonTotalParam);
        mprWriteJsonObj(jsonResp, "$", jsonOBJ);
    }
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
    #if POSSIBLE
    /*
            Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif

}


void CameraWBparam(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        SetHandler(conn, SetCameraWBparam);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");

	CConfigWhiteBalance wbConfig;
	wbConfig.update();
	CONFIG_WHITEBALANCE &cfgCamerawb = wbConfig.getConfig();

    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);

    mprWriteJson(jsonResp, "WBMode", sfmt("%d", cfgCamerawb.WhiteBalanceMode), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "WBr", sfmt("%d", cfgCamerawb.wbr), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "WBg", sfmt("%d", cfgCamerawb.wbg), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "WBb", sfmt("%d", cfgCamerawb.wbb), MPR_JSON_NUMBER);

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
    #if POSSIBLE
    /*
            Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif

}


void Cameraprofile(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, SetCameraprofile);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    CConfigCameraprofile *pCameraprofile = new CConfigCameraprofile();
    pCameraprofile->update();
    cameraprofile &cfgcameraprofile = pCameraprofile->getConfig();
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    char buf[50];
    mprWriteJson(jsonResp, "Always", sfmt("%d", cfgcameraprofile.Always), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "DayTime", ChangeTimeSection(buf, sizeof(buf),cfgcameraprofile.DayTime), MPR_JSON_STRING);
    mprWriteJson(jsonResp, "Mode", sfmt("%d", cfgcameraprofile.Mode), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "Reserve", "", MPR_JSON_STRING);
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
    delete pCameraprofile;
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void SupplyLight(HttpConn *conn)
{
    #ifdef FUN_SUPPORT_SUPPLY_LIGHT
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, SetSupplyLight);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }

    httpAddHeaderString(conn, "Content-Type", "application/json");
    CConfigSupplyLight *pSupplyLight = new CConfigSupplyLight();
    pSupplyLight->update();
    CONFIG_SUPPLY_LIGHT &cfgSupplyLight = pSupplyLight->getConfig();
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);

    mprWriteJson(jsonResp, "Enable", sfmt("%d", cfgSupplyLight.Enable), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "AdjustMode", sfmt("%d", cfgSupplyLight.AdjustMode), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "Brightness", sfmt("%d", cfgSupplyLight.Brightness), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "Mode", sfmt("%d", cfgSupplyLight.Mode), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "FilterTime", sfmt("%d", cfgSupplyLight.FilterTime), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "Sensitivity", sfmt("%d", cfgSupplyLight.Sensitivity), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "BeginTime", sfmt("%d-%02d-%02d %02d:%02d:%02d", cfgSupplyLight.BeginTime.year, cfgSupplyLight.BeginTime.month, cfgSupplyLight.BeginTime.day,
                                             cfgSupplyLight.BeginTime.hour, cfgSupplyLight.BeginTime.minute, cfgSupplyLight.BeginTime.second), MPR_JSON_STRING);
    mprWriteJson(jsonResp, "EndTime", sfmt("%d-%02d-%02d %02d:%02d:%02d", cfgSupplyLight.EndTime.year, cfgSupplyLight.EndTime.month, cfgSupplyLight.EndTime.day,
                                           cfgSupplyLight.EndTime.hour, cfgSupplyLight.EndTime.minute, cfgSupplyLight.EndTime.second), MPR_JSON_STRING);

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
    delete pSupplyLight;
    #else
    httpSetStatus(conn, 400);
    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "StatusCode", "3", MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "statusString", "Invalid Operation", MPR_JSON_STRING);
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
    #endif
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}
void CustomSnap(HttpConn *conn)
{
    #ifdef ENC_SUPPORT_CUSTOMTOMSNAP
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, SetCustomSnap);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }

    httpAddHeaderString(conn, "Content-Type", "application/json");
    CConifgCustomSnaptel *pCustomSnaptel = new CConifgCustomSnaptel();
    pCustomSnaptel->update();
    Customsnaptel &cfgCustomSnaptel = pCustomSnaptel->getConfig();
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);

    mprWriteJson(jsonResp, "HostIP", sfmt("0x%.8X", cfgCustomSnaptel.HostIP.l), MPR_JSON_STRING);
    mprWriteJson(jsonResp, "TCPPort", sfmt("%d", cfgCustomSnaptel.TCPPort), MPR_JSON_NUMBER);

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
    delete pCustomSnaptel;
    #else
    httpSetStatus(conn, 400);
    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "StatusCode", "3", MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "statusString", "Invalid Operation", MPR_JSON_STRING);
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
    #endif
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}


void Version(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    char value[32] = { 0 };
    NetGetMAC("eth0", value, 32);
    SYSTEM_TIME buildDate;
    CVersion::instance()->GetBuildDate(&buildDate);
    char version[32] = { 0 };
    //
    CVersion::instance()->GetVersion(version, sizeof(version));
    char Serial[32] = { 0 };
    CVersion::instance()->GetSerialNumber(Serial, 32);
    mprWriteJson(jsonResp, "AlarmInChannel", sfmt("%d", g_nAlarmIn), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "AlarmOutChannel", sfmt("%d", g_nAlarmOut), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "AudioInChannel", sfmt("%d", g_CapsEx.HasAudioBoard ? g_nAlarmOut : 0), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "BulidDate", sfmt("%d-%02d-%02d %02d:%02d:%02d",
                                             buildDate.year, buildDate.month, buildDate.day, buildDate.hour, buildDate.minute, buildDate.second), MPR_JSON_STRING);
    mprWriteJson(jsonResp, "CustemExt", GetIspVersion(), MPR_JSON_STRING);
    mprWriteJson(jsonResp, "DigChannel", "0", MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "HardWareVersion", "V1.0", MPR_JSON_STRING);
    mprWriteJson(jsonResp, "MacAddr", value, MPR_JSON_STRING);
    mprWriteJson(jsonResp, "SeriaNo", Serial, MPR_JSON_STRING);
    mprWriteJson(jsonResp, "Version", version, MPR_JSON_STRING);
    mprWriteJson(jsonResp, "VideoInChannel", sfmt("%d", g_nCapture), MPR_JSON_NUMBER);

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

// 
void* WriteFwThread(void *args)
{
    pthread_detach(pthread_self());

    sleep(5);//

    long cur_file_size  = *(long*)args;
    printf("\033[1;31m func:%s line:%d file size:%ld %ld \n\033[0m",__func__,__LINE__,g_upgrade.fileSize,cur_file_size);
    printf("Start web Upgrade !\n");
    CUpgrader::instance()->setFile(IPC_APP_UPGRADE_FILE, cur_file_size);
    CUpgrader::instance()->UpgradeByDaemon();
    usleep(1000*1000*30);
    return NULL;
}

// kill ipcam
void* KillThread(void *args)
{
    pthread_detach(pthread_self());

    char cmd[1024] = {0};
    memset(&cmd, 0, sizeof(cmd));
    snprintf(cmd,sizeof(cmd)-1, "killall -9 ipcam");
    sleep(3);
    SystemShell(cmd); 
    return NULL;
}

void UpgradeInit(HttpConn *conn)
{

/*
{
    "fileName": "firmware_v1.2.3.bin",
    "fileSize": 16,
    "chunkSize": 65536,
    "md5": "abc123def456..."
}
*/
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
    }

    CGI_PRINT("%s init web upgrade \n", __func__);

    // libwebsocket
    std::string statusString = "OK";
	char szCmd[32];
	snprintf(szCmd,sizeof(szCmd)-1, "mkdir -p %s", "/var/Cloud");
	SystemShell(szCmd);
	unlink( WEB_PIPE_PATH );
	int ret = mkfifo(WEB_PIPE_PATH,0777);
	if(ret != 0)
    {
        printf("mkfifo failed ...\n");
        statusString = "Failed to create the file";
    }
	if (access(WEB_PIPE_PATH, F_OK) == -1) 
        statusString = "Failed to create the file";    

    int ID = -1;
    char saveCMD[128] = {0};
    ID = SystemGetPID("udhcpd");
    if(ID != -1)
    {
        memset(saveCMD, 0, sizeof(saveCMD));
        snprintf(saveCMD,sizeof(saveCMD)-1, "kill -9 %d", ID);
        SystemShell(saveCMD);
        sleep(1);
    }
    
    ID = SystemGetPID("wpa_supplicant");
    if(ID != -1)
    {
        memset(saveCMD, 0, sizeof(saveCMD));
        snprintf(saveCMD,sizeof(saveCMD)-1, "kill -9 %d", ID);
        SystemShell(saveCMD);
        sleep(1);
    }
    
    ID = SystemGetPID("hostapd");
    if(ID != -1)
    {
        memset(saveCMD, 0, sizeof(saveCMD));
        snprintf(saveCMD,sizeof(saveCMD)-1, "kill -9 %d", ID);
        SystemShell(saveCMD);
        sleep(1);
    }
    ID = SystemGetPID("gaia");
    if(ID != -1)
    {
        memset(saveCMD, 0, sizeof(saveCMD));
        snprintf(saveCMD,sizeof(saveCMD)-1, "kill -9 %d", ID);
        SystemShell(saveCMD);
        sleep(1);
    }
    ID = SystemGetPID("ntpd");
    if(ID != -1)
    {
        memset(saveCMD, 0, sizeof(saveCMD));
        snprintf(saveCMD,sizeof(saveCMD)-1, "kill -9 %d", ID);
        SystemShell(saveCMD);
        sleep(1);
    }
    ID = SystemGetPID("syslogd");
    if(ID != -1)
    {
        memset(saveCMD, 0, sizeof(saveCMD));
        snprintf(saveCMD,sizeof(saveCMD)-1, "kill -9 %d", ID);
        SystemShell(saveCMD);
        sleep(1);
    }
    ID = SystemGetPID("klogd");
    if(ID != -1)
    {
        memset(saveCMD, 0, sizeof(saveCMD));
        snprintf(saveCMD,sizeof(saveCMD)-1, "kill -9 %d", ID);
        SystemShell(saveCMD);
        sleep(1);
    }
    ID = SystemGetPID("dropbear");
    if(ID != -1)
    {
        memset(saveCMD, 0, sizeof(saveCMD));
        snprintf(saveCMD,sizeof(saveCMD)-1, "kill -9 %d", ID);
        SystemShell(saveCMD);
        sleep(1);
    }
    
	sync();
    for(int i = 0; i < 2; i++)
	{
		char saveCMD[256];
		int ID = -1;
		ID = SystemGetPID("udhcpc");
		if(ID != -1)
		{
			memset(saveCMD, 0, sizeof(saveCMD));
			snprintf(saveCMD,sizeof(saveCMD)-1, "kill -9 %d", ID);
			SystemShell(saveCMD);
		}
	}
    SystemDropCaches();

    // ipcam, wserver
    pthread_t pid = 0;
    pthread_create(&pid, NULL, KillThread, NULL);

    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "statusString", statusString.c_str(), MPR_JSON_STRING);
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);

#if 0
    memset(&g_upgrade,0,sizeof(Upgrade_t));
    cchar *readJson = mprReadJson(mJson, "md5");
    if(readJson)
    {
        strlcpy(g_upgrade.md5, readJson,sizeof(g_upgrade.md5));
    }
    readJson = mprReadJson(mJson, "fileSize");
    if(readJson)
    {
        g_upgrade.fileSize = stoi(readJson);
    }

    // SD
    _uint64 totle= 0;
    _uint64  free = 0;
    {
        IDE_INFO64 ideinfor64; 
        g_DriverManager.GetIdeInfo(&ideinfor64);
        if(ideinfor64.ide_num > 0) //
        {
            SYS_USE_INFO info;
            g_DriverManager.GetFSInfo(&info);

            int nTotal, nEmpty;
            
            nTotal = (info.drive_space-130);//130MB
            nEmpty = info.drive_free_space;
            if (nEmpty > nTotal)
                nEmpty = nTotal;
            
            totle = nTotal;
            free = nEmpty;
        }
    }
    g_upgrade.upgradeFile = fopen(IPC_APP_UPGRADE_FILE , "wb+" );

    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);

    if(!g_upgrade.upgradeFile || free < (g_upgrade.fileSize + 8))
    {
        mprWriteJson(jsonResp, "statusCode", "1001", MPR_JSON_STRING);
        mprWriteJson(jsonResp, "statusString", "Storage space is insufficient", MPR_JSON_STRING);
        CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
        httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
        httpFinalize(conn);
        return;
    }

    mprWriteJson(jsonResp, "statusString", "OK", MPR_JSON_STRING);
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);

    CGI_PRINT("%s upgradeFile:%p fileSize:%d free:%llu\n", __func__, g_upgrade.upgradeFile, g_upgrade.fileSize, free);
#if 0 
	//
	CUpgrader::instance()->prepare();
	SystemShell("echo 3 > /proc/sys/vm/drop_caches");
    SystemDropCaches();
	usleep(1000);

    usleep(1000*100);
    WatchdogDestory();
    pthread_t pid = 0;
    static int needReboot = 3;
    pthread_create(&pid, NULL, CGIRebootThread, &needReboot);

#else
	SystemShell("rm -rf /var/wpa_supplicant");
	SystemShell("rm -rf /var/hostapd");
	SystemShell("rm -rf /var/a*");
	SystemShell("rm -rf /var/c*");
	SystemShell("rm -rf /var/d*");
	SystemShell("rm -rf /var/n*");
	SystemShell("rm -rf /var/r*");
	SystemShell("rm -rf /var/test.*");
	SystemShell("rm -rf /var/udhcpd");
    int ID = -1;
    char saveCMD[128] = {0};
    ID = SystemGetPID("udhcpd");
    if(ID != -1)
    {
        memset(saveCMD, 0, sizeof(saveCMD));
        snprintf(saveCMD,sizeof(saveCMD), "kill -9 %d", ID);
        SystemShell(saveCMD);
        sleep(1);
    }
    
    ID = SystemGetPID("wpa_supplicant");
    if(ID != -1)
    {
        memset(saveCMD, 0, sizeof(saveCMD));
        snprintf(saveCMD,sizeof(saveCMD), "kill -9 %d", ID);
        SystemShell(saveCMD);
        sleep(1);
    }
    
    ID = SystemGetPID("hostapd");
    if(ID != -1)
    {
        memset(saveCMD, 0, sizeof(saveCMD));
        snprintf(saveCMD, sizeof(saveCMD),"kill -9 %d", ID);
        SystemShell(saveCMD);
        sleep(1);
    }
    ID = SystemGetPID("gaia");
    if(ID != -1)
    {
        memset(saveCMD, 0, sizeof(saveCMD));
        snprintf(saveCMD, sizeof(saveCMD),"kill -9 %d", ID);
        SystemShell(saveCMD);
        sleep(1);
    }
    ID = SystemGetPID("ntpd");
    if(ID != -1)
    {
        memset(saveCMD, 0, sizeof(saveCMD));
        snprintf(saveCMD,sizeof(saveCMD), "kill -9 %d", ID);
        SystemShell(saveCMD);
        sleep(1);
    }
    ID = SystemGetPID("syslogd");
    if(ID != -1)
    {
        memset(saveCMD, 0, sizeof(saveCMD));
        snprintf(saveCMD,sizeof(saveCMD), "kill -9 %d", ID);
        SystemShell(saveCMD);
        sleep(1);
    }
    ID = SystemGetPID("klogd");
    if(ID != -1)
    {
        memset(saveCMD, 0, sizeof(saveCMD));
        snprintf(saveCMD,sizeof(saveCMD), "kill -9 %d", ID);
        SystemShell(saveCMD);
        sleep(1);
    }
    
	sync();
    for(int i = 0; i < 2; i++)
	{
		char saveCMD[256];
		int ID = -1;
		ID = SystemGetPID("udhcpc");
		if(ID != -1)
		{
			memset(saveCMD, 0, sizeof(saveCMD));
			snprintf(saveCMD,sizeof(saveCMD), "kill -9 %d", ID);
			SystemShell(saveCMD);
		}
	}
	SystemShell("echo 3 > /proc/sys/vm/drop_caches");

	//
	CUpgrader::instance()->prepare();
	SystemShell("echo 3 > /proc/sys/vm/drop_caches");
    SystemDropCaches();
	// usleep(1000);

    g_Challenger.Cleanup();
    delete &g_PacketManager;
    g_Encode.StopMonitor();
    CDevCapture::stopAllCapture();

    // g_TimerManager.Stop();
    g_General.Stop();
    // g_Alarm.Stop();

    SystemDropCaches();
#endif
#endif

}
//  wbsrv 
void UpgradeDownload(HttpConn *conn)
{
    return;
    #if 0
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    HttpRx *rx = conn->rx;
    const char *chunkIndexStr = NULL;
    HttpUploadFile *chunkFile = NULL;
    char *chunkData = NULL;
    int receivedSize = 0;
    std::string statusString = "OK";
    int statusCode = 0;
    
    FILE *fp = NULL;
    long fileSize = 0;
    size_t bytesRead = 0;

    httpSetStatus(conn, 200);

    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);

    /*  */ 
    chunkIndexStr = httpGetParam(conn, "chunkIndex", NULL);
    if (!chunkIndexStr) {
        statusString = "Parameter error";
        statusCode = 2001;
        goto Exit;
    }
    CGI_PRINT("%s, recv chunkIndex: %d \n", __func__, strtol(chunkIndexStr,NULL,10));

    /*  */ 
    if (!rx->files || mprGetListLength(rx->files) <= 0) {
        statusString = "Invalid file";
        statusCode = 2002;
        goto Exit;
    }
    chunkFile = (HttpUploadFile*)mprGetItem(rx->files, 0);
    if (!chunkFile || !chunkFile->filename) {
        statusString = "Invalid file";
        statusCode = 2002;
        goto Exit;
    }
    fp = fopen(chunkFile->filename, "rb");
    if (!fp) {
        statusString = "Invalid file";
        statusCode = 2002;
        goto Exit;
    }
    fseek(fp, 0, SEEK_END);
    fileSize = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    if (fileSize <= 0 || fileSize > 128 * 1024) {
        CGI_PRINT("invalid chunk size: %ld\n", fileSize);
        fclose(fp);
        unlink(chunkFile->filename);
        statusString = "Invalid file";
        statusCode = 2002;
        goto Exit;
    }
    chunkData = (char*)malloc(fileSize);
    if (!chunkData) {
        fclose(fp);
        unlink(chunkFile->filename);
        statusString = "Data upload failed";
        statusCode = 2003;
        goto Exit;
    }
    bytesRead = fread(chunkData, 1, fileSize, fp);
    fclose(fp);
    if (bytesRead != fileSize) {
        free(chunkData);
        unlink(chunkFile->filename);
        statusString = "Data upload failed";
        statusCode = 2003;
        goto Exit;
    }
    receivedSize = bytesRead;
    CGI_PRINT("%s, read success, chunkIndex: %d, %ld bytes T_TarHeader:%d\n", __func__, strtol(chunkIndexStr,NULL,10),
     fileSize, sizeof(T_TarHeader));

    /*  */
    static bool bHeader = false;
    static int curSize = 0;
    if (false == bHeader) 
    {
        int headLen = 0;
        if (bytesRead > sizeof(T_TarHeader)) 
        {
            printf("upgradeFile = %p\n", g_upgrade.upgradeFile);
            if (!CUpgrader::instance()->CheckUpgradeHeade((char *)chunkData, headLen) || g_upgrade.upgradeFile == NULL) 
            {
                printf("Header is invalid! or No SD card!\n");
                free(chunkData);
                unlink(chunkFile->filename); 
                //,
                g_Challenger.Reboot();
                return;
            } 
            else 
            {
                printf("Header Check success !\n");
            }
            bHeader = true;
            fwrite((char *)chunkData + headLen, 1, bytesRead - headLen, g_upgrade.upgradeFile);
            memcpy_s(&g_upgrade.pakHead,sizeof(g_upgrade.pakHead), chunkData, sizeof(g_upgrade.pakHead));
            MD5Init(&g_upgrade.Md5Ctx);
            MD5Update(&g_upgrade.Md5Ctx, (unsigned char *)chunkData + headLen, bytesRead - headLen);
        }
    } 
    else 
    {
        if (g_upgrade.upgradeFile) 
        { 
            curSize += bytesRead;
            fwrite(chunkData, 1, bytesRead, g_upgrade.upgradeFile);
            MD5Update(&g_upgrade.Md5Ctx, (unsigned char*)chunkData, bytesRead);
        }
    }
    free(chunkData);
    goto Exit;

Exit:
    httpAddHeaderString(conn, "Content-Type", "application/json");
    mprWriteJson(jsonResp, "statusString", statusString.c_str(), MPR_JSON_STRING);
    mprWriteJson(jsonResp, "statusCode", sfmt("%d",statusCode), MPR_JSON_NUMBER);

    if (statusCode == 0) {
        mprWriteJson(jsonResp, "chunkIndex", sfmt("%d", strtol(chunkIndexStr ? chunkIndexStr : "-1",NULL,10)), MPR_JSON_NUMBER);
        mprWriteJson(jsonResp, "receivedSize", sfmt("%d", receivedSize), MPR_JSON_NUMBER);
    }

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
    #endif 

}
//  wbsrv 
void UpgradeFinalize(HttpConn *conn)
{
    return;
    #if 0
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    std::string statusString = "OK";
    int statusCode = 0;

    httpSetStatus(conn, 200);

    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    httpAddHeaderString(conn, "Content-Type", "application/json");

    SystemDropCaches();
    g_upgrade.StartUpdate = 1;
    if(g_upgrade.upgradeFile)
    {
        fclose(g_upgrade.upgradeFile);
    }
    g_upgrade.upgradeFile = NULL;

    sync();
	FILE *pfd = fopen(IPC_APP_UPGRADE_FILE, "r");
	if(NULL == pfd)
	{
		CGI_PRINT("download upgrade file failure!!!\n");
        mprWriteJson(jsonResp, "statusString", "The firmware failed to open", MPR_JSON_STRING);
        mprWriteJson(jsonResp, "statusCode", "3001", MPR_JSON_NUMBER);
        CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
        httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
        httpFinalize(conn);
        sleep(2);
		g_Challenger.Reboot();
		return;
	}


    char result[64];
    memset(result, 0, sizeof(result));
    MD5Final((unsigned char*)result, &g_upgrade.Md5Ctx);

    char result_hex[64] = {0};
    for(int i=0;i<=16;i++)
    {
        int val = result[i] >> 4;
        if(val < 0xa )
        {
            result_hex[i*2] = 48+val;
        }
        else 
        {
            result_hex[i*2] = 97 + val -0x0a;
        }
        val = result[i] & 0x0f;
        if(val < 0xa )
        {
            result_hex[i*2+1] = 48+val;
        }
        else 
        {
            result_hex[i*2+1] = 97 + val -0x0a;
        }
    }

    int ret_very = verify_sign((unsigned char*)result_hex,32,(unsigned char*)g_upgrade.pakHead.signVery,256);
    if(ret_very!= 0)
    {
        CGI_PRINT("veriy pak failed.\n");

        mprWriteJson(jsonResp, "statusString", "Firmware verification failed", MPR_JSON_STRING);
        mprWriteJson(jsonResp, "statusCode", "3002", MPR_JSON_NUMBER);
        CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
        httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
        httpFinalize(conn);
        if(access(IPC_APP_UPGRADE_FILE, F_OK) == 0)
        {
            unlink(IPC_APP_UPGRADE_FILE);
        }
        sleep(2);
        g_Challenger.Reboot();
        return;
    }
	
	fseek(pfd, 0, SEEK_END);
	static long local_file_size = ftell(pfd); //
	fseek(pfd, 0, SEEK_SET);
	fclose(pfd);

    mprWriteJson(jsonResp, "statusString", "OK", MPR_JSON_STRING);
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);

    // 
    pthread_t pid = 0;
    // pthread_create(&pid, NULL, WriteFwThread, &local_file_size);
    #endif
}

//  wbsrv 
void UpgradeCancel(HttpConn *conn)
{
    return;
    #if 0
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
    }

    cchar *readJson = mprReadJson(mJson, "reboot");
    if(readJson)
    {
        MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
        httpAddHeaderString(conn, "Content-Type", "application/json");
        mprWriteJson(jsonResp, "statusString", "OK", MPR_JSON_STRING);
        CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
        httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
        httpFinalize(conn);

        pthread_t pid = 0;
        static int needReboot = 1;
        pthread_create(&pid, NULL, CGIRebootThread, &needReboot);
    }
    #endif

}

void RecordConfig(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    char *URL = conn->rx->uri;
    int channel = getChannel(URL);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        //CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, SetRecordConfig, channel);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    CConfigRecord *pCfgRecord = new CConfigRecord();
    CConfigRECWorksheet *pCfgWorksheet = new CConfigRECWorksheet();
    pCfgRecord->update();
    pCfgWorksheet->update();
    CONFIG_RECORD &cfgReocrd = pCfgRecord->getConfig(channel);
    CONFIG_WORKSHEET &cfgWorksheet = pCfgWorksheet->getConfig(channel);
    MprJson *jsonRecordConfig = mprCreateJson(MPR_JSON_OBJ);
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    MprJson *jsonMask = mprCreateJson(MPR_JSON_ARRAY);

    CConfigRECState *configRecState = new CConfigRECState();
    configRecState->update();
    CONFIG_RECSTATE &cfgRecStat = configRecState->getConfig(0);

    for (int i = 0; i < N_WEEKS; i++) //0:normal, 1:motion, 2:alarm
    {
        MprJson *jsonItem = mprCreateJson(MPR_JSON_ARRAY);
        for (int j = 0; j < N_TSECT; j++)
        {
            int MaskTmp = 0;
            if (cfgWorksheet.tsSchedule[i][j].enable & 0x1) //normal
                MaskTmp |= 0x1;
            if (cfgRecStat.recstate[i][j] & BITMSK(0)) //motion
                MaskTmp |= 0x2;
            if (cfgRecStat.recstate[i][j] & BITMSK(1)) //alarm
                MaskTmp |= 0x4;
            mprWriteJsonObj(jsonItem, "$", mprCreateJsonValue(sfmt("0x%.8x", MaskTmp), MPR_JSON_STRING));
        }
        mprWriteJsonObj(jsonMask, "$", jsonItem);
    }

    mprWriteJsonObj(jsonResp, "Mask", jsonMask);
    mprWriteJson(jsonResp, "PacketLength", sfmt("%d", cfgReocrd.iPacketLength), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "PreRecord", sfmt("%d", cfgReocrd.iPreRecord), MPR_JSON_NUMBER);

    std::string recModeStr;
    uint64 recmask = g_Record.LoadRecordControl();
    if (((recmask >> (2 * channel)) & 0x3) == AUTOMATIC_REC)
    {
#ifdef HIFOCUS
        /* ManualRecord ↔ AUTOMATIC_REC+ */
        recModeStr = "ManualRecord";
#else
        recModeStr = "ConfigRecord";
#endif
    }
#ifdef HIFOCUS
    else if (((recmask >> (2 * channel)) & 0x3) == EVENT_REC)
    {
        /* ConfigRecord ↔ EVENT_REC/ */
        recModeStr = "ConfigRecord";
    }
#endif
    else if (((recmask >> (2 * channel)) & 0x3) == MANUAL_REC)
    {
        recModeStr = "ManualRecord";
    }
    else if (((recmask >> (2 * channel)) & 0x3) == CLOSED_REC)
    {
        recModeStr = "ClosedRecord";
    }

    mprWriteJson(jsonResp, "RecordMode", sfmt("%s", recModeStr.c_str()), MPR_JSON_STRING);
    mprWriteJson(jsonResp, "Redundancy", BOOL2cchar(cfgReocrd.bRedundancy), MPR_JSON_FALSE);
#ifdef HIFOCUS	
	CConfigMotionDetect *pMotion = new CConfigMotionDetect();
	pMotion->update();
	CONFIG_MOTIONDETECT &cfgMotion = pMotion->getConfig();
	int RecordLatch = cfgMotion.hEvent.iRecordLatch;
    mprWriteJson(jsonResp, "RecordLatch", sfmt("%d", cfgMotion.hEvent.iRecordLatch), MPR_JSON_NUMBER);
	delete pMotion;
#endif	
    MprJson *jsonTimeSection = mprCreateJson(MPR_JSON_ARRAY);
    char buf[50];
    for (int i = 0; i < N_WEEKS; i++)
    {
        MprJson *jsonItem = mprCreateJson(MPR_JSON_ARRAY);
        for (int j = 0; j < N_TSECT; j++)
        {
            memset(buf, 0, sizeof(buf));
            cfgWorksheet.tsSchedule[i][j].enable |= cfgRecStat.recstate[i][j] & BITMSK(0);
            cfgWorksheet.tsSchedule[i][j].enable |= cfgRecStat.recstate[i][j] & BITMSK(1);
            cfgWorksheet.tsSchedule[i][j].enable = (cfgWorksheet.tsSchedule[i][j].enable == 0) ? 0 : 1;
            mprWriteJsonObj(jsonItem, "$", mprCreateJsonValue(ChangeTimeSection(buf, sizeof(buf),cfgWorksheet.tsSchedule[i][j]), MPR_JSON_STRING));
        }
        mprWriteJsonObj(jsonTimeSection, "$", jsonItem);
    }
    mprWriteJsonObj(jsonResp, "TimeSection", jsonTimeSection);

    mprWriteJsonObj(jsonRecordConfig, "RecordConfig", jsonResp);
    #ifdef _FUN_RECORD_MULTISTREAM
    CConfigRecordMultiStream pCfgMultiStream;
    pCfgMultiStream.update();
    CONFIG_RECORD_MULTI_STREAM &cfgMultiStream = pCfgMultiStream.getConfig(channel);
    if (cfgMultiStream.streammain & BITMSK(channel))
    {
        mprWriteJson(jsonRecordConfig, "Stream", "0", MPR_JSON_NUMBER);
    }
    else
    {
        mprWriteJson(jsonRecordConfig, "Stream", "1", MPR_JSON_NUMBER);
    }
    #endif
    //CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonRecordConfig, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonRecordConfig, MPR_JSON_QUOTES));
    delete pCfgWorksheet;
    delete pCfgRecord;
    delete configRecState;
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void SnapshotConfig(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    char *URL = conn->rx->uri;
    int channel = getChannel(URL);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        // CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, SetSnapConfig, channel);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");

    CConfigSnap *pCfgSnap = new CConfigSnap();
    CConfigSnapWorksheet *pCfgWorksheet = new CConfigSnapWorksheet();
    pCfgSnap->update();
    pCfgWorksheet->update();
    CONFIG_SNAP &cfgSnap = pCfgSnap->getConfig(channel);
    CONFIG_WORKSHEET &cfgWorksheet = pCfgWorksheet->getConfig(channel);

    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    MprJson *jsonMask = mprCreateJson(MPR_JSON_ARRAY);

    for (int i = 0; i < N_WEEKS; i++) //0:normal, 1:motion, 2:alarm
    {
        MprJson *jsonItem = mprCreateJson(MPR_JSON_ARRAY);
        for (int j = 0; j < N_TSECT; j++)
        {
            int MaskTmp = 0;
            if (cfgWorksheet.tsSchedule[i][j].enable & BITMSK(0)) //normal
                MaskTmp |= 0x1;
            if (cfgWorksheet.tsSchedule[i][j].enable & BITMSK(1)) //motion
                MaskTmp |= 0x2;
            if (cfgWorksheet.tsSchedule[i][j].enable & BITMSK(2)) //alarm
                MaskTmp |= 0x4;
            mprWriteJsonObj(jsonItem, "$", mprCreateJsonValue(sfmt("0x%.8x", MaskTmp), MPR_JSON_STRING));
        }
        mprWriteJsonObj(jsonMask, "$", jsonItem);
    }
    mprWriteJsonObj(jsonResp, "Mask", jsonMask);

    mprWriteJson(jsonResp, "Enable", BOOL2cchar(cfgSnap.Enable), MPR_JSON_FALSE);
    mprWriteJson(jsonResp, "SnapQuality", sfmt("%d", cfgSnap.SnapQuality), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "PeriodInterval", sfmt("%d", cfgSnap.SnapInterval / 1000), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "SnapCount", sfmt("%d",cfgSnap.SnapCount), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "SnapMaxSize", "150", MPR_JSON_NUMBER);	
	mprWriteJson(jsonResp, "SnapTimerMode", sfmt("%d",cfgSnap.SnapTimerMode), MPR_JSON_NUMBER);	
	mprWriteJson(jsonResp, "TimingInterval", sfmt("%d",cfgSnap.TimingInterval), MPR_JSON_NUMBER);	
	
    MprJson *jsonTimeSection = mprCreateJson(MPR_JSON_ARRAY);
    char buf[50];
    for (int i = 0; i < N_WEEKS; i++)
    {
        MprJson *jsonItem = mprCreateJson(MPR_JSON_ARRAY);
        for (int j = 0; j < N_TSECT; j++)
        {
            memset(buf, 0, sizeof(buf));
            cfgWorksheet.tsSchedule[i][j].enable = (cfgWorksheet.tsSchedule[i][j].enable == 0) ? 0 : 1;
            mprWriteJsonObj(jsonItem, "$", mprCreateJsonValue(ChangeTimeSection(buf, sizeof(buf),cfgWorksheet.tsSchedule[i][j]), MPR_JSON_STRING));
        }
        mprWriteJsonObj(jsonTimeSection, "$", jsonItem);
    }
    mprWriteJsonObj(jsonResp, "TimeSection", jsonTimeSection);

    CConfigSnapTiming *pCfgTiming = new CConfigSnapTiming();
    pCfgTiming->update();
    CONFIG_SNAP_TIMING &cfgTiming = pCfgTiming->getConfig();
	mprWriteJson(jsonResp, "TimingSupport", sfmt("%d",SNAP_TIMING_MAX), MPR_JSON_NUMBER);	
    MprJson *jsonTimingSection = mprCreateJson(MPR_JSON_ARRAY);
    for (int i = 0; i < cfgTiming.TimingList; i++)
    {
		memset(buf, 0, sizeof(buf));
		snprintf(buf,sizeof(buf)-1,"%02d:%02d:%02d",cfgTiming.timing[i].hour,cfgTiming.timing[i].minute,cfgTiming.timing[i].second);
		mprWriteJsonObj(jsonTimingSection, "$", mprCreateJsonValue(buf, MPR_JSON_STRING));
	}
    mprWriteJsonObj(jsonResp, "TimingSection", jsonTimingSection);

    CConfigEncode pCfgEncode;
	pCfgEncode.update();
    CONFIG_ENCODE &ConfigEncode = pCfgEncode.getConfig();
    mprWriteJson(jsonResp, "SnapResolution", LoadMap(ConfigEncode.dstExtraFmt[0].vfFormat.iResolution, emVideoResolution), MPR_JSON_STRING);
	int ResolutionMask = 1<<ConfigEncode.dstExtraFmt[0].vfFormat.iResolution;
    mprWriteJson(jsonResp, "ResolutionMask", sfmt("%d",ResolutionMask), MPR_JSON_NUMBER);

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
	delete pCfgTiming;
    delete pCfgSnap;
    delete pCfgWorksheet;
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}
void Storageinfo(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        printf("[%s:%s:%d:time(%ld)]checkSessionIdValid failed! socket:%d\n",
               strrchr("/" __FILE__, '/') + 1, __func__, __LINE__, time(NULL),(conn && conn->sock)?(conn->sock->fd):(-1111));

        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");

    if (getStorageStatus() == HDD_FORMAT || getStorageStatus() == HDD_PARTITION)
    {
        httpWrite(conn->writeq, "null");
        return httpFinalize(conn);
    }

    MprJson *jsonResp = mprCreateJson(MPR_JSON_ARRAY);

    IDE_INFO64 ideinfor64; //
    g_DriverManager.GetIdeInfo(&ideinfor64);
    for (int iIndex = 0; iIndex < ideinfor64.ide_num; iIndex++)
    {
        DRIVER_INFO drivinfor;

        uint uidriver_type = 0;
        for (int i = 0; i < MAX_PARTITIONS; i++)
        {
            MprJson *jsonOBJ = mprCreateJson(MPR_JSON_OBJ);
            int ret = g_DriverManager.GetDriverInfo(iIndex, i, &drivinfor);
            if (0 == i)
            {
                mprWriteJson(jsonOBJ, "Current", BOOL2cchar(drivinfor.is_current), MPR_JSON_FALSE);
				#ifdef _FUN_SD_RECORD
				//,WEB
				ret = 1;
				#endif
            }

            if (ret)
            {
                g_DriverManager.GetDriverType(iIndex, i, &uidriver_type);

                if (3 == uidriver_type)
                {
                    mprWriteJson(jsonOBJ, "StorageTpye", "Redundance", MPR_JSON_STRING); // 
                }
                else if (4 == uidriver_type) //
                {
                    mprWriteJson(jsonOBJ, "StorageTpye", "ReadWrite", MPR_JSON_STRING);
                }
                else if (1 == uidriver_type)
                {
                    mprWriteJson(jsonOBJ, "StorageTpye", "ReadOnly", MPR_JSON_STRING);
                }
                else if (0 == uidriver_type)
                {
                    mprWriteJson(jsonOBJ, "StorageTpye", "ReadWrite", MPR_JSON_STRING);
                }
                else
                {
                    mprWriteJson(jsonOBJ, "StorageTpye", "ReadWrite", MPR_JSON_STRING);
                }

                mprWriteJson(jsonOBJ, "Storage", sfmt("%d-%d", iIndex + 1, i + 1), MPR_JSON_STRING);

                //if(drivinfor.total_space > (50 * BITMSK(10)))
                //{
                //	mprWriteJson(jsonOBJ, "StorageSize", sfmt("%dGB",drivinfor.total_space/BITMSK(10)), MPR_JSON_STRING);
                //}
                //else
                {
                    mprWriteJson(jsonOBJ, "StorageSize", sfmt("%dMB", drivinfor.total_space), MPR_JSON_STRING);
                }

                //if(drivinfor.remain_space > (50 * BITMSK(10)))
                //{
                //	mprWriteJson(jsonOBJ, "StorageRemain", sfmt("%dGB",drivinfor.remain_space/BITMSK(10)), MPR_JSON_STRING);
                //}
                //else
                {
                    mprWriteJson(jsonOBJ, "StorageRemain", sfmt("%dMB", drivinfor.remain_space), MPR_JSON_STRING);
                }

                char sdFsName[16] = {0};
                if (0 == i && g_DriverManager.GetSdNeedFormat(sdFsName, sizeof(sdFsName)))
                {
                    /* [B208] card present but file system not supported (NTFS/exFAT/blank): tell the page to ask for format */
                    mprWriteJson(jsonOBJ, "StorageState", "NeedFormat", MPR_JSON_STRING);
                    mprWriteJson(jsonOBJ, "StorageFsType", sdFsName, MPR_JSON_STRING);
                    mprWriteJson(jsonOBJ, "StorageTip", sfmt("SD card file system (%s) is not supported, please format the card.", sdFsName), MPR_JSON_STRING);
                }
                else if (drivinfor.error_flag)
                {
                    mprWriteJson(jsonOBJ, "StorageState", "StateErr", MPR_JSON_STRING);
                }
                else
                {
                    mprWriteJson(jsonOBJ, "StorageState", "StateOK", MPR_JSON_STRING);
                }
                #if 0
                DRIVER_SECTION	driver_section;
                g_DriverManager.GetDriverSection(iIndex,i,drivinfor.index, &driver_section);
                mprWriteJson(jsonOBJ, "TimeSection", sfmt("startTime:    %d- %d- %d  %d: %d: %d - endTime:   %d- %d- %d  %d: %d: %d",
                                                          driver_section.start_time.year,driver_section.start_time.month,driver_section.start_time.day,
                                                          driver_section.start_time.hour,driver_section.start_time.minute,driver_section.start_time.second,
                                                          driver_section.end_time.year,driver_section.end_time.month,driver_section.end_time.day,
                                                          driver_section.end_time.hour,driver_section.end_time.minute,driver_section.end_time.second), MPR_JSON_STRING);
                #endif
            }
            else
            {
                break;
            }
            mprWriteJsonObj(jsonResp, "$", jsonOBJ);
        }
    }
    if (0 == ideinfor64.ide_num) httpWrite(conn->writeq, "null");
    else httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}
void Storageopt(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        printf("[%s:%s:%d:time(%ld)]\n",
               strrchr("/" __FILE__, '/') + 1, __func__, __LINE__, time(NULL));

        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, SetStorageopt);
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");

    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}
void Formatstate(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        printf("[%s:%s:%d:time(%ld)]checkSessionIdValid failed\n",
               strrchr("/" __FILE__, '/') + 1, __func__, __LINE__, time(NULL));
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    /*
        Storageopt()WEB
    */
    static int hddProgress = 0;
    if (getStorageStatus() == HDD_FORMAT)
    {
        hddProgress += 25;
        if (hddProgress >= 100) hddProgress = 99;
        mprWriteJson(jsonResp, "Action", "Clear", MPR_JSON_STRING);
        mprWriteJson(jsonResp, "State", sfmt("%d", hddProgress), MPR_JSON_NUMBER);
        mprWriteJson(jsonResp, "statusString", "OK", MPR_JSON_STRING);
    }
    else if (getStorageStatus() == HDD_FORMAT_COMPLETE)
    {
        hddProgress = 0;
        mprWriteJson(jsonResp, "Action", "Clear", MPR_JSON_STRING);
        mprWriteJson(jsonResp, "State", "100", MPR_JSON_NUMBER);
        mprWriteJson(jsonResp, "statusString", "OK", MPR_JSON_STRING);
    }
    else if (getStorageStatus() == HDD_PARTITION)
    {
        hddProgress += 5;
        if (hddProgress >= 100) hddProgress = 99;
        mprWriteJson(jsonResp, "Action", "Partition", MPR_JSON_STRING);
        mprWriteJson(jsonResp, "State", sfmt("%d", hddProgress), MPR_JSON_NUMBER);
        mprWriteJson(jsonResp, "statusString", "OK", MPR_JSON_STRING);
    }
    else if (getStorageStatus() == HDD_PARTITION_COMPLETE)
    {
        hddProgress = 0;
        mprWriteJson(jsonResp, "Action", "Partition", MPR_JSON_STRING);
        mprWriteJson(jsonResp, "State", "100", MPR_JSON_NUMBER);
        mprWriteJson(jsonResp, "statusString", "OK And Reboot", MPR_JSON_STRING);
    }
    else
    {
        mprWriteJson(jsonResp, "Action", "Clear", MPR_JSON_STRING); //"Clear", "Partition"
        mprWriteJson(jsonResp, "State", "0", MPR_JSON_NUMBER); //, 100-complete
        mprWriteJson(jsonResp, "statusString", "OK", MPR_JSON_STRING); //OK, OK And Reboot
    }
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));

    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
    printf("[%s:%s:%d:time(%ld)]getStorageStatus:%d,hddProgress:%d\n",
           strrchr("/" __FILE__, '/') + 1, __func__, __LINE__, time(NULL), getStorageStatus(), hddProgress);

    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void Diskfull(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    CGI_PRINT("mJson->length=%d\n", mJson->length);
    if (mJson->length > 0)
    {
        CConfigGeneral *pCfgGeneral = new CConfigGeneral();
        pCfgGeneral->update();
        CONFIG_GENERAL &cfgGeneral = pCfgGeneral->getConfig();
        cfgGeneral.iOverWrite = SaveMap((char *)mprReadJson(mJson, "OverWrite"), em_overwrite);
        pCfgGeneral->commit();
        delete pCfgGeneral;
        MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
        mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
        mprWriteJson(jsonResp, "statusCode", "1", MPR_JSON_NUMBER);
        mprWriteJson(jsonResp, "statusString", "OK", MPR_JSON_STRING);
        httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
        httpFinalize(conn);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    CConfigGeneral *pCfgGeneral = new CConfigGeneral();
    pCfgGeneral->update();
    CONFIG_GENERAL &cfgGeneral = pCfgGeneral->getConfig();

    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "OverWrite",  LoadMap(cfgGeneral.iOverWrite, em_overwrite), MPR_JSON_STRING);

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
    delete pCfgGeneral;
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void AutoDelFile(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_QUOTES));
        CConfigAutoMaintain *pCfgAutoMain = new CConfigAutoMaintain();
        pCfgAutoMain->update();
        CONFIG_AUTOMAINTAIN &cfgAutomain = pCfgAutoMain->getConfig();
        cfgAutomain.iAutoDeleteFilesDays = stoi(mprReadJson(mJson, "AutoDeleteFilesDays"));
        pCfgAutoMain->commit();
        delete pCfgAutoMain;
        MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
        mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
        mprWriteJson(jsonResp, "statusCode", "1", MPR_JSON_NUMBER);
        mprWriteJson(jsonResp, "statusString", "OK", MPR_JSON_STRING);
        httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
        httpFinalize(conn);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    CConfigAutoMaintain *pCfgAutoMain = new CConfigAutoMaintain();
    pCfgAutoMain->update();
    CONFIG_AUTOMAINTAIN &cfgAutomain = pCfgAutoMain->getConfig();
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "AutoDeleteFilesDays", sfmt("%d", cfgAutomain.iAutoDeleteFilesDays), MPR_JSON_NUMBER);
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    delete pCfgAutoMain;
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void LogList(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length < 0)
    {
        httpSetStatus(conn, 401);
        httpFinalize(conn);
        return;
    }
    CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
    Loginfo loginfo;
    char *startime = (char *)mprReadJson(mJson, "StartTime");
    char *endtime = (char *)mprReadJson(mJson, "EndTime");
    
    struct tm tm_s = {0};
    struct tm tm_e = {0};
    
    strptime(startime, "%Y-%m-%d %H:%M:%S", &tm_s);
    strptime(endtime, "%Y-%m-%d %H:%M:%S", &tm_e);

    // utc 
    time_t ts_s = timegm(&tm_s);
    time_t ts_e = timegm(&tm_e);

    struct tm local_s, local_e;
    localtime_r(&ts_s, &local_s);
    localtime_r(&ts_e, &local_e);

    char time_s[20];
    char time_e[20];
    strftime(time_s, sizeof(time_s), "%Y-%m-%d %H:%M:%S", &local_s);
    strftime(time_e, sizeof(time_e), "%Y-%m-%d %H:%M:%S", &local_e);
    printf("startime='%s', endtime='%s'\n", time_s, time_e);

    loginfo.pos = stoi(mprReadJson(mJson, "pos"));
    loginfo.type = stoi(mprReadJson(mJson, "Type"));
    loginfo.direct = stoi(mprReadJson(mJson, "Direct"));
    sscanf(time_s,
           "%04d-%02d-%02d %02d:%02d:%02d",
           &loginfo.startTime.year,
           &loginfo.startTime.month,
           &loginfo.startTime.day,
           &loginfo.startTime.hour,
           &loginfo.startTime.minute,
           &loginfo.startTime.second
          );

    sscanf(time_e,
           "%04d-%02d-%02d %02d:%02d:%02d",
           &loginfo.endTime.year,
           &loginfo.endTime.month,
           &loginfo.endTime.day,
           &loginfo.endTime.hour,
           &loginfo.endTime.minute,
           &loginfo.endTime.second
          );
    getloginfo(conn, loginfo);
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}
void DelLogList(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }
    SetHandler(conn, DelLog);
}
void Restore(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    SetHandler(conn, Restore, 0);

    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

// 
void OneClickRestore(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length <= 0)
    {
        // return;
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));  
    }  


    char *cookieStr = (conn->rx->cookie);

    char realsessionId[64];
    memset(realsessionId, 0, sizeof(realsessionId));

    char *ptr = NULL;

    if (cookieStr) ptr = strstr(cookieStr, "webSessionID=");

    if (ptr) strlcpy(realsessionId, ptr + strnlen("webSessionID=",16), 16);

    bool bNeedRestore = false;
    CConfigTable cfgUserAll;
    g_userManager.getUserAll(cfgUserAll);
    for (unsigned int i = 0; i < CgiLoginVec.size(); i++)
    {
        if (!strcmp(realsessionId, CgiLoginVec[i].realSessionID))
        {
            for (unsigned int userIndex = 0; userIndex < cfgUserAll.size(); userIndex++)
            {
                if (!strcmp(CgiLoginVec[i].userName, cfgUserAll[userIndex]["Name"].asCString()))
                {
                    for (unsigned int j = 0; j < cfgUserAll[userIndex]["AuthorityList"].size(); j++)
                    {
                        if (!strcmp("SysUpgrade", cfgUserAll[userIndex]["AuthorityList"][j].asCString()))
                        {
                            bNeedRestore = true;
                            tracef("Restore! The requested user is <%s>. \n", CgiLoginVec[i].userName);
                        }
                    }
                }
            }
        }
    }
    std::string statusStr;
    if (bNeedRestore)
    {
        tracef("Device Restore...........");
        g_Config.SetDefaultConfig(DEFAULT_CFG_ALL);
        g_userManager.setDefault();
        //  ONVIF
        #ifdef ONVIFNEW
        g_onvif_server_init.OnvifSreverSyncPasswordFromWeb();
        #endif
        //sleep(10);
        g_Challenger.Reboot(2, SHUT_ONFIF);
        statusStr = "OK And Restore";
    }
    else
    {
        statusStr = "NoAuthority";
    }

    httpAddHeaderString(conn, "Content-Type", "application/json");
	MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
	mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
	mprWriteJson(jsonResp, "statusCode", "1", MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "statusString", sfmt("%s", statusStr.c_str()), MPR_JSON_STRING);
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
	httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);

    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

static bool parseRecordFilelistTimes(MprJson *mJson, Filelistinfo *filelist)
{
    cchar *beginStr = mprReadJson(mJson, "BeginTime");
    cchar *endStr = mprReadJson(mJson, "EndTime");

    if (beginStr == NULL || endStr == NULL)
    {
        return false;
    }
    if (!CGI_ParseDateTime(beginStr, &filelist->beginTime))
    {
        return false;
    }
    if (!CGI_ParseDateTime(endStr, &filelist->endTime))
    {
        return false;
    }
    return CGI_IsTimeRangeValid(&filelist->beginTime, &filelist->endTime);
}

void Recordfilelist(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson == NULL || mJson->length <= 0)
    {
        httpWrite(conn->writeq, "null");
        httpFinalize(conn);
        return;
    }
    CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
    httpAddHeaderString(conn, "Content-Type", "application/json");
    Filelistinfo filelist;
    memset(&filelist, 0, sizeof(filelist));
    cchar *readJson = mprReadJson(mJson, "Channel");
    filelist.Channel = readJson ? stoi(readJson) : 0;
    readJson = mprReadJson(mJson, "Type");
    if (readJson)
    {
        strlcpy(filelist.type, readJson, 10);
    }
    readJson = mprReadJson(mJson, "Event");
    if (readJson)
    {
        strlcpy(filelist.event, readJson, 20);
    }
    readJson = mprReadJson(mJson, "DriverTypeMask");
    filelist.driverTypeMask = readJson ? stoi(readJson) : 0;
    if (!parseRecordFilelistTimes(mJson, &filelist))
    {
        httpSetStatus(conn, 400);
        httpWrite(conn->writeq, "null");
        httpFinalize(conn);
        return;
    }
    QueryLocalFilesCfg(conn, filelist);
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}


void RecordScheduleList(HttpConn *conn)
{
/*
{
  "Channel": 0,
  "BeginTime": "2025-10-20 00:00:00",
  "EndTime": "2025-10-20 23:59:59"
}
*/

    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length <= 0)
    {
        return;
    }
    CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
    httpAddHeaderString(conn, "Content-Type", "application/json");
    Filelistinfo filelist;
    memset(&filelist, 0, sizeof(filelist));
    filelist.Channel = stoi(mprReadJson(mJson, "Channel"));
    if (!parseRecordFilelistTimes(mJson, &filelist))
    {
        httpSetStatus(conn, 400);
        httpWrite(conn->writeq, "null");
        httpFinalize(conn);
        return;
    }
    QueryLocalFilesScheduleInfoV2(conn, filelist);
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}


void DefaultCfg(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, SetDefaultCfg);
        if (!strcmp(conn->rx->method, "PUT")) return;

    }
    httpFinalize(conn);

}

void Rs485Config(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        SetHandler(conn, SetCommConfig);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");

    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    MprJson *jsonAttribute = mprCreateJson(MPR_JSON_ARRAY);
    mprWriteJsonObj(jsonAttribute, "$", mprCreateJsonValue(sfmt("%d", 9600), MPR_JSON_NUMBER));
    mprWriteJsonObj(jsonAttribute, "$", mprCreateJsonValue("NONE", MPR_JSON_STRING));
    mprWriteJsonObj(jsonAttribute, "$", mprCreateJsonValue(sfmt("%d", 8), MPR_JSON_NUMBER));
    mprWriteJsonObj(jsonAttribute, "$", mprCreateJsonValue(sfmt("%d", 1), MPR_JSON_NUMBER));
    mprWriteJsonObj(jsonResp, "Attribute", jsonAttribute);
    mprWriteJson(jsonResp, "DeviceNo", sfmt("%d", 1), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "NumberInMatrixs", sfmt("%d", 0), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "PortNo", sfmt("%d", 1), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "ProtocolName", "NONE", MPR_JSON_STRING);

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif

}

void PtzConfig(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        SetHandler(conn, SetCommConfig);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");

    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    MprJson *jsonAttribute = mprCreateJson(MPR_JSON_ARRAY);
    mprWriteJsonObj(jsonAttribute, "$", mprCreateJsonValue(sfmt("%d", 9600), MPR_JSON_NUMBER));
    mprWriteJsonObj(jsonAttribute, "$", mprCreateJsonValue("NONE", MPR_JSON_STRING));
    mprWriteJsonObj(jsonAttribute, "$", mprCreateJsonValue(sfmt("%d", 8), MPR_JSON_NUMBER));
    mprWriteJsonObj(jsonAttribute, "$", mprCreateJsonValue(sfmt("%d", 1), MPR_JSON_NUMBER));
    mprWriteJsonObj(jsonResp, "Attribute", jsonAttribute);
    mprWriteJson(jsonResp, "DeviceNo", sfmt("%d", 1), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "NumberInMatrixs", sfmt("%d", 0), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "PortNo", sfmt("%d", 1), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "ProtocolName", "NONE", MPR_JSON_STRING);

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif

}

void AFAbility(HttpConn *conn)
{
    if (!checkSessionIdValid(conn)) {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0) {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
    }

    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);

    mprWriteJson(jsonResp, "ZoomMax", itos(PtzGetZoomValueMax()), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "ZoomMin", itos(PtzGetZoomValueMin()), MPR_JSON_NUMBER);

    mprWriteJson(jsonResp, "FocusMax", "0", MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "FocusMin", "0", MPR_JSON_NUMBER);

    mprWriteJson(jsonResp, "PresetMax", "8", MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "PresetMin", "1", MPR_JSON_NUMBER);

	int support_af = get_support_AF_control();
	int support_af_type = get_support_AF_type();
	if(support_af && support_af_type == 1){
		mprWriteJson(jsonResp, "SpeedMax", "7", MPR_JSON_NUMBER);
		mprWriteJson(jsonResp, "SpeedMin", "1", MPR_JSON_NUMBER);
	}else if(support_af && support_af_type == 2){
		mprWriteJson(jsonResp, "SpeedMax", "10", MPR_JSON_NUMBER);
		mprWriteJson(jsonResp, "SpeedMin", "1", MPR_JSON_NUMBER);
	}

    mprWriteJson(jsonResp, "IrisLargeMax", "0", MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "IrisLargeMin", "0", MPR_JSON_NUMBER);
    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));

    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);

    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void AFControl(HttpConn *conn)
{
    if (!checkSessionIdValid(conn)) {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if(mJson->length > 0) {
        SetHandler(conn, SetAfControl);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }

    char zoom_value[16] = {0};
    snprintf(zoom_value, sizeof(zoom_value), "%.6lf", motor_get_zoom_ratio());
    
    httpAddHeaderString(conn, "Content-Type", "application/json");
    MprJson *jsonResp = mprCreateJson(MPR_JSON_ARRAY);
    MprJson *jsonObj = mprCreateJson(MPR_JSON_OBJ);

    mprWriteJson(jsonObj, "Action", "0", MPR_JSON_NUMBER);
    mprWriteJson(jsonObj, "Command", "GetPos", MPR_JSON_STRING);
    mprWriteJson(jsonObj, "VarFocus", "0", MPR_JSON_NUMBER);
    mprWriteJson(jsonObj, "VarParam", "1", MPR_JSON_NUMBER);
    mprWriteJson(jsonObj, "VarZoom", zoom_value, MPR_JSON_STRING);
    mprWriteJsonObj(jsonResp, "$", jsonObj);

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
    
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void PTZControl(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        #if 0
        SetHandler(conn, SetPTZControl);
        #else
        SetHandler(conn, SetPTZControl_v2);
        #endif
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");

    MprJson* jsonResp = mprCreateJson(MPR_JSON_ARRAY);
    MprJson *jsonObj = NULL;
    MprJson* jsonParameter = NULL;
    MprJson* JsonAUX = NULL;

#if defined(EDMPCLOUD)
    CConfigJiuanYsCfg YsConfig;
    YsConfig.update();
    CONFIG_JIUANYS_CONF& ysCfg = YsConfig.getConfig();
    
    jsonObj = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonObj, "Command", "GetSpeed", MPR_JSON_STRING);
    jsonParameter = mprCreateJson(MPR_JSON_OBJ);
    JsonAUX = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(JsonAUX, "Number", sfmt("%d", ysCfg.ptzSpeed), MPR_JSON_STRING);
    mprWriteJson(JsonAUX, "Status", "0", MPR_JSON_STRING);
    mprWriteJsonObj(jsonParameter, "AUX", JsonAUX);
    mprWriteJsonObj(jsonObj, "Parameter", jsonParameter);
    mprWriteJsonObj(jsonResp, "$", jsonObj);

#ifdef AUTOFOUCS_ENABLE
	int zoom_ratio = motor_get_zoom_ratio();
	jsonObj = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonObj, "Command", "GetZoomRatio", MPR_JSON_STRING);
    jsonParameter = mprCreateJson(MPR_JSON_OBJ);
    JsonAUX = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(JsonAUX, "Number", sfmt("%d", zoom_ratio), MPR_JSON_STRING);
    mprWriteJson(JsonAUX, "Status", "0", MPR_JSON_STRING);
    mprWriteJsonObj(jsonParameter, "AUX", JsonAUX);
    mprWriteJsonObj(jsonObj, "Parameter", jsonParameter);
    mprWriteJsonObj(jsonResp, "$", jsonObj);
#endif	
#endif

#ifdef SUPPORTPTZ
    {
        PresetPoint presetList[10];
        unsigned int tourTime = 5;
        unsigned int presetMax = 8;
        memset(presetList, 0, sizeof(presetList));
        int n = motor_get_preset_info(presetList, (int)(sizeof(presetList) / sizeof(presetList[0])),
                                      &tourTime, &presetMax);
        if (n < 0) {
            n = 0;
            presetMax = 8;
            for (int i = 0; i < 8; i++) {
                presetList[i].PresetId = i + 1;
                presetList[i].IsSet = 0;
                presetList[i].IsGuard = 0;
            }
            n = 8;
        }

        jsonObj = mprCreateJson(MPR_JSON_OBJ);
        mprWriteJson(jsonObj, "Command", "GetPresetPointInfo", MPR_JSON_STRING);
        jsonParameter = mprCreateJson(MPR_JSON_OBJ);
        mprWriteJson(jsonParameter, "TourTime", sfmt("%d", tourTime), MPR_JSON_NUMBER);
        mprWriteJson(jsonParameter, "PresetMax", sfmt("%d", presetMax > 0 ? presetMax : n), MPR_JSON_NUMBER);
        MprJson *jsonPresetList = mprCreateJson(MPR_JSON_ARRAY);
        for (int i = 0; i < n; i++) {
            MprJson *item = mprCreateJson(MPR_JSON_OBJ);
            mprWriteJson(item, "PresetId", sfmt("%d", presetList[i].PresetId), MPR_JSON_STRING);
            /* Web  === "1"/"0"  */
            mprWriteJson(item, "IsSet", presetList[i].IsSet ? "1" : "0", MPR_JSON_STRING);
            mprWriteJson(item, "IsGuard", presetList[i].IsGuard ? "1" : "0", MPR_JSON_STRING);
            mprWriteJsonObj(jsonPresetList, "$", item);
        }
        mprWriteJsonObj(jsonParameter, "PresetList", jsonPresetList);
        mprWriteJsonObj(jsonObj, "Parameter", jsonParameter);
        mprWriteJsonObj(jsonResp, "$", jsonObj);
    }
#endif

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));

    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif

}


void FacereCognition(HttpConn *conn)
{

    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0)
    {
        CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, SetFacereCognition);
        if (!strcmp(conn->rx->method, "PUT")) return;
        return httpFinalize(conn);
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");

    CConfigFaceSnap *pFaceSnap = new CConfigFaceSnap();
    pFaceSnap->update();
    CONFIG_FACE_SNAP &cfgFaceSnap = pFaceSnap->getConfig();
    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);

    mprWriteJson(jsonResp, "isFaceSnap",  sfmt("%d", cfgFaceSnap.isFaceSnap), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "isFaceFram", sfmt("%d", cfgFaceSnap.isFaceFram), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "showTemperature", sfmt("%d", cfgFaceSnap.showTemperature), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "faceGuideFrame", sfmt("%d", cfgFaceSnap.faceGuideFrame), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "snaptype", sfmt("%d", cfgFaceSnap.snaptype), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "isSavePanorama", sfmt("%d", cfgFaceSnap.isSavePanorama), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "minrotationAngle", sfmt("%d", cfgFaceSnap.minrotationAngle), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "maxrotationAngle", sfmt("%d", cfgFaceSnap.maxrotationAngle), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "mininclinedAngle", sfmt("%d", cfgFaceSnap.mininclinedAngle), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "maxinclinedAngle",  sfmt("%d", cfgFaceSnap.maxinclinedAngle), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "minpitchAngle", sfmt("%d", cfgFaceSnap.minpitchAngle), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "maxpitchAngle", sfmt("%d", cfgFaceSnap.maxpitchAngle), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "minsize", sfmt("%d", cfgFaceSnap.minsize), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "outsideCoefficient",  sfmt("%f", cfgFaceSnap.outsideCoefficient), MPR_JSON_NUMBER);
    mprWriteJson(jsonResp, "optimalFrame",  sfmt("%d", cfgFaceSnap.optimalFrame), MPR_JSON_NUMBER);


    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));

    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    delete pFaceSnap;
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void FaceMetaData(HttpConn *conn)
{

    if (!checkSessionIdValid(conn))
    {
        return;
    }

    //WEBnull.
    httpAddHeaderString(conn, "Content-Type", "application/json");
    #ifdef FACE_CAPTURE

    char *cookieStr = (conn->rx->cookie);

    char realsessionId[64];
    memset(realsessionId, 0, sizeof(realsessionId));

    char *ptrCookie = NULL;
    if (cookieStr)
    {
        ptrCookie = strstr(cookieStr, "webSessionID=");
    }
    if (ptrCookie)
    {
        strlcpy(realsessionId, ptrCookie + strnlen("webSessionID=",16), 16);
    }

    if (g_FaceMetaData.isEmpty(realsessionId))
    {
        httpWrite(conn->writeq, "null");
        httpFinalize(conn);
        return;
    }

    CPacket *pPkt = NULL;
    CPacket *pBase64Pkt = NULL;
    uchar *pBuffer = NULL;
    uchar *pBase64Buffer = NULL;

    SYSTEM_TIME stStartTime;
    sFaceMetaData faceData;

    cJSON *jsonResp = cJSON_CreateArray();
    cJSON *jsonOBJ = NULL;
    int off = 0;
    faceData.iChannel = 0;

    uint ret = 0;
    uint base64Len = 0;

    pBase64Pkt = g_PacketManager.GetPacket(256 * 1024);
    bool hasData = false;

    while ((ret = g_FaceMetaData.popBuffer(&pPkt, &faceData, realsessionId)) > 0)
    {
        hasData = true;
        /*
        printf("[FaceMeta] CGI pop type=0x%x len=%d session=%.16s\n",
            (unsigned)faceData.iFaceImgType, faceData.iImgLength, realsessionId);
        */
        base64Len = ret * 3 / 2; //base643
        if (pBase64Pkt && (pBase64Pkt->GetSize() < base64Len))
        {
            printf("pBase64Pkt size:<%d> current length:<%d>,reallocate. \n", pBase64Pkt->GetSize(), base64Len);
            pBase64Pkt->Release();
            pBase64Pkt = NULL;
        }
        if (NULL == pBase64Pkt)
        {
            pBase64Pkt = g_PacketManager.GetPacket(base64Len);
            if (NULL == pBase64Pkt)
            {
                errorf("GetPacket error.\n");
                continue;
            }
            printf("packet size:<%d> length:<%d>. \n", pBase64Pkt->GetSize(), base64Len);
        }

        pBuffer = pPkt->GetBuffer();
        pBase64Buffer = pBase64Pkt->GetBuffer();
        off = ez_base64encode((char *)pBase64Buffer, (const char *)pBuffer, faceData.iImgLength);
        off -= 1;
        *(pBase64Buffer + off) = '\0';

        timedh2sys(&stStartTime, &faceData.iImgTime);

        cJSON_AddItemToArray(jsonResp, jsonOBJ = cJSON_CreateObject());
        cJSON_AddNumberToObject(jsonOBJ, "channel", faceData.iChannel);
        cJSON_AddNumberToObject(jsonOBJ, "faceImageType", faceData.iFaceImgType);
        cJSON_AddNumberToObject(jsonOBJ, "faceImageLength", faceData.iImgLength);
        cJSON_AddStringToObject(jsonOBJ, "faceImageTime", sfmt("%d-%02d-%02d %02d:%02d:%02d",
                                                               stStartTime.year, stStartTime.month, stStartTime.day, stStartTime.hour, stStartTime.minute, stStartTime.second));
        cJSON_AddNumberToObject(jsonOBJ, "temperature", faceData.itemperature);
        cJSON_AddStringToObject(jsonOBJ, "faceImage", sfmt("%s", pBase64Buffer));
        pPkt->Release();
    }
    if (!hasData)
    {
        cJSON_Delete(jsonResp);
        httpWrite(conn->writeq, "null");
    }
    else
    {
        cJson_httpWrite(conn, jsonResp);
    }
    pBase64Pkt->Release();
    #else
    httpWrite(conn->writeq, "null");
    #endif
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void PromptMusic(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }

    httpAddHeaderString(conn, "Content-Type", "application/json");
    #ifdef VOICE_PROMPTS

    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);

    CConfigVoicePrompts *pVoicePrompts = new CConfigVoicePrompts();
    pVoicePrompts->update();
    CONFIG_VOICE_PROMPTS &cfgVoicePrompts = pVoicePrompts->getConfig();

    if (mJson->length > 0)
    {
        //CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));

        uint dataLength = 0;
        CPacket *pBase64Pkt = NULL;
        uchar *pBase64DecBuffer = NULL;

        if ((dataLength = strnlen(mprReadJson(mJson, "welcomeMusic"),1024*24)) > 8)
        {
            if (pBase64Pkt)
            {
                if (dataLength > pBase64Pkt->GetSize())
                {
                    pBase64Pkt->Release();
                    pBase64Pkt = g_PacketManager.GetPacket(dataLength);
                }
                else
                {
                    pBase64Pkt->SetLength(dataLength);
                }
            }
            else
            {
                pBase64Pkt = g_PacketManager.GetPacket(dataLength);
            }
            if (pBase64Pkt)
            {
                pBase64DecBuffer = pBase64Pkt->GetBuffer();

                dataLength = ez_base64decode((char *)pBase64DecBuffer, (const char *)mprReadJson(mJson, "welcomeMusic"));

                cchar *readJson = mprReadJson(mJson, "welcomeMusicName");
                if (readJson)
                {
                    strlcpy(cfgVoicePrompts.WelcomeName, readJson, sizeof(cfgVoicePrompts.WelcomeName));
                }

                //MP3wav
                char cmpStr[64];
                int i = 0;
                while (cfgVoicePrompts.WelcomeName[i])
                {
                    cmpStr[i] = tolower(cfgVoicePrompts.WelcomeName[i]);
                    i++;
                }
                if (strstr(cmpStr, ".wav")) g_VoicePrompts.WAVToG711(pBase64DecBuffer, dataLength, cfgVoicePrompts.WelcomeName, VOICE_PROMPTS_WELCOME);
                else g_VoicePrompts.MP3ToG711(pBase64DecBuffer, dataLength, cfgVoicePrompts.WelcomeName, VOICE_PROMPTS_WELCOME);
            }
        }

        if ((dataLength = strnlen(mprReadJson(mJson, "alarmMusic"),1024*8)) > 8)
        {
            if (pBase64Pkt)
            {
                if (dataLength > pBase64Pkt->GetSize())
                {
                    pBase64Pkt->Release();
                    pBase64Pkt = g_PacketManager.GetPacket(dataLength);
                }
                else
                {
                    pBase64Pkt->SetLength(dataLength);
                }
            }
            else
            {
                pBase64Pkt = g_PacketManager.GetPacket(dataLength);
            }
            if (pBase64Pkt)
            {
                pBase64DecBuffer = pBase64Pkt->GetBuffer();

                dataLength = ez_base64decode((char *)pBase64DecBuffer, (const char *)mprReadJson(mJson, "alarmMusic"));

                cchar *readJson = mprReadJson(mJson, "alarmMusicName");
                if (readJson)
                {
                    strlcpy(cfgVoicePrompts.AlarmName, readJson, sizeof(cfgVoicePrompts.AlarmName));
                }

                //MP3wav
                char cmpStr[64];
                int i = 0;
                while (cfgVoicePrompts.AlarmName[i])
                {
                    cmpStr[i] = tolower(cfgVoicePrompts.AlarmName[i]);
                    i++;
                }
                if (strstr(cmpStr, ".wav")) g_VoicePrompts.WAVToG711(pBase64DecBuffer, dataLength, cfgVoicePrompts.AlarmName, VOICE_PROMPTS_ALARM);
                else g_VoicePrompts.MP3ToG711(pBase64DecBuffer, dataLength, cfgVoicePrompts.AlarmName, VOICE_PROMPTS_ALARM);
            }
        }

        cfgVoicePrompts.Enable = stoi(mprReadJson(mJson, "promptEnable"));

        if (pBase64Pkt != NULL) pBase64Pkt->Release();

        pVoicePrompts->commit();

        MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
        mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
        mprWriteJson(jsonResp, "statusCode", "1", MPR_JSON_NUMBER);
        mprWriteJson(jsonResp, "statusString", "OK", MPR_JSON_STRING);
        httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
        delete pVoicePrompts;
        return httpFinalize(conn);
    }

    MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "promptEnable",  sfmt("%d", cfgVoicePrompts.Enable), MPR_JSON_FALSE);
    mprWriteJson(jsonResp, "welcomeMusic",  "", MPR_JSON_STRING);
    mprWriteJson(jsonResp, "welcomeMusicName",  sfmt("%s", cfgVoicePrompts.WelcomeName), MPR_JSON_STRING);
    mprWriteJson(jsonResp, "alarmMusic", "", MPR_JSON_STRING);
    mprWriteJson(jsonResp, "alarmMusicName", sfmt("%s", cfgVoicePrompts.AlarmName), MPR_JSON_STRING);

    CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));

    delete pVoicePrompts;
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    #else
    httpWrite(conn->writeq, "null");
    #endif
    httpFinalize(conn);
    #if POSSIBLE
    /*
        Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
    #endif
}

void AudioInOutput(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }
	httpSetStatus(conn, 200);

	char *URL = conn->rx->uri;
	int channel = getChannel(URL);

	MprJson *mJson = httpGetParams(conn);
	if (mJson->length > 0)
	{
		CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
		SetHandler(conn, SetAudioInOutput, channel);
		if (!strcmp(conn->rx->method, "PUT")) return;
	}
	httpAddHeaderString(conn, "Content-Type", "application/json");
	CConfigAudioInFormat *pAudioInOut = new CConfigAudioInFormat();
	pAudioInOut->update();
	CONFIG_AUDIOIN_FORMAT &cfgAudioInOut = pAudioInOut->getConfig(channel);
	MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
	mprWriteJson(jsonResp, "AudioInEnable", BOOL2cchar(cfgAudioInOut.AudioInEnable), MPR_JSON_FALSE);
	// mprWriteJson(jsonResp, "AudioInExternal", BOOL2cchar(cfgAudioInOut.AudioInExternal), MPR_JSON_FALSE);
    mprWriteJson(jsonResp, "AudioInMode", em_AudioIn[cfgAudioInOut.AudioInExternal].name, MPR_JSON_STRING);

	mprWriteJson(jsonResp, "AudioInVolumn",  sfmt("%d", cfgAudioInOut.AudioInVolumn), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "AudioOutEnable", BOOL2cchar(cfgAudioInOut.AudioOutEnable), MPR_JSON_FALSE);
	// mprWriteJson(jsonResp, "AudioOutExternal", BOOL2cchar(cfgAudioInOut.AudioOutExternal), MPR_JSON_FALSE);
    mprWriteJson(jsonResp, "AudioOutMode", em_AudioOut[cfgAudioInOut.AudioOutExternal].name, MPR_JSON_STRING);

    MprJson *AudioInList = mprCreateJson(MPR_JSON_ARRAY);
    int mode = get_support_mic_mode();
    if(mode == 2 || mode == 3)
    {
        mprWriteJsonObj(AudioInList, "$", mprCreateJsonValue(em_AudioIn[AI_INTERNAL].name, MPR_JSON_STRING));
        mprWriteJsonObj(AudioInList, "$", mprCreateJsonValue(em_AudioIn[AI_EXTERNAL].name, MPR_JSON_STRING));
    }
    else if(mode == 0)
    {
        mprWriteJsonObj(AudioInList, "$", mprCreateJsonValue(em_AudioIn[AI_INTERNAL].name, MPR_JSON_STRING));            
    }
    else
    {
        mprWriteJsonObj(AudioInList, "$", mprCreateJsonValue(em_AudioIn[AI_EXTERNAL].name, MPR_JSON_STRING));      
    }
    mprWriteJsonObj(jsonResp, "AudioInList", AudioInList);

    MprJson *AudioOutList = mprCreateJson(MPR_JSON_ARRAY);
    mode = get_support_speaker_mode();
    if(mode == 2 || mode == 3)
    {
        mprWriteJsonObj(AudioOutList, "$", mprCreateJsonValue(em_AudioOut[AO_INTERNAL].name, MPR_JSON_STRING));
        mprWriteJsonObj(AudioOutList, "$", mprCreateJsonValue(em_AudioOut[AO_EXTERNAL].name, MPR_JSON_STRING));
    }
    else if(mode == 0)
    {
        mprWriteJsonObj(AudioOutList, "$", mprCreateJsonValue(em_AudioOut[AO_INTERNAL].name, MPR_JSON_STRING));            
    }
    else
    {
        mprWriteJsonObj(AudioOutList, "$", mprCreateJsonValue(em_AudioOut[AO_EXTERNAL].name, MPR_JSON_STRING));      
    }
    mprWriteJsonObj(jsonResp, "AudioOutList", AudioOutList);

    /// XXX holy 2026-5-27
    /// G.711U
    if(g_AudioManager.getAuidioInFormate(0) == AUDIO_FORMAT_G711a)
    {
        mprWriteJson(jsonResp, "AudioInEncodeType", sfmt("%s", "G.711A"), MPR_JSON_STRING);
    }
    else if(g_AudioManager.getAuidioInFormate(0) == AUDIO_FORMAT_G711u)
    {
        mprWriteJson(jsonResp, "AudioInEncodeType", sfmt("%s", "G.711U"), MPR_JSON_STRING);
    }
    else if(g_AudioManager.getAuidioInFormate(0) == AUDIO_FORMAT_PCM8K)
    {
        mprWriteJson(jsonResp, "AudioInEncodeType", sfmt("%s", "PCM8K"), MPR_JSON_STRING);
    }
    else
    {
        mprWriteJson(jsonResp, "AudioInEncodeType", sfmt("%s", "G.711U"), MPR_JSON_STRING);
    }

    MprJson *AudioInEncodeTypeList = mprCreateJson(MPR_JSON_ARRAY);
    mprWriteJsonObj(AudioInEncodeTypeList, "$", mprCreateJsonValue("G.711U", MPR_JSON_STRING));
    mprWriteJsonObj(AudioInEncodeTypeList, "$", mprCreateJsonValue("G.711A", MPR_JSON_STRING));
    mprWriteJsonObj(jsonResp, "AudioInEncodeTypeList", AudioInEncodeTypeList);

	CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
	httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

	httpFinalize(conn);
	delete pAudioInOut;
#if POSSIBLE
	/*
		Useful things to do in actions
	 */
	httpRedirect(conn, 302, "/other-uri");
	httpError(conn, 409, "My message : %d", 5);
#endif

}

void BasicInfo(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");
    httpSetStatus(conn, 200);
	
    char version[32] = { 0 };
    CVersion::instance()->GetVersion(version, sizeof(version));
    char Serial[32] = { 0 };
    CVersion::instance()->GetSerialNumber(Serial, 32);

	MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);	
    mprWriteJson(jsonResp, "ProductModel", get_support_product_module(), MPR_JSON_STRING);

	mprWriteJson(jsonResp, "SoftwareVersion", sfmt("%s", version), MPR_JSON_STRING);
    mprWriteJson(jsonResp, "HardwareVersion", sfmt("%s", "V1.0"), MPR_JSON_STRING);
    mprWriteJson(jsonResp, "BootVersion", sfmt("%s", "V1.0"), MPR_JSON_STRING);
    mprWriteJson(jsonResp, "SerialNumber", sfmt("%s", Serial), MPR_JSON_STRING);
	
	SYSTEM_TIME localTime;
    memset(&localTime, 0, sizeof(SYSTEM_TIME));
    SystemGetCurrentTime(&localTime);
    mprWriteJson(jsonResp, "SystemTime", sfmt("%04d/%02d/%02d %02d:%02d:%02d", 
		localTime.year, localTime.month, localTime.day, localTime.hour, localTime.minute, localTime.second), MPR_JSON_STRING);

    double uptime;
	unsigned int runday = 0,runhour = 0,runmin = 0;
    FILE* fp = fopen("/proc/uptime", "r");
    if (fp) {
        fscanf(fp, "%lf", &uptime);
		if(uptime >= 86400){
			runday = (unsigned int)(uptime/86400);
			uptime -= runday*86400;
		}
		if(uptime >= 3600){
			runhour = (unsigned int)(uptime/3600);
			uptime -= runhour*3600;
		}
		if(uptime >= 60){
			runmin = (unsigned int)(uptime/60);
			uptime -= runmin*60;
		}
        fclose(fp);
    }
    mprWriteJson(jsonResp, "Uptime", sfmt("%02dday.%02dhour.%02dmin", runday,runhour,runmin), MPR_JSON_STRING);

    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);

}

void OneKeyDisarm(HttpConn *conn)
{
    if (!checkSessionIdValid(conn))
    {
        return;
    }
    httpSetStatus(conn, 200);
    MprJson *mJson = httpGetParams(conn);
    if (mJson->length > 0) {
        SetHandler(conn, SetOneKeyDisarm);
        if (strcmp(conn->rx->method, "PUT") == 0) return;
    }
    httpAddHeaderString(conn, "Content-Type", "application/json");

    CConfigOneKeyDisarm *pDisarm = new CConfigOneKeyDisarm();
    pDisarm->update();
    CONFIG_ONEKEY_DISARM &cfgDisarm = pDisarm->getConfig();

	MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "Enable", BOOL2cchar(cfgDisarm.bEnable), MPR_JSON_FALSE);
    mprWriteJson(jsonResp, "iTimerMode", sfmt("%d", cfgDisarm.iTimerMode), MPR_JSON_NUMBER);

	mprWriteJson(jsonResp, "bMail", BOOL2cchar(cfgDisarm.bMail), MPR_JSON_FALSE);
	mprWriteJson(jsonResp, "bVoice", BOOL2cchar(cfgDisarm.bVoice), MPR_JSON_FALSE);
	mprWriteJson(jsonResp, "bLight", BOOL2cchar(cfgDisarm.bLight), MPR_JSON_FALSE);

	char str[64]={0};
	snprintf(str,sizeof(str)-1,
			"%04d-%02d-%02d %02d:%02d:%02d",
			cfgDisarm.startTime.year,
			cfgDisarm.startTime.month,
			cfgDisarm.startTime.day,
			cfgDisarm.startTime.hour,
			cfgDisarm.startTime.minute,
			cfgDisarm.startTime.second);
	MprJson *jsonDateSchedule = mprCreateJson(MPR_JSON_ARRAY);
	mprWriteJsonObj(jsonDateSchedule,"$",mprCreateJsonValue(str,MPR_JSON_STRING));
	
	memset(str, 0, sizeof(str));
	snprintf(str,sizeof(str)-1,
			"%04d-%02d-%02d %02d:%02d:%02d",
			cfgDisarm.endTime.year,
			cfgDisarm.endTime.month,
			cfgDisarm.endTime.day,
			cfgDisarm.endTime.hour,
			cfgDisarm.endTime.minute,
			cfgDisarm.endTime.second);
	mprWriteJsonObj(jsonDateSchedule,"$",mprCreateJsonValue(str,MPR_JSON_STRING));
	mprWriteJsonObj(jsonResp, "DateSchedule", jsonDateSchedule);
		
	MprJson *jsonTimeSection = mprCreateJson(MPR_JSON_ARRAY);
	for(int i=0;i<N_WEEKS;i++){
		MprJson *jsonItem = mprCreateJson(MPR_JSON_ARRAY);
		for(int j=0;j<N_UI_TSECT;j++){
			memset(str, 0, sizeof(str));
			mprWriteJsonObj(jsonItem,"$",mprCreateJsonValue(ChangeTimeSection(str,sizeof(str),cfgDisarm.tsSchedule[i][j]),MPR_JSON_STRING));
		}
		mprWriteJsonObj(jsonTimeSection,"$",jsonItem);
	}
    mprWriteJsonObj(jsonResp, "TimeSection", jsonTimeSection);
    httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
    httpFinalize(conn);
    delete pDisarm;
#if POSSIBLE
    /*
            Useful things to do in actions
     */
    httpRedirect(conn, 302, "/other-uri");
    httpError(conn, 409, "My message : %d", 5);
#endif

}

#ifdef ONVIFAPPWEB

static void OnvifAppWebRecycle(HTTPCLN *client)
{
    if (!client)
        return;
    HTTPSRV *srv = (HTTPSRV *)client->p_srv;
    client->appweb_state = 0;
    client->appweb_complete = NULL;
    http_free_cln(srv, client);
    http_appweb_leave(srv);
}

class COnvifAppWebSubmitGuard
{
public:
    explicit COnvifAppWebSubmitGuard(HTTPSRV *srv) : m_srv(srv) {}
    ~COnvifAppWebSubmitGuard() { http_appweb_submitted(m_srv); }
private:
    HTTPSRV *m_srv;
};

static void OnvifAppWebComplete(HttpConn *conn, void *data)
{
    HTTPCLN *client = (HTTPCLN *)data;
    if (conn && client && !conn->error && conn->state < HTTP_STATE_COMPLETE)
    {
        const char *raw = client->appweb_response;
        int rawLen = client->appweb_response_len;
        if (raw && rawLen > 0)
        {
            conn->tx->flags |= HTTP_TX_USE_OWN_HEADERS;
            httpSetKeepAliveCount(conn, 0);
            httpWriteBlock(conn->writeq, raw, rawLen, HTTP_BUFFER);
        }
        else
        {
            static const char errorBody[] = "ONVIF response generation failed";
            httpWriteBlock(conn->writeq, errorBody,
                sizeof(errorBody) - 1, HTTP_BUFFER);
        }
        httpFinalize(conn);
    }
    OnvifAppWebRecycle(client);
}

static void OnvifAppWebWorkerComplete(struct http_client *client)
{
    if (!client)
        return;
    unsigned long long seq = client->appweb_seqno;
    int eventRet = httpCreateEvent((uint64)seq,
        OnvifAppWebComplete, client);
    if (eventRet < 0)
    {
        OnvifAppWebRecycle(client);
    }
}

void  OnvifManage(HttpConn *conn)
{
    
    HTTPCLN *p_user = NULL;
    HTTPMSG *rx_msg = NULL;

    if (!conn || !conn->rx || !conn->rx->route)
        return;
    httpSetRouteAutoFinalize(conn->rx->route, false);

    HTTPSRV *srv = GetHttpsrv(1);
    if (!srv || !http_appweb_enter(srv))
    {
        return httpFinalize(conn);
    }
    COnvifAppWebSubmitGuard submitGuard(srv);

    p_user = http_get_idle_cln(srv);

    if (p_user == NULL)
    {
        http_appweb_leave(srv);
        return  httpFinalize(conn);
    }
    bool directOnvifSocket = conn->sock && !mprIsSocketSecure(conn->sock);
    p_user->cfd = -1;
    p_user->rip = Str2Ip(conn->ip);
    p_user->rport = conn->port;
    strlcpy(p_user->lip, conn->sock->acceptIp,31);
    p_user->lport = conn->sock->acceptPort;
    p_user->rcv_dlen = httpGetContentLength(conn);
    p_user->p_rbuf = httpGetParamsString(conn);
    p_user->p_srv = srv;
    p_user->appweb_seqno = conn->seqno;
    p_user->appweb_complete =
        directOnvifSocket ? NULL : OnvifAppWebWorkerComplete;
    p_user->appweb_uri = strdup(conn->rx->uri ? conn->rx->uri : "/onvif");
    if (!p_user->appweb_uri)
    {
        http_appweb_leave(srv);
        pps_fl_push_tail(srv->cln_fl, p_user);
        return httpFinalize(conn);
    }

    if (pps_ctx_ul_add(srv->cln_ul, p_user) == FALSE)
    {
        free(p_user->appweb_uri);
        p_user->appweb_uri = NULL;
        http_appweb_leave(srv);
        pps_fl_push_tail(srv->cln_fl, p_user);
        return httpFinalize(conn);
    }
    if (directOnvifSocket)
    {
        p_user->cfd = httpStealSocketHandle(conn);
        if (p_user->cfd < 0)
        {
            p_user->appweb_state = 0;
            OnvifAppWebRecycle(p_user);
            return httpFinalize(conn);
        }
    }
    p_user->appweb_state = directOnvifSocket ? 5 : 1;

    p_user->hdr_len = conn->rx->headerPacketLength;
    p_user->ctt_len = conn->rx->length;
    int nlen = p_user->ctt_len;

	if(p_user->rcv_dlen > 0 && p_user->p_rbuf == NULL)
	{
        p_user->appweb_state = 0;
        OnvifAppWebRecycle(p_user);
        return httpFinalize(conn);
	}

    if (nlen > 2048)
    {
        rx_msg = http_get_msg_large_buf(nlen + 1);
    }
    else
    {
        rx_msg = http_get_msg_buf();
    }
    if (rx_msg == NULL)
    {
        p_user->appweb_state = 0;
        OnvifAppWebRecycle(p_user);
        return  httpFinalize(conn);
    }
    char *strHead = NULL;
    if (p_user->hdr_len > 2048)
    {
        p_user->dyn_recv_buf = (char *)malloc(p_user->hdr_len + 1);
        strHead = p_user->dyn_recv_buf;
    }
    else strHead = p_user->rcv_buf;

    assert(strHead);
    memset(strHead, '\0', p_user->hdr_len);
    int len = strnlen(strHead,16*1024);
    (void)len;
    if (conn->rx->authDetails != NULL)
    {
        strlcat(strHead, "Authorization: ",sizeof(p_user->rcv_buf));
        strlcat(strHead, conn->authType,sizeof(p_user->rcv_buf));
        strlcat(strHead, " \t",sizeof(p_user->rcv_buf));
        strlcat(strHead, conn->rx->authDetails,sizeof(p_user->rcv_buf));
        strlcat(strHead, "\r\n",sizeof(p_user->rcv_buf));
    }
    strlcat(strHead, "Content-Type: ", sizeof(p_user->rcv_buf));
    if (conn->rx->mimeType != NULL)
    {
        strlcat(strHead, conn->rx->mimeType, sizeof(p_user->rcv_buf));
    }
    strlcat(strHead, "\r\n", sizeof(p_user->rcv_buf));
    strlcat(strHead, "\r\n", sizeof(p_user->rcv_buf));

    http_line_parse(strHead, strnlen(strHead,1024*24), ':', &(rx_msg->hdr_ctx));
    http_ctt_parse(rx_msg);
    rx_msg->first_line.value_string = p_user->appweb_uri;
    if (p_user->ctt_len > 0)
    {
        int parse_len;

        memcpy_s(rx_msg->msg_buf,p_user->ctt_len, p_user->p_rbuf, p_user->ctt_len);
        rx_msg->msg_buf[p_user->ctt_len] = '\0';

        if (ctt_is_string(rx_msg->ctt_type))
        {
        }

        parse_len = http_msg_parse_part2(rx_msg->msg_buf, p_user->ctt_len, rx_msg);
        if (parse_len != p_user->ctt_len)
        {
            printf("%s, http_msg_parse_part2=%d, sdp_pkt_len=%d!!!\r\n", __FUNCTION__, parse_len, p_user->ctt_len);
        }
    }
    if (http_commit_rx_msg(p_user, rx_msg) == false)
    {
        http_free_msg(rx_msg);
        p_user->appweb_state = 0;
        OnvifAppWebRecycle(p_user);
        return httpFinalize(conn);
    }
    if (directOnvifSocket)
    {
        httpFinalize(conn);
        return;
    }
    return;

}
#endif

#ifdef HIFOCUS

#include <httpxml/tinyxml/tinyxml.h>
#define XML_BUFLEN_MAX 1024*64

bool CheckBasicUser(HttpConn *conn)
{
	cchar *webUserName = NULL, *webPassWord = NULL;
    if(conn->authType && strcmp(conn->authType,"basic") == 0x00)
	{
		httpBasicParse(conn, &webUserName, &webPassWord);
		if(webUserName && webPassWord)
		{
			CConfigTable cfgUserAll;
			g_userManager.getUserAll(cfgUserAll);
			for (unsigned int userIndex = 0; userIndex < cfgUserAll.size(); userIndex++)
			{
				if (!strcmp(webUserName, cfgUserAll[userIndex]["Name"].asCString()))
				{
					char passSaltMd5[64];
					memset(passSaltMd5, 0, sizeof(passSaltMd5));
					g_userManager.WJA_Superencipherment((char *)cfgUserAll[userIndex]["Password"].asCString(), passSaltMd5, false);
					if (!strcmp(passSaltMd5, webPassWord)  || "" == cfgUserAll[userIndex]["Password"].asString())
					{
						return true;
					}
				}
			}
		}
    }
	else
	{
		httpSetStatus(conn, 401);
		httpBasicLogin(conn);
		return false;
    }
	
	httpSetStatus(conn, 401);
	httpWrite(conn->writeq, "The account or password is incorrect.");
	httpFinalize(conn);
	return false;
}

TiXmlElement* CreateParamElement(const char* name, const char* text, int param=0)
{
    TiXmlElement* elem = new TiXmlElement(name);
	if(text){
    	elem->LinkEndChild(new TiXmlText(sfmt("%s",text)));
		return elem;
	}
	elem->LinkEndChild(new TiXmlText(sfmt("%d",param)));
    return elem;
}

void CreatePlatformInfo(TiXmlElement* parent, const char* name, const char* version)
{
    TiXmlElement* platform = new TiXmlElement("platformInfo");
	parent->LinkEndChild(platform);
	platform->LinkEndChild(CreateParamElement("name", name));
	platform->LinkEndChild(CreateParamElement("version", version));
}

void CreateTimeBlock(TiXmlElement* parent, CONFIG_WORKSHEET *Worksheet)
{
	for(int i=0;i<N_WEEKS;i++)
	{
		TiXmlElement* TimeBlock = new TiXmlElement("TimeBlock");
		parent->LinkEndChild(TimeBlock);
		for(int j=0;j<N_UI_TSECT;j++)
		{
			TIMESECTION& timesection = Worksheet->tsSchedule[i][j];
			TiXmlElement* TimeRange = new TiXmlElement("TimeRange");
			TimeBlock->LinkEndChild(TimeRange);
			TimeRange->LinkEndChild(CreateParamElement("timeEnable", NULL, timesection.enable));
			char beginTime[50]={0};
			snprintf(beginTime,sizeof(beginTime)-1,"%02d:%02d:%02d",timesection.startHour,timesection.startMinute,timesection.startSecond);
			TimeRange->LinkEndChild(CreateParamElement("beginTime", beginTime));
			char endTime[50]={0};
			snprintf(endTime,sizeof(endTime)-1,"%02d:%02d:%02d",timesection.endHour,timesection.endMinute,timesection.endSecond);
			TimeRange->LinkEndChild(CreateParamElement("endTime", endTime));
		}

	}
}

static char ISAPI_TimeZone[TIMEZONE_NUM][16] = 
{
	{"CST-0:00"},
	{"CST-1:00"},
	{"CST-2:00"},
	{"CST-3:00"},
	{"CST-3:30"},
	{"CST-4:00"},
	{"CST-4:30"},
	{"CST-5:00"},
	{"CST-5:30"},
	{"CST-5:45"},
	{"CST-6:00"},
	{"CST-6:30"},
	{"CST-7:00"},
	{"CST-8:00"},
	{"CST-9:00"},
	{"CST-9:30"},
	{"CST-10:00"},
	{"CST-11:00"},
	{"CST-12:00"},
	{"CST-13:00"},
	{"CST+1:00"},
	{"CST+2:00"},
	{"CST+3:00"},
	{"CST+3:30"},
	{"CST+4:00"},
	{"CST+5:00"},
	{"CST+6:00"},
	{"CST+7:00"},
	{"CST+8:00"},
	{"CST+9:00"},
	{"CST+10:00"},
	{"CST+11:00"},
	{"CST+12:00"}
};

int ISAPI_SetTime(void *mConn, int Index)
{
	int IRet = 0;
	HttpConn *conn = ((MyConn *)mConn)->conn;
    char* rx_string = httpGetParamsString(conn);
    int rx_length = conn->rx->length;

	if(rx_length <= 0 || rx_string == NULL){
		printf("\033[31m %s:%d Invalid parameter \033[0m\n",__func__,__LINE__);
		return IRet;
	}
	
	printf("\033[33m %s:%d rx_length:%d rx_string:\n%s \033[0m\n", __func__, __LINE__, rx_length, rx_string);
	TiXmlDocument doc;
	if (doc.Parse(rx_string) != 0) {
		printf("\033[31m %s:%d doc.Parse fail \033[0m\n",__func__,__LINE__);
		return IRet;
	}
    TiXmlElement* root = doc.RootElement();
    if (!root) {
        printf("\033[31m %s:%d doc.RootElement fail \033[0m\n",__func__,__LINE__);
        return IRet;
    }

    TiXmlElement* localTimeElem = root->FirstChildElement("localTime");
    if (localTimeElem && localTimeElem->FirstChild()) {
		SYSTEM_TIME NetTimeCfg;
		CConfigLocation *pCfgLocation = new CConfigLocation();
		pCfgLocation->update();
		CONFIG_LOCATION &cfgLocation = pCfgLocation->getConfig();
		memset(&NetTimeCfg, 0, sizeof(SYSTEM_TIME));
		sscanf(localTimeElem->FirstChild()->Value(),
			   "%04d-%02d-%02d %02d:%02d:%02d",
			   &NetTimeCfg.year,
			   &NetTimeCfg.month,
			   &NetTimeCfg.day,
			   &NetTimeCfg.hour,
			   &NetTimeCfg.minute,
			   &NetTimeCfg.second
			  );
        printf("\033[31m %s:%d localTime:%s \033[0m\n",__func__,__LINE__,localTimeElem->FirstChild()->Value());
		IRet = g_General.UpdateSystemTime(&NetTimeCfg, -2);
		delete 	pCfgLocation;
    }
	
	CConfigNetNTP *pCfgNetNtp = new CConfigNetNTP();
	pCfgNetNtp->update();
	CONFIG_NET_NTP &cfgNtp = pCfgNetNtp->getConfig();

    TiXmlElement* timeZoneElem = root->FirstChildElement("timeZone");
    if (timeZoneElem && timeZoneElem->FirstChild()) {
		for(int idex=0; idex<TIMEZONE_NUM; idex++){
			if(strstr(ISAPI_TimeZone[idex],timeZoneElem->FirstChild()->Value()) != NULL){
				cfgNtp.TimeZone = idex;
				break;
			}
		}
        printf("\033[31m %s:%d timeZone:%s \033[0m\n",__func__,__LINE__,emTimezone[cfgNtp.TimeZone].name);
    }

    TiXmlElement* timeModeElem = root->FirstChildElement("timeMode");
    if (timeModeElem && timeModeElem->FirstChild()) {
        const char* valu = timeModeElem->FirstChild()->Value();
        if(valu && strnlen(valu,32) > 0)
        {
            if(strcmp(valu,"NTP") == 0x00){
			cfgNtp.Enable = TRUE;
            }else if(strcmp(valu,"manual") == 0x00){
			cfgNtp.Enable = FALSE;
            }else if(strcmp(valu,"Satellite") == 0x00){

		}
            printf("\033[31m %s:%d timeMode:%s \033[0m\n",__func__,__LINE__,valu);
        }
    }
	IRet |= pCfgNetNtp->commit();	
	delete pCfgNetNtp;
    	
	return IRet;
}


void ISAPI_LocalTime(HttpConn *conn)
{
    if(!CheckBasicUser(conn))
    {
		return;
    }

	if(conn->rx->length > 0)
    {    
		//
        for (unsigned int i = 0; i < CgiLoginVec.size(); i++)
        {
            CgiLoginVec[i].timeOutCount = 0;
        }

        SetHandler(conn, ISAPI_SetTime);
        if (!strcmp(conn->rx->method, "PUT")) return;
    }
	httpAddHeaderString(conn, "Content-Type", "application/xml");
	
    CConfigNetNTP *pCfgNetNtp = new CConfigNetNTP();
    pCfgNetNtp->update();
    CONFIG_NET_NTP &cfgNtp = pCfgNetNtp->getConfig();
	
    CConfigLocation *pCfgLocation = new CConfigLocation();
    pCfgLocation->update();
    CONFIG_LOCATION &cfgLocation = pCfgLocation->getConfig();

	SYSTEM_TIME NetTime;
    memset(&NetTime, 0, sizeof(SYSTEM_TIME));
    SystemGetCurrentTime(&NetTime);

    TiXmlDocument doc;

    TiXmlElement* timeElem = new TiXmlElement("Time");
	if(!timeElem){
		printf("%s:%d newTiXmlElement fail\n",__func__,__LINE__);
		return;
	}
    doc.LinkEndChild(timeElem);    
	if(cfgNtp.Enable){
		timeElem->LinkEndChild(CreateParamElement("timeMode", "manual"));
	}
	else {
		timeElem->LinkEndChild(CreateParamElement("timeMode", "NTP"));
	}
    timeElem->LinkEndChild(CreateParamElement("localTime", sfmt("%d-%02d-%02d %02d:%02d:%02d",
                                                  NetTime.year, NetTime.month, NetTime.day, NetTime.hour, NetTime.minute, NetTime.second)));
	timeElem->LinkEndChild(CreateParamElement("timeZone", ISAPI_TimeZone[cfgNtp.TimeZone]));
    
    char xmlBuf[XML_BUFLEN_MAX]={0};
    doc.DocToString(xmlBuf);
	
    printf("[%s] resp\n%s\n", __func__, xmlBuf);
    httpWrite(conn->writeq, xmlBuf);
    httpFinalize(conn);

	delete pCfgNetNtp;
	delete pCfgLocation;
}

void ISAPI_ChannelInfo(HttpConn *conn)
{
    if(!CheckBasicUser(conn))
    {
		return;
    }
    httpSetStatus(conn, 200);
    httpAddHeaderString(conn, "Content-Type", "application/xml");

	TiXmlDocument doc;	
	TiXmlElement* InputProxyChannel = new TiXmlElement("InputProxyChannel");
	if(!InputProxyChannel){
		printf("%s:%d newTiXmlElement fail\n",__func__,__LINE__);
		return;
	}
	doc.LinkEndChild(InputProxyChannel);    

    InputProxyChannel->LinkEndChild(CreateParamElement("id", "ID2282301082371790841066"));
    InputProxyChannel->LinkEndChild(CreateParamElement("quickAdd", "ID2282301082371790841066"));

	TiXmlElement* InputPortDescriptor = new TiXmlElement("sourceInputPortDescriptor");
	InputProxyChannel->LinkEndChild(InputPortDescriptor);    

	InputPortDescriptor->LinkEndChild(CreateParamElement("access", "D59A4180E1B41873CC4BC3AE06449FFE"));
	InputPortDescriptor->LinkEndChild(CreateParamElement("enable", NULL, 1));
	InputPortDescriptor->LinkEndChild(CreateParamElement("channel", NULL, 1));

	CConfigChannelTitle pCfgTitle;
	pCfgTitle.update();
	CONFIG_CHANNELTITLE& ConfigTitle = pCfgTitle.getConfig();
	InputPortDescriptor->LinkEndChild(CreateParamElement("channelName", ConfigTitle.strName));
	
	InputPortDescriptor->LinkEndChild(CreateParamElement("adminProtocol", "Onvif"));
	InputPortDescriptor->LinkEndChild(CreateParamElement("addressingFormatType", "ipaddress"));

	char addr[16]={0}, hwaddr[32]={0}, submask[16]={0};
    IPInfo info;
    NetGetMAC("eth0", hwaddr, 32);
	NetGetHostIP("eth0", addr,sizeof(addr), submask,sizeof(submask));
	
	InputPortDescriptor->LinkEndChild(CreateParamElement("ipAddress", addr));
	InputPortDescriptor->LinkEndChild(CreateParamElement("Mac", hwaddr));

	InputPortDescriptor->LinkEndChild(CreateParamElement("adminPortNo", NULL, 80));
	InputPortDescriptor->LinkEndChild(CreateParamElement("srcInputPort", NULL, 1));

	char password[64]={0};
	CConfigTable user;
	g_userManager.getUser("admin", user);
	printf("%s:%d g_userManager.getUser user:[admin] Password:[%s]\n",__func__,__LINE__,user["Password"].asString().c_str());
	strlcpy(password , user["Password"].asString().c_str(),sizeof(password)-1);

	//DES
	char passSaltMd5[64];
	memset(passSaltMd5, 0, sizeof(passSaltMd5));
	char passwdMd5Key[16];
	memset(passwdMd5Key, 0, sizeof(passwdMd5Key));
	g_userManager.WJA_Superencipherment((char *)user["Password"].asString().c_str(), passSaltMd5, false);
	hex_md5(passSaltMd5, strnlen(passSaltMd5,sizeof(passSaltMd5)), passwdMd5Key);
	printf("%s:%d passSaltMd5:%s passwdMd5Key:%s\n",__func__,__LINE__,passSaltMd5,passwdMd5Key);

	InputPortDescriptor->LinkEndChild(CreateParamElement("userName", "admin"));
	InputPortDescriptor->LinkEndChild(CreateParamElement("password", password));
	InputPortDescriptor->LinkEndChild(CreateParamElement("streamType", "tcp"));
	
	CConfigNetRtspSet cRtspConfig;
	cRtspConfig.update();
	RTSP_SET &stRtspSet = cRtspConfig.getConfig();
	char mainRtspURL[128]={0};
	snprintf(mainRtspURL,sizeof(mainRtspURL)-1,"rtsp://%s:%d/user=admin&password=%s&channel=1&stream=0.sdp",addr,stRtspSet.usListernPort,password);
	InputPortDescriptor->LinkEndChild(CreateParamElement("mainstreamRtspURL", mainRtspURL));
	char subRtspURL[128]={0};
	snprintf(subRtspURL,sizeof(subRtspURL)-1,"rtsp://%s:%d/user=admin&password=%s&channel=1&stream=1.sdp",addr,stRtspSet.usListernPort,password);
	InputPortDescriptor->LinkEndChild(CreateParamElement("substreamRtspURL", subRtspURL));

	InputPortDescriptor->LinkEndChild(new TiXmlElement("hostName"));
	InputPortDescriptor->LinkEndChild(new TiXmlElement("ipv6Address"));
	InputPortDescriptor->LinkEndChild(new TiXmlElement("ipProxy"));
	InputPortDescriptor->LinkEndChild(new TiXmlElement("serialnumber"));
	InputPortDescriptor->LinkEndChild(new TiXmlElement("deviceID"));
	
	InputPortDescriptor->LinkEndChild(new TiXmlElement("connMode"));
	InputPortDescriptor->LinkEndChild(new TiXmlElement("deciphering"));
	InputPortDescriptor->LinkEndChild(new TiXmlElement("MUCURL"));
	InputPortDescriptor->LinkEndChild(new TiXmlElement("MUCport"));

    char xmlBuf[XML_BUFLEN_MAX]={0};
    doc.DocToString(xmlBuf);

    printf("[%s] resp\n%s\n", __func__, xmlBuf);
    httpWrite(conn->writeq, xmlBuf);
    httpFinalize(conn);
}

void ISAPI_DiskManagInfo(HttpConn *conn)
{
    if(!CheckBasicUser(conn))
    {
		return;
    }
    httpSetStatus(conn, 200);
    httpAddHeaderString(conn, "Content-Type", "application/xml");

    httpWrite(conn->writeq, "null");
    httpFinalize(conn);
}

void ISAPI_DeviceInfo(HttpConn *conn)
{
    if(!CheckBasicUser(conn))
    {
		return;
    }
    httpSetStatus(conn, 200);
    httpAddHeaderString(conn, "Content-Type", "application/xml");

	TiXmlDocument doc;      
    TiXmlElement* deviceInfo = new TiXmlElement("DeviceInfo");
	if(!deviceInfo){
		printf("%s:%d newTiXmlElement fail\n",__func__,__LINE__);
		return;
	}
    doc.LinkEndChild(deviceInfo);
    
    deviceInfo->LinkEndChild(CreateParamElement("factoryNumber", "ID0000000000000000000000"));

    char serialNumber[32] = { 0 };
    CVersion::instance()->GetSerialNumber(serialNumber, 32);
	deviceInfo->LinkEndChild(CreateParamElement("serialNumber", serialNumber));

    deviceInfo->LinkEndChild(CreateParamElement("model", CConfigGeneral::getLatest().iProductModel));
    char version[32] = { 0 };
    CVersion::instance()->GetVersion(version, sizeof(version));
    deviceInfo->LinkEndChild(CreateParamElement("firmwareVersion", version));

    deviceInfo->LinkEndChild(CreateParamElement("webVersion", "V1.0.0"));
    deviceInfo->LinkEndChild(CreateParamElement("hardwareVersion", "V1.0.0"));
    
    deviceInfo->LinkEndChild(new TiXmlElement("trafficVersion"));
    deviceInfo->LinkEndChild(new TiXmlElement("mediaVersion"));
    deviceInfo->LinkEndChild(new TiXmlElement("algVersion"));
    deviceInfo->LinkEndChild(new TiXmlElement("algModelVersion"));
    deviceInfo->LinkEndChild(new TiXmlElement("aiModuleVersion"));
    
    deviceInfo->LinkEndChild(CreateParamElement("CPU", "1"));
    deviceInfo->LinkEndChild(CreateParamElement("Memory", "59"));
    deviceInfo->LinkEndChild(CreateParamElement("FLASH", "0"));
    deviceInfo->LinkEndChild(CreateParamElement("uiVersion", "GUI_V1.0.0"));
    
    TiXmlElement* platformList = new TiXmlElement("platformVersionList");
    deviceInfo->LinkEndChild(platformList);
    
    // 
    CreatePlatformInfo(platformList, "cgi", "CGI_V1.0.0");
    CreatePlatformInfo(platformList, "p2p", "V1.0.0");
    CreatePlatformInfo(platformList, "rtsp", "V1.0.0");
    CreatePlatformInfo(platformList, "app", "V1.0.0");

    char xmlBuf[XML_BUFLEN_MAX]={0};
    doc.DocToString(xmlBuf);

    printf("[%s] resp\n%s\n", __func__, xmlBuf);
    httpWrite(conn->writeq, xmlBuf);
    httpFinalize(conn);
}

void ISAPI_Snapshot(HttpConn *conn)
{
    if(!CheckBasicUser(conn))
    {
		return;
    }
    httpSetStatus(conn, 200);
    httpAddHeaderString(conn, "Content-Type", "application/xml");

    CConfigSnap pCfgSnap;
    CConfigSnapWorksheet pCfgWorksheet;
    pCfgSnap.update();
    pCfgWorksheet.update();
    CONFIG_SNAP &cfgSnap = pCfgSnap.getConfig(0);
    CONFIG_WORKSHEET &cfgWorksheet = pCfgWorksheet.getConfig(0);

	TiXmlDocument doc;     
    TiXmlElement* SnapshotChannel = new TiXmlElement("SnapshotChannel");
	if(!SnapshotChannel){
		printf("%s:%d newTiXmlElement fail\n",__func__,__LINE__);
		return;
	}
    doc.LinkEndChild(SnapshotChannel);

    SnapshotChannel->LinkEndChild(CreateParamElement("id", NULL, 0));
    SnapshotChannel->LinkEndChild(CreateParamElement("videoInputChannelID", NULL, 1));

    TiXmlElement* timingCapture = new TiXmlElement("timingCapture");
    SnapshotChannel->LinkEndChild(timingCapture);
    timingCapture->LinkEndChild(CreateParamElement("enabled", NULL, TRUE));
    timingCapture->LinkEndChild(CreateParamElement("supportSchedule", NULL, TRUE));
	//CreateTimeBlock(timingCapture, &cfgWorksheet);

    TiXmlElement* compress = new TiXmlElement("compress");
    timingCapture->LinkEndChild(compress);
    compress->LinkEndChild(CreateParamElement("quality", NULL, 50));
    compress->LinkEndChild(CreateParamElement("captureMode", NULL, 0));
    compress->LinkEndChild(CreateParamElement("captureInterval", NULL, 0));
    compress->LinkEndChild(CreateParamElement("captureLinkFTP", NULL, FALSE));
    compress->LinkEndChild(CreateParamElement("captureLinkEmail", NULL, FALSE));

    TiXmlElement* TimeBlockList = new TiXmlElement("TimeBlockList");
    compress->LinkEndChild(TimeBlockList);
	//CreateTimeBlock(TimeBlockList, &cfgWorksheet);
	
    TiXmlElement* eventCapture = new TiXmlElement("eventCapture");
    SnapshotChannel->LinkEndChild(eventCapture);
    eventCapture->LinkEndChild(CreateParamElement("enabled", NULL, TRUE));
    eventCapture->LinkEndChild(CreateParamElement("supportSchedule", NULL, FALSE));

    TiXmlElement* compress1 = new TiXmlElement("compress");
    eventCapture->LinkEndChild(compress1);
    compress1->LinkEndChild(CreateParamElement("quality", NULL, 50));
    compress1->LinkEndChild(CreateParamElement("captureMode", NULL, 0));
    compress1->LinkEndChild(CreateParamElement("captureInterval", NULL, 0));
    compress1->LinkEndChild(CreateParamElement("captureLinkFTP", NULL, FALSE));
    compress1->LinkEndChild(CreateParamElement("captureLinkEmail", NULL, FALSE));

    char xmlBuf[XML_BUFLEN_MAX]={0};
    doc.DocToString(xmlBuf);

    printf("[%s] resp\n%s\n", __func__, xmlBuf);
    httpWrite(conn->writeq, xmlBuf);
    httpFinalize(conn);
}

void ISAPI_RecordingInfo(HttpConn *conn)
{
    if(!CheckBasicUser(conn))
    {
		return;
    }
    httpSetStatus(conn, 200);
    httpAddHeaderString(conn, "Content-Type", "application/xml");

    httpWrite(conn->writeq, "null");
    httpFinalize(conn);
}

void ISAPI_StorageInfo(HttpConn *conn)
{
    if(!CheckBasicUser(conn))
    {
		return;
    }
    httpSetStatus(conn, 200);
    httpAddHeaderString(conn, "Content-Type", "application/xml");

    httpWrite(conn->writeq, "null");
    httpFinalize(conn);
}

void ISAPI_SdcardInfo(HttpConn *conn)
{
    if(!CheckBasicUser(conn))
    {
		return;
    }
    httpSetStatus(conn, 200);
    httpAddHeaderString(conn, "Content-Type", "application/xml");

    TiXmlDocument doc;
    TiXmlElement* SdcardInfo = new TiXmlElement("SdcardInfo");
	if(!SdcardInfo){
		printf("%s:%d newTiXmlElement fail\n",__func__,__LINE__);
		return;
	}
    doc.LinkEndChild(SdcardInfo);

    IDE_INFO64 ideinfor64;
    g_DriverManager.GetIdeInfo(&ideinfor64);
	if(ideinfor64.ide_num > 0)
	{
        DRIVER_INFO drivinfor;
		g_DriverManager.GetDriverInfo(0, 0, &drivinfor);
		SdcardInfo->LinkEndChild(CreateParamElement("status", (drivinfor.error_flag?"Err":"Ok")));
		{
			char sdFsName[16] = {0};
			if (g_DriverManager.GetSdNeedFormat(sdFsName, sizeof(sdFsName)))
			{
				/* [B208] keep "status" as before, add an explicit need-format hint */
				SdcardInfo->LinkEndChild(CreateParamElement("fsStatus", "NeedFormat"));
				SdcardInfo->LinkEndChild(CreateParamElement("fsType", sdFsName));
			}
		}
		SdcardInfo->LinkEndChild(CreateParamElement("capacity", sfmt("%d", drivinfor.total_space)));
		SdcardInfo->LinkEndChild(CreateParamElement("usedSpace", sfmt("%d", drivinfor.remain_space)));
		SdcardInfo->LinkEndChild(CreateParamElement("freeSpace", sfmt("%d", drivinfor.total_space-drivinfor.remain_space)));
	}else{
		SdcardInfo->LinkEndChild(CreateParamElement("status", "Err"));
	}

	char xmlBuf[XML_BUFLEN_MAX]={0};
    doc.DocToString(xmlBuf);

    CGI_PRINT("[%s] resp\n%s\n", __func__, xmlBuf);
    httpWrite(conn->writeq, xmlBuf);
    httpFinalize(conn);
}

void ISAPI_NtpServer(HttpConn *conn)
{
    if(!CheckBasicUser(conn))
    {
		return;
    }
    httpSetStatus(conn, 200);
    httpAddHeaderString(conn, "Content-Type", "application/xml");

	char *URL = conn->rx->uri;
    int channel = getChannel(URL);
    MprJson *mJson = httpGetParams(conn);
    CGI_PRINT("mJson->length=%d\n", mJson->length);
    if (mJson->length <= 0){
		return;
    }
	//addressingFormatType
	//ipAddress
	//portNo
}

int ISAPI_SetCamName(void *mConn, int Index)
{
	int IRet = 0;
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	MprJson *JsonChnTitle = mprReadJsonObj(mJson, "ChnTitle");

	if(JsonChnTitle){
		CConfigChannelTitle ccfgTitle;
		ccfgTitle.update();
		copy_json_str(ccfgTitle.getConfig().strName, CHANNEL_NAME_MAX_LEN - 1, mprReadJson(JsonChnTitle, "chnTitle"));
		IRet = ccfgTitle.commit(NULL);
	}
	return IRet;
}

void ISAPI_CamName(HttpConn *conn)
{
    if(!CheckBasicUser(conn))
    {
		return;
    }
    httpSetStatus(conn, 200);
    httpAddHeaderString(conn, "Content-Type", "application/xml");

    MprJson *mJson = httpGetParams(conn);
	if (mJson->length > 0)
    {
        printf("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, ISAPI_SetCamName);
		if (!strcmp(conn->rx->method, "PUT")) return;
    }
	
    TiXmlDocument doc;
    TiXmlElement* ChnTitle = new TiXmlElement("ChnTitle");
	if(!ChnTitle){
		printf("%s:%d newTiXmlElement fail\n",__func__,__LINE__);
		return;
	}
    doc.LinkEndChild(ChnTitle);	

	CConfigChannelTitle ccfgTitle;
	ccfgTitle.update();
	ChnTitle->LinkEndChild(CreateParamElement("chnTitle", ccfgTitle.getConfig().strName));

    char xmlBuf[XML_BUFLEN_MAX]={0};
    doc.DocToString(xmlBuf);

    CGI_PRINT("[%s] resp\n%s\n", __func__, xmlBuf);
    httpWrite(conn->writeq, xmlBuf);
    httpFinalize(conn);
}

int ISAPI_SetCamOsd(void *mConn, int Index)
{
	int IRet = 0;
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	MprJson *JsonCustomTitle = mprReadJsonObj(mJson, "OsdTitle");
	if(JsonCustomTitle){
		CConfigCustomTitle ccfgTitle;
		ccfgTitle.update();
		copy_json_str(ccfgTitle.getConfig().strTitle, CHANNEL_NAME_MAX_LEN - 1, mprReadJson(JsonCustomTitle, "osdTitle"));
		IRet = ccfgTitle.commit(NULL);
	}
	return IRet;
}

void ISAPI_CamOsd(HttpConn *conn)
{
    if(!CheckBasicUser(conn))
    {
		return;
    }
    httpSetStatus(conn, 200);
    httpAddHeaderString(conn, "Content-Type", "application/xml");

    MprJson *mJson = httpGetParams(conn);
	if (mJson->length > 0)
    {
        printf("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
        SetHandler(conn, ISAPI_SetCamName);
		if (!strcmp(conn->rx->method, "PUT")) return;
    }
	
    TiXmlDocument doc;
    TiXmlElement* OsdTitle = new TiXmlElement("OsdTitle");
	if(!OsdTitle){
		printf("%s:%d newTiXmlElement fail\n",__func__,__LINE__);
		return;
	}
    doc.LinkEndChild(OsdTitle);	

	CConfigCustomTitle ccfgTitle;
	ccfgTitle.update();
	OsdTitle->LinkEndChild(CreateParamElement("osdTitle", ccfgTitle.getConfig().strTitle));

    char xmlBuf[XML_BUFLEN_MAX]={0};
    doc.DocToString(xmlBuf);

    CGI_PRINT("[%s] resp\n%s\n", __func__, xmlBuf);
    httpWrite(conn->writeq, xmlBuf);
    httpFinalize(conn);
}

#endif
