#ifndef __JUAN_MOBILE_NETWORK_MANAGE_THREAD_H__
#define __JUAN_MOBILE_NETWORK_MANAGE_THREAD_H__

#ifdef _USB_JIMI_4G_MODULE


#include <unistd.h>
#include <unordered_map>
#include "Main.h"
#include "System/Object.h"
#include "System/Packet.h"
#include "System/AppEvent.h"			/**/
#include "Functions/Record.h"
#include "Functions/Snap.h"
#include "Functions/DriverManager.h"
#include "MultiTask/Thread.h"
#include "Configs/ConfigManager.h"
#include "Configs/ConfigEvents.h"
#include "APIs/Ptz.h"
#include "APIs/Lte.h"
#include "APIs/ttyusb.h"
#include "Functions/AudioManager.h"
#include "APIs/Net.h"
#include "Net/NetWorkService.h"
#include "System/Log.h"
#include "Configs/ConfigNet.h"
#include "Net/NetConfig.h"
#include "Net/Dlg/DlgDDNSCli.h"
#include "System/Console.h"
#include "Net/INet/INet.h"

#define AT_SIM_INFO_FILE	"/mnt/mtd/Config/at_sim_info.conf"
#define AT_WRITE_IMEI	"/mnt/mtd/WriteImei"
#define AT_APN_FILE	"/mnt/mtd/Config/apn_info.conf"  // apn

enum OPERATOR_TYPE
{
	/**/
	OPERATOR_TYPE_UNKNOWN = 0,
	/**/
	OPERATOR_TYPE_CMCC,
	/**/
	OPERATOR_TYPE_CUCC,
	/**/
	OPERATOR_TYPE_CTCC,
	/*Airtel*/
	OPERATOR_TYPE_AIRTRL,
	/*Jio*/
	OPERATOR_TYPE_JIO = 5,
	/*Vi*/
	OPERATOR_TYPE_VI,
	/*AIRCEL*/
	OPERATOR_TYPE_AIRCEL,
	/*BSNL*/
	OPERATOR_TYPE_BSNL,
	/*Reliance*/
	OPERATOR_TYPE_RELIANCE,
	/*Uninor*/
	OPERATOR_TYPE_UNINOR = 10,
};

class JiMiMobileNetworkManageThread: public CThread
{
public:
	PATTERN_SINGLETON_DECLARE(JiMiMobileNetworkManageThread);
	JiMiMobileNetworkManageThread();
	~JiMiMobileNetworkManageThread();
	
	bool Start();
	bool Stop(bool bWaited = false);
	int GetNetworkStatus(); //0:  1
	int Match_Operator_Info(char* response);//cops
	int Huasim_Query_HuaSim_AT_FOTA(void);

	int Huasim_Query_AT_ECHO(int enable);

	int Huasim_Query_AT_CPIN(void);//PIN 

	int Huasim_Query_AT_ATI(void);// MT   ID 

	int Huasim_Query_AT_CEREG(void);//EPS 

	int Huasim_Set_HuaSim_AT_QIACT(void);

	int Huasim_Query_AT_CIMI(char* response);// IMSI
	
	int Huasim_Query_AT_ICCID(char* response);//

	int Huasim_Query_AT_CGSN(char* response);//  IMEI     SN 

	int Huasim_Query_AT_EGMR(char* imei);//  IMEI     SN 

	int Huasim_Query_AT_COPS(void);// 

	int Huasim_Query_AT_CSQ(void);//
		
	int Huasim_Query_AT_CNUM (char* response);//

	 // 
	int Huasim_Query_AT_CGATT(void);
	int Set_AT_CGATT(int mode);
	int Set_AT_CFUN(int mode);
	int Huasim_Query_AT_PROD(int mode);

private:
	void ThreadProc();	

	bool Init();
	
	bool RefreshRoute(bool check = false);

	int Write_AT_Command(const char *startString, void* pData, int len);

	int LteWrite(void* pData, unsigned int len);

	int LteRead(void* pData, unsigned int len, int iTimeout);

	int Huasim_Set_AT_DongleMode(void);
	//
	int Set_AT_CGDCONT(int index, char* apn, char *pdpAddr, char *pdpType); //APN
	int Get_AT_QNETDEVCTL(); // 
	
	int dhcpcLteNetwork(void);

	int set_wifi_4g_power_state(int state);

	static void* DevUSBNodeReadThread(void *args);

	static void* DevUSBNodeUpdateReadThread(void *args);
	
private:
	static CMutex m_LteFdMutex;
	CMutex m_RefreshRouteMutex;
	
	unsigned long long m_timetick;
	int m_checkTimeInterval;

	bool m_isCheckFinsh;

	static bool m_checkOTAFlag;
	static bool m_audioPlayFlag;
	static int m_lte_fd;

	int 	m_maintainflag;
	bool 	m_connectsuccessflag;

	int 	m_networkstatus;
	int 	m_isSimCardOK;
	int 	m_SimConnectAudio;
	int 	m_SimDisConnectAudio;
	MANUFACTURER m_mfg;
};

#define g_JiMiMobileNetworkManage (*JiMiMobileNetworkManageThread::instance())

#endif  // _USB_JIMI_4G_MODULE

#endif
