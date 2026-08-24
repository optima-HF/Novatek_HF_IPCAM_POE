/* EXCERPT - see README for original path and build context */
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
 // Wait for two heartbeat updates before treating the session as expired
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

// "*" grants default access; add new CGI routes here
static AUTH_MAP emAuthorityList[] =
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
 { "/CGI/General/initgeneral", "GeneralConfig" },
 { "/CGI/General/supportlanguage", "GeneralConfig" },
 { "/CGI/General/general", "Monitor_01" },
 { "/CGI/General/location", "GeneralConfig" },
 { "/CGI/General/coordinate", "GeneralConfig" },
 { "/CGI/General/ntp", "GeneralConfig" },
 { "/CGI/General/ntpserver", "GeneralConfig" },
 { "/CGI/General/time", "GeneralConfig" },
 { "/CGI/General/timezone", "GeneralConfig" },
 { "/CGI/General/autoMaintainConfig", "AutoMaintain" },
 { "/CGI/General/guiset", "GeneralConfig" },
 { "/CGI/General/videoout", "GeneralConfig" },
 { "/CGI/General/week", "GeneralConfig" },
 { "/CGI/General/security", "GeneralConfig" },
 { "/CGI/General/reboot", "ShutDown" },
 { "/CGI/General/restore", "DefaultConfig" },
 { "/CGI/General/OneClickrestore", "DefaultConfig" },
 { "/CGI/General/default", "DefaultConfig" },
 { "/CGI/General/FacereCognition", "GeneralConfig" },
 { "/CGI/General/FaceMetaData", "GeneralConfig" },
 { "/CGI/General/PromptMusic", "GeneralConfig" },
 { "/CGI/General/audioinout", "GeneralConfig" },
 { "/CGI/General/basicinfo", "GeneralConfig" },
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
 { "/CGI/NetService/ftp", "NetConfig" },
 { "/CGI/NetService/ftptest", "NetConfig" },
 { "/CGI/NetService/ftpPath", "NetConfig" },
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
 { "/CGI/NetService/otaupgrade", "NetConfig" },
 { "/CGI/NetService/upgradestate", "NetConfig" },
 { "/CGI/NetService/httpupgrade", "NetConfig" },
#ifdef HIFOCUS
 { "/CGI/NetService/debug", "NetConfig" },
 { "/CGI/NetService/webSocket", "NetConfig"},
 { "/CGI/NetService/snmp", "NetConfig"},
	{ "/CGI/NetService/infopush", "NetConfig"},
#endif
 { "/CGI/NetService/factory", "NetConfig" },
//Network
 { "/CGI/Network/netcommon", "NetConfig" },
 { "/CGI/Network/netcommontest", "NetConfig" },
 { "/CGI/Network/dhcp", "NetConfig" },
 { "/CGI/Network/mtu", "NetConfig" },
 { "/CGI/Network/dns", "NetConfig" },
 { "/CGI/Network/ipversion", "NetConfig" },
 { "/CGI/Network/ipv6", "NetConfig" },
 //NetPlatform (HiFocus)
 { "/CGI/NetPlatform/rtmp", "NetConfig" },
 //Alarm
 { "/CGI/Alarm/motion/channels/*", "AlarmIO" },
 { "/CGI/Alarm/blind/channels/*", "AlarmIO" },
 { "/CGI/Alarm/human/channels/0", "AlarmIO" },
 { "/CGI/Alarm/alarmin/channels/*", "AlarmIO" },
