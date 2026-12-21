/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: ConfigManager.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __CONFIG_MANAGER__
#define __CONFIG_MANAGER__

#include "config-x.h"

#include "System/Object.h"
#include "System/File.h"
#include "System/ZxCCInterface.h"

#include "AuxLibs/Zlib/zlib.h"
#include "MultiTask/Timer.h"

#include "ConfigLocation.h"
#include "ConfigGeneral.h"
#include "ConfigVideoColor.h"
#include "ConfigWorksheet.h"
#include "ConfigRecord.h"
#include "ConfigEvents.h"
#include "ConfigComm.h"
#include "ConfigPlay.h"
#include "ConfigEncode.h"
#include "ConfigVideoWidget.h"
#include "ConfigChannelTitle.h"
#include "ConfigAutoMaintain.h"
#include "ConfigCamera.h"

#include "ConfigNet.h"
#ifdef ONVIFNEW
#include "Configs/ConfigOnvif.h"
#endif

#include <map>
#include <set>

#define MODULE_NAME_CONFIG "ConfigModule"	//
#define MODULE_VER_CONFIG "_V001.001_001"	//
#define DEFAULT_LOGLEVEL "fatal"

enum defualt_cfg
{
	DEFAULT_CFG_GENERAL = 0,
	DEFAULT_CFG_ENCODE,
	DEFAULT_CFG_RECORD,
	DEFAULT_CFG_COMM,
	DEFAULT_CFG_NET,
	DEFAULT_CFG_ALARM = 5,
	DEFAULT_CFG_DETECT,
	DEFAULT_CFG_PTZ,
	DEFAULT_CFG_AUT,
	DEFAULT_CFG_CHANTITLE = 9,
	DEFAULT_CFG_EXCEP,
	DEFAULT_CFG_ALL = 31,
	DEFAULT_CFG_END,
};

std::string getString(const CConfigTable &table);

class map_value_finder
{
public:
	map_value_finder(int cmp_type):m_i_cmp_type(cmp_type){}
	bool operator ()(const std::map<std::string,int>::value_type &pair)
	{
		if (pair.second == m_i_cmp_type)
			return true;
		return false;
	}
private:
	const int m_i_cmp_type;
};

class CConfigManager : public CObject
#ifdef DBG_PROXY
	, public CICCInterface
#endif
{
	typedef std::map<std::string, CConfigExchange*> CONFIG_MAP;
	typedef std::map<int, std::string> CONFIG_MAPR;
	typedef std::map<std::string, int> MAP_TRANSLATE;
	typedef std::map<std::string, int>::value_type valueType;
	typedef std::set<std::string> ConfigSetExceptional;

public:
	PATTERN_SINGLETON_DECLARE(CConfigManager);
	
	CConfigManager();

	//! 
	void initialize();
	int recallConfig(const char* name, const char* user = NULL, int index = -1);
	int recallConfigAll(const char* user = NULL);
	//! 
	void saveFile();
	//! GUI
	int SetDefaultConfig(int iConfigType);

	/// 
	int GetConfigFileData(void* pBuf, int& iLen);
	/// 
	int SetConfigFileData(void* pBuf, int iLen, ConfigSetExceptional& cfgExceptional);
	
#ifdef DBG_PROXY
	int CheckLogLevelValid(std::string &level);
	//CICCInterface
	int OnCommand(CCmd &command);
#endif
    //! 
    int getNameByType(int type, char *name, int ilen);

private:
	void CheckCreateDevini();
#ifdef HSDP2P
	void CheckCreateHsdCfgini();
#endif
	void setupConfig(const char* name, CConfigExchange& xchg);
	void onConfigChanged(CConfigExchange& xchg, int& ret);
	//CConfigTable& locate(CConfigTable& table, const char* name);
	const char* nameFromID(int id);
	CConfigExchange* xchgFromName(const char* name);
	VD_BOOL readConfig(const char* chPath, std::string& input);
	void onTimer(uint arg);
	//!
	int setDefaultNetConfig();

#ifdef DBG_PROXY
	int ShowBaseVersion();
	int ShowModuleVersion();
#endif

private:
	CConfigTable m_configAll;				/*!<  */
	CMutex m_tableMutex;				/*!< guards m_configAll; never held while taking CConfigExchange::m_mutex */
	VD_BOOL m_changed;							/*!<  */
	gzFile m_fileConfig;					/*!<  */

	CONFIG_MAP m_map;						/*!<  */
	CONFIG_MAPR m_mapReverse;				/*!< ID */

	MAP_TRANSLATE m_mapTranslate;			/*!< */

	//
	CConfigLocation			m_configLocation;	/*!<  */
	CConfigGeneral			m_configGeneral;	/*!<  */

	CConfigChannelTitle 	m_configChannelTitle;
 #ifdef FUNC_MUTILINE_TITLE
    CConfigMutlineTitle 	m_configMutlineTitle;
 #endif
	CConfigOSDParam			m_configOSDParam;
	CConfigCustomTitle		m_configCustomTitle;

	CConfigVideoColor	m_configVideoColor;	/*!<  */
	CConfigOsdWeek    m_OsdWeek;//OSD
	CConfigCameraprofile  m_configCameraprofile;

#ifdef FUN_SUPPORT_COLOR_TYPE
	CConfigVideoColor_EX	m_configVideoColorEx;	/*!<  */
#endif

	CConfigCamera			m_configCamera;		/* 2762*/
	CConfigCameraADD		m_configCameraAdd;	//
	CConfigCamerISP       	m_configCameraIsp;
#ifdef FUN_SUPPORT_SUPPLY_LIGHT
	CConfigSupplyLight      m_configSupplyLight;
#endif

	CConfigFaceSnap 		m_FaceSnap;

#ifdef FACE_CAPTURE
	CConfigFaceAlarmInfo    m_FaceInfo; //
#endif
	CConfigWhiteBalance     m_configWhiteBalance;  /*RGB */
	CConfigSenSor		m_configSensor;
	CConfigCameraExt                m_configCameraExt;

	CConfigComm				m_configComm;		/*!<  */
	CConfigRECWorksheet		m_configRECWorksheet;	/*!<  */
	CConfigALMWorksheet		m_configALMWorksheet;	/*!<  */
	CConfigNetAlmWorksheet		m_configNetALMWorksheet;	/*!<  */
	CConfigMTDWorksheet		m_configMTDWorksheet;	/*!<  */
	CConfigBLDWorksheet		m_configBLDWorksheet;	/*!<  */
	CConfigVLTWorksheet		m_configVLTWorksheet;	/*!<  */
	CConfigSnapWorksheet		m_configSnapWorksheet;	/*!<  */
	CConfigDecAlmWorksheet    m_configDecAlmWorksheet; /*!<>!*/
	CConfigRIWorksheet	m_configRegionWorksheet; /*!<  >!*/
	CConfigHumanWorksheet m_configHumanWorksheet;
	CConfigTWWorksheet m_configTripWireWorksheet; /*!<  >!*/
#ifdef FUNCTION_SAVIA_INTELLIGENT  //add langzi 2009-12-17 savia	
	CConfigINTWorksheet     m_configINTWorksheet;   /*!<  add langzi 2009-12-10*/
#endif
#ifdef FUNCTION_INTELLIGENT
	CConfigREDWorksheet    m_configRedWorksheet;    /*!<  */
#endif	

#ifdef ENC_SUPPORT_CUSTOMTOMSNAP
	CConifgCustomSnaptel    m_conifgCustomSnaptel;    
#endif   
	CConfigRecord			m_configRecord;		/*!<  */
	
	CConfigAlarm			m_configAlarm;		/*!<  */
	CConfigNetAlarm			m_configNetAlarm;	/*!<  */
	CConfigTripWireDetect	m_configTripWire;	/*!<  */
	CConfigRegionDetect		m_configRegion;		/*!<  */
	CConfigMotionDetect		m_configMotion;		/*!<  */
	CConfigLossDetect		m_configLoss;		/*!<  */
	CConfigDecoderAlarm          m_configDecAlm;    /*!<  */
#ifdef FUNCTION_SAVIA_INTELLIGENT  //add langzi 2009-12-17 savia
	CConfigIntelligentDetect m_configIntelligent; //  add langzi 2009-12-10
#endif
#ifdef FUNCTION_INTELLIGENT
	CConfigRedDetect m_configIntelRedAlarm;// 
#endif	
	CConfigBlindDetect		m_configBlind;		/*!<  */
	CConfigPlay				m_configPlay;		/*!<  */

	CConfigStorageNotExist	m_configStorageNotExist;	/*!<  */
	CConfigStorageFailure	m_configStorageFailure;		/*!<  */
	CConfigStorageLowSpace	m_configStorageLowSpace;	/*!<  */
	CConfigNetAbort			m_configNetAbort;			/*!< */
	CConfigNetArp			m_configNetArp;				/*!< IP*/
	CConfigEncode			m_configEncode;		/*!<  */

	CConfigVideoWidget		m_configVideoWidget;/*!<  */

	CConfigAutoMaintain		m_configAutoMaintain;/*!< */

	CConfigOneKeyDisarm	m_configOneKeyDisarm; /*!< */

	CConfigVideoRoimap		m_configVideoRoimap; /*!< */
	
	CConfigSnap m_configSnap; /*!< >*/
	CConfigSnapTiming 		m_configSnapTiming; 	/*!<  */
	/************network************************/
	/************network************************/
	CConfigNetIpv6		m_configNetIpv6;
	CConfigNetCommon     m_configNetCommon;
	CConfigNetHttps 	m_configNethttps;
	CConfigWjaServerInfo m_configWjaServerInfo;
	CConfigFTPServer            m_configFTPServer;
	CConfigFTPApplication     m_configFTPApplication;
	CConfigNetIPFilter        m_configNetIPFilter;
	CConfigNetMultiCast     m_configNetMultiCast;
	CConfigNetDDNS         m_configNetDDNS;
	CConfigNetAlarmServer  m_configNetAlarmServer;
	CConfigNetNTP           m_configNetNTP;
	CConfigNetEmail          m_configNetEmail;
	CConfigNetSniffer         m_configNetSniffer;
	CConfigRECState	m_configRECState;

	CConifgRegServer          m_configRegServer;
	CConfigDHCP              m_configDHCP;
	CConfigAudioInFormat 	m_configAudioInFormat;
    CConfigVoicePrompts     m_ConfigVoicePrompts;/*!<  */
	CConfigNetUPNP           m_configUPNP;	
	CConfigAUTH				m_configauth;
    CConfigStoragePath      m_configStoragePath;

#ifdef HIFOCUS
	CConfigWebSocket m_configWebSocket;
	CConfigNetPush m_configNetPush;
#endif
#ifdef SUPPORT_SSH
	CConfigDeveloperDebug m_configSshDebug;
#endif

#ifdef SUPPORT_SNMP
	CConfigNetSnmp m_configNetSnmp;
#endif

#ifdef FUNCTION_SUPPORT_RTSP
    CConfigNetRtspSet m_configNetRtspSet;
#endif

#if defined(LIBRTMP) || defined(LIBRTMPS)
	CConfigLIBRTMP m_configLibRtmpSet;
#endif

//zmyadd
#ifdef GB28181
	CConfigGBRegSet m_configGBRegSet;
	CConifgGBCatalogSet m_configGBCatalogSet;
	CConifgGBParam m_configGBParam;
	CConifgGB28181 m_configGB28181;
#endif


#ifdef _SUVA
	CConfigSuvaDetect m_ConfigSuvaDetect;
    CConfigSuvaWorksheet m_ConfigSuvaWorksheet;
#endif
#ifdef _FUN_RECORD_MULTISTREAM
    CConfigRecordMultiStream m_ConfigRecordMultiStream;
#endif

#ifdef ONVIFNEW
	CConfigOnvifServer m_configOnvifServer;
#endif
/*BEGIN:add by longyuanbin 2019-9-24*/
#ifdef ONVIFNEW  
	CConfigOnvifAnalyticsCfg m_configOnvifAnalytics;
	CConfigOnvifOSDs m_configOnvifOSDs;
	CConfigOnvifAudioDecodes m_configOnvifAudioDecode;
	CConfigOnvifAudioSource m_configOnvifAudioSource;
#endif 
/*END:add by longyuanbin */
#ifdef _2761_EXCEPTION_CHK_
	CConfigEncoderDetect m_EncoderDetect;
#endif
	CConfigNetCloudSet m_CloudSet;
#ifdef COM_TRANS_PIC
	CConfigComPic m_ComPic;
#endif
#ifdef DAHUA_PRIVATE
	CConfigNetDahuaTCP m_Dhtcp;
#endif
#ifdef TUYAP2P
	CConfigTUYACloud m_TUYACloud;
#endif
#ifdef QIPCP2P
	CConfigQIPCCloud m_QIPCCloud;
#endif
#if defined(WIFI_QUICKCONNECT) || defined(SIGNALINKS_WIFI)
	CConfigWifiPair m_WifiPair;
#endif
#ifdef SHARPI
	CConfigSharpIOTA m_sharpiOTA;
#endif

#ifdef TIANYING
	CConfigTianYingOTA m_tiantingOTA;
#endif

#ifdef NEWWAYP2P
	CConfigNEWWAYCloud m_NEWWAYCloud;
#endif

#ifdef RTMP_CLIENT
	CConfigRTMPClient m_RTMPClient;
#endif

#ifdef ACCUMSMART
	CConfigAccumSmartPost m_AccumSmartPost;
#endif

#ifdef PPCSP2P
	CConfigPPCSPwd m_PPCSPwd;
#endif

#ifdef TUTK
	CConfigTUTKPwd m_TUTKPwd;
#endif

#if defined(JIUANYS) || defined(EDMPCLOUD)
	CConfigJiuanYsCfg m_JiuanYsCfg;
#endif

#if defined(HDMPCLOUD)
	CConfigHdmpCfg m_HdmpCfg;
#endif


	CTimer m_Timer;
	std::string m_stream;	// 
	
private:
	int ZipConfig(CConfigTable& cfg);
	int CopyConfigData(void* pBuf, int& iLen);
	int WriteConfigData(void* pBuf, int iLen);
	int UnZipConfig(CConfigTable& cfg);

private:
	gzFile	 		m_ZipConfig;
	CFile 			m_pFileReadWrite;
	std::string 	m_StrConfig;
	
#define TempZipConfigFile			"/var/tmp/ZipConfigTmp"
};

#define g_Config (*CConfigManager::instance())

#endif //__CONFIG_MANAGER__

