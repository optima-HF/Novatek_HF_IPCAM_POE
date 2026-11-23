#ifndef __ONVIF_SERVER_API_H
#define __ONVIF_SERVER_API_H

#include <sys/prctl.h>
#include "System/BaseTypedef.h"
#include "System/Object.h"
#include "MultiTask/Thread.h"

#include "Configs/ConfigNet.h"
#include "Configs/ConfigLocation.h"
#include "Configs/ConfigManager.h"
#include "Net/NetConfig.h"
#include "Net/NetApp.h"
#include "Main.h"
#include "System/Log.h"
#include "APIs/System.h"
#include "../Intervideo/onvif/onvif/onvif.h"
#include "../Intervideo/onvif/onvif/onvif_cm.h"
#include "Functions/Alarm.h"
#include "Configs/ConfigOnvif.h"
#include "MultiTask/Timer.h"
#include "Functions/Encode.h"
#include "Configs/ConfigEvents.h"

#define onvifUpdate 9999

#define ONVIF_MAIN_STREAM 0
#define ONVIF_EXTRA_STREAM 1
#define ONVIF_MJPEG_STREAM 4

#define ONVIF_NTSC     0x01
#define ONVIF_PAL      0x00
#define ONVIF_CLEAR_ALARM 0

#include "Onvif_Server_SDK.h"

#define SET_THREAD_NAME(name) (prctl(PR_SET_NAME, (unsigned long)name))

class COnvif : public CThread
{
public:
	PATTERN_SINGLETON_DECLARE(COnvif);
	COnvif();
	~COnvif();

public:
	VD_INT32 Start();
	VD_INT32 Stop();

	int StartService();
	int StopService();

	void ThreadProc();
public:

	int OnvifInitServerStruceCommands();
	
	static int OnvifServerOSDPosOnvifconvertIPC(const char* value, int* left, int* top);
	static int OnvifServerOSDPosIPCconvertOnvif(const int left, const int top, char* value);
	static int OnvifServerOSDPosIPCconvertOnvif(const int left, const int top, onvif_Vector* value);
	
	static int OnvifSreverGetConfigEncodeParam(int StreamType, int cmd, char *value);
	static int OnvifSreverSetConfigEncodeParam(int StreamType, int cmd, char *value);
	static int OnvifSreverSetConfigPtzParam(int StreamType, int cmd, char *value);
	static int OnvifSreverGetConfigPtzParam(int StreamType, int cmd, char *value);
	static int OnvifSreverGetConfigMotionDetecParam(int cmd, char *value);
	static int OnvifSreverSetConfigMotionDetecParam(int cmd,char *value);
	static int OnvifSreverGetConfigBlindMotionDetecParam(int cmd, char *value);
	static int OnvifSreverSetConfigBlindMotionDetecParam(int cmd, char *value);
	static int OnvifSreverAddConfigAnalicsConfiguretion(int UseCount,char *ProfileToken,char *ConfigToken);
	static int OnvifSreverRemoveConfigAnalicsConfiguretion(int UseCount,char *ProfileToken);
	static int OnvifSreverMulticastControlConfiguration(void *arg);	
	static int OnvifSreverSetAudioOutputConfiguration(void *arg);
	static int OnvifSreverSetAudioSourceConfiguration(void *arg);
	static int OnvifSreverCreateOSDsConfiguration(int type);
	static int OnvifSreverDeleteOSDsConfiguration(int type);
	static int OnvifServerGetIsEnableStatesConfig(int type,int *state);
	static int OnvifSreverSetAudioDecodeConfiguration(void *arg);
	static int OnvifSreverStartMulticastStreaming(void *arg);
	static int OnvifSreverStopMulticastStreaming(void *arg);
	static int OnvifServerSetSynchronizationPoint(void);
	static int OnvifSreverGetConfigServerPort(int cmd,char *value);
	static int OnvifReinitServiceXaddr(void);
	static int OnvifGetRecordInformations(int cmd,void *arg,int type);
	static int OnvifGetReplayUri(char *Uri);
	static int OnvifSetRecordingConfiguration(int cmd,char *value);
	

	/*add by dingcan*/
	static void OnvifSreverGetUser(CConfigOnvifServer* cConfigUser, int& ret);
	void OnvifSreverGetIPFilter(CConfigNetIPFilter* cConfigUser, int& ret);
	static int onvif_update_NetworkInterface(BOOL isGet,const char* token );
	static int onvif_verify_NetworkInterface(void * arg);
	static int OnvifSreverGETNet(int cmd,void * arg);
	static int OnvifGetTimezoneIndex(const char *acTimezone);
	static int OnvifSreverSetNet(int cmd,void * arg);
	static int OnvifSreverUpdateUser(int cmd,void* arg);
	static int OnvifSreverUpdateDeviceIo(int cmd,void* arg);
	static int OnvifSreverUpdateIPFilter(int cmd,void* arg);
	static int AddIPFilter(int type,onvif_IPAddressFilter *Filterinfo);
	static int SetIPFilter(int type,onvif_IPAddressFilter *Filterinfo);
	static int  GetLogInfo(LogInfo   * arg);
	void OnvifSreverUpdateUser();
	
	/*add by dingcan*/
private:
	int onvif_event_start();
	int onOnvifEvent(appEventCode code, int index, appEventAction action, EVENT_HANDLER *param, const CConfigTable* pData);
	int onvif_pust_event_message(appEventAction action,appEventCode code,int index);
private:
	int SystemInitSucessFlag;
};	



#define g_onvif  (*COnvif::instance())


#endif


