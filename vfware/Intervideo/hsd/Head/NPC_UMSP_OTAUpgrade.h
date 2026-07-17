#ifndef __NPC_UMSP_OTA_UPGRADE_H__
#define __NPC_UMSP_OTA_UPGRADE_H__

#ifdef HSDP2P_CLOUD_OTA

#include "../Head/NPC_TypeDef.h"
#include "Configs/ConfigBase.h"

using std::string;

typedef struct _OTA_QUERY_DEVICE_INFO
{
	char curVersion[8];
	char newVersion[8];
	int newVersionOtaType;
}OTA_QUERY_DEVICE_INFO;

void *Deal_upgrade_check(void *arg);
NPC_BOOL NPC_UMSP_F_OTA_GetDeviceAuthentication(string &token);
NPC_BOOL NPC_UMSP_F_OTA_QueryDeviceVersionInfo(int upgradeType, OTA_QUERY_DEVICE_INFO *deviceInfo = NULL);
NPC_BOOL NPC_UMSP_F_OTA_Upgrade_Thread_Create();
#endif

#endif

