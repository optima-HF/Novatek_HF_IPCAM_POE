#ifndef __NPC_UMSP_HTTP_IOT_H__
#define __NPC_UMSP_HTTP_IOT_H__


#include "../Head/NPC_TypeDef.h"
#include "Configs/ConfigBase.h"

using std::string;

typedef struct UMSPHTTPSERVERINFO
{
	char	https_ip[32];
	int		https_prot;
	char	cloud_ip[32];
	int		cloud_port;
	char	open_ip[32];
	int		open_port;
	char	http_ip[32];
	int		http_prot;
	char	ip[32];
	int		port;
}stUmspHttpServerInfo;


NPC_BOOL NPC_UMSP_F_HTTP_UMEYE_API();

NPC_BOOL NPC_UMSP_F_HTTP_UMEYE_GET_SERVER_INFO(stUmspHttpServerInfo *pServerInfo);

NPC_BOOL NPC_UMSP_F_HTTP_UMEYE_IOT_UID_AUTH(string &wifiSSID, string &wifiPW, string &Random);

NPC_BOOL NPC_UMSP_F_HTTP_UMEYE_API_AUTH_DEV(string &token);

#endif

