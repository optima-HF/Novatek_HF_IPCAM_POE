

#include "Functions/JiMiMobileNetworkManageThread.h"
#include "APIs/Lte.h"
#include "APIs/ttyusb.h"

#ifdef _USB_JIMI_4G_MODULE

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <termios.h>
#include <sys/prctl.h>

#include <sys/types.h>
#include <sys/shm.h>
#include <iostream>
#include <sys/time.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include "System/DevSearch.h"
#include "System/System.h"

#if defined(HDMPCLOUD)
#include "hdmpManager.h"
#endif

#define TERMIOS_CLEAR_ISIG      (1 << 0)
#define TERMIOS_RAW_CRNL_INPUT  (1 << 1)
#define TERMIOS_RAW_CRNL_OUTPUT (1 << 2)
#define TERMIOS_RAW_CRNL        (TERMIOS_RAW_CRNL_INPUT|TERMIOS_RAW_CRNL_OUTPUT)
#define TERMIOS_RAW_INPUT       (1 << 3)

// 
#if defined(HDMPCLOUD) ||  (defined(HSDP2P) && defined(HIFOCUS))
#define PINFADDR_1 "www.google.com"
#define PINFADDR_2 "www.hfaiot.com" // hifocus 
#else
#define PINFADDR_1 "www.google.com"
#define PINFADDR_2 "www.baidu.com"
#endif

typedef struct
{
	char	iccid[32];
	char	imsi[32];
	char	imei[32];
	char	sequence;//(1,2,3,4)
	char	networkStatus;//,0-failed 1-success
	char	csq;//0-99, 99-
	char	phoneType;//,0-,1-,2-,3-
	char	reserve[3];
	char	errorMsg;//,0-,1-
	int		opercode;
	char	reserve1[28];
}AT_SIM_INFO;

typedef struct
{
	char		defaultUseSeedCard;//(),0-,1-sim1,2-sim2
	char		plineStatus;//,0-, 1-
	char		curUseSeedCard;//,1-sim1,2-sim2
	char		isActive;//,0-no, 1-yes
	char		lteDeviceStatus;//Lte 4G,0-,1-,,4G
	char		reserve[3];
	AT_SIM_INFO	seedCard[2];//
	char		lac[16];
	char		cell[16];
	char		reserve1[32];
}AT_SIM_INFO_T;

CMutex JiMiMobileNetworkManageThread::m_LteFdMutex;
int JiMiMobileNetworkManageThread::m_lte_fd = -1;
bool JiMiMobileNetworkManageThread::m_checkOTAFlag = true;
bool JiMiMobileNetworkManageThread::m_audioPlayFlag = true;

int  get_termios_and_make_raw(int fd, struct termios *newterm, struct termios *oldterm, int flags)
{int r;

	memset(oldterm, 0, sizeof(*oldterm)); /* paranoia */
	r = tcgetattr(fd, oldterm);
	*newterm = *oldterm;
	newterm->c_lflag &= ~(ICANON | ECHO | ECHONL);
	if (flags & TERMIOS_CLEAR_ISIG) {
		newterm->c_lflag &= ~ISIG;
	}
	newterm->c_cc[VMIN] = 1;
	newterm->c_cc[VTIME] = 0;

	if (flags & TERMIOS_RAW_CRNL_INPUT) {
		newterm->c_iflag &= ~(IXON | ICRNL);
	}
	if (flags & TERMIOS_RAW_INPUT) {
#ifndef IMAXBEL
# define IMAXBEL 0
#endif
#ifndef IUCLC
# define IUCLC 0
#endif
#ifndef IXANY
# define IXANY 0
#endif
		newterm->c_iflag &= ~(IXOFF|IXON|IXANY|BRKINT|INLCR|ICRNL|IUCLC|IMAXBEL);
	}
	return r;
}


void* JiMiMobileNetworkManageThread::DevUSBNodeUpdateReadThread(void *args)
{
	pthread_detach(pthread_self());

	sleep(90);
	char usbpath[32] = {0};
	int i = 0;
	
	do{
		sleep(1);
		LIBDVR_PRINT("Start DevUSBNodeUpdateReadThread i = %d\n", i);
			
		memset(usbpath,0x0, sizeof(usbpath));
		snprintf(usbpath,sizeof(usbpath), "/dev/ttyUSB%d", i);
		if(access(usbpath, F_OK) == 0)
		{
			break;
		}
		i++;
	}while(i < 20);

	if(strnlen(usbpath,sizeof(usbpath)) == 0)
	{
		return NULL;
	}

	char data[1024];
	FILE *fp = NULL;
	char cmd[128] = {0};
	
	LIBDVR_PRINT("usbpath: <%s> \n", usbpath);
	snprintf(cmd, sizeof(cmd),"cat %s", usbpath);
	fp = popen(cmd, "r");
	int nread = 0;
	nread = fread(data,1,1024,fp); //,5	
	LIBDVR_PRINT("FOTA Finish, data: <%s> \n", data);

	sleep(5);
	SystemShell("sync &");
	sleep(1);
	SystemShell("reboot");
}


void* JiMiMobileNetworkManageThread::DevUSBNodeReadThread(void *args)
{
	JiMiMobileNetworkManageThread *pYsMobileNetworkManageThread = (JiMiMobileNetworkManageThread*)args;
	prctl(PR_SET_NAME, "DevUSBNodeReadThread");
	
	pthread_detach(pthread_self());

	if(m_lte_fd < 0)
	{
		LIBDVR_PRINT("LteRead lte_fd < 0\n");
		return NULL;
	}

	LIBDVR_PRINT("Start HuaSim Module FOTA Check Thread\n");

	int iRet = -1;
	char data[1024] = {0};
	char *pData = data;
	int off = 0, ret = 0;
	static int update = 0;  

	while(1)
	{
		m_LteFdMutex.Enter();
		ret = read(m_lte_fd, pData + off, sizeof(data) - off);
		if(ret <= 0)
		{
			if(strnlen(data,sizeof(data)) > 0)
			{
				LIBDVR_PRINT("data : %s \n", data);
				if(strstr(data, "$FOTA_NONE") || strstr(data, "$AMS CONNECT ERROR"))
				{					
					LIBDVR_PRINT("HuaSim Module No FOTA Task \n");
					#if 0
					iRet = PingIPAddr((char *)"www.google.com", (char *)"eth1", 2);//
					if (100 == iRet)
					{
						printf("ping www.google.com failed, try www.baidu.com \n");
						iRet = PingIPAddr((char *)"www.baidu.com", (char *)"eth1", 2);//
						if(iRet == 100)
						{
							if(m_lte_fd > 0)
							{
								close(m_lte_fd);
								m_lte_fd = -1;
							}
							
							m_LteFdMutex.Leave();
					#endif		
							sleep(1);
							pYsMobileNetworkManageThread->set_wifi_4g_power_state(0);
							sleep(2);
							pYsMobileNetworkManageThread->set_wifi_4g_power_state(1);
							sleep(5);

							m_audioPlayFlag = false;							
							m_checkOTAFlag = false;
							pYsMobileNetworkManageThread->Init();
							return NULL;
					#if 0		
						}
					}

					m_checkOTAFlag = false;
					m_LteFdMutex.Leave();
					return NULL;
					#endif
				}else if(strcmp(data, "$FOTA_UPDATE") == 0)
				{
					LIBDVR_PRINT("HuaSim Module Get FOTA Task \n");
				}else if(strstr(data, "$FOTA_DL_0")) /*FOTA,USB,update,UBS0/USB2*/
				{
					LIBDVR_PRINT("FOTA Task Downloading <%s> \n", data);
					if(0 == update)
					{
						update = 1;
						//update
						pthread_t ttyusb_read_thread = 0;
						pthread_create(&ttyusb_read_thread, NULL, DevUSBNodeUpdateReadThread, NULL);
					}
					
				}else if(strstr(data, "+QIND: \"FOTA\""))
				{
					if(strstr(data, "+QIND: \"FOTA\",\"DOWNLOADING\""))
					{
						if(0 == update)
						{
							update = 1;
							//update
							pthread_t ttyusb_read_thread = 0;
							pthread_create(&ttyusb_read_thread, NULL, DevUSBNodeUpdateReadThread, NULL);
						}
					}
					
					if(strstr(data, "+QIND: \"FOTA\",\"END\",504"))  //504,OTA,,OTA
					{
						if(m_lte_fd > 0)
						{
							close(m_lte_fd);
							m_lte_fd = -1;
						}
						
						m_checkOTAFlag = false;
						m_LteFdMutex.Leave();	
						
						sleep(1);
						pYsMobileNetworkManageThread->set_wifi_4g_power_state(0);
						sleep(2);
						pYsMobileNetworkManageThread->set_wifi_4g_power_state(1);
						sleep(5);

						m_audioPlayFlag = false;							
						m_checkOTAFlag = false;
						pYsMobileNetworkManageThread->Init();
							
						LIBDVR_PRINT("Exit HuaSim Module FOTA Check Thread \n");
						return NULL;
					}else if(strstr(data, "+QIND: \"FOTA\",\"HTTPEND\",707"))
					{
						m_LteFdMutex.Leave();
						LIBDVR_PRINT("HttpServer Close! Exit HuaSim Module FOTA Check Thread \n");
						return NULL;
					}
				}else if(strcmp(data, "POWER ON") == 0)
				{
					LIBDVR_PRINT("FOTA Task Finish, PowerOn Device!! <%s> \n", data);
					SystemShell("sync &");
					sleep(1);
					SystemShell("reboot");
				}else if(strstr(data, "$AMS Download Fail")) //
				{
					g_JiMiMobileNetworkManage.Huasim_Query_HuaSim_AT_FOTA();
				}
			}
			memset(data, 0x0, sizeof(data));
			off = 0;
			ret = 0;
			m_LteFdMutex.Leave();
			continue;
		}
		off += ret;
		m_LteFdMutex.Leave();
		usleep(10000);
	}
}

PATTERN_SINGLETON_IMPLEMENT(JiMiMobileNetworkManageThread);

static int GetOperatorType(const char* operatorCode)
{
	if(!operatorCode){
		return OPERATOR_TYPE_UNKNOWN;
	}
    // 
    if (strcmp(operatorCode, "CHINA MOBILE") == 0 ||
        strcmp(operatorCode, "46000") == 0 ||
        strcmp(operatorCode, "46002") == 0 ||
        strcmp(operatorCode, "46007") == 0) {
        return OPERATOR_TYPE_CMCC;
    }
    
    // 
    if (strcmp(operatorCode, "UNICOM") == 0 ||
        strcmp(operatorCode, "46001") == 0 ||
        strcmp(operatorCode, "46006") == 0) {
        return OPERATOR_TYPE_CUCC;
    }
    
    // 
    if (strcmp(operatorCode, "CHN-CT") == 0 ||
        strcmp(operatorCode, "46003") == 0 ||
        strcmp(operatorCode, "46005") == 0 ||
        strcmp(operatorCode, "46011") == 0) {
        return OPERATOR_TYPE_CTCC;
    }
    
    // Airtel ()
    if (strcmp(operatorCode, "40410") == 0 ||
        strcmp(operatorCode, "40402") == 0 ||
        strcmp(operatorCode, "40403") == 0 ||
        strcmp(operatorCode, "40416") == 0 ||
        strcmp(operatorCode, "40431") == 0 ||
        strcmp(operatorCode, "40440") == 0 ||
        strcmp(operatorCode, "40445") == 0 ||
        strcmp(operatorCode, "40449") == 0 ||
        strcmp(operatorCode, "63310") == 0 ||
        strcmp(operatorCode, "40470") == 0 ||
        strcmp(operatorCode, "40490") == 0 ||
        strcmp(operatorCode, "40492") == 0 ||
        strcmp(operatorCode, "40493") == 0 ||
        strcmp(operatorCode, "40494") == 0 ||
        strcmp(operatorCode, "40495") == 0 ||
        strcmp(operatorCode, "40496") == 0 ||
        strcmp(operatorCode, "40497") == 0 ||
        strcmp(operatorCode, "40498") == 0 ||
        strcmp(operatorCode, "40551") == 0 ||
        strcmp(operatorCode, "40552") == 0 ||
        strcmp(operatorCode, "40553") == 0 ||
        strcmp(operatorCode, "40554") == 0 ||
        strcmp(operatorCode, "40555") == 0 ||
        strcmp(operatorCode, "40556") == 0 ||
        strcmp(operatorCode, "40525") == 0 ||
        strcmp(operatorCode, "40526") == 0 ||
        strcmp(operatorCode, "40527") == 0 ||
        strcmp(operatorCode, "40528") == 0 ||
        strcmp(operatorCode, "40529") == 0 ||
        strcmp(operatorCode, "40530") == 0 ||
        strcmp(operatorCode, "40531") == 0 ||
        strcmp(operatorCode, "40532") == 0 ||
        strcmp(operatorCode, "40533") == 0 ||
        strcmp(operatorCode, "40534") == 0 ||
        strcmp(operatorCode, "40535") == 0 ||
        strcmp(operatorCode, "40536") == 0 ||
        strcmp(operatorCode, "40537") == 0 ||
        strcmp(operatorCode, "40538") == 0 ||
        strcmp(operatorCode, "40539") == 0 ||
        strcmp(operatorCode, "40541") == 0 ||
        strcmp(operatorCode, "40542") == 0 ||
        strcmp(operatorCode, "40543") == 0 ||
        strcmp(operatorCode, "40544") == 0 ||
        strcmp(operatorCode, "40545") == 0 ||
        strcmp(operatorCode, "40546") == 0 ||
        strcmp(operatorCode, "40547") == 0) {
        return OPERATOR_TYPE_AIRTRL;
    }
    
    // Jio ()
    if (strcmp(operatorCode, "405872") == 0 ||
        strcmp(operatorCode, "405840") == 0 ||
        strcmp(operatorCode, "40554") == 0 ||
        strcmp(operatorCode, "40555") == 0 ||
        strcmp(operatorCode, "40556") == 0 ||
        strcmp(operatorCode, "405857") == 0 ||
        strcmp(operatorCode, "405858") == 0 ||
        strcmp(operatorCode, "405859") == 0 ||
        strcmp(operatorCode, "405860") == 0 ||
        strcmp(operatorCode, "405861") == 0 ||
        strcmp(operatorCode, "405862") == 0 ||
        strcmp(operatorCode, "405863") == 0 ||
        strcmp(operatorCode, "405864") == 0 ||
        strcmp(operatorCode, "405865") == 0 ||
        strcmp(operatorCode, "405866") == 0 ||
        strcmp(operatorCode, "405867") == 0 ||
        strcmp(operatorCode, "405868") == 0 ||
        strcmp(operatorCode, "405869") == 0 ||
        strcmp(operatorCode, "405870") == 0 ||
        strcmp(operatorCode, "405871") == 0 ||
        strcmp(operatorCode, "405872") == 0 ||
        strcmp(operatorCode, "405873") == 0 ||
        strcmp(operatorCode, "405874") == 0) {
        return OPERATOR_TYPE_JIO;
    }
    
    // VI ()
    if (strcmp(operatorCode, "40411") == 0 ||
        strcmp(operatorCode, "40401") == 0 ||
        strcmp(operatorCode, "40404") == 0 ||
        strcmp(operatorCode, "40405") == 0 ||
        strcmp(operatorCode, "40407") == 0 ||
        strcmp(operatorCode, "40412") == 0 ||
        strcmp(operatorCode, "40413") == 0 ||
        strcmp(operatorCode, "40414") == 0 ||
        strcmp(operatorCode, "40415") == 0 ||
        strcmp(operatorCode, "40419") == 0 ||
        strcmp(operatorCode, "40420") == 0 ||
        strcmp(operatorCode, "40422") == 0 ||
        strcmp(operatorCode, "40424") == 0 ||
        strcmp(operatorCode, "40427") == 0 ||
        strcmp(operatorCode, "40430") == 0 ||
        strcmp(operatorCode, "40443") == 0 ||
        strcmp(operatorCode, "40444") == 0 ||
        strcmp(operatorCode, "40446") == 0 ||
        strcmp(operatorCode, "40456") == 0 ||
        strcmp(operatorCode, "40460") == 0 ||
        strcmp(operatorCode, "40478") == 0 ||
        strcmp(operatorCode, "40482") == 0 ||
        strcmp(operatorCode, "40484") == 0 ||
        strcmp(operatorCode, "40486") == 0 ||
        strcmp(operatorCode, "40487") == 0 ||
        strcmp(operatorCode, "40488") == 0 ||
        strcmp(operatorCode, "40489") == 0 ||
        strcmp(operatorCode, "40566") == 0 ||
        strcmp(operatorCode, "40567") == 0 ||
        strcmp(operatorCode, "40570") == 0 ||
        strcmp(operatorCode, "405750") == 0 ||
        strcmp(operatorCode, "405751") == 0 ||
        strcmp(operatorCode, "405752") == 0 ||
        strcmp(operatorCode, "405753") == 0 ||
        strcmp(operatorCode, "405754") == 0 ||
        strcmp(operatorCode, "405755") == 0 ||
        strcmp(operatorCode, "405756") == 0 ||
        strcmp(operatorCode, "405799") == 0 ||
        strcmp(operatorCode, "405845") == 0 ||
        strcmp(operatorCode, "405846") == 0 ||
        strcmp(operatorCode, "405847") == 0 ||
        strcmp(operatorCode, "405848") == 0 ||
        strcmp(operatorCode, "405849") == 0 ||
        strcmp(operatorCode, "405850") == 0 ||
        strcmp(operatorCode, "405851") == 0 ||
        strcmp(operatorCode, "405852") == 0 ||
        strcmp(operatorCode, "405853") == 0 ||
        strcmp(operatorCode, "405908") == 0 ||
        strcmp(operatorCode, "405909") == 0 ||
        strcmp(operatorCode, "405910") == 0 ||
        strcmp(operatorCode, "405911") == 0) {
        return OPERATOR_TYPE_VI;
    }
    
    // Aircel ()
    if (strcmp(operatorCode, "40417") == 0 ||
        strcmp(operatorCode, "40425") == 0 ||
        strcmp(operatorCode, "40428") == 0 ||
        strcmp(operatorCode, "40429") == 0 ||
        strcmp(operatorCode, "40435") == 0 ||
        strcmp(operatorCode, "40437") == 0 ||
        strcmp(operatorCode, "40441") == 0 ||
        strcmp(operatorCode, "40442") == 0 ||
        strcmp(operatorCode, "40491") == 0 ||
        strcmp(operatorCode, "405800") == 0 ||
        strcmp(operatorCode, "405801") == 0 ||
        strcmp(operatorCode, "405803") == 0 ||
        strcmp(operatorCode, "405804") == 0 ||
        strcmp(operatorCode, "405805") == 0 ||
        strcmp(operatorCode, "405806") == 0 ||
        strcmp(operatorCode, "405809") == 0 ||
        strcmp(operatorCode, "405810") == 0 ||
        strcmp(operatorCode, "405811") == 0) {
        return OPERATOR_TYPE_AIRCEL;
    }
    
    // BSNL ()
    if (strcmp(operatorCode, "40434") == 0 ||
        strcmp(operatorCode, "40438") == 0 ||
        strcmp(operatorCode, "40451") == 0 ||
        strcmp(operatorCode, "40453") == 0 ||
        strcmp(operatorCode, "40454") == 0 ||
        strcmp(operatorCode, "40455") == 0 ||
        strcmp(operatorCode, "40457") == 0 ||
        strcmp(operatorCode, "40458") == 0 ||
        strcmp(operatorCode, "40459") == 0 ||
        strcmp(operatorCode, "40462") == 0 ||
        strcmp(operatorCode, "40464") == 0 ||
        strcmp(operatorCode, "40466") == 0 ||
        strcmp(operatorCode, "40471") == 0 ||
        strcmp(operatorCode, "40472") == 0 ||
        strcmp(operatorCode, "40473") == 0 ||
        strcmp(operatorCode, "40474") == 0 ||
        strcmp(operatorCode, "40475") == 0 ||
        strcmp(operatorCode, "40476") == 0 ||
        strcmp(operatorCode, "40477") == 0 ||
        strcmp(operatorCode, "40479") == 0 ||
        strcmp(operatorCode, "40480") == 0 ||
        strcmp(operatorCode, "40481") == 0) {
        return OPERATOR_TYPE_BSNL;
    }
    
    // Reliance ()
    if (strcmp(operatorCode, "40409") == 0 ||
        strcmp(operatorCode, "40418") == 0 ||
        strcmp(operatorCode, "40436") == 0 ||
        strcmp(operatorCode, "40450") == 0 ||
        strcmp(operatorCode, "40452") == 0 ||
        strcmp(operatorCode, "40467") == 0 ||
        strcmp(operatorCode, "40483") == 0 ||
        strcmp(operatorCode, "40485") == 0 ||
        strcmp(operatorCode, "40501") == 0 ||
        strcmp(operatorCode, "40503") == 0 ||
        strcmp(operatorCode, "40504") == 0 ||
        strcmp(operatorCode, "40505") == 0 ||
        strcmp(operatorCode, "40506") == 0 ||
        strcmp(operatorCode, "40507") == 0 ||
        strcmp(operatorCode, "40508") == 0 ||
        strcmp(operatorCode, "40509") == 0 ||
        strcmp(operatorCode, "40510") == 0 ||
        strcmp(operatorCode, "40511") == 0 ||
        strcmp(operatorCode, "40512") == 0 ||
        strcmp(operatorCode, "40513") == 0 ||
        strcmp(operatorCode, "40514") == 0 ||
        strcmp(operatorCode, "40515") == 0 ||
        strcmp(operatorCode, "40517") == 0 ||
        strcmp(operatorCode, "40518") == 0 ||
        strcmp(operatorCode, "40519") == 0 ||
        strcmp(operatorCode, "40520") == 0 ||
        strcmp(operatorCode, "40521") == 0 ||
        strcmp(operatorCode, "40522") == 0 ||
        strcmp(operatorCode, "40523") == 0) {
        return OPERATOR_TYPE_RELIANCE;
    }
    
    // Uninor ()
    if (strcmp(operatorCode, "405819") == 0 ||
        strcmp(operatorCode, "405818") == 0 ||
        strcmp(operatorCode, "405820") == 0 ||
        strcmp(operatorCode, "405821") == 0 ||
        strcmp(operatorCode, "405822") == 0 ||
        strcmp(operatorCode, "405880") == 0 ||
        strcmp(operatorCode, "405927") == 0 ||
        strcmp(operatorCode, "405929") == 0) {
        return OPERATOR_TYPE_UNINOR;
    }
    
    return OPERATOR_TYPE_UNKNOWN;
}

JiMiMobileNetworkManageThread::JiMiMobileNetworkManageThread():CThread("JiMiMobileNetworkManageThread", 20, g_nLogicNum)
{
	m_timetick = 0;
	m_checkTimeInterval = 60;
	m_isCheckFinsh = false;
	m_checkOTAFlag = true;
	m_audioPlayFlag = true;
	m_lte_fd = -1;
	m_maintainflag = 0;
	m_connectsuccessflag = false;
	m_networkstatus = 0;
	m_isSimCardOK = 0;
	m_SimConnectAudio = 0;
	m_SimDisConnectAudio = 0;
	m_waitRegisterOper = false;
}


JiMiMobileNetworkManageThread::~JiMiMobileNetworkManageThread()
{

}

bool JiMiMobileNetworkManageThread::Start()
{
	if(!IsThreadOver())
	{
		return true;
	}

	#ifdef JIUANYS
	CConfigJiuanYsCfg YsConfig;
    YsConfig.update();
    CONFIG_JIUANYS_CONF &ysCfg = YsConfig.getConfig();
	m_maintainflag = ysCfg.mainttainFlag;
	ysCfg.mainttainFlag = 0;
	YsConfig.commit();
	#endif

	if(m_maintainflag == 1)
	{
		m_audioPlayFlag = false;
	}
	
	if(!CreateThread())
	{
		trace("CreateThread failed\n");
		return false;
	}

	return true;
}


bool JiMiMobileNetworkManageThread::Stop(bool bWaited)
{
	return DestroyThread(bWaited);
}

int JiMiMobileNetworkManageThread::GetNetworkStatus()
{
	return m_networkstatus;
}

int JiMiMobileNetworkManageThread::Match_Operator_Info(char* response)
{
	return GetOperatorType(response);
}


void JiMiMobileNetworkManageThread::ThreadProc()
{
	int iRet = -1;
	bool initFlag = true;
	unsigned long long timetick = 0;
	int firstFailure = 1;
	int tryCount = 0;
	int simOk = 0;
	int Hotswap = 0; // SIM
	
	#if 0
	//,
	CConfigVideoWidget _ccfgVW,* pccfgVW = &_ccfgVW;
	pccfgVW->update();
	CONFIG_VIDEOWIDGET&  cfgvw_t = pccfgVW->getConfig();
	
	CConfigChannelTitle pCfgTitle;
	pCfgTitle.update();
	CONFIG_CHANNELTITLE& ConfigTitle = pCfgTitle.getConfig();
	
	memset(ConfigTitle.strName, 0, sizeof(ConfigTitle.strName));
	pCfgTitle.commit();

	cfgvw_t.TimeTitle.bEncodeBlend = 1;
	cfgvw_t.TimeTitle.bPreviewBlend = 1;
#if defined(PLAT_RTS3917N) || defined(PLAT_RTS3918N)
	//CPPLUS
	cfgvw_t.TimeTitle.rcRelativePos.left= 250;
	cfgvw_t.TimeTitle.rcRelativePos.top= 250;
#else
	cfgvw_t.TimeTitle.rcRelativePos.left= 7000;
	cfgvw_t.TimeTitle.rcRelativePos.top= 100;
#endif
	cfgvw_t.TimeTitle.rcRelativePos.right= 8192;
	cfgvw_t.TimeTitle.rcRelativePos.bottom= 8192;
	pccfgVW->commit();
	#endif

	bool rlt = true;

	if(!Init())
	{
		printf("\033[34m[112233] LTE Init Failure!!!  FILE:%s,FUC:%s,LINE:%d\033[0m\n", __FILE__,__func__,__LINE__);
		rlt = false;
		//return;
	}

	if(rlt)
	{
		while(m_checkOTAFlag)
		{
			sleep(1);
		}

		//dhcp
		// sleep(3);
	}
	
	while(m_bLoop)
	{		
		if(sys_checkLostMscTime(m_timetick) > m_checkTimeInterval*1000)
		{
			RefreshRoute();
		}
		if(sys_checkLostMscTime(timetick) > 5*1000)
		{
			simOk = Huasim_Query_AT_CPIN();
			if(Hotswap && simOk != AT_ERROR)
			{				
				if(!m_SimConnectAudio)
				{
					g_AudioManager.customAudioTip("/mnt/custom/voice/v_SimcardDetected.pcm");
					m_isSimCardOK = 1;
					m_SimConnectAudio = 1;
				}	
									
				// 
				SystemShell("udhcpc -i eth1 -s /mnt/custom/default.script -n");
				initFlag = true;
				firstFailure = 1;
				tryCount = 0;
				Hotswap = 0;
				m_connectsuccessflag = false;
				m_SimDisConnectAudio = 0;
				m_isSimCardOK = 1;
			}


			if(initFlag)
			{
				iRet = PingIPAddr((char *)PINFADDR_1, (char *)"eth1", 2);//
				if(iRet != 100)
				{
					//g_AudioManager.customAudioTip("/var/voice/v_FourGNowWasConnectionSucceed.pcm");
				}else if (100 == iRet)
				{
					printf("ping %s failed, try %s \n", PINFADDR_1, PINFADDR_2);
					iRet = PingIPAddr((char *)PINFADDR_2, (char *)"eth1", 2);//
				}

				if(iRet != 100)
				{
					if(false == m_connectsuccessflag)
					{
						trace("4G Connection Successful !!!\n");
						g_AudioManager.customAudioTip("/mnt/custom/voice/v_FourGNowWasConnectionSucceed.pcm");
						m_connectsuccessflag = true;
					}
					tryCount = 5;
				}else if(iRet == 100 && firstFailure && simOk != AT_ERROR) 
				{
					if(tryCount >= 5) // 4G
					{
						trace("4G Network Connection Failed !!!\n");
						g_AudioManager.customAudioTip("/mnt/custom/voice/v_4GNetworkConnectionFailed.pcm");
						firstFailure = 0;
					}
				}

				if(iRet == 100) //
				{
					iRet = PingIPAddr((char *)PINFADDR_1, (char *)"eth0", 2);//
					if (100 == iRet)
					{
						printf("ping %s failed, try %s \n",PINFADDR_1, PINFADDR_2);
						iRet = PingIPAddr((char *)PINFADDR_2, (char *)"eth0", 2);//
					}
				}

				tryCount++;
				if(iRet != 100 && tryCount > 5) // 4G
				{
					m_isCheckFinsh = true;
					initFlag = false;
				}
			}
			
			// sim
			if(simOk == AT_ERROR)	
			{
				if(!m_SimDisConnectAudio)
				{
					g_AudioManager.customAudioTip("/mnt/custom/voice/v_SimcardNotDetected.pcm");
					m_isSimCardOK = 0;
					m_SimDisConnectAudio = 1;
				}
				m_SimConnectAudio = 0;
				Hotswap = 1;
				Set_AT_CFUN(0);
				sleep(1);
				Set_AT_CFUN(1);
			}

			timetick = sys_getTimeTick();
		}
		usleep(500*1000);
	}
	
}

bool JiMiMobileNetworkManageThread::Init()
{
InitAgain:
	int ret = 0;
	bool rlt = false;
	FILE *fp = NULL;
	if(m_lte_fd > 0)
	{
		close(m_lte_fd);
		m_lte_fd = -1;
	}

	int check = 10;
	while(check>0)
	{
		if(access("/dev/ttyUSB0", F_OK) == 0 || access("/dev/ttyUSB1", F_OK) == 0 
		|| access("/dev/ttyUSB2", F_OK) == 0|| access("/dev/ttyUSB4", F_OK) == 0
		|| access("/dev/ttyUSB4", F_OK) == 0)
		{
			break;
		}
		check--;
		sleep(1);
	}
	int opercode = 0;
	AT_SIM_INFO_T simInfo = {0};
	if ((fp = fopen(AT_SIM_INFO_FILE, "r")) != NULL)
	{
		ret = fread(&simInfo, sizeof(simInfo), 1, fp);
		if (ret > 0){
			opercode = simInfo.seedCard[1].opercode;
			printf("func:%s line:%d simInfo[%d]\n",__func__,__LINE__,opercode);
		}
		fclose(fp);
		fp = NULL;
	}

	MANUFACTURER mfg;
	SERIALTYPE   m_type = TYPE_4G_MODULE;;
	char ttyusb_path[256] = {0};
	memset(ttyusb_path,0,256);
	ret = ttyusb_search_port((unsigned int)PORTAT, ttyusb_path, 256, &mfg, m_type);
	LIBDVR_PRINT("Lte Dev mfg = %d, ttyusb_path = %s\n", mfg, ttyusb_path);
	m_mfg = mfg;
	if(ret != 0 || mfg == MFG_MIN)
	{
		ERR_PRINT("\033[1;32m-->ttyusb_search_port Failure \n \033[0m");
		return false;
	}
	
	if((m_lte_fd = open(ttyusb_path, O_RDWR)) < 0)
	{
		trace("Open Lte Dev Failed ! errno=%d\n",m_lte_fd);
		return false;
	}
	
	struct termios ts;
	struct termios old_ts;
	//struct termios otd;
	tcgetattr(m_lte_fd,&ts); /* STDIN_FILENO1, */
	//ots = ts;
	if(mfg == MOMAGIC)
	{
    get_termios_and_make_raw(m_lte_fd, &ts, &old_ts, 0
        | TERMIOS_CLEAR_ISIG
        | TERMIOS_RAW_INPUT
        | TERMIOS_RAW_CRNL
    );
	}
	 ts.c_lflag &= ~ECHO; /* */
	 ts.c_lflag |= ECHONL;
	tcsetattr(m_lte_fd,TCSAFLUSH,&ts); /*  */
	//tcsetattr(lte_fd,TCSANOW,&ots); /* , */
	trace("Open Lte Dev Successful\n");
#if defined(JIUANYS) || defined(EDMPCLOUD) || defined(TUTK)
	if(m_maintainflag == 0)
	{
		g_AudioManager.customAudioTip("/mnt/custom/voice/v_Start4GMode.pcm");
		sleep(1);
	}
#endif

	// bsp
	OSD_SetModulStstus(1);

	Huasim_Query_AT_ATI();
	if(mfg == MOMAGIC)
	{
		Huasim_Query_AT_ECHO(0);//echo 
		//ip
		Huasim_Set_AT_DongleMode();
		if(Huasim_Query_AT_CPIN() == AT_ERROR)
		{
			if(m_maintainflag == 0)
			{
				g_AudioManager.customAudioTip("/mnt/custom/voice/v_SimcardNotDetected.pcm");
				m_isSimCardOK = 0;
			}
			return rlt;
		}
		rlt = true;
		m_isSimCardOK = 1;

		Huasim_Query_AT_CEREG();
	}
	if(mfg == QUECTEL) // 
	{
		if(Huasim_Query_AT_CPIN() == AT_ERROR)
		{
			if(m_maintainflag == 0)
			{
				g_AudioManager.customAudioTip("/mnt/custom/voice/v_SimcardNotDetected.pcm");
				m_isSimCardOK = 0;
				m_SimDisConnectAudio = 1;
			}
		}else
		{
			g_AudioManager.customAudioTip("/mnt/custom/voice/v_SimcardDetected.pcm");
			m_isSimCardOK = 1;
			m_SimConnectAudio = 1;
		}

		// imeiIMEIFacInfo.PTPIMEI4GIMEI
		// if(access(AT_WRITE_IMEI, F_OK) != 0) // 
		{
			usleep(10*1000);
			#if defined(HDMPCLOUD) ||  (defined(HSDP2P) && defined(HIFOCUS))
			FILE *markFile = NULL;
			char imei[32] = {0};

			//imei
			SAVENANDINFO_T FacInfo;
			memset(&FacInfo, 0, sizeof(FacInfo));	
			int iRet = NandRead(&FacInfo, sizeof(SAVENANDINFO_T));
			Huasim_Query_AT_CGSN(imei);
			debugf("FacInfo.PTPIMEI:[%s] AT IMEI:[%s]\n",FacInfo.PTPIMEI,imei);

			if(strnlen(FacInfo.PTPIMEI,sizeof(FacInfo.PTPIMEI)) > 0 && strcmp(imei, FacInfo.PTPIMEI) != 0)
			{
				debugf("found new imei:%s\n",FacInfo.PTPIMEI);
				// imei
				if(Huasim_Query_AT_EGMR(FacInfo.PTPIMEI) == AT_OK)
				{
					markFile = fopen(AT_WRITE_IMEI, "w");
					if(markFile != NULL)
					{
						fwrite(&imei,sizeof(imei),1,markFile);
						fclose(markFile);
						markFile = NULL;
						debugf("new imei has been written into 4G module success!!!\n");
					}				
				}
			}
			#endif
		}
		simInfo.seedCard[1].sequence = 2;
		memset(&simInfo.seedCard[1].imsi, 0, 32);
		Huasim_Query_AT_CIMI(simInfo.seedCard[1].imsi);

		#if defined(HIFOCUS)	
		if(opercode > 0){
			//
			Set_AT_COPS(COPS_MODE_MANUAL,COPS_FORMAT_NUMERIC,opercode);
			printf("func:%s line:%d Set_AT_COPS[%d]\n",__func__,__LINE__,opercode);
		}
		#endif		

		// APN
		static int productCode = -1, customCode = -1;
		if(productCode < 0 || customCode < 0)
		{
			g_Challenger.GetProductInfo(productCode, customCode);
		}
		// APN, 8apn
		#if defined(JIUANYS) || defined(EDMPCLOUD) || defined(TUTK) || defined(HIFOCUS)
		{
			//APN:www,Jionet,airtelgprs.com,internet,bsnlnet,IP
			// hifocus apnAirtelL IOT.COM, M2MISAFE, JIONET
			//
			printf("Set India Apn\n");
			int index = 1;
			Set_AT_CGDCONT(index++, "www", NULL, "IPV4V6");
			Set_AT_CGDCONT(index++, "Jionet", NULL, "IPV4V6");
			Set_AT_CGDCONT(index++, "airtelgprs.com", NULL, "IPV4V6");
			Set_AT_CGDCONT(index++, "internet", NULL, "IPV4V6");
			Set_AT_CGDCONT(index++, "bsnlnet", NULL, "IPV4V6");
			#if defined(HIFOCUS)
			Set_AT_CGDCONT(index++, "M2MISAFE", NULL, "IPV4V6");
			Set_AT_CGDCONT(index++, "AirtelL IOT.COM", NULL, "IPV4V6");
			#endif
			// apn
			char apn[32] = {0};
			if ((fp = fopen(AT_APN_FILE, "r")) != NULL)
			{
				ret = fread(apn, 1, sizeof(apn), fp);
				if (ret > 0)
				{
					printf("Set custom Apn:%s\n", apn);
					Set_AT_CGDCONT(index++, apn , NULL, "IPV4V6");
				}
				fclose(fp);
				fp = NULL;
			}

			// Set_AT_CFUN(0);
			Set_AT_CFUN(1);
			sleep(3);
			//
			// Get_AT_QNETDEVCTL();
		}
		#endif

		if(!m_isSimCardOK)
		{
			return rlt;
		}

		int i = 0;
		int delay = 5;
		int timeout = 200/delay;
		int value = Huasim_Query_AT_CGATT();
		if(value != 1)
		{
			m_waitRegisterOper = true;

			//,
			if(opercode > 0)
			{
				Set_AT_COPS(COPS_MODE_AUTOMATIC);
				simInfo.seedCard[1].opercode = 0;
				if ((fp = fopen(AT_SIM_INFO_FILE, "w")) != NULL)
				{
					ret = fwrite(&simInfo, sizeof(simInfo), 1, fp);
					if (ret <= 0){
						printf("fwrite %s failed. \n", AT_SIM_INFO_FILE);
					}
					fclose(fp);
					fp = NULL;
				}
			}
			do{
				if(AT_OK == Set_AT_CGATT(1))
				{
					if(AT_OK == Set_AT_CFUN(1))
					{
						break;
					}
				}
				sleep(delay);
				i++;
			}while(i < timeout);
			m_waitRegisterOper = false;
			
		}
		rlt = true;
		Huasim_Query_AT_CEREG();
		
		//
		Get_AT_QNETDEVCTL();
	}
	else //jimi
	{
		//ip
		Huasim_Set_AT_DongleMode();

		if(Huasim_Query_AT_CPIN() == AT_ERROR)
		{
			if(m_maintainflag == 0)
			{
				g_AudioManager.customAudioTip("/mnt/custom/voice/v_SimcardNotDetected.pcm");
				m_isSimCardOK = 0;
			}
			return rlt;
		}

		m_isSimCardOK = 1;

		int i = 5;
		while(i > 0)//,QIACT
		{
			if(i == 5 && m_audioPlayFlag)
			{
				if(m_maintainflag == 0)
				{
					#if defined(JIUANYS) || defined(EDMPCLOUD) || defined(TUTK)
					g_AudioManager.customAudioTip("/mnt/custom/voice/v_TheNetworkIsConnecting.pcm");
					#else
					g_AudioManager.customAudioTip("/mnt/custom/voice/v_SearchFourGNow.pcm");
					#endif
				}
				sleep(1);
			}
			
			if(Huasim_Query_AT_CEREG() == 1)
			{
				//PDP
				if(Huasim_Set_HuaSim_AT_QIACT() == AT_OK)
				{
					rlt = true;
					break;
				}

				ERR_PRINT("\033[1;32m-->Set_HuaSim_AT_QIACT Failure \n \033[0m");
			}
			#if defined(JIUANYS) || defined(EDMPCLOUD) || defined(TUTK)
			else{ 
				if(m_audioPlayFlag && i == 5)
				{
					if(m_maintainflag == 0)
					{
						sleep(1);
						g_AudioManager.customAudioTip("/mnt/custom/voice/v_Failed_to_launch_the_platform.pcm");
					}
				}
			}
			#endif
			i--;
			sleep(2);
		}

	}
	
	#ifndef JIUANYS
	if(rlt && m_audioPlayFlag)
	{
		if(m_maintainflag == 0)
		{
			g_AudioManager.customAudioTip("/mnt/custom/voice/v_TheNetworkIsConnecting.pcm");
		}
	}
	#endif

	int size = -1;
	
	if (strnlen(simInfo.seedCard[1].imsi,sizeof(simInfo.seedCard[1].imsi)) == 0)
	{
		simInfo.seedCard[1].errorMsg = 1;//,
		simInfo.seedCard[1].networkStatus = 0;
		simInfo.seedCard[1].csq = 99;
	}
	else
	{
		simInfo.seedCard[1].errorMsg = 0;
		memset(&simInfo.seedCard[1].iccid, 0, 32);
		Huasim_Query_AT_ICCID(simInfo.seedCard[1].iccid);

		memset(&simInfo.seedCard[1].imei, 0, 32);
		Huasim_Query_AT_CGSN(simInfo.seedCard[1].imei);

		Set_AT_COPS(COPS_MODE_SET_FORMAT_ONLY,COPS_FORMAT_SHORT_ALPHANUM);
		if ((ret = Huasim_Query_AT_COPS()) > 0)
			simInfo.seedCard[1].phoneType = ret;

	#if defined(HIFOCUS)	
		if(opercode == 0)
		{
			int i=0;
			m_waitRegisterOper = true;
			if ((ret = Huasim_Query_AT_COPS_V1()) > 0){
				simInfo.seedCard[1].opercode = ret;
			}	
			m_waitRegisterOper = false;
		}
	#endif		
		simInfo.seedCard[1].networkStatus = 0; //GetLteNetworkStatus()
		simInfo.seedCard[1].csq = Huasim_Query_AT_CSQ();

		simInfo.curUseSeedCard = 2;//
	}
	
	if ((fp = fopen(AT_SIM_INFO_FILE, "w")) == NULL)
	{
		printf("fopen %s failed \n", AT_SIM_INFO_FILE);
		return -1;
	}
	ret = fwrite(&simInfo, sizeof(simInfo), 1, fp);
	if (ret <= 0)
	{
		printf("fwrite %s failed. \n", AT_SIM_INFO_FILE);
	}
	fclose(fp);
	fp = NULL;
	
	dhcpcLteNetwork();

	if ((fp = fopen(AT_SIM_INFO_FILE, "r")) != NULL)
	{
		ret = fread(&simInfo, sizeof(simInfo), 1, fp);
		if (ret <= 0)
		{
			printf("fread %s failed. \n", AT_SIM_INFO_FILE);
		}
		else
		{
			fseek(fp, 0, SEEK_END);
			size = ftell(fp);
		}
		fclose(fp);
		fp = NULL;
	}

	//
	if(m_maintainflag)
	{
		m_connectsuccessflag = true;
	}

	//
	//m_maintainflag = 1;
	
	if(m_checkOTAFlag && m_maintainflag == 1)
	{
		//,FOTA
		if(m_mfg == MOMAGIC || m_mfg == QUECTEL)
		{

		}
		else
		{
			Huasim_Query_HuaSim_AT_FOTA();
		}
		
		//FOTA log 
		//pthread_t ttyusb_read_thread = 0;
		//pthread_create(&ttyusb_read_thread, NULL, YsMobileNetworkManageThread::DevUSBNodeReadThread, this);

		int iRet = -1;
		char data[1024] = {0};
		char *pData = data;
		int off = 0, ret = 0;
		static int update = 0;  

		
		if(m_mfg == MOMAGIC || m_mfg == QUECTEL)
		{
		}
		else
		{
			while(1)
			{
				ret = read(m_lte_fd, pData + off, sizeof(data) - off);
				if(ret <= 0)
				{
					if(strnlen(data,sizeof(data)) > 0)
					{
						LIBDVR_PRINT("data : %s \n", data);
						if(strstr(data, "$FOTA_NONE") || strstr(data, "$AMS CONNECT ERROR")) //OTA,,OTA
						{					
							LIBDVR_PRINT("HuaSim Module No FOTA Task \n");
							break;
						}else if(strstr(data, "$FOTA_UPDATE"))
						{
							LIBDVR_PRINT("HuaSim Module Get FOTA Task \n");
							
						}else if(strstr(data, "$AMS Login Fail")) //,
						{
							LIBDVR_PRINT("HuaSim Module AMS Login Fail \n");
							break;
							/*
							sleep(5);
							SystemShell("sync &");
							sleep(1);
							SystemShell("reboot");	
							*/
						}
						
						if(strstr(data, "$FOTA_DL_0")) /*FOTA,USB,update,UBS0/USB2*/
						{
							LIBDVR_PRINT("FOTA Task Downloading <%s> \n", data);

							//if(strstr(data, "$FOTA_DL_0_OK"))
							{
								if(0 == update)
								{
									update = 1;
									//update
									pthread_t ttyusb_read_thread = 0;
									pthread_create(&ttyusb_read_thread, NULL, DevUSBNodeUpdateReadThread, NULL);
								}
							}
						}

						if(strstr(data, "+QIND: \"FOTA\""))
						{
							if(strstr(data, "+QIND: \"FOTA\",\"DOWNLOADING\""))
							{
								if(0 == update)
								{
									update = 1;
									//update
									pthread_t ttyusb_read_thread = 0;
									pthread_create(&ttyusb_read_thread, NULL, DevUSBNodeUpdateReadThread, NULL);
								}
							}
							
							if(strstr(data, "+QIND: \"FOTA\",\"END\",504"))  //504,OTA,,OTA
							{
								LIBDVR_PRINT("No Need FOTA! \n");
								break;
							}else if(strstr(data, "+QIND: \"FOTA\",\"HTTPEND\",707"))
							{
								LIBDVR_PRINT("HttpServer Close! Exit HuaSim Module FOTA Check Thread \n");
								break;
							}
						}

						if(strcmp(data, "POWER ON") == 0)
						{
							LIBDVR_PRINT("FOTA Task Finish, PowerOn Device!! <%s> \n", data);
							SystemShell("sync &");
							sleep(1);
							SystemShell("reboot");
						}

						if(strstr(data, "$AMS Download Fail")) //
						{
							Huasim_Query_HuaSim_AT_FOTA();
						}
					}
					memset(data, 0x0, sizeof(data));
					off = 0;
					ret = 0;
					continue;
				}
				off += ret;
				usleep(10000);
			}
		}

		iRet = PingIPAddr((char *)"www.google.com", (char *)"eth1", 2);//
		if (100 == iRet)
		{
			printf("ping www.google.com failed, try www.baidu.com \n");
			iRet = PingIPAddr((char *)"www.baidu.com", (char *)"eth1", 2);//
			if(iRet == 100)
			{
				if(m_lte_fd > 0)
				{
					close(m_lte_fd);
					m_lte_fd = -1;
				}
										
				sleep(1);
				set_wifi_4g_power_state(0);
				sleep(2);
				set_wifi_4g_power_state(1);
				sleep(2);

				m_audioPlayFlag = false;							
				m_checkOTAFlag = false;
				m_maintainflag = 0;
				goto InitAgain;
			}
		}

		m_checkOTAFlag = false;
		m_maintainflag = 0;
	}else{
		m_checkOTAFlag = false;
		m_maintainflag = 0;
	}
	return rlt;
}

//false=,true-
bool JiMiMobileNetworkManageThread::RefreshRoute(bool check)
{
	static int lastype = -1;
	int type = 2, iRet = 0, pingTry = 0;
	char eth0IP[32], eth0Mask[32];
	char eth1IP[32], eth1Mask[32];
	char gw[32] = {0};
	char buff[64], buff1[64];
	int ip[4] = {0}, ip1[4] = {0};
	int dhcpTimeoutCnt = 0;
	bool pingOK = true;
	static int FourGFailed = 1;
	
	int dhcpEnable = 0;
	NetGetDhcpEnable(&dhcpEnable);
	
	printf("RefreshRoute begin. \n");

	int ipMaxCnt = 3;
#if defined(HDMPCLOUD)	||  (defined(HSDP2P) && defined(HIFOCUS))
	char *pingList[] = {
		"www.hfaiot.com",
		"caapi.hfaiot.com", //  hifocus 		
		"www.google.com",
		NULL
	};
#else
	char *pingList[] = {		
		"www.google.com",
		"www.baidu.com",
		"14.215.177.38", //
		NULL
	};
#endif
	SystemShell("killall udhcpc");

	pingTry = 0;
	dhcpTimeoutCnt = 0;
	for(int i = 0; i < 256; i++)
	{
		if (NULL == pingList[i])
		{
			break;
		}
	
		iRet = PingIPAddr(pingList[i], (char *)"eth1", 3);						
		//trace("eth1 ##############PingIPAddr [%s] = %d",pingList[i], iRet);
		if (100 == iRet){
			pingTry++;
		}else{
			//4gip,,ping0
			// if(NetGetHostIP("eth1", eth1IP, sizeof(eth1IP), eth1Mask, sizeof(eth1Mask)) == -2)
			// {
			// 	pingTry = ipMaxCnt;
			// }
			// else
			{
				if(false == m_connectsuccessflag)
				{
					trace("4G connection successful !!!!\n");
					g_AudioManager.customAudioTip("/mnt/custom/voice/v_FourGNowWasConnectionSucceed.pcm");
					m_connectsuccessflag = true;
				}
			}
			break; 
		}
	}

	//printf("\033[34m[112233]= eth1 pingTry = %d ====FILE:%s,FUC:%s,LINE:%d\033[0m\n", pingTry, __FILE__,__func__,__LINE__);
	if(pingTry >= ipMaxCnt) //4g
	{
		pingTry = 0;
		if(dhcpEnable == 1){
			//ip 1.108,dhcpping
			SystemShell("udhcpc -i eth0 -s /mnt/custom/default_eth0.script -n");
		}	
		for(int i = 0; i < ipMaxCnt; i++)
		{
			
			//printf("\033[34m[112233]= pingList[%d] = %s ====FILE:%s,FUC:%s,LINE:%d\033[0m\n", i, pingList[i], __FILE__,__func__,__LINE__);
			if (NULL == pingList[i])
			{
				break;
			}

			
			//printf("\033[34m[112233]= eth0 pingList[%d] = %s ====FILE:%s,FUC:%s,LINE:%d\033[0m\n", i, pingList[i], __FILE__,__func__,__LINE__);
			
			iRet = PingIPAddr(pingList[i], (char *)"eth0", 1);						
			//trace("eth0 ##############PingIPAddr [%s] = %d",pingList[i], iRet);
			if (100 == iRet){
				pingTry++;
			}else{
				break;
			}
		}

		//printf("\033[34m[112233]= eth0 pingTry = %d ====FILE:%s,FUC:%s,LINE:%d\033[0m\n", pingTry, __FILE__,__func__,__LINE__);
		if(pingTry >= ipMaxCnt) //
		{
			type = -2;
			pingOK = false;
		}else{
			pingOK = true;
			type = 0;  
		}
	}
	else
	{
		pingOK = true;
		type = 1;
	}

	//printf("\033[34m[112233]= lastype = %d type = %d ====FILE:%s,FUC:%s,LINE:%d\033[0m\n", lastype, type, __FILE__,__func__,__LINE__);
	if(lastype != type || type == -2)
	{
		if(type == 0 || type == -2) //
		{
			SystemShell("echo 0 > /var/eth0metric");
			SystemShell("echo 10 > /var/eth1metric");
		}else{ //4g
			SystemShell("echo 0 > /var/eth1metric");
			SystemShell("echo 10 > /var/eth0metric");
		}
	
		SystemShell("killall udhcpc");

		//dhcpdns,dns
		if(type == 0 || type == -2) //
		{			
			SystemShell("udhcpc -i eth1 -s /mnt/custom/default.script -n");
			if(dhcpEnable == 1)
			{
				SystemShell("udhcpc -i eth0 -s /mnt/custom/default_eth0.script -n");
			}else{
				memset(gw, 0x0, sizeof(gw));
				if(NetGetGateway("eth1", gw, sizeof(gw)) != 0)
				{
					sleep(5);
					return -1;
				}
				printf("system[route del default dev eth1 ] = %d\n", SystemShell("route del default dev eth1"));
				snprintf(buff1, sizeof(buff1),"route add default gw %s dev eth1 metric 10", gw);
				SystemShell(buff1);
				
				memset(gw, 0x0, sizeof(gw));
				if(NetGetGateway("eth0", gw, sizeof(gw)) != 0)
				{
					sleep(5);
					return -1;
				}
				printf("system[route del default dev eth0 ] = %d\n", SystemShell("route del default dev eth0"));
				snprintf(buff1, sizeof(buff1),"route add default gw %s dev eth0 metric 0", gw);
				SystemShell(buff1);
			}
		}
		else
		{
			if(dhcpEnable == 1)
			{
				SystemShell("udhcpc -i eth0 -s /mnt/custom/default_eth0.script -n");
			}else{
				memset(gw, 0x0, sizeof(gw));
				if(NetGetGateway("eth0", gw, sizeof(gw)) != 0)
				{
					sleep(5);
					return -1;
				}
				printf("system[route del default dev eth0 ] = %d\n", SystemShell("route del default dev eth0"));
				snprintf(buff1, sizeof(buff1),"route add default gw %s dev eth0 metric 10", gw);
				SystemShell(buff1);
			}
			SystemShell("udhcpc -i eth1 -s /mnt/custom/default.script -n");
		}

		if(access("/var/eth1metric", F_OK) != 0) //dhcp
		{							
			memset(gw, 0x0, sizeof(gw));
			if(NetGetGateway("eth1", gw, sizeof(gw)) != 0)
			{
				sleep(5);
				return -1;
			}
			
			printf("system[route del default dev eth1 ] = %d\n", SystemShell("route del default dev eth1"));				
			snprintf(buff,sizeof(buff), "route add default gw %s dev eth1 metric 20", gw);
			SystemShell(buff);

			dhcpTimeoutCnt++;
		}

		if(dhcpEnable == 1 && access("/var/eth0metric", F_OK) != 0) //dhcp
		{			
			memset(gw, 0x0, sizeof(gw));
			if(NetGetGateway("eth0", gw, sizeof(gw)) != 0)
			{
				sleep(5);
				return -1;
			}
			
		 	printf("system[route del default dev eth0 ] = %d\n", SystemShell("route del default dev eth0"));
			snprintf(buff1, sizeof(buff1),"route add default gw %s dev eth0 metric 20", gw);
			SystemShell(buff1);

			dhcpTimeoutCnt++;
		}

		if(dhcpTimeoutCnt >= 2) //4gdhcp,
		{
			//system("sync");
			//sleep(5);
			//g_Challenger.Reboot();
			//system("reboot");
			printf("\033[34m[112233]= both dhcp failure ====FILE:%s,FUC:%s,LINE:%d\033[0m\n", __FILE__,__func__,__LINE__);
		}

		dhcpTimeoutCnt = 0;
		lastype = type;
	}

	if(false == pingOK) //4g
	{
		if(m_isSimCardOK == 1) //
		{
			m_networkstatus = 0;
			m_checkTimeInterval = 60;
		}else{
			m_networkstatus = 1;
			m_checkTimeInterval = 5*60;
		}
	}else{//
		m_checkTimeInterval = 5*60;
		m_networkstatus = 1;
	}

	m_timetick = sys_getTimeTick();
	
	return 0;
}

int JiMiMobileNetworkManageThread::Write_AT_Command(const char *startString, void* pData, int len)
{
	int retVal = -1;
	int iTimeout = 0;
	char tx_buf[AT_TX_BUF_LEN] = {0};
	strlcpy(tx_buf, startString, sizeof(tx_buf));

	if (-1 == m_lte_fd)
	{
		printf("\033[1;32m-->Write_AT_Command write fail lte_fd = %d \n \033[0m", m_lte_fd);
		return AT_ERROR;
	}

	//printf("\033[31m[112233]==startString:<%s>======FILE:%s,FUC:%s,LINE:%d\033[0m\n",startString, __FILE__,__func__,__LINE__);	
	//printf("\033[33m send:[%s]\033[0m\n",tx_buf);
	retVal = LteWrite(tx_buf, strnlen(tx_buf,sizeof(tx_buf)));
	if(AT_OK != retVal)
	{
		printf("\033[1;32m-->Write_AT_Command write fail error = %d \n \033[0m",retVal);
		return AT_ERROR;
	}

	if(strstr(startString, "QFOTADL"))
	{
		iTimeout = 9;
	}else{
		iTimeout = 10;
	}

	retVal = LteRead(pData, len, iTimeout);	
	if(retVal <= 0)
	{
		printf("\033[1;32m-->Write_AT_Command read fail error = %d \n \033[0m",retVal);
		return AT_ERROR;
	}
	//printf("\033[31m recv:[%s]\033[0m\n",pData);
	//printf("\033[31m[112233]==pCur:<%s>==iTimeout:%d====FILE:%s,FUC:%s,LINE:%d\033[0m\n",(char *)pData,iTimeout, __FILE__,__func__,__LINE__);
	return AT_OK;
}


int JiMiMobileNetworkManageThread::LteWrite(void* pData, unsigned int len)
{
	if(pData == NULL)
	{
		trace("LteRead pData is NULL\n");
		return -1;
	}
	else if(len <= 0)
	{
		trace("LteRead len Must Be > 0\n");
		return -2;
	}

	if(m_lte_fd < 0)
	{
		trace("LteRead lte_fd < 0\n");
		return -3;
	}

	m_LteFdMutex.Enter();

	int written = -1;
	
	//fdflag
	int flags = fcntl(m_lte_fd, F_GETFL);
	//fdflagO_NONBLOCK
	flags &= ~O_NONBLOCK;
	//flag
	fcntl(m_lte_fd, F_SETFL, flags);

	written = write(m_lte_fd, pData, len);
	if (written < 0)
	{
		printf("\033[1;32m-->LteWrite fail written = %d \n \033[0m",written);
		m_LteFdMutex.Leave();
		return -3;
	}
	written = write(m_lte_fd, "\r", 1);
	if (written < 0)
	{
		printf("\033[1;32m-->LteWrite fail written = %d \n \033[0m",written);
		m_LteFdMutex.Leave();
		return -3;
	}
	usleep(50*1000);

	m_LteFdMutex.Leave();

	return 0;
}

int JiMiMobileNetworkManageThread::LteRead(void* pData, unsigned int len, int iTimeout)
{
	int off = 0;
	int ret = AT_ERROR;
	int retval = 0;

	if(pData == NULL)
	{
		trace("LteRead pData is NULL\n");
		return -1;
	}
	else if(len <= 0)
	{
		trace("LteRead len Must Be > 0\n");
		return -2;
	}

	if(m_lte_fd < 0)
	{
		trace("LteRead lte_fd < 0\n");
		return -3;
	}
	
	m_LteFdMutex.Enter();

	fd_set readfds;
	struct timeval timeout={0,3};
	FD_ZERO(&readfds); //
	FD_SET(m_lte_fd,&readfds); //

	timeout.tv_sec=iTimeout;
	timeout.tv_usec=0;

	retval = select(m_lte_fd+1,&readfds,NULL,NULL,&timeout);
	/*  */
    if(retval < 0)
    {
        perror("select");
		m_LteFdMutex.Leave();
		return ret;
    }
	if(FD_ISSET(m_lte_fd,&readfds))
	{
		//fdflag
		int flags = fcntl(m_lte_fd, F_GETFL);
		//fdflagO_NONBLOCK
		flags |= O_NONBLOCK;
		//flag
		fcntl(m_lte_fd, F_SETFL, flags);

		for(off = 0; off < len;)
		{
			ret = ::read(m_lte_fd, pData + off, len - off);
			if(ret <= 0)
			{
				break;
			}
			off += ret;
			usleep(10000);
		}
	}

	m_LteFdMutex.Leave();
	usleep(50*1000);

	return off; 
}
int JiMiMobileNetworkManageThread::Huasim_Query_AT_ECHO(int enable)
{

	char tx_buf[AT_TX_BUF_LEN]={0};
	char rx_buf[AT_RX_BUF_LEN]={0};
	int retVal = AT_ERROR;
	int len = 0;
	char *pCur = rx_buf;
	char * pCurTmp = NULL;
	char * pOK = NULL;

	
	snprintf(tx_buf, sizeof(tx_buf),"ATE%d", enable);
	len = strnlen(tx_buf,sizeof(tx_buf));

	
	retVal = Write_AT_Command(tx_buf, rx_buf, sizeof(rx_buf));
	if(AT_OK != retVal)
	{	
		ERR_PRINT("\033[1;32m-->Query_AT_ATI write cmd fail \n \033[0m");
		return AT_ERROR;
	}

	if ((pOK=strstr(pCur, "OK")) != NULL)
	{
		LIBDVR_PRINT("Query_AT_ATI<%s>\n", pCur);
	}else{
		return AT_ERROR;
	}

	return AT_OK;
}


int JiMiMobileNetworkManageThread::Huasim_Query_AT_CPIN(void)
{
	char tx_buf[AT_TX_BUF_LEN]={0};
	char rx_buf[AT_RX_BUF_LEN]={0};
	int retVal = AT_ERROR;
	int len= 0;
	char *pCur = rx_buf;
	char * pCurTmp=NULL;
	char * pOK=NULL;

	if(m_waitRegisterOper){
		return AT_OK;
	}
	
	strlcpy(tx_buf, CPIN,sizeof(tx_buf));
	len = strnlen(tx_buf,sizeof(tx_buf));
	
	retVal = Write_AT_Command(tx_buf, rx_buf, sizeof(rx_buf));
	if(AT_OK != retVal)
	{	
		printf("\033[1;32m-->Query_AT_CPIN write cmd fail \n \033[0m");
		return AT_ERROR;
	}

	// ec801e-cn OKREADY
	if ((pOK=strstr(pCur, "OK")) != NULL || 
		(m_mfg == QUECTEL && (pOK=strstr(pCur, "READY")) != NULL))
	{	
		while(strstr(pCur, tx_buf))
		{
			pCurTmp = strstr(pCur, tx_buf);
			if (NULL == pCurTmp)
				return AT_ERROR;
			if (pCurTmp >= pOK)
				break;
			pCur = pCurTmp+len;
		}
		/*AT*/
		while(*pCur == '\r' || *pCur == '\n' || *pCur == ' ')
		{
			pCur++;
		}

		//printf("pCur:<%s> \n", pCur);
		if (strstr(pCur, "+CPIN:"))
		{
			pCur = pCur + strnlen("+CPIN:",6);
			
			if (strstr(pCur, "READY"))
			{
				retVal = 0;
			}
			else if (strstr(pCur, "SIM PIN"))
			{
				retVal = 1;
			}
			else if (strstr(pCur, "SIM PUK"))
			{
				retVal = 2;
			}
			else if (strstr(pCur, "SIM PIN2"))
			{
				retVal = 3;
			}
			else if (strstr(pCur, "SIM PUK2"))
			{
				retVal = 4;
			}
			else if (strstr(pCur, "SIM REMOVED"))
			{
				retVal = 5;
			}
			else
			{
				retVal = -1;//+CPIN: NO SIM
			}
		}
		else
		{
			return AT_ERROR;
		}
	}
	else
	{		
		// LIBDVR_PRINT("\033[1;32m-->Query_AT_CPIN fail \n \033[0m");
		return AT_ERROR;
	}
	
	LIBDVR_PRINT("\033[1;32m-->Query_AT_CPIN retVal = <%d> \n \033[0m",retVal);
	return retVal;	
}

int JiMiMobileNetworkManageThread::Huasim_Query_AT_ATI(void)
{
	char tx_buf[AT_TX_BUF_LEN]={0};
	char rx_buf[AT_RX_BUF_LEN]={0};
	int retVal = AT_ERROR;
	int len = 0;
	char *pCur = rx_buf;
	char * pCurTmp = NULL;
	char * pOK = NULL;

	
	snprintf(tx_buf, sizeof(tx_buf),"%s", ATI);
	len = strnlen(tx_buf,sizeof(tx_buf));

	
	retVal = Write_AT_Command(tx_buf, rx_buf, sizeof(rx_buf));
	if(AT_OK != retVal)
	{	
		ERR_PRINT("\033[1;32m-->Query_AT_ATI write cmd fail \n \033[0m");
		return AT_ERROR;
	}

	if ((pOK=strstr(pCur, "OK")) != NULL)
	{
		LIBDVR_PRINT("Query_AT_ATI<%s>\n", pCur);
	}else{
		return AT_ERROR;
	}

	return AT_OK;
}

int JiMiMobileNetworkManageThread::Huasim_Set_AT_DongleMode(void)
{
	char tx_buf[AT_TX_BUF_LEN]={0};
	char rx_buf[AT_RX_BUF_LEN]={0};
	int retVal = AT_ERROR;
	int len = 0;
	char *pCur = rx_buf;
	char * pCurTmp = NULL;
	char * pOK = NULL;

	if(m_mfg == MOMAGIC)
	{
		snprintf(tx_buf, sizeof(tx_buf),"%s", "AT$QCPCFG=usbCtrl,0");
		len = strnlen(tx_buf,sizeof(tx_buf));

		
		retVal = Write_AT_Command(tx_buf, rx_buf, sizeof(rx_buf));
		if(AT_OK != retVal)
		{	
			ERR_PRINT("\033[1;32m-->Huasim_Set_AT_DongleMode QCPCFG write cmd fail \n \033[0m");
			return AT_ERROR;
		}

		if ((pOK=strstr(pCur, "OK")) != NULL)
		{
			LIBDVR_PRINT("Huasim_Set_AT_DongleMode QCPCFG<%s>\n", pCur);
		}else{
			return AT_ERROR;
		}

		memset(tx_buf, 0, sizeof(tx_buf));
		snprintf(tx_buf, sizeof(tx_buf),"%s", "AT$QCNETDEVCTL=3,1,1");//AT$QCNETDEVCTL=3,1,1
		len = strnlen(tx_buf,sizeof(tx_buf));

		retVal = Write_AT_Command(tx_buf, rx_buf, sizeof(rx_buf));
		if(AT_OK != retVal)
		{	
			ERR_PRINT("\033[1;32m-->Huasim_Set_AT_DongleMode QCNETDEVCTL write cmd fail \n \033[0m");
			return AT_ERROR;
		}

		if ((pOK=strstr(pCur, "OK")) != NULL)
		{
			LIBDVR_PRINT("Huasim_Set_AT_DongleMode QCNETDEVCTL<%s>\n", pCur);
		}else{
			return AT_ERROR;
		}

		return AT_OK;
	}
	else
	{
		snprintf(tx_buf, sizeof(tx_buf),"%s", "at*lwipctrl=mode,dongle,0\r\n");
		len = strnlen(tx_buf,sizeof(tx_buf));

		
		retVal = Write_AT_Command(tx_buf, rx_buf, sizeof(rx_buf));
		if(AT_OK != retVal)
		{	
			ERR_PRINT("\033[1;32m-->Huasim_Set_AT_DongleMode write cmd fail \n \033[0m");
			return AT_ERROR;
		}

		if ((pOK=strstr(pCur, "OK")) != NULL)
		{
			LIBDVR_PRINT("Huasim_Set_AT_DongleMode<%s>\n", pCur);
		}else{
			return AT_ERROR;
		}

		return AT_OK;

	}
	
}

int JiMiMobileNetworkManageThread::Huasim_Query_AT_CEREG(void)
{
	char tx_buf[AT_TX_BUF_LEN]={0};
	char rx_buf[AT_RX_BUF_LEN]={0};
	int retVal = AT_ERROR;
	int len= 0;
	char *pCur = rx_buf;
	char * pCurTmp=NULL;
	char * pOK=NULL;
	const char* reg = "+CEREG:";
	
	strlcpy(tx_buf, CEREG,sizeof(tx_buf));
	len = strnlen(tx_buf,sizeof(tx_buf));

	retVal = Write_AT_Command(tx_buf, rx_buf, sizeof(rx_buf));
	if(AT_OK != retVal)
	{	
		ERR_PRINT("\033[1;32m-->Query_AT_CGREG write cmd fail \n \033[0m");
		return AT_ERROR;
	}
	printf("\033[1;32m-->Query_AT_CEREG:%s\n \033[0m",pCur);
	if ((pOK=strstr(pCur, "OK")) != NULL)
	{
		if (strstr(pCur, reg) == NULL)
		{
			return AT_ERROR;
		}

		if (strstr(pCur, reg))
		{
			pCur = strstr(pCur, reg);
			pCur = pCur + strnlen(reg,16);
			while(*pCur == ' ')
			{
				pCur++;
			}
			
			/*AT*/
			while(*pCur != ',')
			{
				pCur++;
			}
			
			retVal = strtol(pCur + 1,NULL,10);
			printf("\033[1;32m-->Query_AT_CEREG retVal = <%d> \n \033[0m",retVal);
			return retVal;
		}
		else
		{
			return AT_ERROR;
		}
	}
	else
	{		
		printf("\033[1;32m-->Query_AT_CEREG fail \n \033[0m");
		return AT_ERROR;
		
	}
	LIBDVR_PRINT("\033[1;32m-->Query_AT_CEREG retVal = <%d> \n \033[0m",retVal);
	return AT_OK;	
}

int JiMiMobileNetworkManageThread::Huasim_Set_HuaSim_AT_QIACT(void)
{
	char tx_buf[AT_TX_BUF_LEN]={0};
	char rx_buf[AT_RX_BUF_LEN]={0};
	int retVal = AT_ERROR;
	int len = 0;
	char *pCur = rx_buf;
	char * pCurTmp = NULL;
	char * pOK = NULL;

	if(m_mfg == MOMAGIC)
	{
		return AT_OK;
	}
	snprintf(tx_buf,sizeof(tx_buf), "%s", "AT+QIACT=1");
	len = strnlen(tx_buf,sizeof(tx_buf));
	
	retVal = Write_AT_Command(tx_buf, rx_buf, sizeof(rx_buf));
	if(AT_OK != retVal)
	{	
		ERR_PRINT("\033[1;32m-->Set_HuaSim_AT_QIACT write cmd fail \n \033[0m");
		return AT_ERROR;
	}

	if ((pOK=strstr(pCur, "OK")) != NULL)
	{
		LIBDVR_PRINT("Set_HuaSim_AT_QIACT<%s>\n", pCur);
	}else{
		return AT_ERROR;
	}

	return AT_OK;
}

int JiMiMobileNetworkManageThread::Huasim_Query_AT_CIMI(char* response)
{
	int retVal = AT_ERROR;
	int i = 0;
	int len = 0;

	char tx_buf[AT_TX_BUF_LEN] = {0};
	char rx_buf[AT_RX_BUF_LEN] = {0};
	char *pCur = rx_buf;
	char *pCurTmp = NULL;
	char *pOK = NULL;

	if (NULL == response)
	{
		return AT_ERROR;
	}
	
	strlcpy(tx_buf, CIMI, sizeof(tx_buf));
	len = strnlen(tx_buf,sizeof(tx_buf));
	
	retVal = Write_AT_Command(tx_buf, rx_buf, sizeof(rx_buf));
	if(AT_OK != retVal)
	{
		ERR_PRINT("\033[1;32m-->Query_AT_CIMI write cmd fail \n \033[0m");
		return AT_ERROR;
	}
	
	if ((pOK=strstr(pCur, "OK")) != NULL)
	{
		if(m_mfg == MOMAGIC)
		{
			
		}
		else
		{
			while(strstr(pCur, tx_buf))
			{
				pCurTmp = strstr(pCur, tx_buf);
				if (NULL == pCurTmp)
					return AT_ERROR;
				if (pCurTmp >= pOK)
					break;
				pCur = pCurTmp+len;
			}

		}
		/*AT*/
		while(*pCur == '\r' || *pCur == '\n' || *pCur == ' ')
		{
			pCur++;
		}
		
		/*AT(SN)*/
		while(*pCur != '\n')
		{
			response[i++] = *pCur;
			pCur++;
		}
	}
	else
	{
		ERR_PRINT("\033[1;32m-->Query_AT_CIMI fail \n \033[0m");
		return AT_ERROR;
	}
	LIBDVR_PRINT("\033[1;32m-->Query_AT_CIMI IMSI = <%s>  \n \033[0m",response);
	return AT_OK;
}

int JiMiMobileNetworkManageThread::Huasim_Query_AT_ICCID(char* response)
{
	char tx_buf[AT_TX_BUF_LEN]={0};
	char rx_buf[AT_RX_BUF_LEN]={0};
	int retVal = AT_ERROR;
	int i = 0;
	int len = 0;
	char *pCur = rx_buf;
	char * pCurTmp = NULL;
	char * pOK = NULL;

	if (NULL == response)
	{
		return AT_ERROR;
	}
	if(m_mfg == MOMAGIC)
	{
		char ccid_c[16] = {"AT$QCICCID"};
		char ccid[16] = {"ICCID:"};
		
		strlcpy(tx_buf, ccid_c, sizeof(tx_buf));
		len = strnlen(tx_buf,sizeof(tx_buf));

		retVal = Write_AT_Command(tx_buf, rx_buf, sizeof(rx_buf));
		if(AT_OK != retVal)
		{
			ERR_PRINT("\033[1;32m-->Query_AT_ICCID write cmd fail \n \033[0m");
			return AT_ERROR;
		}

		if ((pOK=strstr(pCur, "OK")) != NULL)
		{
			if (strstr(pCur, ccid) == NULL)
			{
				return AT_ERROR;
			}
			

			if (strstr(pCur, ccid))
			{
				pCur = strstr(pCur, ccid);
				pCur = pCur + strnlen(ccid,sizeof(ccid));
				while(*pCur == ' ')
				{
					pCur++;
				}
				/*AT(SN)*/
				while(*pCur != '\n')
				{
					response[i++] = *pCur;
					pCur++;
				}
				printf("CCID:<%s> \n", response);
			}
			else
			{
				return AT_ERROR;
			}
		}
		else
		{
			ERR_PRINT("\033[1;32m-->Query_AT_ICCID fail \n \033[0m");
			return AT_ERROR;
		}
		
		LIBDVR_PRINT("\033[1;32m-->Query_AT_ICCID response = <%s>  \n \033[0m",response);
		return AT_OK;	

	}
	else
	{
		const char* ccid = "+CCID:";
		
		strlcpy(tx_buf, ICCID, sizeof(tx_buf));
		len = strnlen(tx_buf,sizeof(tx_buf));

		retVal = Write_AT_Command(tx_buf, rx_buf, sizeof(rx_buf));
		if(AT_OK != retVal)
		{
			ERR_PRINT("\033[1;32m-->Query_AT_ICCID write cmd fail \n \033[0m");
			return AT_ERROR;
		}

		if ((pOK=strstr(pCur, "OK")) != NULL)
		{
			if (strstr(pCur, ccid) == NULL)
			{
				return AT_ERROR;
			}
			

			if (strstr(pCur, ccid))
			{
				pCur = strstr(pCur, ccid);
				pCur = pCur + strnlen(ccid,sizeof(ccid));
				while(*pCur == ' ')
				{
					pCur++;
				}
				/*AT(SN)*/
				while(*pCur != '\n')
				{
					response[i++] = *pCur;
					pCur++;
				}
				printf("CCID:<%s> \n", response);
			}
			else
			{
				return AT_ERROR;
			}
		}
		else
		{
			ERR_PRINT("\033[1;32m-->Query_AT_ICCID fail \n \033[0m");
			return AT_ERROR;
		}
		
		LIBDVR_PRINT("\033[1;32m-->Query_AT_ICCID response = <%s>  \n \033[0m",response);
		return AT_OK;	
	}
	const char* ccid = "+CCID:";
	
	strlcpy(tx_buf, ICCID, sizeof(tx_buf));
	len = strnlen(tx_buf,sizeof(tx_buf));

	retVal = Write_AT_Command(tx_buf, rx_buf, sizeof(rx_buf));
	if(AT_OK != retVal)
	{
		ERR_PRINT("\033[1;32m-->Query_AT_ICCID write cmd fail \n \033[0m");
		return AT_ERROR;
	}

	if ((pOK=strstr(pCur, "OK")) != NULL)
	{
		if (strstr(pCur, ccid) == NULL)
		{
			return AT_ERROR;
		}
		

		if (strstr(pCur, ccid))
		{
			pCur = strstr(pCur, ccid);
			pCur = pCur + strnlen(ccid,sizeof(ccid));
			while(*pCur == ' ')
			{
				pCur++;
			}
			/*AT(SN)*/
			while(*pCur != '\n')
			{
				response[i++] = *pCur;
				pCur++;
			}
			printf("CCID:<%s> \n", response);
		}
		else
		{
			return AT_ERROR;
		}
	}
	else
	{
		ERR_PRINT("\033[1;32m-->Query_AT_ICCID fail \n \033[0m");
		return AT_ERROR;
	}
	
	LIBDVR_PRINT("\033[1;32m-->Query_AT_ICCID response = <%s>  \n \033[0m",response);
	return AT_OK;	
}

int JiMiMobileNetworkManageThread::Huasim_Query_AT_CNUM(char* response)
{
	char tx_buf[AT_TX_BUF_LEN]={0};
	char rx_buf[AT_RX_BUF_LEN]={0};
	int retVal = AT_ERROR;
	int i = 0;
	int len = 0;
	char *pCur = rx_buf;
	char * pCurTmp = NULL;
	char * pOK = NULL;

	if (NULL == response)
	{
		return AT_ERROR;
	}

	const char* cnum = "+CNUM:";
	
	if(m_mfg == MOMAGIC)
	{
		strlcpy(tx_buf,"AT+CNUM", sizeof(tx_buf));
	}
	else
	{
		strlcpy(tx_buf, CNUM,sizeof(tx_buf));
	}
	strlcpy(tx_buf, CNUM, sizeof(tx_buf));
	len = strnlen(tx_buf,sizeof(tx_buf));

	retVal = Write_AT_Command(tx_buf, rx_buf, sizeof(rx_buf));
	if(AT_OK != retVal)
	{
		ERR_PRINT("\033[1;32m-->Query_AT_CNUM write cmd fail \n \033[0m");
		return AT_ERROR;
	}

	// LIBDVR_PRINT("\033[1;32m-->Query_AT_CNUM response = <%s>  \n \033[0m",pCur);

	if ((pOK=strstr(pCur, "OK")) != NULL)
	{
		if (strstr(pCur, cnum) == NULL)
		{
			return AT_ERROR;
		}
		
		if (strstr(pCur, cnum))
		{
			pCur = strstr(pCur, cnum);
			pCur = pCur + strnlen(cnum,16);
			//LIBDVR_PRINT("\033[1;32m-->Query_AT_CNUM response = <%s>  \n \033[0m",pCur);
			//
			if (!strstr(pCur, "+"))
			{
				printf("unkown CNUM response. \n");
				return AT_ERROR;
			}

			while(*pCur != '+')
			{
				pCur++;
			}
			// pCur = pCur+5;
			//LIBDVR_PRINT("\033[1;32m-->Query_AT_CNUM response = <%s>  \n \033[0m",pCur);
			/*AT*/
			while(*pCur != '\"')
			{
				response[i++] = *pCur;
				pCur++;
			}
			printf("CNUM:<%s> \n", response);
		}
		else
		{
			return AT_ERROR;
		}
	}
	else
	{
		ERR_PRINT("\033[1;32m-->Query_AT_CNUM fail \n \033[0m");
		return AT_ERROR;
	}

	
	LIBDVR_PRINT("\033[1;32m-->Query_AT_CNUM response = <%s>  \n \033[0m",response);
	return AT_OK;	
}


int JiMiMobileNetworkManageThread::Huasim_Query_AT_CGSN(char* response)
{
	if (NULL == response)
	{
		return AT_ERROR;
	}

	int retVal = AT_ERROR;
	int i = 0;
	int len = 0;

	char tx_buf[AT_TX_BUF_LEN] = {0};
	char rx_buf[AT_RX_BUF_LEN] = {0};
	char *pCur = rx_buf;
	char *pCurTmp = NULL;
	char *pOK = NULL;
	const char* cgsn = "+CGSN:";

	strlcpy(tx_buf, CGSN, sizeof(tx_buf));
	len = strnlen(tx_buf,sizeof(tx_buf));

	
	retVal = Write_AT_Command(tx_buf, rx_buf, sizeof(rx_buf));
	if(AT_OK != retVal)
	{
		ERR_PRINT("\033[1;32m-->Query_AT_CGSN write cmd fail \n \033[0m");
		return AT_ERROR;
	}
	
	if ((pOK=strstr(pCur, "OK")) != NULL)
	{		

		if(m_mfg == QUECTEL)
		{
			while(strstr(pCur, tx_buf))
			{
				pCurTmp = strstr(pCur, tx_buf);
				if (NULL == pCurTmp)
					return AT_ERROR;
				if (pCurTmp >= pOK)
					break;
				pCur = pCurTmp+len;
			}
		}
		else
		{

		}

		/*AT*/
		while(*pCur == '\r' || *pCur == '\n' || *pCur == ' ')
		{
			pCur++;
		}
		
		/*AT(SN)*/
		while(*pCur != '\n')
		{
			response[i++] = *pCur;
			pCur++;
		}
	}
	else
	{
		ERR_PRINT("\033[1;32m-->Query_AT_CGSN fail \n \033[0m");
		return AT_ERROR;
	}
	LIBDVR_PRINT("\033[1;32m-->Query_AT_CGSN CGSN = <%s>  \n \033[0m",response);
	return AT_OK;	
}

/*
* IMEI
* 
	at*prod=1           //   	
	AT+EGMR=1,7,"IMEI"  //IMEIIMEIIMEI
	at*prod=0           //
*/
int JiMiMobileNetworkManageThread::Huasim_Query_AT_EGMR(char* imei)
{
	if (NULL == imei)
	{
		return AT_ERROR;
	}

	int retVal = AT_ERROR;
	int i = 0;
	int len = 0;

	char tx_buf[AT_TX_BUF_LEN] = {0};
	char rx_buf[AT_RX_BUF_LEN] = {0};
	char *pCur = rx_buf;

	if(m_mfg == QUECTEL)
	{
		// 
		retVal = Huasim_Query_AT_PROD(1);
		if(AT_OK != retVal)
		{
			ERR_PRINT("\033[1;32m-->Huasim_Query_AT_PROD 1 write cmd fail \n \033[0m");
			return AT_ERROR;
		}	

		// imei
		memset(tx_buf, 0, sizeof(tx_buf));
		snprintf(tx_buf, sizeof(tx_buf), "%s=1,7,\"%s\"", EGMR, imei);
		retVal = Write_AT_Command(tx_buf, rx_buf, sizeof(rx_buf));
		LIBDVR_PRINT("\033[1;32m-->Huasim_Query_AT_EGMR rx_buf=%s \n \033[0m", rx_buf);
		if(AT_OK != retVal)
		{
			ERR_PRINT("\033[1;32m-->Huasim_Query_AT_EGMR write cmd fail \n \033[0m");
			return AT_ERROR;
		}	
		if (strstr(pCur, "OK") == NULL)
		{
			ERR_PRINT("\033[1;32m-->Huasim_Query_AT_EGMR write cmd fail \n \033[0m");
			return AT_ERROR;
		}

		// 
		retVal = Huasim_Query_AT_PROD(0);
		if(AT_OK != retVal)
		{
			ERR_PRINT("\033[1;32m-->Huasim_Query_AT_PROD 0 write cmd fail \n \033[0m");
			// return AT_ERROR;
		}	
	}

	return AT_OK;

}

/*
	
	mode: 0-1-
*/
int JiMiMobileNetworkManageThread::Huasim_Query_AT_PROD(int mode)
{
	int retVal = AT_ERROR;
	int i = 0;
	int len = 0;

	char tx_buf[AT_TX_BUF_LEN] = {0};
	char rx_buf[AT_RX_BUF_LEN] = {0};
	char *pCur = rx_buf;
	char* prod = "at*prod";

	if(mode)
	{
		//
		snprintf(tx_buf,sizeof(tx_buf), "%s=1", prod);
	}
	else
	{
		//
		snprintf(tx_buf,sizeof(tx_buf), "%s=0", prod);
	}

	retVal = Write_AT_Command(tx_buf, rx_buf, sizeof(rx_buf));
	if(AT_OK != retVal)
	{
		ERR_PRINT("\033[1;32m-->at*prod=1 write cmd fail \n \033[0m");
		return AT_ERROR;
	}	
	if (strstr(pCur, "OK") == NULL)
	{
		ERR_PRINT("\033[1;32m-->at*prod=1 write cmd fail \n \033[0m");
		return AT_ERROR;
	}

	return AT_OK;

}


int JiMiMobileNetworkManageThread::Huasim_Query_AT_COPS(char* oper_name, int size)
{
	char tx_buf[AT_TX_BUF_LEN]={0};
	char rx_buf[AT_RX_BUF_LEN]={0};
	int retVal = AT_ERROR;
	int len= 0;
	char *pCur = rx_buf;
	char * pCurTmp=NULL;
	char * pOK=NULL;
	char response[32] = {0};
	int i = 0;
	const char* cops = "+COPS:";

	snprintf(tx_buf,sizeof(tx_buf), "%s?", COPS);
	len = strnlen(tx_buf,sizeof(tx_buf));

	retVal = Write_AT_Command(tx_buf, rx_buf, sizeof(rx_buf));
	if(AT_OK != retVal)
	{
		ERR_PRINT("\033[1;32m-->Query_AT_COPS write cmd fail \n \033[0m");
		return AT_ERROR;
	}

	if ((pOK=strstr(pCur, "OK")) != NULL)
	{
#if 0
		if (strstr(pCur, tx_buf) == NULL)
			return AT_ERROR;
	
		while(strstr(pCur, tx_buf))
		{
			pCurTmp = strstr(pCur, tx_buf);
			if (NULL == pCurTmp)
				return AT_ERROR;
			if (pCurTmp >= pOK)
				break;
			pCur = pCurTmp+len;
		}
#endif	

		if (strstr(pCur, cops) == NULL)
		{
			return AT_ERROR;
		}

		/*AT*/
		while(*pCur == '\r' || *pCur == '\n' || *pCur == ' ')
		{
			pCur++;
		}

		if (strstr(pCur, "+COPS:"))
		{
			pCur = pCur + strnlen("+COPS:",6);

			if (!strstr(pCur, "\""))
			{
				printf("unkown COPS response. \n");
				return AT_ERROR;
			}
		
			/**/
			while(*pCur != '"')
			{
				pCur++;
			}
			pCur++;

			/*AT*/
			while(*pCur != '"')
			{
				response[i++] = *pCur;
				pCur++;
			}
			if(oper_name && size > 0){
				strlcpy(oper_name,response,size);
			}
			printf("COPS:<%s> \n", response);
			retVal = Match_Operator_Info(response);
		}
		else
		{
			return AT_ERROR;
		}
	}
	else
	{
		ERR_PRINT("\033[1;32m-->Query_AT_COPS fail \n \033[0m");
		return AT_ERROR;
	}
	LIBDVR_PRINT("\033[1;32m-->Query_AT_COPS=%d  \n \033[0m",retVal);
	return retVal;
}

int JiMiMobileNetworkManageThread::Huasim_Query_HuaSim_AT_FOTA(void)
{
	char tx_buf[AT_TX_BUF_LEN]={0};
	char rx_buf[AT_RX_BUF_LEN]={0};
	int retVal = AT_ERROR;
	int len = 0;
	char *pCur = rx_buf;
	char * pCurTmp = NULL;
	char * pOK = NULL;

	if(m_mfg == MOMAGIC)
	{
		return AT_OK;
	}
	//AMS
	snprintf(tx_buf, sizeof(tx_buf),"%s", "AT$AMSFOTA=0\r\n");

	//http	
	//http OTA
	//snprintf(tx_buf,sizeof(tx_buf),"%s", "AT+QFOTADL=\"http://8.129.122.18:9003/KI/001_002.bin_1\",1,100,100");
	//snprintf(tx_buf,sizeof(tx_buf),"%s", "AT+QFOTADL=\"http://8.129.122.18:9003/KI/002_001.bin_1\",1,100,100");
		
	len = strnlen(tx_buf,sizeof(tx_buf));
	
	retVal = Write_AT_Command(tx_buf, rx_buf, sizeof(rx_buf));
	if(AT_OK != retVal)
	{	
		ERR_PRINT("\033[1;32m-->Query_HuaSim_AT_FOTA write cmd fail \n \033[0m");
		return AT_ERROR;
	}

	if ((pOK=strstr(pCur, "OK")) != NULL)
	{
		LIBDVR_PRINT("Query_HuaSim_AT_FOTA<%s>\n", pCur);
	}else{
		return AT_ERROR;
	}

	return AT_OK;
}

int JiMiMobileNetworkManageThread::Huasim_Query_AT_CSQ(void)
{
	char tx_buf[AT_TX_BUF_LEN]={0};
	char rx_buf[AT_RX_BUF_LEN]={0};
	int retVal = AT_ERROR;
	int len = 0;
	char *pCur = rx_buf;
	char * pCurTmp = NULL;
	char * pOK = NULL;
	const char * csq = "+CSQ:";

	if(m_waitRegisterOper){
		return 29;
	}
	strlcpy(tx_buf, CSQ,sizeof(tx_buf));
	len = strnlen(tx_buf,sizeof(tx_buf));
	
	retVal = Write_AT_Command(tx_buf, rx_buf, sizeof(rx_buf));
	if(AT_OK != retVal)
	{
		ERR_PRINT("\033[1;32m-->Query_AT_CSQ write cmd fail \n \033[0m");
		return AT_ERROR;
	}

	if ((pOK=strstr(pCur, "OK")) != NULL)
	{
		if (strstr(pCur, csq) == NULL)
		{
			return AT_ERROR;
		}


		if (strstr(pCur, csq))
		{
			pCur = strstr(pCur, csq);
			pCur = pCur + strnlen(csq,16);
			while(*pCur == ' ')
			{
				pCur++;
			}
			/*AT*/
			retVal = strtol(pCur,NULL,10);
		}
		else
		{
			printf("\033[1;31m func:%s line:%d pCur:%s\n\033[0m",__func__,__LINE__,pCur);
			return AT_ERROR;
		}
	}
	else
	{
		LIBDVR_PRINT("\033[1;32m-->Query_AT_CSQ fail \n \033[0m");
		return AT_ERROR;
	}
	LIBDVR_PRINT("\033[1;32m-->Query_AT_CSQ retVal = <%d> \n \033[0m",retVal);
	return retVal;	
}


//
int JiMiMobileNetworkManageThread::Get_AT_QNETDEVCTL()
{
	char tx_buf[AT_TX_BUF_LEN]={0};
	char rx_buf[AT_RX_BUF_LEN]={0};
	int retVal = AT_ERROR;
	char *pCur = rx_buf;


	snprintf(tx_buf, sizeof(tx_buf),"%s=3,1,1", QNETDEVCTL);

	retVal = Write_AT_Command(tx_buf, rx_buf, sizeof(rx_buf));
	LIBDVR_PRINT("\033[1;32m-->Get_AT_QNETDEVCTL rx = %s \n \033[0m", rx_buf);
	if(AT_OK != retVal)
	{
		ERR_PRINT("\033[1;32m-->Get_AT_QNETDEVCTL write cmd fail \n \033[0m");
		return AT_ERROR;
	}
	
	if (strstr(pCur, "OK") != NULL)
	{
		return AT_OK;
	}
	else
	{
		ERR_PRINT("\033[1;32m-->Get_AT_QNETDEVCTL fail, rx_buf = %s \n \033[0m", rx_buf);
		return retVal;
	}
	
	return AT_OK;
}


//  GPRS 
int JiMiMobileNetworkManageThread::Set_AT_CGATT(int mode)
{
	char tx_buf[AT_TX_BUF_LEN]={0};
	char rx_buf[AT_RX_BUF_LEN]={0};
	int retVal = AT_ERROR;
	char *pCur = rx_buf;


	snprintf(tx_buf,sizeof(tx_buf), "%s=%d", CGATT, mode);

	retVal = Write_AT_Command(tx_buf, rx_buf, sizeof(rx_buf));
	//LIBDVR_PRINT("\033[1;32m-->Set_AT_CGATT rx = %s \n \033[0m", rx_buf);
	if(AT_OK != retVal)
	{
		ERR_PRINT("\033[1;32m-->Set_AT_CGATT write cmd fail \n \033[0m");
		return AT_ERROR;
	}
	
	if (strstr(pCur, "OK") != NULL)
	{
		return AT_OK;
	}
	else
	{
		ERR_PRINT("\033[1;32m-->Set_AT_CGATT fail, rx_buf = %s \n \033[0m", rx_buf);
		return retVal;
	}
	
	return AT_OK;
}

// GPRS 
int JiMiMobileNetworkManageThread::Huasim_Query_AT_CGATT(void)
{
	char tx_buf[AT_TX_BUF_LEN]={0};
	char rx_buf[AT_RX_BUF_LEN]={0};
	int retVal = AT_ERROR;
	int len = 0;
	char *pCur = rx_buf;
	char * pCurTmp = NULL;
	char * pOK = NULL;

	
	//strlcpy(tx_buf,sizeof(tx_buf),CGATT);
	snprintf(tx_buf, sizeof(tx_buf),"%s?", CGATT);
	len = strnlen(tx_buf,sizeof(tx_buf));

	
	retVal = Write_AT_Command(tx_buf, rx_buf, sizeof(rx_buf));
	//ERR_PRINT("\033[1;32m-->Query_AT_CGATT write cmd rx_buf = %s \n \033[0m", rx_buf);
	if(AT_OK != retVal)
	{	
		ERR_PRINT("\033[1;32m-->Query_AT_CGATT write cmd fail \n \033[0m");
		return AT_ERROR;
	}

	if ((pOK=strstr(pCur, "OK")) != NULL)
	{
		if (strstr(pCur, tx_buf) == NULL)
			return AT_ERROR;
		
		while(strstr(pCur, tx_buf))
		{
			pCurTmp = strstr(pCur, tx_buf);
			if (NULL == pCurTmp)
				return AT_ERROR;
			if (pCurTmp >= pOK)
				break;
			pCur = pCurTmp+len;
		}
		/*AT*/
		while(*pCur == '\r' || *pCur == '\n' || *pCur == ' ')
		{
			pCur++;
		}

		if (strstr(pCur, "+CGATT:"))
		{
			pCur = pCur + strnlen("+CGATT:",7);
			while(*pCur == ' ')
			{
				pCur++;
			}
			retVal = strtol(pCur,NULL,10);
		}
		else
		{
			return AT_ERROR;
		}	
	}
	else
	{			
		LIBDVR_PRINT("\033[1;32m-->Query_AT_CGATT fail \n \033[0m");
		return AT_ERROR;
	}
	
	LIBDVR_PRINT("\033[1;32m-->Query_AT_CGATT CGATT = <%d> \n \033[0m",retVal);
	
	return retVal;	
}

/**@brief        APN
 * @param[in]    index APN,1-7
 * @param[in]    apn,GGSN
 * @param[in]    pdpAddr,IP
 * @param[out]   
 * @return       0- -
*/
int JiMiMobileNetworkManageThread::Set_AT_CGDCONT(int index, char* apn, char *pdpAddr, char *pdpType)
{
	char tx_buf[AT_TX_BUF_LEN]={0};
	char rx_buf[AT_RX_BUF_LEN]={0};
	char type[16] = {0};
	int retVal = AT_ERROR;
	char *pCur = rx_buf;

	if (NULL == apn)
	{
		return AT_ERROR;
	}

	if(NULL != pdpType)
	{
		snprintf(type, sizeof(type), "%s", pdpType);
	}else{
		snprintf(type, sizeof(type), "%s", "IP");
	}

	if (NULL == pdpAddr)
	{
		snprintf(tx_buf, sizeof(tx_buf), "%s=%d,\"%s\",\"%s\"", CGDCONT, index, type, apn);
	}
	else
	{
		snprintf(tx_buf, sizeof(tx_buf), "%s=%d,\"%s\",\"%s\",\"%s\"", CGDCONT, index, type, apn, pdpAddr);
	}
	LIBDVR_PRINT("\033[1;32m-->Set_AT_CGDCONT tx_buf = <%s>  \n \033[0m",tx_buf);
	
	retVal = Write_AT_Command(tx_buf, rx_buf, sizeof(rx_buf));
	if(AT_OK != retVal)
	{
		ERR_PRINT("\033[1;32m-->Set_AT_CGDCONT write cmd fail \n \033[0m");
		return AT_ERROR;
	}
	
	if (strstr(pCur, "OK") != NULL)
	{
		return AT_OK;
	}
	else
	{
		ERR_PRINT("\033[1;32m-->Set_AT_CGDCONT fail  \n \033[0m");
		return AT_ERROR;
	}
	if (NULL == pdpAddr){
		LIBDVR_PRINT("\033[1;32m-->Set_AT_CGDCONT apn=%s \n \033[0m",apn);
	}else{
		LIBDVR_PRINT("\033[1;32m-->Set_AT_CGDCONT apn=%s, pdpAddr=%s \n \033[0m",apn,pdpAddr);
	}
	return AT_OK;
}


int JiMiMobileNetworkManageThread::Set_AT_CFUN(int mode)
{
	char tx_buf[AT_TX_BUF_LEN]={0};
	char rx_buf[AT_RX_BUF_LEN]={0};
	int retVal = AT_ERROR;
	char *pCur = rx_buf;

	snprintf(tx_buf, sizeof(tx_buf), "%s=%d", CFUN, mode);
	
	retVal = Write_AT_Command(tx_buf, rx_buf, sizeof(rx_buf));
	if(AT_OK != retVal)
	{
		ERR_PRINT("\033[1;32m-->Set_AT_CFUN=%d write cmd fail \n \033[0m", mode);
		return AT_ERROR;
	}
	// LIBDVR_PRINT("\033[1;32m-->Set_AT_CFUN rx_buf=%s \n \033[0m", rx_buf);
	if (strstr(pCur, "OK") != NULL)
	{
		if (mode == 1)
		{
			sleep(1);//1
		}
		
		// LIBDVR_PRINT("\033[1;32m-->Set_AT_CFUN rx_buf=%s \n \033[0m", rx_buf);
		return AT_OK;
	}
	else
	{
		// ERR_PRINT("\033[1;32m-->Set_AT_CFUN=%d fail \n \033[0m",mode);
		return AT_ERROR;
	}
	
	// LIBDVR_PRINT("\033[1;32m-->Set_AT_CFUN mode=%d retVal=%d \n \033[0m",mode,retVal);
	return AT_OK;
}

int JiMiMobileNetworkManageThread::Set_AT_COPS(int mode, int oper_format, int opercode)
{
	char tx_buf[AT_TX_BUF_LEN]={0};
	char rx_buf[AT_RX_BUF_LEN]={0};
	int retVal = AT_ERROR;
	char *pCur = rx_buf;

	if(mode == COPS_MODE_MANUAL && opercode >= 0){
		snprintf(tx_buf,sizeof(tx_buf),"AT+COPS=%d,2,\"%d\",7", mode, opercode);
	}else if(mode == COPS_MODE_SET_FORMAT_ONLY && oper_format >= 0){
		snprintf(tx_buf,sizeof(tx_buf), "AT+COPS=%d,%d", mode, oper_format);
	}else if(mode == COPS_MODE_AUTOMATIC){
		snprintf(tx_buf,sizeof(tx_buf), "AT+COPS=%d", mode);
	}else{
		ERR_PRINT("\033[1;32m-->%s write cmd fail \n \033[0m", tx_buf);
		return AT_ERROR;
	}
	retVal = Write_AT_Command(tx_buf, rx_buf, sizeof(rx_buf));
	if(AT_OK != retVal)
	{
		ERR_PRINT("\033[1;32m-->%s write cmd fail \n \033[0m", tx_buf);
		return AT_ERROR;
	}
	if (strstr(pCur, "OK") == NULL)
	{
		return AT_ERROR;
	}
	printf("\033[33m-->%s write cmd \n \033[0m", tx_buf);
	return AT_OK;
}

int JiMiMobileNetworkManageThread::Huasim_Query_AT_COPS_V1(void)
{
	char tx_buf[AT_TX_BUF_LEN]={0};
	char rx_buf[AT_RX_BUF_LEN]={0};
	int retVal = AT_ERROR;
	int len= 0;
	char *pCur = rx_buf;
	char * pCurTmp=NULL;
	char * pOK=NULL;
	const char* cops = "+COPS:";

	snprintf(tx_buf,sizeof(tx_buf),"%s=?", COPS);
	len = strnlen(tx_buf,sizeof(tx_buf));

	retVal = Write_AT_Command(tx_buf,rx_buf, sizeof(rx_buf));
	if(AT_OK != retVal)
	{
		ERR_PRINT("\033[1;32m-->Query_AT_COPS write cmd fail \n \033[0m");
		return AT_ERROR;
	}
	if (strstr(pCur, "+COPS: (2") == NULL){
		int i=0;
		do
		{
			retVal = LteRead(rx_buf, sizeof(rx_buf), 10);
			if(retVal > 0 && (strstr(pCur, "+COPS: (2") != NULL)){
				break;
			}
			i++;
			sleep(5);
		}
		while (i < 40);
	}
		
	if (strstr(pCur, "+COPS: (2") != NULL)
	{
		const char *p = pCur;
		char buffer[256]={0};
		char oper_code[8] = {0};
		//  "2," 
		while ((p = strstr(p, "(2,")) != NULL) {
			//  buffer
			char *end = strchr(p, ')');
			if (!end) break;
			
			int len = end - p + 1;
			if (len >= sizeof(buffer)) break;
			
			strlcpy(buffer, p, len);
			buffer[len] = '\0';
			
			char *code_start = buffer;
			for (int i = 0; i < 5; i++) {
				code_start = strchr(code_start, '"');
				if (!code_start) { p++; continue; }
				code_start++;
			}
			
			char *code_end = strchr(code_start, '"');
			if (!code_end) { p++; continue; }
			
			int code_len = code_end - code_start;
			if (code_len > 0 && code_len < 8) {
				strlcpy(oper_code, code_start, sizeof(oper_code));
				oper_code[code_len] = '\0';
				printf("%s:%d oper_code[%s]\n",__func__,__LINE__,oper_code);
				return (int)strtol(oper_code, NULL, 10);
			}
			
			p = end + 1;
		}
	}
	return 0;
}

int JiMiMobileNetworkManageThread::dhcpcLteNetwork(void)
{
	char CMD[256];
	int ID = -1;
	ID = SystemGetPID("udhcpc");
	if(ID != -1)
	{
		memset(&CMD, 0, sizeof(CMD));
		snprintf(CMD, sizeof(CMD), "kill -9 %d", ID);
		printf("kill dhcpc CMD=<%s> \n", CMD);
		SystemShell(CMD);
	}
	
	SystemShell("udhcpc -i eth1 -s /mnt/custom/default.script -n");

	return 0;
}

///< WIFI/4g,state 0-,1-
int JiMiMobileNetworkManageThread::set_wifi_4g_power_state(int state)
{
	int Gpio = 28;
	int on = 1;
	int off = 0;
	unsigned int iRet = 0;	
	char buf[128] = {0};

#if defined(PLATFORM_FH8626)
	Gpio = 28;
#elif defined(PLATFORM_FH885XV200) || defined(PLATFORM_FH885XV20X) || defined(PLATFORM_FH865X) || defined(PLATFORM_FH8626V200) || defined(PLATFORM_FH885XV310)
	Gpio = 47;
#else
	return -1;
#endif

	snprintf(buf, sizeof(buf), "/sys/class/gpio/GPIO%d", Gpio);

	if(access(buf, F_OK) != 0)
	{
		fh_gpio_export(Gpio);
	}

	if (0 == state)
		iRet = fh_gpio_set_value(Gpio, off);//
	else
		iRet = fh_gpio_set_value(Gpio, on);//

	return 0;
}


#endif // _USB_JIMI_4G_MODULE

///////////////////// bsp ////////////////////
/* 
* 
* 0sim1 2 3 4
*/
int Query_AT_SignalLevel(void)
{
	int iRet = 0;
	int csq_level = 0;

#ifdef _USB_JIMI_4G_MODULE
	iRet = g_JiMiMobileNetworkManage.Huasim_Query_AT_CPIN();
	if (iRet == AT_ERROR)
	{
		return 0;
	}
	
	iRet = g_JiMiMobileNetworkManage.Huasim_Query_AT_CSQ(); //
	if(iRet >= 27 && iRet <= 31)
	{
		csq_level = 4; //
	}else if(iRet >= 21 && iRet <= 26)
	{
		csq_level = 3; //3
	}else if(iRet >= 11 && iRet <= 20)
	{
		csq_level = 2; //2
	}else
	{
		csq_level = 1; //1
	}
#endif

	return csq_level;
}

