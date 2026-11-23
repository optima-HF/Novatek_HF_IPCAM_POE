#ifndef __ONVIF_SERVER_SDK_H__
#define __ONVIF_SERVER_SDK_H__

#include "System/Object.h"
#include "Configs/ConfigNet.h"
#include "Configs/ConfigEvents.h"
#include "Configs/ConfigEncode.h"
#include "Configs/ConfigComm.h"
#include "Configs/ConfigOnvif.h"
#include "Devices/DevCapture.h"

#include "MultiTask/Timer.h"
#define SET_THREAD_NAME(name) (prctl(PR_SET_NAME, (unsigned long)name))

enum Commp{
 H264,
 H265,
 MPEG4,
 JPEG
};
 enum _VIDEOFORMAT{
	STREAM_MAIN,
	STREAM_SUB,
	STREAM_DEFAULT
 };

int GetSwitchResolution(int Resolution,int *W,int *H,int VideoFmt);

class OnvifServerSDK: public CObject 
{
	public:
		PATTERN_SINGLETON_DECLARE(OnvifServerSDK);
		OnvifServerSDK();
		~OnvifServerSDK();
		/*add by dingcan*/
		CConfigAUTH m_cfgAuth;
		CConfigOnvifServer  m_CfgOnvif ;
		CConfigNetIPFilter  m_configNetIPFilter;
		CConfigComm	m_CfgCom;
		CConfigAlarm m_ConfigAlarm;
		CConfigEncode m_cfgEncode;
		int m_videomaxnum;//
		//int m_videomaxnum;//
		 CTimer m_Timer;

		 
		void onTimer(uint arg);
		void OnUpdateNetInfo();
		 
		int OnvifServerInitUuid();
		void OnvifSreverGetDeviceInformation();
		void onvifGETSerialPort(CConfigComm* cConfigCom, int& ret);
		void onvifGETDeviceIO(CConfigAlarm* cConfigAlarm, int& ret);
		void Onvif_Dingcan_init();
		void onvif_init_NetworkInterface();
		void OnvifSreverinitNet();
		void OnvifInitProfile(CConfigEncode *,int iRet);
		void OnvifSreverGetUser(CConfigOnvifServer* cConfigUser, int& ret);
        void OnvifSreverUpdateUser();
        /*  ONVIF  */
        void OnvifSreverSyncPasswordFromWeb();
		void OnvifSreverGetAuth(CConfigAUTH* cConfigAuth, int& ret);
		void OnvifSreverGetIPFilter(CConfigNetIPFilter* cConfigIPFilter, int& ret);
		/*add by dingcan*/
		
		void Onvif_Init_Cfg();
		int Onvif_ServerInit();
		void onvif_init_ptz();
		void onvif_config_profile_init();
		void onvif_config_scope_init();

		void onvif_init_xaddr(char * addr, int addrlen, const char * suffix);
		void onvif_init_capabilities();
		void onvif_init_SystemDateTime();
		void onvif_init_VideoSourceConfigurationOptions();
		void onvif_init_VideoEncoderConfigurationOptions();
		
		void Onvif_Init_VideoEncodeConfigurationOptions();
		void Onvif_Init_Main_VideoEncodeConfigurationOptions();
		void Onvif_Init_Sub_VideoEncodeConfigurationOptions();
#ifdef MEDIA2_SUPPORT
		void onvif_init_MaskOptions();
#endif
		void onvif_chk_server_cfg();
		
#ifdef AUDIO_SUPPORT
		void onvif_init_AudioSource();
		void onvif_init_AudioEncoderConfigurationOptions();
		void onvif_init_AudioDecoderConfigurations();
		void onvif_init_AudioDecoderConfigurationOptions();
	#ifdef MEDIA2_SUPPORT
		void onvif_init_AudioDecoder2ConfigurationOptions();
	#endif	
#endif
		void onvif_init_ImagingSettings();
		void onvif_init_ImagingOptions();
		void onvif_init_MetadataConfiguration();
		void onvif_init_MetadataConfigurationOptions();
		void onvif_init_OSDConfigurationOptions();
#ifdef VIDEO_ANALYTICS
		int onvif_init_VideoAnalyticsConfiguration();
#endif

#ifdef PROFILE_C_SUPPORT 
		void onvif_init_DoorList();
		void onvif_init_AreaInfoList();
		void onvif_init_AccessPointList();
#endif

#ifdef DEVICEIO_SUPPORT
	#ifdef AUDIO_SUPPORT
		void onvif_init_AudioOutput();
	#endif
		void onvif_init_RelayOutput();
		void onvif_init_DigitInput();
		void onvif_init_SerialPort();
#endif
		int onvif_loader_config_init();
#ifdef PROFILE_G_SUPPORT
		void onvif_init_Recording();
		void onvif_init_RecordingJob();
#endif
#ifdef CREDENTIAL_SUPPORT
		int onvif_init_Credential();
#endif	
#ifdef ACCESS_RULES
		int onvif_init_AccessProfile();
#endif
	private:
		
};



#define g_onvif_server_init  (*OnvifServerSDK::instance())

#ifdef __cplusplus
extern "C" {
#endif

#ifdef AUDIO_SUPPORT
void OnvifSyncAudioEncoderFormat(int audioFormat);
void OnvifApplyAudioEncoderEncoding(const char *encoding);
#endif

#ifdef __cplusplus
}
#endif

#endif
