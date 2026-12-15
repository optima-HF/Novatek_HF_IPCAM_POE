#include "Intervideo/webserver/WebUtil.h"
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#if defined(USEOPENSSL)
#include <openssl/evp.h>
#elif defined(USEMBDETLS)
#include "mbedtls/version.h"
#include "mbedtls/sha256.h"
#include "mbedtls/aes.h"
#endif
#include "System/AppConfig.h"
#include "Configs/ConfigOnvif.h"
#include "ez_libs/ezutil/str_opr.h"
#include <arpa/inet.h>
#include <time.h>

char* strrev(char* s)
{
    if (!s)
    {
        return s;
    }
    char* h = s;    
    char* t = s;
    char ch;
    while(*t++){};
    t--;    
    t--;    
    while(h < t)
    {
        ch = *h;
        *h++ = *t;    
        *t-- = ch;   
    }
 
    return(s);
}



//bool(int)true/false
cchar* BOOL2cchar(int t)
{
	cchar *ptr;
	ptr=(t==0)?"false":"true";
	return ptr;
}

//true/falseint(0-false,-true)
int cchar2BOOL(cchar* s)
{
	if (!s)
	{
		return 0;
	}
	return ((strcmp(s,"TRUE")==0)||(strcmp(s,"true")==0))?1:0;
}

void Dnsrev(int ddnsVal[],char *pprimary,int size)
{
		memset(ddnsVal, 0, sizeof(int)*size);
		if(pprimary==NULL)
			return ;
		char *p;
		char *saveptr; 
		p = strtok_r(pprimary, ".",&saveptr);
		for (int i = 0; i <size; i++){
			if (!p)
				break;
			ddnsVal[i] = stoi(p);
			p = strtok_r(NULL, ".",&saveptr);
		}
}


MprJson * GetWidgetAttribute(VIDEO_WIDGET *attribute)
{
	MprJson *jsonAttribute = mprCreateJson(MPR_JSON_OBJ);
	mprWriteJson(jsonAttribute, "BackColor", sfmt("0x%.8X",attribute->rgbaBackground), MPR_JSON_STRING);
	mprWriteJson(jsonAttribute, "EncodeBlend", BOOL2cchar(attribute->bEncodeBlend), MPR_JSON_FALSE);
	mprWriteJson(jsonAttribute, "FrontColor", sfmt("0x%.8X",attribute->rgbaFrontground), MPR_JSON_STRING);
	mprWriteJson(jsonAttribute, "PreviewBlend", BOOL2cchar(attribute->bPreviewBlend), MPR_JSON_FALSE);
#if 0
	MprJson *jsonRelativePos = mprCreateJson(MPR_JSON_ARRAY);
	mprWriteJsonObj(jsonRelativePos,"$",mprCreateJsonValue("0",MPR_JSON_NUMBER));
	mprWriteJsonObj(jsonRelativePos,"$",mprCreateJsonValue("0",MPR_JSON_NUMBER));
	mprWriteJsonObj(jsonRelativePos,"$",mprCreateJsonValue("0",MPR_JSON_NUMBER));
	mprWriteJsonObj(jsonRelativePos,"$",mprCreateJsonValue("0",MPR_JSON_NUMBER));
	mprWriteJsonObj(jsonAttribute, "RelativePos", jsonRelativePos);
#else	
	MprJson *jsonRelativePos = mprCreateJson(MPR_JSON_ARRAY);
	mprWriteJsonObj(jsonRelativePos,"$",mprCreateJsonValue(sfmt("%d",attribute->rcRelativePos.left),MPR_JSON_NUMBER));
	mprWriteJsonObj(jsonRelativePos,"$",mprCreateJsonValue(sfmt("%d",attribute->rcRelativePos.top),MPR_JSON_NUMBER));
	mprWriteJsonObj(jsonRelativePos,"$",mprCreateJsonValue(sfmt("%d",attribute->rcRelativePos.right),MPR_JSON_NUMBER));
	mprWriteJsonObj(jsonRelativePos,"$",mprCreateJsonValue(sfmt("%d",attribute->rcRelativePos.bottom),MPR_JSON_NUMBER));
	mprWriteJsonObj(jsonAttribute, "RelativePos", jsonRelativePos);
#endif	
	return jsonAttribute;
	
}
void SetWidgetAttribute(VIDEO_WIDGET *attribute,MprJson *Jsonattribute)
{
    cchar *val;
    if (!attribute || !Jsonattribute)
    {
        return;
    }
    val = mprReadJson(Jsonattribute,"BackColor");
    if (val) attribute->rgbaBackground=stoiradix(val,16,NULL);
    val = mprReadJson(Jsonattribute,"EncodeBlend");
    if (val) attribute->bEncodeBlend=cchar2BOOL(val);
    val = mprReadJson(Jsonattribute,"FrontColor");
    if (val) attribute->rgbaFrontground=stoiradix(val,16,NULL);
    val = mprReadJson(Jsonattribute,"PreviewBlend");
    if (val) attribute->bPreviewBlend=cchar2BOOL(val);

    //  SetWidgetPos 
    #if 0 
    MprJson *JsonRelativePos=mprReadJsonObj(Jsonattribute,"RelativePos");
    attribute->rcRelativePos.left=stoi(mprReadJson(JsonRelativePos,"0"));
    attribute->rcRelativePos.top=stoi(mprReadJson(JsonRelativePos,"1"));
    attribute->rcRelativePos.right=stoi(mprReadJson(JsonRelativePos,"2"));
    attribute->rcRelativePos.bottom=stoi(mprReadJson(JsonRelativePos,"3"));	
    #endif
}

// 
void SetWidgetPos(VIDEO_WIDGET *attribute,MprJson *Jsonattribute)
{
	cchar *val;
	if (!attribute)
	{
		return;
	}
	// 0-8192
	MprJson *JsonRelativePos=mprReadJsonObj(Jsonattribute,"RelativePos");
	if(JsonRelativePos)
	{
		val = mprReadJson(JsonRelativePos, sfmt("%d", 0));
		if (val) attribute->rcRelativePos.left=stoi(val);
		val = mprReadJson(JsonRelativePos, sfmt("%d", 1));
		if (val) attribute->rcRelativePos.top=stoi(val);
		val = mprReadJson(JsonRelativePos, sfmt("%d", 2));
		if (val) attribute->rcRelativePos.right=stoi(val);
		val = mprReadJson(JsonRelativePos, sfmt("%d", 3));
		if (val) attribute->rcRelativePos.bottom=stoi(val);
	}
}

void SetOnvifInfo(OnvifUserInfo *attribute,MprJson *Jsonattribute)
{	
	// const char* p  = mprReadJson(Jsonattribute, "Username");
	// if(p)
	// {
	// 	strncpy(attribute->Username, p, 64);
	// }
	// p  = mprReadJson(Jsonattribute, "Password");
	// if(p)
	// {
	// 	strncpy(attribute->Password, p, 64);
	// }
	// attribute->UserLevel=stoi(mprReadJson(Jsonattribute,"UserLevel"));

}

MprJson * GetOnvifInfo(OnvifUserInfo *attribute)
{	
	MprJson *jsonAttribute = mprCreateJson(MPR_JSON_OBJ);
	mprWriteJson(jsonAttribute, "Username", sfmt("%s",attribute->Username), MPR_JSON_STRING);
	mprWriteJson(jsonAttribute, "Password", sfmt("%s",attribute->Username), MPR_JSON_STRING);
	mprWriteJson(jsonAttribute, "UserLevel", sfmt("%d",attribute->UserLevel), MPR_JSON_NUMBER);
	// attribute->UserLevel=stoi(mprReadJson(Jsonattribute,"UserLevel"));

	return jsonAttribute;
}

char * ChangeTimeSection(char* buf,int len,TIMESECTION& timesection)
{
	snprintf(buf,len -1,
			"%d %02d:%02d:%02d-%02d:%02d:%02d",
			timesection.enable,
			timesection.startHour,
			timesection.startMinute,
			timesection.startSecond,
			timesection.endHour,
			timesection.endMinute,
			timesection.endSecond);
	return buf;
}
TIMESECTION LoadingTimeSection(cchar *ch_s)
{
	TIMESECTION	timesection;
	memset(&timesection, 0, sizeof(timesection));
	if (!ch_s)
	{
		return timesection;
	}
	sscanf(ch_s,
			"%01d %02d:%02d:%02d-%02d:%02d:%02d",
			&timesection.enable,
			&timesection.startHour,
			&timesection.startMinute,
			&timesection.startSecond,
			&timesection.endHour,
			&timesection.endMinute,
			&timesection.endSecond);
	return timesection;
	
}
char* LoadMap(int value,ENUM_MAP* map)
{
	while(map->name)
	{
		if(map->value==value)
		{
			return (char*)map->name;	
		}
		map++;
	}
	return NULL;
}
int SaveMap(cchar *t_name,ENUM_MAP* map)
{
	if (!t_name || !map)
	{
		return -999;
	}
	char *name=(char*)t_name;
	while(map->name)
	{
		if(!strcmp(name,map->name))
		{
			return map->value;	
		}
		map++;
	}
	return -999;
}

char* LoadWEBMap(cchar *t_name)
{
	if (!t_name)
	{
		return (char *)"";
	}
	int logotype = AppConfig::instance()->getNumber("Global.ShowLogo", 0);
	if (0 == logotype)
	{	
    	AUTH_MAP *map = emCgiToWebLanguage;
		char *name=(char*)t_name;
		while(map->uri)
		{
			if(!strcmp(name,map->uri))
			{
				return (char*)map->auth;	
			}
			map++;
		}
		return name;
	}
	else
	{
		return (char*)t_name;
	}
}

bool is_space_char(char ch)
{
	return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

bool is_empty_text(cchar *text)
{
	if (!text)
	{
		return true;
	}
	while (*text)
	{
		if (!is_space_char(*text))
		{
			return false;
		}
		++text;
	}
	return true;
}

bool is_email_placeholder(cchar *text)
{
	if (!text)
	{
		return true;
	}
	return !strcmp(text, "none") || !strcmp(text, "none@xx.com") || !strcmp(text, "none@xxx.com");
}

bool is_email_local_char(char ch)
{
	if (ch >= 'a' && ch <= 'z') return true;
	if (ch >= 'A' && ch <= 'Z') return true;
	if (ch >= '0' && ch <= '9') return true;
	return ch == '.' || ch == '_' || ch == '%' || ch == '+' || ch == '-';
}

bool is_email_domain_char(char ch)
{
	if (ch >= 'a' && ch <= 'z') return true;
	if (ch >= 'A' && ch <= 'Z') return true;
	if (ch >= '0' && ch <= '9') return true;
	return ch == '.' || ch == '-' || ch == '_';
}

bool is_valid_email_addr(cchar *text)
{
	if (!text)
	{
		return false;
	}

	int len = strnlen(text, EMAIL_ADDR_LEN);
	if (len <= 0 || len >= EMAIL_ADDR_LEN)
	{
		return false;
	}
	if (is_space_char(text[0]) || is_space_char(text[len - 1]))
	{
		return false;
	}

	const char *at = strchr(text, '@');
	if (!at || at == text || *(at + 1) == '\0')
	{
		return false;
	}
	if (strchr(at + 1, '@'))
	{
		return false;
	}

	for (const char *p = text; p < at; ++p)
	{
		if (!is_email_local_char(*p))
		{
			return false;
		}
	}

	const char *domain = at + 1;
	bool hasDot = false;
	for (const char *p = domain; *p; ++p)
	{
		if (!is_email_domain_char(*p))
		{
			return false;
		}
		if (*p == '.')
		{
			if (p == domain || *(p + 1) == '\0' || *(p - 1) == '.')
			{
				return false;
			}
			hasDot = true;
		}
	}
	return hasDot;
}

bool is_valid_ipv4_hex(cchar *text)
{
	if (!text)
	{
		return false;
	}

	int len = strnlen(text, 11);
	if (len != 10)
	{
		return false;
	}
	if (!((text[0] == '0') && (text[1] == 'x' || text[1] == 'X')))
	{
		return false;
	}

	for (int i = 2; i < 10; ++i)
	{
		char ch = text[i];
		if (!((ch >= '0' && ch <= '9') || (ch >= 'a' && ch <= 'f') || (ch >= 'A' && ch <= 'F')))
		{
			return false;
		}
	}

	return true;
}

bool is_valid_ntp_address(const char *text)
{
	if (!text)
        return false;

    int len = strnlen(text, 256);
    if (len < 1 || len > 255)
        return false;

    if (text[0] == '.' || text[0] == '-' || text[0] == ':')
        return false;
    if (text[len - 1] == '.' || text[len - 1] == '-' || text[len - 1] == ':')
        return false;

    int double_colon_count = 0;
    bool has_dot_or_colon = false; 

    for (int i = 0; i < len; ++i)
    {
        unsigned char ch = (unsigned char)text[i];

        if (!isalnum(ch) && ch != '.' && ch != '-' && ch != ':')
            return false;

        if (ch == '.' || ch == ':')
            has_dot_or_colon = true;

        if (i > 0 && text[i] == '.' && text[i - 1] == '.')
            return false;

        if (i > 0 && text[i] == '-' && text[i - 1] == '-')
            return false;

        if (ch == ':' && i > 0 && text[i - 1] == ':')
        {
            double_colon_count++;
            if (double_colon_count > 1)
                return false;
        }
    }

    if (!has_dot_or_colon)
        return false;

    return true;
}

bool is_valid_ipv6_addr(cchar *text)
{
	if (!text || is_empty_text(text))
	{
		return false;
	}

	struct in6_addr addr;
	memset(&addr, 0, sizeof(addr));
	return inet_pton(AF_INET6, text, &addr) == 1;
}

void GetServer(MprJson *jsonServer,REMOTE_SERVER &Server)
{
	mprWriteJson(jsonServer, "Address", sfmt("0x%.8X",Server.ip.l), MPR_JSON_STRING);
	mprWriteJson(jsonServer, "Anonymity", BOOL2cchar(Server.Anonymity), MPR_JSON_FALSE);
	mprWriteJson(jsonServer, "Name", sfmt("%s",Server.ServerName), MPR_JSON_STRING);
	mprWriteJson(jsonServer, "Password", sfmt("%s",Server.Password), MPR_JSON_STRING);
	mprWriteJson(jsonServer, "Port", sfmt("%d",Server.Port), MPR_JSON_NUMBER);
	mprWriteJson(jsonServer, "UserName", Server.UserName, MPR_JSON_STRING);

}
void SetServer(MprJson *jsonServer,REMOTE_SERVER &Server)
{
	cchar *val;
	if (!jsonServer)
	{
		return;
	}
	val = mprReadJson(jsonServer,"Address");
	if (val) Server.ip.l=stoiradix(val,16,NULL);
	val = mprReadJson(jsonServer,"Anonymity");
	if (val) Server.Anonymity=cchar2BOOL(val);
	val = mprReadJson(jsonServer,"Name");
	if (val) strlcpy(Server.ServerName,val,sizeof(Server.ServerName));
	val = mprReadJson(jsonServer,"Password");
	if (val) strlcpy(Server.Password,val,sizeof(Server.Password));
	val = mprReadJson(jsonServer,"Port");
	if (val) Server.Port=stoi(val);
	val = mprReadJson(jsonServer,"UserName");
	if (val) strlcpy(Server.UserName,val,sizeof(Server.UserName));
}

void copy_json_str(char *dst, size_t n, cchar *src)
{
	if (!dst || n == 0 || !src)
	{
		return;
	}
	strlcpy(dst, src, n);
}

cchar *json_named_value(MprJson *obj, cchar *name)
{
	MprJson *item = mprReadJsonObj(obj, name);
	if (!item || !item->value)
	{
		return NULL;
	}
	return item->value;
}

MprJson* GetEventHandler(EVENT_HANDLER &hEvent,CONFIG_WORKSHEET *Worksheet)
{
	MprJson *jsonEventHandler = mprCreateJson(MPR_JSON_OBJ);
	mprWriteJson(jsonEventHandler, "AlarmInfo","", MPR_JSON_STRING);//
	mprWriteJson(jsonEventHandler, "AlarmOutEnable", BOOL2cchar(hEvent.bAlarmOutEn), MPR_JSON_FALSE);
	mprWriteJson(jsonEventHandler, "AlarmOutLatch", sfmt("%d",hEvent.iAOLatch), MPR_JSON_NUMBER);
	mprWriteJson(jsonEventHandler, "AlarmOutMask",sfmt("0x%.8X",hEvent.dwAlarmOut), MPR_JSON_STRING);
	mprWriteJson(jsonEventHandler, "BeepEnable",  BOOL2cchar(hEvent.bBeep), MPR_JSON_FALSE);
	mprWriteJson(jsonEventHandler, "EventLatch", sfmt("%d",hEvent.iEventLatch), MPR_JSON_NUMBER);
	mprWriteJson(jsonEventHandler, "FTPEnable", BOOL2cchar(hEvent.bFTP), MPR_JSON_FALSE);
	mprWriteJson(jsonEventHandler, "LogEnable",  BOOL2cchar(hEvent.bLog), MPR_JSON_FALSE);
	mprWriteJson(jsonEventHandler, "MailEnable", BOOL2cchar(hEvent.bMail), MPR_JSON_FALSE);
	mprWriteJson(jsonEventHandler, "AttachPicEnable", BOOL2cchar(hEvent.bAttachPicEn), MPR_JSON_FALSE);
	mprWriteJson(jsonEventHandler, "MatrixEnable", BOOL2cchar(hEvent.bMatrixEn), MPR_JSON_FALSE);
	mprWriteJson(jsonEventHandler, "MatrixMask",  sfmt("0x%.8X",hEvent.dwMatrix), MPR_JSON_STRING);
	mprWriteJson(jsonEventHandler, "MessageEnable", BOOL2cchar(hEvent.bMessage), MPR_JSON_FALSE);
	mprWriteJson(jsonEventHandler, "MsgtoNetEnable", BOOL2cchar(hEvent.bMessagetoNet), MPR_JSON_FALSE);
	mprWriteJson(jsonEventHandler, "MultimediaMsgEnable", "false", MPR_JSON_FALSE);//
	mprWriteJson(jsonEventHandler, "PtzEnable",BOOL2cchar(hEvent.bPtzEn), MPR_JSON_FALSE);
	MprJson *jsonPtzLink = mprCreateJson(MPR_JSON_ARRAY);
	for(int i=0;i<N_SYS_CH;i++)
    {
        MprJson *jsonItem = mprCreateJson(MPR_JSON_ARRAY);
        mprWriteJsonObj(jsonItem,"$",mprCreateJsonValue(LoadMap(hEvent.PtzLink[i].iType,emPTZLinkType),MPR_JSON_STRING));
        mprWriteJsonObj(jsonItem,"$",mprCreateJsonValue(sfmt("%d",hEvent.PtzLink[i].iValue),MPR_JSON_NUMBER));
        mprWriteJsonObj(jsonPtzLink,"$",jsonItem);
    }
	mprWriteJsonObj(jsonEventHandler, "PtzLink", jsonPtzLink);
	mprWriteJson(jsonEventHandler, "RecordEnable", BOOL2cchar(hEvent.bRecordEn), MPR_JSON_FALSE);
	mprWriteJson(jsonEventHandler, "RecordLatch", sfmt("%d",hEvent.iRecordLatch), MPR_JSON_NUMBER);
	mprWriteJson(jsonEventHandler, "RecordMask",sfmt("0x%.8X",hEvent.dwRecord), MPR_JSON_STRING);
	mprWriteJson(jsonEventHandler, "ShortMsgEnable", "false", MPR_JSON_FALSE);//
	mprWriteJson(jsonEventHandler, "ShowInfo", "false", MPR_JSON_FALSE);//
	mprWriteJson(jsonEventHandler, "ShowInfoMask", "0x00000000", MPR_JSON_STRING);//
	mprWriteJson(jsonEventHandler, "SnapEnable",   BOOL2cchar(hEvent.bSnapEn), MPR_JSON_FALSE);
	mprWriteJson(jsonEventHandler, "SnapShotMask", sfmt("0x%.8X",hEvent.dwSnapShot), MPR_JSON_STRING);
	char buf[50];
	if(Worksheet!=NULL)
	{
		MprJson *jsonTimeSection = mprCreateJson(MPR_JSON_ARRAY);
		for(int i=0;i<N_WEEKS;i++)
		{
            MprJson *jsonItem = mprCreateJson(MPR_JSON_ARRAY);
            for(int j=0;j<N_UI_TSECT;j++)
            {
                memset(buf, 0, sizeof(buf));
            	mprWriteJsonObj(jsonItem,"$",mprCreateJsonValue(ChangeTimeSection(buf,sizeof(buf),Worksheet->tsSchedule[i][j]),MPR_JSON_STRING));
            	
            }
            mprWriteJsonObj(jsonTimeSection,"$",jsonItem);
		}
		mprWriteJsonObj(jsonEventHandler, "TimeSection", jsonTimeSection);
	}

	mprWriteJson(jsonEventHandler, "TipEnable",BOOL2cchar( hEvent.bTip), MPR_JSON_FALSE);
	mprWriteJson(jsonEventHandler, "TourEnable", BOOL2cchar(hEvent.bTourEn), MPR_JSON_FALSE);
	mprWriteJson(jsonEventHandler, "TourMask", sfmt("0x%.8X",hEvent.dwTour), MPR_JSON_STRING);
	mprWriteJson(jsonEventHandler, "VoiceEnable", BOOL2cchar(hEvent.bVoice), MPR_JSON_FALSE);
	mprWriteJson(jsonEventHandler, "bLightEn", BOOL2cchar(hEvent.bLightEn), MPR_JSON_FALSE);
	
	return jsonEventHandler;

}

void SetEventHandler(MprJson *mJson,EVENT_HANDLER &hEvent,CONFIG_WORKSHEET *Worksheet)
{
	int i,j;
	cchar *val;
	if (!mJson)
	{
		return;
	}
	/*  */
	val = mprReadJson(mJson,"AlarmOutEnable");
	if (val) hEvent.bAlarmOutEn=cchar2BOOL(val);
	val = mprReadJson(mJson,"AlarmOutLatch");
	if (val) hEvent.iAOLatch=stoi(val);
	val = mprReadJson(mJson,"AlarmOutMask");
	if (val) hEvent.dwAlarmOut=stoiradix(val,16,NULL);
	val = mprReadJson(mJson,"BeepEnable");
	if (val) hEvent.bBeep=cchar2BOOL(val);
	val = mprReadJson(mJson,"EventLatch");
	if (val) hEvent.iEventLatch=stoi(val);
	val = mprReadJson(mJson,"FTPEnable");
	if (val) hEvent.bFTP=cchar2BOOL(val);
	val = mprReadJson(mJson,"LogEnable");
	if (val) hEvent.bLog=cchar2BOOL(val);
	val = mprReadJson(mJson,"MailEnable");
	if (val) hEvent.bMail=cchar2BOOL(val);
	val = mprReadJson(mJson,"AttachPicEnable");
	if (val) hEvent.bAttachPicEn=cchar2BOOL(val);
	val = mprReadJson(mJson,"MatrixEnable");
	if (val) hEvent.bMatrixEn=cchar2BOOL(val);
	val = mprReadJson(mJson,"MatrixMask");
	if (val) hEvent.dwMatrix=stoiradix(val,16,NULL);
	val = mprReadJson(mJson,"MessageEnable");
	if (val) hEvent.bMessage=cchar2BOOL(val);
	val = mprReadJson(mJson,"MsgtoNetEnable");
	if (val) hEvent.bMessagetoNet=cchar2BOOL(val);
	val = mprReadJson(mJson,"PtzEnable");
	if (val) hEvent.bPtzEn=cchar2BOOL(val);
	MprJson *jsonPtzLink=mprReadJsonObj(mJson,"PtzLink");
	if (jsonPtzLink)
	{
		for(i=0;i<N_SYS_CH;i++)
		{
			MprJson *JsonItem=mprReadJsonObj(jsonPtzLink,sfmt("%d",i));
			if (!JsonItem)
			{
				continue;
			}
			MprJson *typeItem=mprReadJsonObj(JsonItem,"0");
			MprJson *valueItem=mprReadJsonObj(JsonItem,"1");
			if (typeItem && typeItem->value)
			{
				hEvent.PtzLink[i].iType=SaveMap(typeItem->value,emPTZLinkType);
			}
			if (valueItem && valueItem->value)
			{
				hEvent.PtzLink[i].iValue=stoi(valueItem->value);
			}
		}
	}
	val = mprReadJson(mJson,"RecordEnable");
	if (val) hEvent.bRecordEn=cchar2BOOL(val);
	val = mprReadJson(mJson,"RecordLatch");
	if (val) hEvent.iRecordLatch=stoi(val);
	val = mprReadJson(mJson,"RecordMask");
	if (val) hEvent.dwRecord=stoiradix(val,16,NULL);
	val = mprReadJson(mJson,"SnapEnable");
	if (val) hEvent.bSnapEn=cchar2BOOL(val);
	val = mprReadJson(mJson,"SnapShotMask");
	if (val) hEvent.dwSnapShot=stoiradix(val,16,NULL);
	MprJson *jsonTimeSection=mprReadJsonObj(mJson,"TimeSection");
	if(Worksheet != NULL && jsonTimeSection)
	{
		for(i=0;i<N_WEEKS;i++)
		{
			MprJson *JsonItem=mprReadJsonObj(jsonTimeSection,sfmt("%d",i));
			if (!JsonItem)
			{
				continue;
			}
			for(j=0;j<N_UI_TSECT;j++)
			{
				MprJson *slot=mprReadJsonObj(JsonItem,sfmt("%d",j));
				if (!slot || !slot->value)
				{
					continue;
				}
				Worksheet->tsSchedule[i][j]=LoadingTimeSection(slot->value);
			}
		}
	}
	val = mprReadJson(mJson,"TipEnable");
	if (val) hEvent.bTip=cchar2BOOL(val);
	val = mprReadJson(mJson,"TourEnable");
	if (val) hEvent.bTourEn=cchar2BOOL(val);
	val = mprReadJson(mJson,"TourMask");
	if (val) hEvent.dwTour=stoiradix(val,16,NULL);
	val = mprReadJson(mJson,"VoiceEnable");
	if (val) hEvent.bVoice=cchar2BOOL(val);
	val = mprReadJson(mJson,"bLightEn");
	if (val) hEvent.bLightEn=cchar2BOOL(val);
}


void hex_md5(const char *inStr, int len, char *outStr)
{

    char result[64];
    memset(result, 0, sizeof(result));

    MD5_CTX context;
	MD5Init(&context);
	MD5Update(&context, (uint8 *)inStr, len);
	MD5Final((uint8 *)result, &context);

	for(int i=0;i<=7;i++){
		outStr[i]=((result[2*i]+result[2*i+1])%62);
		if(((signed char)outStr[i]>=0)&&((signed char)outStr[i]<=9))
		{
			outStr[i]+=48;
		}
		else
		{
			if(((signed char)outStr[i]>=10)&&((signed char)outStr[i]<=35))
			{
				outStr[i]+=55;
			}
			else
			{
				outStr[i]+=61;
			}
		}
	}  
    return;
}

void hex_sha256(const char *inStr, int len, char *outStr)
{
    unsigned char hash[32];

    if (!outStr)
    {
        return;
    }
    outStr[0] = '\0';
    if (!inStr || len < 0)
    {
        return;
    }
    memset(hash, 0, sizeof(hash));

#if defined(USEOPENSSL)
    unsigned int hashLen = 0;
    EVP_MD_CTX *mdctx = EVP_MD_CTX_new();
    if (!mdctx)
    {
        return;
    }
    if (EVP_DigestInit_ex(mdctx, EVP_sha256(), NULL) != 1
        || EVP_DigestUpdate(mdctx, inStr, (size_t)len) != 1
        || EVP_DigestFinal_ex(mdctx, hash, &hashLen) != 1
        || hashLen != 32)
    {
        EVP_MD_CTX_free(mdctx);
        return;
    }
    EVP_MD_CTX_free(mdctx);
#elif defined(USEMBDETLS)
#if MBEDTLS_VERSION_NUMBER >= 0x03000000
    if (mbedtls_sha256((const unsigned char *)inStr, (size_t)len, hash, 0) != 0)
    {
        return;
    }
#else
    if (mbedtls_sha256_ret((const unsigned char *)inStr, (size_t)len, hash, 0) != 0)
    {
        return;
    }
#endif
#else
    return;
#endif

    for (unsigned int i = 0; i < 32; i++)
    {
        snprintf(outStr + (i * 2), 3, "%02x", hash[i]);
    }
}

static int web_aes_hex_nibble(char c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

/* sessionDigest  SHA-256  64 AES-128  16  */
static int web_aes_key_from_digest(const char *digest, unsigned char key[16])
{
    if (!digest)
    {
        return -1;
    }
    for (int i = 0; i < 16; i++)
    {
        int hi = web_aes_hex_nibble(digest[i * 2]);
        int lo = web_aes_hex_nibble(digest[i * 2 + 1]);
        if (hi < 0 || lo < 0)
        {
            return -1;
        }
        key[i] = (unsigned char)((hi << 4) | lo);
    }
    return 0;
}

static int web_aes_random(unsigned char *buf, int len)
{
    int fd;
    int got = 0;

    if (!buf || len <= 0)
    {
        return -1;
    }
    fd = open("/dev/hwrng", O_RDONLY);
    if (fd < 0)
    {
        return -1;
    }
    while (got < len)
    {
        ssize_t n = read(fd, buf + got, (size_t)(len - got));
        if (n < 0)
        {
            close(fd);
            return -1;
        }
        if (n == 0)
        {
            break;
        }
        got += (int)n;
    }
    close(fd);
    return got == len ? 0 : -1;
}

static int web_aes128_cbc(const unsigned char *key, unsigned char iv[16],
    const unsigned char *in, unsigned char *out, int len, int enc)
{
#if defined(USEOPENSSL)
    AES_KEY aes;
    int rc = enc ? AES_set_encrypt_key(key, 128, &aes)
                 : AES_set_decrypt_key(key, 128, &aes);
    if (rc != 0)
    {
        return -1;
    }
    AES_cbc_encrypt(in, out, (size_t)len, &aes, iv, enc ? AES_ENCRYPT : AES_DECRYPT);
    return 0;
#elif defined(USEMBDETLS)
    mbedtls_aes_context ctx;
    int rc;
    mbedtls_aes_init(&ctx);
    rc = enc ? mbedtls_aes_setkey_enc(&ctx, key, 128)
             : mbedtls_aes_setkey_dec(&ctx, key, 128);
    if (rc != 0)
    {
        mbedtls_aes_free(&ctx);
        return -1;
    }
    rc = mbedtls_aes_crypt_cbc(&ctx, enc ? MBEDTLS_AES_ENCRYPT : MBEDTLS_AES_DECRYPT,
        (size_t)len, iv, in, out);
    mbedtls_aes_free(&ctx);
    return rc == 0 ? 0 : -1;
#else
    (void)key;
    (void)iv;
    (void)in;
    (void)out;
    (void)len;
    (void)enc;
    return -1;
#endif
}

int str_AesCbc_base64(char *inStr, char *outStr, int outCap, char *sessionDigest, bool type)
{
    unsigned char key[16];
    unsigned char iv[16];
    /*  4096PKCS7  16 16  IV */
    unsigned char plainBuf[4096 + 16];
    /*  1 ez_base64decode  '\0' */
    unsigned char cryptBuf[16 + 4096 + 16 + 1];
    int plainLen;
    int cryptLen;
    int off;

    if (!inStr || !outStr || outCap <= 1 || !sessionDigest)
    {
        return -1;
    }
    if (web_aes_key_from_digest(sessionDigest, key) != 0)
    {
        return -1;
    }

    if (type)
    {
        plainLen = (int)strnlen(inStr, 4096);
        if (plainLen >= 4096)
        {
            return -1;
        }
        memcpy_s(plainBuf, sizeof(plainBuf), inStr, (size_t)plainLen);
        {
            int pad = 16 - (plainLen % 16);
            if (plainLen + pad > (int)sizeof(plainBuf))
            {
                return -1;
            }
            memset(plainBuf + plainLen, pad, (size_t)pad);
            plainLen += pad;
        }
        if (web_aes_random(iv, 16) != 0)
        {
            return -1;
        }
        memcpy_s(cryptBuf, sizeof(cryptBuf), iv, 16);
        if (web_aes128_cbc(key, iv, plainBuf, cryptBuf + 16, plainLen, 1) != 0)
        {
            return -1;
        }
        cryptLen = 16 + plainLen;
        if (((cryptLen + 2) / 3) * 4 + 1 > outCap)
        {
            return -1;
        }
        off = ez_base64encode(outStr, (const char *)cryptBuf, cryptLen);
        if (off <= 1)
        {
            return -1;
        }
        off -= 1;
        outStr[off] = '\0';
        return off;
    }

    /* 4128  Base64  5504 ez_base64decode  cryptBuf */
    if (strnlen(inStr, 5505) >= 5505)
    {
        return -1;
    }
    cryptLen = ez_base64decode((char *)cryptBuf, inStr);
    if (cryptLen <= 16 || cryptLen > (int)sizeof(cryptBuf) || ((cryptLen - 16) % 16) != 0)
    {
        return -1;
    }
    memcpy_s(iv, sizeof(iv), cryptBuf, 16);
    if (web_aes128_cbc(key, iv, cryptBuf + 16, plainBuf, cryptLen - 16, 0) != 0)
    {
        return -1;
    }
    {
        int pad = plainBuf[cryptLen - 16 - 1];
        int i;
        if (pad < 1 || pad > 16)
        {
            return -1;
        }
        for (i = 0; i < pad; i++)
        {
            if (plainBuf[cryptLen - 16 - 1 - i] != (unsigned char)pad)
            {
                return -1;
            }
        }
        plainLen = cryptLen - 16 - pad;
    }
    if (plainLen < 0 || plainLen >= outCap)
    {
        return -1;
    }
    if (plainLen > 0)
    {
        memcpy_s(outStr, (size_t)outCap, plainBuf, (size_t)plainLen);
    }
    outStr[plainLen] = '\0';
    return plainLen;
}


int str_Des_base64(char *inStr, char *outStr, char *DESKey, bool type) 
{

    if (strnlen(inStr,4096) >= 4096)
        return -1;

    //char DESKey[16] = "nTBCS19C"; 
    //memset(DESKey, 0, sizeof(DESKey));
    //hex_md5(userPass, strlen(userPass), DESKey);

    char inStrBuf[4096];
    char outStrBuf[4096];
    memset(inStrBuf, 0, sizeof(inStrBuf));
    memset(outStrBuf, 0, sizeof(outStrBuf));

    int inStrlen = 0;
    if (type){
        strlcpy(inStrBuf, inStr, sizeof(inStrBuf));
        inStrlen = strnlen(inStrBuf,sizeof(inStrBuf));
    }
    else
        inStrlen = ez_base64decode(inStrBuf, inStr);    
    
    int orglen = 0;
    //8 byte align: 921 -> 928
    if (!(orglen=(inStrlen+7)&0xfffffff8))
        return -1;

    char inDes[64];
    char outDes[64];
    char *ptr = inStrBuf;
    int off = 0;
    for(int i=0,j=orglen>>3;i<j;++i){
        off =8*i;
        memset(outDes, 0, sizeof(outDes));
        memset(inDes, 0, sizeof(inDes));
        memcpy_s(inDes,sizeof(inDes), ptr+off, 8);

        if (type)
            DesEncrypt(outDes, inDes, 8, DESKey, 8);
        else
            DesDecrypt(outDes, inDes, 8, DESKey, 8);
        
        memcpy_s(outStrBuf+off,8, outDes, 8);
    }
   
    off = off + 8;
    if (type){
        off = ez_base64encode(outStr, outStrBuf, off);
        off -= 1;
        *(outStr+off) = '\0';
    }
    else{
        memcpy_s(outStr,off, outStrBuf, off);
        *(outStr+off) = '\0';
    }
  
    return off;
}

int OnGetRandom( char *output, size_t output_len)
{
    int fd;
    ssize_t ret;
    size_t total_read = 0;
	size_t bytes_needed = 0; //,snprintf"\0"
    unsigned char temp_buf[256]={0};
    if (!output || output_len == 0) 
	{
        return -1;
    }
    fd = open("/dev/hwrng", O_RDONLY);
    if (fd < 0) 
    {
        printf(" func:%s line:%d  get hwrng failed \n\033[0m",__func__,__LINE__);
        return -1;
    }

	bytes_needed = output_len / 2;

    while (total_read < bytes_needed) 
	{
        ret = read(fd, temp_buf + total_read, bytes_needed - total_read);
        if (ret < 0) 
		{
            close(fd);
            return -1;
        }
        if (ret == 0) 
			break; 
        total_read += ret;
    }
    close(fd);

	int i = 0;
	while(i < total_read)
	{
		snprintf(output + i*2, output_len - (i*2),"%02x", temp_buf[i]);
		i++;
	}

    return 0;
}
bool genrand(char *str, int len)
{
	if(OnGetRandom(str,len) == 0)
    {
		return true;
	}
	else
	{
		return false;
	}
	#if 0
    char chr[] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9',
        'A', 'B', 'C', 'D', 'E', 'F', 'G', 
        'H', 'I', 'J', 'K', 'L', 'M', 'N',
        'O', 'P', 'Q', 'R', 'S', 'T', 
        'U', 'V', 'W', 'X', 'Y', 'Z',
        'a', 'b', 'c', 'd', 'e', 'f', 'g',
        'h', 'i', 'j', 'k', 'l', 'm', 'n',
        'o', 'p', 'q', 'r', 's', 't', 
        'u', 'v', 'w', 'x', 'y', 'z'};
 
	static unsigned int count = 0;
	count++;
	if((count >= ~(unsigned int)0/2) || count <=0)
		count = 1;

    srand((time(NULL)+count*60*30));

	char *ptr = str;
    for (int i=0; i<len; i++) {
        int idx = rand()%62;
        *ptr = chr[idx];
		ptr++;
    }
	*ptr = '\0';
    
    return true;
	#endif
}

int str_AES_base64(char *inStr, char *outStr, unsigned char *AESKey, bool type) 
{

#if defined(USEOPENSSL) 
    if (strnlen(inStr,4096) >= 4096)
        return -1;

    //unsigned char AESKey[16]; 
    //memset(AESKey, 0, sizeof(AESKey));
    //hex_md5("wjaipcam", 8, (char *)AESKey);

    AES_KEY key;
    if(type)
        AES_set_encrypt_key(AESKey, 128, &key);
    else
        AES_set_decrypt_key(AESKey, 128, &key);

    char inStrBuf[4096];
    char outStrBuf[4096];
    memset(inStrBuf, 0, sizeof(inStrBuf));
    memset(outStrBuf, 0, sizeof(outStrBuf));
  
    int inStrlen = 0;
    if (type){
        //memcpy(inStrBuf, inStr, sizeof(inStrBuf));
        strlcpy(inStrBuf, inStr, sizeof(inStrBuf));
        inStrlen = strnlen(inStrBuf,sizeof(inStrBuf)); 
    }
    else{
        inStrlen = ez_base64decode(inStrBuf, inStr);   
    }
    
    int orglen = 0;
    //16 byte align: 6 -> 16
    if (!(orglen=(inStrlen+15)&0xfffffff0))
        return -1;
 
    unsigned char inDes[16];
    unsigned char outDes[16];
    char *ptr = inStrBuf;
    int off = 0;
    for(int i=0,j=orglen>>4;i<j;++i){
        off =16*i;
        memset(outDes, 0, sizeof(outDes));
        memset(inDes, 0, sizeof(inDes));
        memcpy_s(inDes,16, ptr+off, 16);  
  
        if (type)
            AES_encrypt(inDes, outDes, &key);
        else
            AES_decrypt(inDes, outDes, &key);
        
        memcpy_s(outStrBuf+off,16, outDes, 16);
    }
    off = off + 16;
  
    if (type){
        off = ez_base64encode(outStr, outStrBuf, off);
        off -= 1; 
        *(outStr+off) = '\0';
    }
    else{
        memcpy_s(outStr,off, outStrBuf, off);
        *(outStr+off) = '\0';
    }
  
    return off;
	#endif
	return 0;
}

int getChannel(char* url)
{
    char *pos=strrchr(url,'/')+1;
    return stoi(pos);
}

int hex2num(char c)
{
    if (c>='0' && c<='9') return c - '0';
    if (c>='a' && c<='z') return c - 'a' + 10;//+10:16a10
    if (c>='A' && c<='Z') return c - 'A' + 10;
    
    tracef("unexpected char: %c", c);
    return '0';
}

int URLEncode(const char* str, const int strSize, char* result, const int resultSize)
{
    int i;
    int j = 0;//for result index
    char ch;
 
    if ((str==NULL) || (result==NULL) || (strSize<=0) || (resultSize<=0)) {
        return 0;
    }
 
    for ( i=0; (i<strSize)&&(j<resultSize); ++i) {
        ch = str[i];
        if (((ch>='A') && (ch<'Z')) ||
            ((ch>='a') && (ch<'z')) ||
            ((ch>='0') && (ch<'9'))) {
            result[j++] = ch;
        } else if (ch == ' ') {
            result[j++] = '+';
        } else if (ch == '.' || ch == '-' || ch == '_' || ch == '*') {
            result[j++] = ch;
        } else {
            if (j+3 < resultSize) {
                snprintf(result+j,resultSize-j-1, "%%%02X", (unsigned char)ch);
                j += 3;
            } else {
                return 0;
            }
        }
    }
 
    result[j] = '\0';
    return j;
}
 
int URLDecode(const char* str, const int strSize, char* result, const int resultSize)
{
    char ch,ch1,ch2;
    int i;
    int j = 0;//record result index
 
    if ((str==NULL) || (result==NULL) || (strSize<=0) || (resultSize<=0)) {
        return 0;
    }
 
    for ( i=0; (i<strSize) && (j<resultSize); ++i) {
        ch = str[i];
        switch (ch) {
            case '+':
                result[j++] = ' ';
                break;
            case '%':
                if (i+2<strSize) {
                    ch1 = hex2num(str[i+1]);//4
                    ch2 = hex2num(str[i+2]);//4
                    if ((ch1!='0') && (ch2!='0'))
                        result[j++] = (char)((ch1<<4) | ch2);
                    i += 2;
                    break;
                } else {
                    break;
                }
            default:
                result[j++] = ch;
                break;
        }
    }
    
    result[j] = 0;
    return j;
}

static int days_in_month(int year, int month)
{
    static const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (month < 1 || month > 12)
    {
        return 0;
    }

    int maxDay = days[month - 1];
    if (month == 2)
    {
        bool leap = ((year % 4 == 0) && (year % 100 != 0)) || (year % 400 == 0);
        if (leap)
        {
            maxDay = 29;
        }
    }
    return maxDay;
}

bool CGI_IsValidSystemTime(const SYSTEM_TIME *time)
{
    if (time == NULL)
    {
        return false;
    }

    if (time->year < 2000 || time->year > 2099)
    {
        return false;
    }
    if (time->month < 1 || time->month > 12)
    {
        return false;
    }

    int maxDay = days_in_month(time->year, time->month);
    if (time->day < 1 || time->day > maxDay)
    {
        return false;
    }
    if (time->hour < 0 || time->hour > 23)
    {
        return false;
    }
    if (time->minute < 0 || time->minute > 59)
    {
        return false;
    }
    if (time->second < 0 || time->second > 59)
    {
        return false;
    }

    return true;
}

bool CGI_ParseDateTime(cchar *str, SYSTEM_TIME *time)
{
    if (str == NULL || time == NULL)
    {
        return false;
    }

    int year = 0;
    int month = 0;
    int day = 0;
    int hour = 0;
    int minute = 0;
    int second = 0;
    int consumed = 0;

    if (sscanf(str, "%04d-%02d-%02d %02d:%02d:%02d%n",
               &year, &month, &day, &hour, &minute, &second, &consumed) != 6)
    {
        return false;
    }
    if (str[consumed] != '\0')
    {
        return false;
    }

    memset(time, 0, sizeof(SYSTEM_TIME));
    time->year = year;
    time->month = month;
    time->day = day;
    time->hour = hour;
    time->minute = minute;
    time->second = second;

    return CGI_IsValidSystemTime(time);
}

bool CGI_IsTimeRangeValid(const SYSTEM_TIME *begin, const SYSTEM_TIME *end)
{
    if (begin == NULL || end == NULL)
    {
        return false;
    }
    if (!CGI_IsValidSystemTime(begin) || !CGI_IsValidSystemTime(end))
    {
        return false;
    }

    struct tm tmBegin = {0};
    struct tm tmEnd = {0};

    tmBegin.tm_year = begin->year - 1900;
    tmBegin.tm_mon = begin->month - 1;
    tmBegin.tm_mday = begin->day;
    tmBegin.tm_hour = begin->hour;
    tmBegin.tm_min = begin->minute;
    tmBegin.tm_sec = begin->second;
    tmBegin.tm_isdst = -1;

    tmEnd.tm_year = end->year - 1900;
    tmEnd.tm_mon = end->month - 1;
    tmEnd.tm_mday = end->day;
    tmEnd.tm_hour = end->hour;
    tmEnd.tm_min = end->minute;
    tmEnd.tm_sec = end->second;
    tmEnd.tm_isdst = -1;

    time_t tBegin = mktime(&tmBegin);
    time_t tEnd = mktime(&tmEnd);
    if (tBegin == (time_t)-1 || tEnd == (time_t)-1)
    {
        return false;
    }

    return tBegin <= tEnd;
}

int cJson_httpWrite(HttpConn *conn, cJSON *jsonResp)
{
    if (NULL == jsonResp)
        return -1;

    if (NULL == conn){
        cJSON_Delete(jsonResp);
        return -1;
    }

    char *buf = cJSON_PrintUnformatted(jsonResp);
    cJSON_Delete(jsonResp);
    if (buf == NULL){
        tracef("[%s] cJSON_PrintUnformatted malloc failed.\n\n", __func__);
        return -1;
    }
    
    //tracef("[%s] resp\n%s\n", __func__, buf);
	httpWrite(conn->writeq, buf);  
    free(buf);
    return 0;
}




static bool is_valid_contiguous_subnet_mask(uint32_t mask)
{
    if (mask == 0 || mask == 0xFFFFFFFFU)
    {
        return false;
    }

    uint32_t inv = ~mask;
    return (inv & (inv + 1U)) == 0;
}

static bool convert_cfg_ip_to_host_u32(uint32_t cfgIp, uint32_t &outHostOrderIp)
{
    char ipText[IP4_STR_LEN + 1] = {0};
    Ip2Str(cfgIp, ipText);

    struct in_addr addr;
    if (inet_aton(ipText, &addr) == 0)
    {
        return false;
    }

    outHostOrderIp = ntohl(addr.s_addr);
    return true;
}

bool is_valid_netcommon_ipv4_config(uint32_t cfgIp, uint32_t cfgMask, uint32_t cfgGateway)
{
    uint32_t ip = 0;
    uint32_t mask = 0;
    uint32_t gateway = 0;

    if (!convert_cfg_ip_to_host_u32(cfgIp, ip)
        || !convert_cfg_ip_to_host_u32(cfgMask, mask)
        || !convert_cfg_ip_to_host_u32(cfgGateway, gateway))
    {
        return false;
    }

    if (!is_valid_contiguous_subnet_mask(mask))
    {
        return false;
    }

    uint32_t network = ip & mask;
    uint32_t broadcast = network | ~mask;

    if (ip == network || ip == broadcast)
    {
        return false;
    }

    if (gateway == 0 || gateway == 0xFFFFFFFFU
        || gateway == ip
        || gateway == network
        || gateway == broadcast)
    {
        return false;
    }

    if ((gateway & mask) != network)
    {
        return false;
    }

    return true;
}

#ifdef FUNCTION_SUPPORT_RTSP
#define RTSP_MULTICAST_SUB_STREAM_OFFSET  2

static bool is_valid_multicast_ipv4_hex(cchar *text)
{
	uint32_t ip;
	uint32_t minIp;
	uint32_t maxIp;

	if (!is_valid_ipv4_hex(text))
	{
		return false;
	}

	ip = ntohl((uint32_t)stoiradix(text, 16, NULL));
	minIp = (uint32_t)Str2Ip("224.0.0.0");
	maxIp = (uint32_t)Str2Ip("239.255.255.255");
	return (ip >= minIp && ip <= maxIp);
}

void writeJsonRtspMulticast(MprJson *jsonResp, const RTSP_SET &cfg)
{
	MprJson *jsonMulticast = mprCreateJson(MPR_JSON_OBJ);

	mprWriteJson(jsonMulticast, "MainAddress",
		sfmt("0x%.8X", cfg.stMulticastIp.l), MPR_JSON_STRING);
	mprWriteJson(jsonMulticast, "MainPort",
		sfmt("%d", cfg.usPort), MPR_JSON_NUMBER);
	mprWriteJson(jsonMulticast, "SubAddress",
		sfmt("0x%.8X", cfg.stMulticastIp.l), MPR_JSON_STRING);
	mprWriteJson(jsonMulticast, "SubPort",
		sfmt("%d", cfg.usPort + RTSP_MULTICAST_SUB_STREAM_OFFSET), MPR_JSON_NUMBER);
	mprWriteJsonObj(jsonResp, "Multicast", jsonMulticast);
}

int applyRtspMulticastFromJson(MprJson *mJson, RTSP_SET &cfg)
{
	MprJson *mJsonMulticast = NULL;
	const char *pValue = NULL;
	int port = 0;

	if (mJson == NULL)
	{
		return 0;
	}

	mJsonMulticast = mprReadJsonObj(mJson, "Multicast");
	if (mJsonMulticast == NULL)
	{
		return 0;
	}

	pValue = mprReadJson(mJsonMulticast, "MainAddress");
	if (pValue)
	{
		if (!is_valid_multicast_ipv4_hex(pValue))
		{
			return CONFIG_APPLY_VALIT_ERROR;
		}
		cfg.stMulticastIp.l = ntohl((uint)stoiradix(pValue, 16, NULL));
	}

	pValue = mprReadJson(mJsonMulticast, "MainPort");
	if (pValue)
	{
		port = stoi(pValue);
		if (port < 1 || port > 65535)
		{
			return CONFIG_APPLY_VALIT_ERROR;
		}
		cfg.usPort = (ushort)port;
	}

	return 0;
}
#endif
