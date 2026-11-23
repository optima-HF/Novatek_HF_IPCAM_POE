#ifndef __CGISETCONFIGHANDLER__
#define __CGISETCONFIGHANDLER__

#include "APIs/Types.h"
#include "APIs/Net.h"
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
#include "Functions/General.h"
#include "Configs/ConfigAutoMaintain.h"
#include "Configs/ConfigComm.h"
#include "Configs/ConfigEncode.h"
#include "Configs/ConfigNet.h"
#include "Net/NetApp.h"
#include "Configs/ConfigEvents.h"
#include "Configs/ConfigWorksheet.h"
#include "Configs/ConfigCamera.h"
#include "Configs/ConfigManager.h"
#include "Net/NetConfig.h"

#include "System/UserManager.h"

#include "System/User.h"
#include "WFS/adapt.h"




struct HttpConn;
typedef struct{
	HttpConn *conn;
	MprJson *mJson;
	BOOL output;

}MyConn;


typedef int (*SetConfig)(void *mConn,int Index);
void SetHandler(HttpConn *conn,SetConfig handler,int Index=-1); 

int Judgeuser(void *mConn,int Index);

int SetPrevcover(void *mConn,int Index);
int SetColorset(void *mConn,int Index);
int SetRoimapConfig(void *mConn,int Index);
int SetCameraparam(void *mConn,int Index);
int SetCameraprofile(void *mConn,int Index);
int SetSupplyLight(void *mConn,int Index);
int SetCustomSnap(void *mConn,int Index);
int SetCameraispparam(void *mConn,int Index);
int SetCameraWBparam(void *mConn, int Index);



int SetRecordConfig(void *mConn,int Index);
int SetSnapConfig(void *mConn,int Index);
int SetGeneralConfig(void *mConn,int Index);
int SetLocationConfig(void *mConn,int Index);
int SetCoordinateConfig(void *mConn, int Index);
int SetNtpConfig(void *mConn,int Index);
int Settime(void *mConn,int Index);
int SetAutoMaintainConfig(void *mConn,int Index);
int SetCommConfig(void *mConn,int Index);
int SetPTZControl(void* mConn, int Index);
int SetPTZControl_v2(void *mConn, int Index);
int SetAfControl(void *mConn, int Index);
int SetEncodeConfig(void *mConn, int Index);
int SetIpfilterConfig(void *mConn,int Index);
int SetDdnsConfig(void *mConn,int Index);
int SetEmailConfig(void *mConn,int Index);
int SetFtpConfig(void *mConn,int Index);
int SetUpnpConfig(void *mConn,int Index);
int SetOnvifConfig(void *mConn,int Index);
int SetLibRtmpConfig(void *mConn,int Index);
int SetRtspConfig(void *mConn,int Index);
int SetGB28181Config(void *mConn,int Index);
int SetRTMPConfig(void *mConn,int Index);
int SetAccumSmartPost(void *mConn,int Index);
int Set4gConfig(void *mConn,int Index);

int	SetNetcommonConfig(void *mConn,int Index);
#ifdef SUPPORT_SSH
int SetDebugConfig(void *mConn, int Index);
#endif
#ifdef HIFOCUS
int SetWebSocketConfig(void *mConn, int Index);
int SetNetPushConfig(void *mConn, int Index);
#endif
#ifdef SUPPORT_SNMP
int SetNetSnmpConfig(void *mConn, int Index);
#endif
int SetFactoryConfig(void *mConn, int Index);
int SetHttpsPortConfig(void *mConn,int Index);
int SetDhcpConfig(void *mConn,int Index);
int SetMtuConfig(void *mConn,int Index);
int SetDahuaTcp(void *mConn,int Index);

int SetDnsConfig(void *mConn,int Index);
int SetRegionAlarm(void *mConn, int Index);
int SetIPv6Config(void *mConn, int Index);
int SetCrossLineAlarm(void *mConn, int Index);
int SetMotionAlarm(void *mConn,int Index);
int SetBlindAlarm(void *mConn,int Index);
int SetHumanAlarm(void *mConn, int Index);
int SetFaceAlarm(void *mConn, int Index);
int SetAlarmIn(void *mConn,int Index);
int SetAlarmOut(void *mConn,int Index);
int SetNodisk(void *mConn,int Index);
int SetDiskerr(void *mConn,int Index);
int SetDisknospace(void *mConn,int Index);
int SetNetdisconn(void *mConn,int Index);
int SetIpconflict(void *mConn,int Index);
int SetGroupConfig(void *mConn,int Index);
int SetUserConfig(void *mConn,int Index);
int SetAudioInOutput(void *mConn, int Index);
int	SetSecurity(void *mConn,int Index);
int SetOsdWeek(void *mConn,int Index);
int SetOneKeyDisarm(void *mConn, int Index);
int Restore(void *mConn,int Index);
int SetDefaultCfg(void *mConn,int Index);
void DefaultFtp(HttpConn *conn);
void DefaultEmail(HttpConn *conn);
void DefaultMTU(HttpConn *conn);
void DefaultNetCommon(HttpConn *conn);
void DefaultNetDHCP(HttpConn *conn);
void DefaultNetDNS(HttpConn *conn);
void DefaultDDNS(HttpConn *conn);
void DefaultUpnp(HttpConn *conn);
void DefaultLibRtmp(HttpConn *conn);
void DefaultRtsp(HttpConn *conn);
void DefaultDaHuaTcp(HttpConn *conn);
void DefaultNetHttps(HttpConn *conn);
void DefaultFaceSnap(HttpConn *conn);

void DefaultFtpPath(HttpConn *conn);
void DefaultEncode(HttpConn *conn);
void DefaultSnap(HttpConn *conn);
void DefaultBlindAlarm(HttpConn *conn);
void DefaultRegionAlarm(HttpConn *conn);
void DefaultTripWireAlarm(HttpConn *conn);
void DefaultMotionAlarm(HttpConn *conn);
void DefaultAlarmIn(HttpConn *conn);
void DefaultAlarmOut(HttpConn *conn);
void DefaultColorset(HttpConn *conn);
void DefaultCamera(HttpConn *conn);
void DefaultCamera(HttpConn *conn);
void DefaultCameraIsp(HttpConn *conn);
void DefaultCameraWBparam(HttpConn *conn);
void DefaultCameraProfile(HttpConn *conn);
void DefaultSupplyLight(HttpConn *conn);
void DefaultGb28181(HttpConn *conn);
void DefaultCustomSnap(HttpConn *conn);


void getloginfo(HttpConn *conn,Loginfo &loginfo);
int DelLog(void *mConn,int Index);
int SetStorageopt(void *mConn,int Index);
void QueryLocalFilesCfg(HttpConn *conn,Filelistinfo &filelist);
void QueryLocalFilesScheduleInfo(HttpConn *conn, Filelistinfo &filelist);
void QueryLocalFilesScheduleInfoV2(HttpConn *conn, Filelistinfo &filelist);
int SetCloudConfig(void *mConn,int Index);
int SetFacereCognition(void *mConn,int Index);

enum {
    HDD_OK,
    HDD_FORMAT,
    HDD_FORMAT_COMPLETE,
    HDD_PARTITION,
    HDD_PARTITION_COMPLETE
};
int getStorageStatus();	
int check_port_is_busy(int port);










#endif 

