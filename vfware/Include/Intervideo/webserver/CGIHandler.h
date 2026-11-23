#ifndef __CGIHANDLER_H__
#define __CGIHANDLER_H__
#include "Configs/ConfigVideoWidget.h"
#include "Configs/ConfigChannelTitle.h"
#include "Intervideo/webserver/WebUtil.h"
#include "Configs/ConfigBase.h"
#include "Configs/ConfigVideoColor.h"
#include "Configs/ConfigRecord.h"
#include "Configs/ConfigWorksheet.h"
#include "Configs/ConfigGeneral.h"
#include "Configs/ConfigLocation.h"
#include "Configs/ConfigNet.h"
#include "APIs/Types.h"
#include "APIs/Net.h"
#include "Configs/ConfigAutoMaintain.h"
#include "Configs/ConfigComm.h"
#include "Configs/ConfigEncode.h"
#include "Configs/ConfigNet.h"
#include "Net/NetApp.h"
#include "Configs/ConfigEvents.h"
#include "Configs/ConfigCamera.h"
#include "System/DevSearchGlobal.h"
#include "Functions/DriverManager.h"
#include "ez_libs/ezutil/md5.h"
#include "Functions/Upgrader.h"

#ifdef ONVIFNEW
#include "Onvif_Server_SDK.h"
#include "Onvif_Server_Api.h"


#endif




void sessionIdThreadBody(void *pdat);
bool checkSessionIdValid(HttpConn *conn, char *userPass = NULL, bool respone = true);
bool getCurUserInfo(HttpConn *conn, char *userName);
/**  Web sessionrealSessionID  sessionID WS  */
bool checkWebSessionIdValid(const char *sessionId);
/**  webSessionID  WebSocket / */
bool getWebSessionUserInfo(const char *sessionId, char *userName, int userNameSize);


struct HttpConn;

//Security
extern void sessionLogin(HttpConn *conn);
extern void userCheck(HttpConn *conn);
extern void sessionHeartbeat(HttpConn *conn);
extern void DeviceInitCheck(HttpConn *conn);
extern void DeviceInitOption(HttpConn *conn);
extern void Lougout(HttpConn *conn);
extern void sessionForget(HttpConn *conn);
extern void forgetCheck(HttpConn *conn);
//Ability
extern void abilitysystemfunction(HttpConn *conn);
extern void abilitycomm(HttpConn *conn);
extern void abilityptz(HttpConn *conn);
extern void abilityuart(HttpConn *conn);
extern void abilitycamera(HttpConn *conn);
extern void devdesc(HttpConn *conn);
extern void abilityencode(HttpConn *conn);
extern void abilityencodefps(HttpConn *conn);
//General
extern void initgeneral(HttpConn *conn);
extern void supportlanguage(HttpConn *conn);
extern void GeneralConfig(HttpConn *conn);
extern void LocationConfig(HttpConn *conn);
extern void CoordinateConfig(HttpConn *conn);
extern void NtpConfig(HttpConn *conn);
extern void ntpserver(HttpConn *conn);
extern void Gettime(HttpConn *conn);
extern void TimeZoneConfig(HttpConn *conn);
extern void AutoMaintainConfig(HttpConn *conn);
extern void guiset(HttpConn *conn);
extern void videoout(HttpConn *conn);
extern void Week(HttpConn *conn);
extern void Security(HttpConn *conn);
extern void Reboot(HttpConn *conn);
extern void Restore(HttpConn *conn);
extern void OneClickRestore(HttpConn *conn);
extern void DefaultCfg(HttpConn *conn);
extern void FacereCognition(HttpConn *conn);
extern void FaceMetaData(HttpConn *conn);
extern void PromptMusic(HttpConn *conn);
extern void AudioInOutput(HttpConn *conn);
extern void BasicInfo(HttpConn *conn);
extern void OneKeyDisarm(HttpConn *conn);
//Encode
extern void EncodeConfig(HttpConn *conn);
//Net Service API Functions
extern void IpfilterConfig(HttpConn *conn);
extern void DdnsConfig(HttpConn *conn);
extern void DdnsStatus(HttpConn *conn);
extern void EmailConfig(HttpConn *conn);
extern void Emailtest(HttpConn *conn);
extern void UpnpConfig(HttpConn *conn);
extern void CloudConfig(HttpConn *conn);
extern void FtpConfig(HttpConn *conn);
extern void ftptest(HttpConn *conn);
extern void ftpPath(HttpConn *conn);
extern void PppoeConfig(HttpConn *conn);
extern void LibRtmpConfig(HttpConn *conn);
extern void RtspConfig(HttpConn *conn);
extern void HttpsConfig(HttpConn *conn);
extern void HttpsPort(HttpConn *conn);
extern void OnvifConfig(HttpConn *conn);
extern void Svrcertinfo(HttpConn *conn);
extern void Removesvrcert(HttpConn *conn);
extern void Exportrootcert(HttpConn *conn);
extern void Importsvrcert(HttpConn *conn);
extern void Exporsvrtcert(HttpConn *conn);
extern void Otaupgrade(HttpConn *conn);
extern void Upgradestate(HttpConn *conn);
extern void Httpupgrade(HttpConn *conn);
extern void GB28181Config(HttpConn *conn);
extern void RTMPConfig(HttpConn *conn);
extern void MobileNetwork(HttpConn *conn);
extern void AccumSmartPost(HttpConn *conn);
extern void Net4gConfig(HttpConn *conn);


//Network
extern void NetcommonConfig(HttpConn *conn);
extern void NetcommonTest(HttpConn *conn);
#ifdef SUPPORT_SSH
extern void DebugConfig(HttpConn *conn);
#endif
#ifdef HIFOCUS
extern void WebSocketConfig(HttpConn *conn);
extern void NetPushConfig(HttpConn *conn);
#endif
#ifdef SUPPORT_SNMP
extern void NetSnmpConfig(HttpConn *conn);
#endif
extern void FactoryConfig(HttpConn *conn);
extern void DhcpConfig(HttpConn *conn);
extern void MtuConfig(HttpConn *conn);
extern void DnsConfig(HttpConn *conn);
extern void DahuaTcp(HttpConn *conn);
extern void IpversionConfig(HttpConn *conn);
extern void IPv6Config(HttpConn *conn);
//NetPlatform
extern void Ltcloud(HttpConn *conn);
extern void Umcloud(HttpConn *conn);
extern void Cloudstate(HttpConn *conn);
extern void QuickResponseCode(HttpConn *conn);
//Alarm
extern void TripWireAlarm(HttpConn *conn);
extern void RegionAlarm(HttpConn *conn);
extern void MotionAlarm(HttpConn *conn);
extern void BlindAlarm(HttpConn *conn);
extern void HumanAlarm(HttpConn *conn);
extern void FaceAlarm(HttpConn *conn);
extern void AlarmIn(HttpConn *conn);
extern void AlarmOut(HttpConn *conn);
extern void Nodisk(HttpConn *conn);
extern void Diskerr(HttpConn *conn);
extern void Disknospace(HttpConn *conn);
extern void Netdisconn(HttpConn *conn);
extern void Ipconflict(HttpConn *conn);
//UserManager
extern void Grouplist(HttpConn *conn);
extern void Userlist(HttpConn *conn);
extern void GroupConfig(HttpConn *conn);
extern void UserConfig(HttpConn *conn);
extern void UserAuthority(HttpConn *conn);
//CameraParam
extern void Prevcover(HttpConn *conn);
extern void Colorset(HttpConn *conn);
extern void Texttitle(HttpConn *conn);
extern void RoimapConfig(HttpConn *conn);
//Custom
extern void CommConfig(HttpConn *conn);
extern void Cameraparam(HttpConn *conn);
extern void Cameraispparam(HttpConn *conn);
extern void CameraWBparam(HttpConn *conn);
extern void Cameraprofile(HttpConn *conn);
extern void SupplyLight(HttpConn *conn);
extern void CustomSnap(HttpConn *conn);

extern void Version(HttpConn *conn);
//Upgrade
extern void UpgradeInit(HttpConn *conn);
extern void UpgradeDownload(HttpConn *conn);
extern void UpgradeFinalize(HttpConn *conn);
extern void UpgradeCancel(HttpConn *conn);

//Video Manager
extern void RecordConfig(HttpConn *conn);
extern void Recordfilelist(HttpConn *conn);
extern void RecordScheduleList(HttpConn *conn);
extern void SnapshotConfig(HttpConn *conn);
extern void Storageinfo(HttpConn *conn);
extern void Storageopt(HttpConn *conn);
extern void Formatstate(HttpConn *conn);
extern void Diskfull(HttpConn *conn);
extern void AutoDelFile(HttpConn *conn);
//Log
extern void LogList(HttpConn *conn);
extern void DelLogList(HttpConn *conn);
//PTZ fuction
extern void Rs485Config(HttpConn *conn);
extern void PtzConfig(HttpConn *conn);
extern void AFAbility(HttpConn *conn);
extern void AFControl(HttpConn *conn);
extern void PTZControl(HttpConn *conn);

#ifdef ONVIFAPPWEB
extern void OnvifManage(HttpConn *conn);
#endif

#ifdef HIFOCUS
extern void ISAPI_LocalTime(HttpConn *conn);
extern void ISAPI_ChannelInfo(HttpConn *conn);
extern void ISAPI_DiskManagInfo(HttpConn *conn);
extern void ISAPI_DeviceInfo(HttpConn *conn);
extern void ISAPI_Snapshot(HttpConn *conn);
extern void ISAPI_RecordingInfo(HttpConn *conn);

extern void ISAPI_StorageInfo(HttpConn *conn);
extern void ISAPI_SdcardInfo(HttpConn *conn);
extern void ISAPI_NtpServer(HttpConn *conn);
extern void ISAPI_CamName(HttpConn *conn);
extern void ISAPI_CamOsd(HttpConn *conn);
#endif

//abilityencode
static ENUM_MAP em_StreamType[] = 
{
    {"MainStream", 0},
    {"ExtraStream2", 1},
    {"ExtraStream3", 3},
    {"ExtraStream4", 4},
    {"JPEGStream", 5},
    {NULL,    }
};


 typedef struct{
	 SYSTEM_TIME startTime;
	 SYSTEM_TIME endTime;
	 int  pos;
	 int type;
	 int direct; 
 }Loginfo;


 typedef struct{
	 SYSTEM_TIME startTime;
	 SYSTEM_TIME endTime;
	 int  pos;
	 int type;
	 int direct; 
 }sendLoginfo;

 typedef struct{
	 int Channel;
	 char type[10];
	 char event[20];
	 int driverTypeMask;
	 SYSTEM_TIME beginTime; 
	 SYSTEM_TIME endTime;
 }Filelistinfo;

/* ()*/
typedef struct Upgrade{
    int totalChunks;			// 
	int chunkSize;				// 
    char md5[64];				// md5
    MD5_CTX Md5Ctx;             // md5
    FILE *upgradeFile;          // 
    size_t fileSize; 			// 
	int StartUpdate; 			// 
	T_TarHeader pakHead;	    // 
}Upgrade_t;

#endif 

