#ifndef __WEBUTIL__
#define __WEBUTIL__
#include <stdint.h>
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
  {"New Password Same As Old", "115"},
  {"NTP Server Cannot Be Empty", "116"},
  {"Invalid Email Address", "117"},
  {"Invalid IP Address", "118"},
  {"FTP Config Invalid", "119"},
  {"NTP Server Address ERROR","120"},
  {"Password Not Empty","121"},
  {"Subnet Mask Or Gateway Mismatch","122"},
  {"The list exists conflict of IP","123"},
  {"Insufficient permissions","124"},

  {NULL,  }
};

#define UNUSED(x) (void)x

#if 1 //CGI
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

/* src  dst strlcpy/strncpy  */
void copy_json_str(char *dst, size_t n, cchar *src);
/*  value  NULL */
cchar *json_named_value(MprJson *obj, cchar *name);

bool is_space_char(char ch);
bool is_empty_text(cchar *text);
bool is_email_placeholder(cchar *text);
bool is_email_local_char(char ch);
bool is_email_domain_char(char ch);
bool is_valid_email_addr(cchar *text);
bool is_valid_ipv4_hex(cchar *text);
bool is_valid_netcommon_ipv4_config(uint32_t cfgIp, uint32_t cfgMask, uint32_t cfgGateway);
bool is_valid_ipv6_addr(cchar *text);
bool is_valid_ntp_address(cchar *text);

void SetOnvifInfo(OnvifUserInfo *attribute,MprJson *Jsonattribute);
MprJson * GetOnvifInfo(OnvifUserInfo *attribute);

/*! MD58DESWEB
  * \param  inStr 
  * \param  len 
  * \param  outStr 8DES
*/
void hex_md5(const char *inStr, int len, char *outStr);

/*! SHA-256 64 outStr  65  */
void hex_sha256(const char *inStr, int len, char *outStr);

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

/*! CGI  AES-128-CBC + PKCS7 + Base64 OTP 
  * Base64( IV[16] || AES-128-CBC(PKCS7()) )
  * sessionDigest  SHA-256  64  16 
  * type true false  4096 outStr  8192
  *  <=0 outStr  inStr 
*/
int str_AesCbc_base64(char *inStr, char *outStr, int outCap, char *sessionDigest, bool type);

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

bool CGI_ParseDateTime(cchar *str, SYSTEM_TIME *time);
bool CGI_IsValidSystemTime(const SYSTEM_TIME *time);
bool CGI_IsTimeRangeValid(const SYSTEM_TIME *begin, const SYSTEM_TIME *end);

#ifdef FUNCTION_SUPPORT_RTSP
void writeJsonRtspMulticast(MprJson *jsonResp, const RTSP_SET &cfg);
int applyRtspMulticastFromJson(MprJson *mJson, RTSP_SET &cfg);
#endif

#endif

