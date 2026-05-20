#ifndef __WEBUTIL__
#define __WEBUTIL__
#include "Configs/ConfigVideoWidget.h"
#include "Configs/ConfigChannelTitle.h"
#include "Intervideo/webserver/appweb/appweb.h"
#include "Configs/ConfigNet.h"
#include "System/DVRDEF.H"
#include "Configs/ConfigEvents.h"
#include "Configs/ConfigWorksheet.h"
#include "ez_libs/ezutil/des.h"
#include "ez_libs/ezutil/md5.h"
#include "ez_libs/ezutil/base64.h"
#include "../Intervideo/onvif/openssl/include/openssl/aes.h"
#include "Intervideo/webserver/appweb/cJSON.h"
#include "Configs/ConfigOnvif.h"

typedef struct tagAUTH_MAP
{
	const char* uri;
	const char* auth;
}
AUTH_MAP;

//WEBWEBWEB
static AUTH_MAP emCgiToWebLanguage[] = 
{
  {"Reserved User", "100"},
  {"Reserved User'authority can't be changed", "101"},
  {"Reserved group can not be deleted", "102"},
  {"The authority large than The Group", "103"},
  {"The Group authority less than Group's users", "104"},
  {"Group has users, cannot delete", "105"},
  {"Password Not Match", "106"},
  {"Restore failed", "107"},
  {"The list is full, up to 64 IP addresses", "108"},
  {"failed", "109"},
  {"NoAuthority", "110"},
  {"Cannot add the same user", "111"},
  {"Cannot modify the same user", "112"},
  {"Cannot add the same group", "113"},
  {"Cannot modify the same group", "114"},

  {NULL,  }
};

#define UNUSED(x) (void)x

#if 0 //CGI
    #define CGI_PRINT tracef
#else
    #define CGI_PRINT
#endif

struct HttpConn;
char* strrev(char* s);


cchar* BOOL2cchar(int t);
int cchar2BOOL(cchar* s);
void Dnsrev(int *ddnsVal,char *pprimary,int size);

MprJson * GetWidgetAttribute(VIDEO_WIDGET *attribute);



void SetWidgetAttribute(VIDEO_WIDGET *attribute,MprJson *Jsonattribute);
void SetWidgetPos(VIDEO_WIDGET *attribute,MprJson *Jsonattribute);

char * ChangeTimeSection(char* buf,int len,TIMESECTION& timesection);

TIMESECTION LoadingTimeSection(cchar *ch_s);
char* LoadMap(int value,ENUM_MAP* map);
int SaveMap(cchar *t_name,ENUM_MAP* map);
char* LoadWEBMap(cchar *t_name);

void GetServer(MprJson *jsonServer,REMOTE_SERVER &Server);
void SetServer(MprJson *jsonServer,REMOTE_SERVER &Server);
MprJson* GetEventHandler(EVENT_HANDLER &hEvent,CONFIG_WORKSHEET *Worksheet);

void SetEventHandler(MprJson *mJson,EVENT_HANDLER &hEvent,CONFIG_WORKSHEET *Worksheet);

void SetOnvifInfo(OnvifUserInfo *attribute,MprJson *Jsonattribute);
MprJson * GetOnvifInfo(OnvifUserInfo *attribute);

/*! MD58DESWEB
  * \param  inStr 
  * \param  len 
  * \param  outStr 8DES
*/
void hex_md5(const char *inStr, int len, char *outStr);

/*! DES + base64 /
  * \param  type    true:   DES base64
                    false: base64DES
  * \param  inStr /, 4096
  * \param  outStr /,outStrinStr
  * \param  DESKey DES/
  * \return : <=0, /
*/
int str_Des_base64(char *inStr, char *outStr, char *DESKey, bool type);

/*! lensessionID
  * \param  str    
  * \param  len   len
  * \return : false:, true:
*/
bool genrand(char *str, int len);

/*! AES + base64 /
  * \param  type    true:   AES base64
                    false: base64AES
  * \param  inStr /, 4096
  * \param  outStr /
  * \param  AESKey AES/
  * \return : <=0, /
*/
int str_AES_base64(char *inStr, char *outStr, unsigned char *AESKey, bool type = true); 

int getChannel(char* url);

/**
 * @brief URLEncode URL
 *
 * @param str 
 * @param strSize (\0)
 * @param result 
 * @param resultSize (\0)
 *
 * @return: >0:resultstring 
 *            0: .
 */
int URLEncode(const char* str, const int strSize, char* result, const int resultSize);

/**
 * @brief URLDecode URL,
 *
 * @param str 
 * @param strSize \0
 * @param result 
 * @param resultSize (\0)
 *
 * @return: >0 result 
 *            0 
 */
int URLDecode(const char* str, const int strSize, char* result, const int resultSize);

int cJson_httpWrite(HttpConn *conn, cJSON *jsonResp);

#endif

