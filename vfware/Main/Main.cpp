
#include <signal.h>
#include "System/Support.h"
#include "System/UserManager.h"
#include "MultiTask/Semaphore.h"
#include "WFS/wfs.h"
#include "System/Log.h"
#include <list>
#include <deque>
#include <vector>


#include "Configs/ConfigManager.h"
#include "APIs/Application.h"
#include "APIs/Net.h"
#include "Devices/DeviceManager.h"
#include "Functions/General.h"
#include "Functions/DriverManager.h"
#include "Functions/Alarm.h"
#include "Functions/Comm.h"
#include "Functions/AutoMaintain.h"
#include "Functions/Daylight.h"
#include "Functions/Camera.h"


#include "Functions/Encode.h"
#include "Functions/Record.h"
#include "Functions/Snap.h"
#include "Functions/LedCtrl.h"//chenzj debug

#include "Functions/AudioManager.h"
#include "Functions/HwStressTest.h"
#include "Functions/SecureBootManager.h" /// XXX holy 2026-03-13
#include "Main.h"

#ifdef FUNC_WDT
#include "Functions/WatchDogTime.h"
#endif

#include "System/Packet.h"
#include "System/Log.h"
#include "System/CMOS.h"
#include "System/DHFile.h"
#include "System/AppConfig.h"
//#include "AuxLibs/Lua/ScriptEngine.h"
#include "System/Version.h"
#include "System/UserManager.h"
#include "System/Console.h"
#include "System/ZxCCInterface.h"
#include "System/Logger.h"
#include "System/Inifile.h"
#include "System/System.h"

#include "Net/NetWorkService.h"

#include "Configs/ConfigNet.h"
#include "Net/NetApp.h"
#include "Net/Teldebug/Telnet.h"

#include<stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include "APIs/WatchDog.h"
#include "Functions/Rijndael.h"
#include "Functions/MbedtlsTool.h"
#include "Functions/RtsOpensslTool.h"
#include "APIs/Ptz.h"
#define DEFAULT_LENGTH 128
extern "C" {
#include "APIs/sysConfig.h"
}

#ifdef ENC_SUPPORT_CUSTOMTOMSNAP
#include "Functions/CustomSnap.h"
#endif

#ifdef __INTERVIDEO_
    #include "../Intervideo/InterVideo.h"
#endif

#ifdef ZBAR_QR_CODE_WIFI
#include "Functions/ZbarQRcodeScan.h"
#endif



#include "System/DevSearch.h"

#include "Functions/FaceCapture.h"

#ifdef WIFI_QUICKCONNECT
#include "Functions/WifiQuickConnect.h"
#endif

#ifdef SIGNALINKS_WIFI
#include "Functions/SignaLinksWifiModules.h"
#endif

#ifdef SHARPI //OTA
#include "../Intervideo/sharpi/SharpIOTA.h"
#endif

#ifdef TIANYING 
#include "../Intervideo/tiany/TianyVideo.h"
#endif

#ifdef ACCUMSMART
#include "../Intervideo/accumsmart/AccumSmartThread.h"
#endif

#ifdef HSDP2P_CLOUD_OTA
#include "../Intervideo/hsd/Head/NPC_UMSP_OTAUpgrade.h"
#endif

#ifdef DEF_CONSOLE_REDIRECT
#include "APIs/Backup.h"
#endif

#ifdef _FUN_SD_RECORD
#include "Functions/SDRecord.h"
#include <sys/mount.h>
#endif

#ifdef RTMP_CLIENT		
#include "RtmpClientThread.h"
#endif


SYSTEM_CAPS        g_CapsEx;//
int                    g_ShieldUSBDev;            //usb
SYSTEM_TIME         g_StartTime;            //
extern int                 g_wja_log_level;//
extern int                 g_wja_log_flag;//
static const char* web_lang_file[LANG_NR] = {
    "webEN.lang", "webCN.lang", "webCNT.lang", "webIT.lang",
    "webES.lang", "webJP.lang", "webRU.lang", "webFR.lang",
    "webDe.lang","webPT.lang","webTR.lang",
    "webPL.lang","webRO.lang","webHU.lang","webFI.lang",
    "webEE.lang","webKR.lang","webFas.lang","webDK.lang",
};
const char * const LOG_CFG_FNAME	 = CONFIG_DIR"/LogConfig";

#ifdef WIN32
extern "C"
{
    void InitApiLib();
}
#elif defined(LINUX)
void SignalFunc(int argc)
{
}
#endif

extern std::string g_strDefaultHostIp;
extern std::string g_strDefaultNetMask;
extern std::string g_strDefaultGateway;
extern int g_iFirstUseDefaultIp;

int  CheckJffs2File(char* file1)
{
	int ret=0;
	FILE* fd=NULL;
    fd=fopen(file1,"rb");
	if(fd==NULL)		
	{
		infof("open faile  %s \r\n",file1);
		return 0;
	}
	fseek(fd,0,SEEK_END);
	int length=ftell(fd);
	fseek(fd,0,SEEK_SET);
	char* buffer=(char*)malloc(length);
	if (NULL == buffer)
	{
		LOG_ERRPR("No memory available to program!");
		fclose(fd);
		return 0;
	}
	memset(buffer, 0, length);
	int readlen=fread(buffer,1,length,fd);	
	if(readlen!=length)	
	{		
		remove(file1);					
		infof("\r\n@@2@@@@@@remove file @@@%s@\\r\n",file1);	
		ret=1;
	}
	free(buffer);
	fclose(fd);
	return ret;
}
void FlashCheckJffs2()
{
	/**********************************************************************
	flash:
	flashmnt
	cmos.cfg  Log  Config1 
	**************************************************************************/
	//!
	extern char FileLogName[VD_MAX_PATH];
	extern char configFileFirst[VD_MAX_PATH];
	extern char configFileSecond[VD_MAX_PATH];
	char FileCmosName[VD_MAX_PATH]=CONFIG_DIR"/cmos.cfg";
	
	int ret=0;
	ret=CheckJffs2File(FileLogName);
	ret=CheckJffs2File(configFileFirst);
	ret=CheckJffs2File(configFileSecond);
	ret=CheckJffs2File(FileCmosName);
	if(ret==1)
	{
	#ifndef WIN32
		sleep(1);
	#endif
		LOG_ERRPR("OnReboot\n");
		SystemReboot();
	}
}


/*Add by longyuanbin 20191230*/
static int InitSystemTime(void)
{
	if (1 == CheckRtcSupport())
	{
		printf("InitSystemTime detect RTC \n");
		/* keep the soft clock up to date as well, it re-seeds the RTC if the RTC ever loses power */
		SoftClockStart();
		return 0;
	}

	struct stat state;
	struct tm *ptm = NULL, tresult;
	SYSTEM_TIME SysTime;
	memset(&state,0,sizeof(state));
	memset(&SysTime,0,sizeof(SYSTEM_TIME));
	
	int result = stat("/mnt/mtd/Log/Log",&state);
	/* no hardware RTC: restore from the saved soft clock (or the log mtime) + reboot gap + uptime */
	time_t t_base = (time_t)SoftClockEstimate(result == 0 ? (long)state.st_mtime : 0);
	if(t_base > 0 && NULL != localtime_r(&t_base, &tresult))
	{
		ptm = &tresult;
		SysTime.year = ptm->tm_year + 1900;
		SysTime.month = ptm->tm_mon + 1;
		SysTime.day = ptm->tm_mday;
		SysTime.hour = ptm->tm_hour;
		SysTime.minute = ptm->tm_min;
		SysTime.second = ptm->tm_sec;
	}
	else
	{
		perror("State:");
		SysTime.year = 2000;
		SysTime.month = 1;
		SysTime.day = 1;
		SysTime.hour = 0;
		SysTime.minute = 0;
		SysTime.second = 0;
	}

	if(SysTime.year < 2000)
	{
		SysTime.year = 2000;
		SysTime.month = 1;
		SysTime.day = 1;
		SysTime.hour = 0;
		SysTime.minute = 0;
		SysTime.second = 0;
	}

	printf("InitSystemTime:<%d:%d:%d  %d:%d:%d>\n",SysTime.year,SysTime.month,SysTime.day,SysTime.hour,SysTime.minute,SysTime.second);

	SystemSetCurrentTime(&SysTime);

	/* keep saving the time so that the next reboot can restore it */
	SoftClockStart();

	return 0;
}
/*Add by longyuanbin*/

int InitLog()
{	
	//
	char Tmp[100] = {0};
	Inifile devIniFile;
	std::string level = DEFAULT_LOGLEVEL;
	if (devIniFile.read_profile_string("DevConfig","loglevel",(char *)Tmp,sizeof(Tmp),DEVINFO_INI) == 0)
	{
		level = (char *)Tmp;
	}
	int iLevel = 0;
#ifdef DBG_PROXY
	iLevel = g_Config.CheckLogLevelValid(level);
	if(-1 == iLevel)
	{
		_LogError << "\n Invalid Log Level: " << level.c_str() << _LogErrorEnd;
		iLevel = Message::PRIO_FATAL;
		level  = DEFAULT_LOGLEVEL;
	}
	DefaultLogger().setLevel(level);//set apps log level
#endif
	return iLevel;
}

#ifdef DEF_CONSOLE_REDIRECT
static void* refresh_console_proc(void *arg)
{
	printf("refresh_console_proc begin.\n");
	
	while(1)
	{
		fflush(stdout);
		sync();
		sleep(5);
	}
	
	return NULL;
}

//TF
static int ConsoleRedirect()
{
	//tf
	BACKUP_DEVICE		backupDevice[2];
	int					backupNum;
	int					BackPart = 0;
	
	char 				fileName[128] = {0};
	
	backupNum = 2;
	memset(backupDevice, 0, sizeof(BACKUP_DEVICE)*2);
	BackupGetDevices(backupDevice, &backupNum);
	printf("BackupGetDevices m_BackupNum:%d  name:<%s> name1:<%s> \n", backupNum, backupDevice[0].name,backupDevice[1].name);
	
	if (2 == backupNum)
	{
		BackPart = 1;//,,TF,mount
	}
	if (0 != BackupStart(&backupDevice[BackPart], NULL, 0))
	{
		BackupFormat(&backupDevice[0]);
		printf("BackupFormat \n");
		
		if (0 != BackupStart(&backupDevice[BackPart], NULL, 0))
		{
			printf("BackupStart failed\n");
			return -1;
		}
	}

	srand((unsigned)time(NULL));
	int number = rand() % 10000;
	if (1 == BackPart)
		snprintf(fileName,sizeof(fileName), "/mnt/SDdir/1/stdout_%d.txt", number);
	else
		snprintf(fileName,sizeof(fileName), "/mnt/SDdir/0/stdout_%d.txt", number);

	printf("ConsoleRedirect success, fileName:<%s>. \n", fileName);
	
	freopen(fileName, "w", stdout);
	//freopen("/var/stdin.txt","r", stdin);
	
	//,
	pthread_t thread_refresh_console = 0;
	pthread_create(&thread_refresh_console, NULL, refresh_console_proc, NULL);


	//fclose(stdin);
	//fclose(stdout);
	return 0;
}
#endif

int CChallenger::GetDevMode()
{
	char buf[16] = {0};

	FILE *fp = fopen("/mnt/mtd/devmode", "rb");
	if (fp != NULL)
	{
		int len = fread(buf,1,sizeof(buf) -1 ,fp);
		if(len > 0)
		{
			if(strcmp("release",buf) == 0)
			{
				m_DeviceMode = 1;
			}
			else
			{
				m_DeviceMode = 0;
			}
		}
	}

	if(fp)
	{
		fclose(fp);
	}
	
	printf("get GetDevMode:%s\n",m_DeviceMode == 1 ? "release" : "factory");
	return m_DeviceMode;
}

int CChallenger::SetDevMode(int mode)
{
	int ret = -1;
	char buf[16] = {0};

	FILE *fp = fopen("/mnt/mtd/devmode", "wb");
	if (fp != NULL)
	{
		snprintf(buf, sizeof(buf), "%s", mode == 1 ? "release" : "factory");
		int len = fwrite(buf,1,strnlen(buf,sizeof(buf)) + 1,fp);
		if(len > 0)
		{
			printf("set GetDevMode:%s ok\n",mode == 1 ? "release" : "factory");
			ret = 0;
		}
	}

	if(fp)
	{
		fclose(fp);
	}
	
	return ret;
}

PATTERN_SINGLETON_IMPLEMENT(CChallenger);

int g_SystemAuthFail = 0;
extern std::string INI_DEFAULT_USER_NAME;
extern std::string INI_DEFAULT_USER_PWD;


CChallenger::CChallenger():m_cTimer("SwitchVga"),m_TimerAlive("KeepAlive"),m_timerNetStatus("NetStatus"),m_timerReboot("Reboottimer")
{
    int nRet;
    m_BInitializeState = VD_FALSE;
    m_productCode = -1;
	m_customCode = -1;
	m_DeviceMode = 0;
    trace("CChallenger::CChallenger()>>>>>>>>>\n");

    // ScriptEngine *luaEngine = ScriptEngine::Instance();

    // nRet = luaEngine->LoadFile(PROFILE_DIR"/init.lua");
//    VFASSERT(nRet);

    //CMOS
//    g_Cmos.Initialize(); //jsk

    OnStartAlive();//challengerdsp
    OnKeepAlive(0);
}

CChallenger::~CChallenger()
{
}

void CChallenger::GetProductInfo(int &productCode, int &customCode)
{
	if(m_productCode > 0 && m_customCode >= 0)
	{
		productCode = m_productCode;
		customCode = m_customCode;
	}else{
		m_productCode = get_support_product_code_id();
		m_customCode = get_support_custom_id();

		productCode = m_productCode;
		customCode = m_customCode;
	}
}

void CChallenger::Initialize(int argc, char * argv[])
{
#ifndef VFWARE_DEBUG
#ifdef FUNC_WDT
	g_WatchDogTime.Start();//wzj-test:
#endif
#endif

#ifdef DEF_CONSOLE_REDIRECT //bspStorageDevCfgdevinfo[MMC_TYPE]1
	ConsoleRedirect();
#endif

    //setbuf(stdout, NULL);//0
    AppConfig * pAppConfig = AppConfig::instance();
#if 0
    /*  */
    int  iLanguage = 1;//SystemGetUILanguage(); 

    int iSupportLan = pAppConfig->getNumber("Global.Language", 0x87);
    int iDefaultLan = pAppConfig->getNumber("Global.LanguageDefault", 0x0);
	printf ("[%s][%d]Start #############################\n", __FILE__, __LINE__);
    /*  */
    if (!(iSupportLan & (1<<iLanguage)))
    {
        printf("not support the language = %d\r\n",iLanguage);
            
        /*  */
        for (int i=0;i<10;i++)
        {
            SystemSetUILanguage((ui_language_t)iDefaultLan);
            if ((ui_language_t)iDefaultLan != SystemGetUILanguage())
            {
                printf("###SystemSetUILanguage failed,iDefaultLan  =  %d\r\n",iDefaultLan);
                SystemMsSleep(10);
            }
            else
            {
                break;
            }
        }
    }
#endif

    g_ShieldUSBDev = (int)pAppConfig->getNumber("Global.Hardware.usbbackupdev", 1);

    int totalsize = (int)pAppConfig->getNumber("Global.Memory.PacketBufSize", PKT_KILOS_DEFAULT) * 1024;

#if defined(TUYAP2P)
	totalsize = 6 * 1024 *1024;//6M
#endif

#if defined(HSDP2P) 
	//
	if(get_support_qrcode() > 0)
	{
		if (totalsize > 6 * 1024 *1024)
			totalsize = 6 * 1024 *1024;//6M
	}
#endif

#if defined(TIANYING)
	totalsize = 5 * 1024 *1024;//5M
#endif
#if defined(PLATFORM_FH885XV310)
	totalsize = 5 * 1024 *1024;
#endif

#if defined(PLATFORM_FH885XV20X_DE)
	totalsize = 5 * 1024 *1024;
#endif

#ifdef FACE_CAPTURE
    int increaseSize = 20480*1024;
    printf ("Face function, increase memory %dKB, old size:<%d>\n",increaseSize/1024,totalsize);
    totalsize += increaseSize;//bufferadd by hgj@2020.4.13
#endif

#if defined(JIUANYS) || defined(TUTK)
	int productCode = -1;
	int customCode = -1;
	GetProductInfo(productCode,customCode);
	
	printf("\033[1;31m func:%s line:%d  productCode,customCode:%d - %d\n\033[0m",__func__,__LINE__,productCode,customCode);
	if(productCode == 136 && (customCode == 4 || customCode ==5 || customCode == 6 || customCode == 7 || customCode == 8))
	{
		totalsize = 5 * 1024 *1024;
	}
	else if(productCode == 123 &&(customCode == 2  ))
	{
		totalsize = 5 * 1024 *1024;
	}
	else if(productCode == 142 &&(customCode == 1 || customCode == 2 ))
	{
		totalsize = 5 * 1024 *1024;
	}
	else if(productCode == 323 && (customCode == 1))
	{
		totalsize = 5 * 1024 *1024;
	}
	else if(productCode == 323 && (customCode == 2 || customCode == 3))
	{
		totalsize = 5 * 1024 *1024;
	}
	else if(productCode == 354 && (customCode == 2 || customCode == 3))
	{
		totalsize = 5 * 1024 *1024;
	}
	else
	{
		totalsize = 4 * 1024 *1024;
	}

#elif defined(EDMPCLOUD)	
	totalsize = 8 * 1024 *1024;
#elif defined(HIFOCUS)
	totalsize = 8 * 1024 *1024;
#endif

	/* B217: 8MB Packet pool, allocated from HDAL after CaptureCreate (HDAL freed ~12.6MB by NRX12 capture) */
	totalsize = 8 * 1024 * 1024;
	SystemShell("echo \"nameserver 114.114.114.114 \" > /tmp/resolv.conf"  );
	SystemShell("echo \"nameserver 2001:4860:4860::8888 \" >> /tmp/resolv.conf"  );// Google ipv6 DNS
#ifdef WEBSOCKET_SERVER
#if 0 //#ifdef EDMPCLOUD
	if (access("/mnt/mtd/ca_cert.crt", F_OK) == 0)
	{
		SystemShell("cp /mnt/mtd/ca_cert.crt /mnt/mtd/ser_cert.crt /mnt/mtd/ser_private.key /var");
	}
	else
	{
		printf("certificate not exist, generates now\n");
		// g_MbedtlsTool.generate_keys_and_cert_v2("/mnt/mtd/ca_cert.crt", "/mnt/mtd/ser_cert.crt", "/mnt/mtd/ser_private.key", "/mnt/mtd/ser_public.key");
		if (access("/mnt/mtd/ca_cert.crt", F_OK) == 0)
		{
			g_RtsOpensslTool.aes_encrypt_decrypt_file("/mnt/mtd/ser_private.key",1);
			g_RtsOpensslTool.aes_encrypt_decrypt_file("/mnt/mtd/ca_private.key",1);
			SystemShell("cp /mnt/mtd/ca_cert.crt /mnt/mtd/ser_cert.crt /mnt/mtd/ser_private.key /var");
		}		
	}

	if(access("/var/ser_private.key", F_OK) == 0)
	{
		g_RtsOpensslTool.aes_encrypt_decrypt_file("/var/ser_private.key",2);
	}
#else
	#if defined(HIFOCUS)
	int fdWebKeyFlag = open("/mnt/mtd/WebKeyFlag", O_RDONLY);
	int webKeyFlagMissing = (fdWebKeyFlag < 0);
	if (fdWebKeyFlag >= 0)
	{
		close(fdWebKeyFlag);
	}
	if((access("/mnt/mtd/web.crt", F_OK) != 0) || (access("/mnt/mtd/web.key", F_OK) != 0) || (access("/mnt/mtd/ca.crt", F_OK) != 0)
	   || webKeyFlagMissing)
	{
		// 
		std::string CaCertFile = "/var/ca.crt";
		std::string CakeyFile = "/var/ca.key";		
		std::string certFile = "/var/web.crt";
		std::string keyFile = "/var/web.key";
		printf("####################The certificate is being generated...####################\n");
		if (g_RtsOpensslTool.generateSelfSignedCertificateByFile(CaCertFile, CakeyFile, certFile, keyFile)) 	
		{
			printf("####################The certificate has been successfully generated!!!####################\n");
			SystemShell("cp /var/web.crt /mnt/mtd/web.crt");
			SystemShell("cp /var/web.key /mnt/mtd/web.key");
			SystemShell("cp /var/ca.crt /mnt/mtd/ca.crt");
			FILE *markFile = fopen("/mnt/mtd/WebKeyFlag", "w");
			if(markFile != NULL)
			{
				fclose(markFile);
			}
		}

		if (access("/mnt/mtd/web.crt", F_OK) == 0)
		{
			// SystemShell("cp /mnt/mtd/ca.crt /mnt/mtd/web.crt /mnt/mtd/web.key /var");
		}
		else if (access("/mnt/custom/ca.crt", F_OK) == 0)
		{
			SystemShell("cp /mnt/custom/ca.crt  /mnt/custom/web.crt /var");
			aes_decrypt_file("/mnt/custom/web.key", "/var/web.key", NULL,NULL);
		}
	}
	else
	{
	
		SystemShell("cp /mnt/mtd/ca.crt /mnt/mtd/web.crt /mnt/mtd/web.key /var");
	}
	#else
		// SystemShell("rm /mnt/mtd/web.key /mnt/mtd/web.crt -rf");
		if (access("/mnt/mtd/web.crt", F_OK) == 0)
		{
			SystemShell("cp /mnt/custom/ca.crt /mnt/mtd/web.crt /mnt/mtd/web.key /var");
		}
		else if (access("/mnt/custom/ca.crt", F_OK) == 0)
		{
			SystemShell("cp /mnt/custom/ca.crt  /mnt/custom/web.crt /var");
			aes_decrypt_file("/mnt/custom/web.key", "/var/web.key", NULL,NULL);
			SystemShell("cp /var/web.crt /var/web.key /mnt/mtd/");
		}
	#endif
	if (access("/bin/enc_key.key", F_OK) == 0)
	{
		aes_decrypt_file("/bin/enc_key.key", "/var/key.key", NULL,NULL);
	}

#endif /*EDMPCLOUD*/
#endif /*WEBSOCKET_SERVER*/
    CPacketManager::config(totalsize, PKT_PAGE_SIZE);
	printf ("################################totalsize = %d\n", totalsize);
	CPacketManager::MemoryDelay(true);
    //!packet
    //!
#ifdef _DISALBE_PACKET_MEMORY_DELAY
    CPacketManager::MemoryDelay(false);
#endif

CPacketManager::MemoryDelay(false);

	/* [B204] The unconditional MemoryDelay(false) that stood here zero-fills the whole 8MB Packet pool at start-up
	 * (Packet.cpp: memset when !s_bMemeoryDelay), making all 8MB resident. Measured: ipcam anon 12.8MB at 24s instead of
	 * 5-7MB, MemAvailable ~4-5MB, whole-system stalls of 3-25s and MEMGUARD reboots on this 52MB-RAM board. The pool is
	 * normally only ~1MB used, so keep the lazy (delayed) allocation. Define _DISALBE_PACKET_MEMORY_DELAY to turn it off. */

    g_strDefaultHostIp  = pAppConfig->getString("Global.DefaultHostIp", DEFAULT_HOST_IP);
    g_strDefaultNetMask = pAppConfig->getString("Global.DefaultNetMask", DEFAULT_SUBMASK);
    g_strDefaultGateway = pAppConfig->getString("Global.DefaultGateway", DEFAULT_GATEWAY);

    g_iFirstUseDefaultIp = (int)pAppConfig->getNumber("Global.UseDefaultIP", 1);

	g_TimerManager.Start();
    g_ThreadManager.RegisterMainThread(ThreadGetID());    // 


	ICaptureManager::instance()->start();
	/* B209: construct Packet pool only after HDAL mem_init so it can live in HDAL */
	(void)CPacketManager::instance();
	printf("[PKTPOOL] instance ready after CaptureCreate\n");

// 2021.05.21 g_DeviceManager.Start();g_Config.initialize();
#if 1 //g_DeviceManager, modify by hgj@2021.4.29
	g_Config.initialize();        //	
	//g_DeviceManager.Start();//g_Config.initialize
	// start set log level
	InitLog();
#else
	g_DeviceManager.Start();

	// start set log level
	InitLog();

	//!logo
	g_Config.initialize();        //
#endif

#ifdef DBG_PROXY
	CTelNet* telnet = new CTelNet();
	CZxCCInterface::Instance()->InsertOutList(telnet);
	CTelNet* logtel = new CTelNet();
	DefaultLogger().SetTelnetOut(logtel);
	_LogTrace<<"main init"<<_LogTraceEnd;
	// end set log level
#endif

	/* IDID
	 */
	GetAuthority(N_SYS_CH); //added by wyf on 091208     
	g_userManager.start();        // 
	GetAuthority(ICaptureManager::instance()->GetLogicChnNum()); //added by wyf on 091208     
	g_General.Start();            //

#if 0
	//RESET ,added by billhe at 2009-8-28
	if (CONFIG_RESUME_YES == SystemGetConfigResume())
	{
	    g_Config.SetDefaultConfig(DEFAULT_CFG_ALL); //
		g_userManager.setDefaultPwd();
	    Reboot();
	}
#endif

	g_Camera.Start();

	//ICaptureManager::instance();
   	g_Log.Init();
	
    //GUI
    g_userManager.start();        // 
	g_localUser.login(INI_DEFAULT_USER_NAME, INI_DEFAULT_USER_PWD, "WEB");	// login as dbg usr

	//
  	g_Encode.Start();            /*!<  */

	//g_Encode.Start(),,,add by hgj@2022.6.9
	CDevCapture::getManager()->Start();

    //
    SYSTEM_TIME time;
    DHTIME exittime;
    uchar exitstate;

    char version[32];
    //
    CVersion::instance()->GetVersion(version, sizeof(version));


    //
    g_Cmos.GetExitTime(&exittime);
    exitstate = g_Cmos.GetExitState();
	if(exitstate==1)
	{
	//!
		 g_Log.Append(LOG_SHUT, SHUT_ERROR);
	}

    //
    g_Cmos.SetExitState(1);

    g_AudioManager.init();	

	/* HW stress firmware: IRCUT 2s + speaker loop (see HwStressTest.cpp) */
	HwStressTest_Start();

    g_DriverManager.Start();            //;; Add by yuxy 2006-12-18

//    g_Console.Start();            //
#ifdef COM_TRANS_PIC
    g_Comm.Start();                //
#endif

	g_AutoMaintain.Start();     //
	g_Daylight.Start();            //


#ifndef SYS_NO_RECORD
	#ifdef _FUN_SD_RECORD
	&g_SdRecord;
	g_Record.Start();//SDfat32,TF
	#else
	if (access("/var/SDConfigFlag", 0) == 0)
	{
		trace("detect /var/SDConfigFlag \n");
		g_Record.Start();
	}
	else
	{
    	g_Record.Start();            //, 
	}
	#endif
#endif

#ifdef ENC_SUPPORT_SNAPSHOT //
    g_Snap.start();
#endif
#ifdef ENC_SUPPORT_CUSTOMTOMSNAP
	g_CustomSnap.Start();
#endif

    g_Alarm.Start();            //

	//IPC ilena zhou 2010-06-18
    g_DriverManager.StartHddAlm();        //;

    g_NetApp.Start();      //

	if(!g_Challenger.GetDevMode())
	{
		printf("factory mode,start net module !!! \n");
		g_Net.Run(0, NULL);            //start net module
	}
	else
	{
		printf("release mode,not start net module !!! \n");
	}


    //
    // httpd
    //
//#ifndef USE_INTERNAL_HTTPD
#if 0
#ifdef IPC_x86
	printf("start WebDebug\n");
#endif
#if 1
	systemCall("cp /mnt/custom/test.key /mnt/custom/test.crt /mnt/custom/ca.crt /var");
    WebStart(8080, CConfigNetCommon::getLatest().TCPPort,
        CConfigLocation::getLatest().iLanguage, "/var/web",
        web_lang_file[MIN(CConfigLocation::getLatest().iLanguage, LANG_NR - 1)]);
#else
    WebStart(CConfigNetCommon::getLatest().HttpPort, CConfigNetCommon::getLatest().TCPPort,
        CConfigLocation::getLatest().iLanguage, WEB_DIR,
        web_lang_file[MIN(CConfigLocation::getLatest().iLanguage, LANG_NR - 1)]);
#endif
#endif

    //
    g_DriverManager.NotifyHDDState();

#ifdef ACCUMSMART
	CAccumSmartThread::getInstance()->Start();
#endif

#ifdef __INTERVIDEO_ 
    g_InterVideo.Start(0, NULL);
#endif

#ifdef FACE_CAPTURE
    g_FaceCapture.Start();
#endif

#ifdef ZBAR_QR_CODE_WIFI // ZBARQRCODE
	if(get_support_qrcode() > 0)
	{
		g_ZbarScan.Start(); // add by linliangqin
	}
#endif
	
#ifdef WIFI_QUICKCONNECT
	g_AtbmWifiModules.Start();
#endif

#ifdef SIGNALINKS_WIFI
	g_SignaLinksWifiModule.Start();
#endif

#ifdef SHARPI //OTA
	g_SharpIOTAThread.Start();
#endif


#ifdef TIANYING //sd
	g_tianyvideoThread.Start();
#endif

#ifdef RTMP_CLIENT		
	g_CRtmpClientThread.Start();
#endif

#ifdef HSDP2P_CLOUD_OTA
	pthread_t td_upgrade;
	pthread_create(&td_upgrade,NULL,Deal_upgrade_check,NULL);
	pthread_detach(td_upgrade);
#endif

//
#ifdef FUNC_MUTILINE_TITLE
    for (int i = 0; i < g_nCapture; i++)
    {
        g_Encode.SetTimeChannelTitle(OSD_OVERLAY_TITLE, i);
        g_Encode.SetTimeChannelTitle(OSD_OVERLAY_TIME, i);
        g_Encode.SetTimeChannelTitle(OSD_OVERLAY_MULTINFO, i);
		g_Encode.SetTimeChannelTitle(OSD_OVERLAY_CUSTOM, i);
    }
#endif
    //
    infof("Challenger[%s] Shut Down at Local Time %d/%d/%d %02d:%02d:%02d with state[%d]\n",version,
        exittime.year + 2000, exittime.month, exittime.day, exittime.hour, exittime.minute, exittime.second, exitstate);
	//
    SystemGetCurrentTime(&time);
    infof("Challenger[%s] Launched at Local Time %d/%d/%d %02d:%02d:%02d!\n",version,
        time.year, time.month, time.day, time.hour, time.minute, time.second);

    //
    m_TimerAlive.Stop();
    g_Challenger.g_UpgradeOK = FALSE;
	
    trace("%s", g_ThreadManager.DumpThreads().c_str());
    
    m_BInitializeState = VD_TRUE;

}


void CChallenger::WriteAesKeyToOTP()
{
    /// XXX holy 2026-03-18
	// AES-256  32 id=3  4  16 id=4  5  16 
	//  eFuse 
	//  insmod ksysinfo.koVPP=C_GPIO(22) ipcam
    const char *kOtpMarkFile = "/mnt/mtd/CheckOTP";
    const int kOtpSlotId = 3;

    int fdOtp = open(kOtpMarkFile, O_RDONLY);
    if (fdOtp >= 0) {
        close(fdOtp);
        printf("[OTP] mark %s exists, skip otp write\n", kOtpMarkFile);
        return;
    }

    SecureBootManager sbm;
    if (!sbm.openDevice()) {
        printf("[OTP] open device failed, skip otp init\n");
        return;
    }

    if (!sbm.writeRandomOtpKey(kOtpSlotId)) {
        printf("[OTP] write aes256 failed, keep running without mark\n");
        return;
    }

    bool bothReady = true;
    for (int id = kOtpSlotId; id <= kOtpSlotId + 1; ++id) {
        OTP_KEY_S otp_key;
        memset(&otp_key, 0, sizeof(otp_key));
        if (!sbm.readOtpKey(id, &otp_key)) {
            printf("[OTP] read key(id=%d) after write failed\n", id);
            bothReady = false;
            continue;
        }
        printf("[OTP] final id=%d:", id);
        for (int j = 0; j < 16; ++j) {
            printf(" %02x", (unsigned char)otp_key.key[j]);
        }
        printf("\n");
        bool allZero = true;
        for (int j = 0; j < 16; ++j) {
            if ((unsigned char)otp_key.key[j] != 0x00) {
                allZero = false;
                break;
            }
        }
        if (allZero) {
            printf("[OTP] id=%d still empty after write path\n", id);
            bothReady = false;
        }
    }

    if (!bothReady) {
        printf("[OTP] slots not ready, do not create mark\n");
        return;
    }

    FILE *mark = fopen(kOtpMarkFile, "w");
    if (mark != NULL) {
        fclose(mark);
        printf("[OTP] aes256 slots ready, created mark file\n");
    } else {
        printf("[OTP] aes256 slots ready, create mark file failed\n");
    }
}

void CChallenger::onNetStatus(uint wParam)
{
    int nUser = 0;
	static VD_INT32 iState = 0;
	
    for (int ii=0; ii<C_MAX_TCP_CONN_NUM; ii++)
    {
        if (g_Net.GetUser(ii)->valid())
        {
            nUser++;
        }
    }
}

VD_BOOL CChallenger::GetInitializeState(void)
{
    return m_BInitializeState;
}
void CChallenger::onTimerReboot(uint arg)
{

   Reboot(0);
}

void CChallenger::OnKeepAlive(uint wParam)
{

}

void CChallenger::OnStartAlive()
{

}

//
void CChallenger::OnStopAlive()
{

}

void CChallenger::Cleanup()
{
	//
	if (FALSE == g_UpgradeOK)
	{
		g_Config.saveFile();// modified wangqin 20070726
	}
    g_Cmos.SetExitState(0);
    g_Record.Stop();
    g_Comm.ResetComm();

#ifdef _FUN_SD_RECORD
	sync();
	// #ifndef EDMPCLOUD // edmpSDota
	#if !defined(EDMPCLOUD) && !defined(TUTK)// && !defined(HIFOCUS)
	if (umount("/mnt/SDdir/") >= 0){
		printf("umount success \n");
	}else{
		printf("umount failed \n");
	}
	#endif
#endif
}

void CChallenger::Restart()
{
    trace("Challenger is restarting...\n");
#ifdef __INTERVIDEO_
        g_InterVideo.Stop(0, NULL);
#endif
    Cleanup();
	LOG_ERRPR("OnReboot\n");
    ApplicationRestart();
}

void CChallenger::Exit()
{
    trace("Challenger is exiting...\n");
#ifdef __INTERVIDEO_
    g_InterVideo.Stop(0, NULL);
#endif
    Cleanup();
    ApplicationExit();
}


void CChallenger::Shutdown()
{
    trace("Challenger is shutting down...\n");

#ifdef __INTERVIDEO_
    g_InterVideo.Stop(0, NULL);
#endif
    Cleanup();

    SYSTEM_TIME systime;
	DHTIME dhtime;
	SystemGetCurrentTime(&systime);
    timesys2dh(&dhtime, &systime);
    g_Cmos.SetExitTime(&dhtime);
	g_Log.Append(LOG_SHUT, 0, &dhtime, sizeof(DHTIME));

	LOG_ERRPR("OnReboot\n");

	SystemShutdown();
}

void CChallenger::Reboot(int iSec,int Flag/*=0*/)
{
    //
    if (iSec > 0)
    {
        m_timerReboot.Start(this, (VD_TIMERPROC)&CChallenger::onTimerReboot, iSec*1000, 0, 0, 0);
        return;
    }
        
    trace("vfware is rebooting...\n");
#ifdef _FUN_SD_RECORD
	g_Record.Stop();//g_InterVideo,
#endif

#ifdef __INTERVIDEO_
    g_InterVideo.Stop(0, NULL);
#endif
    Cleanup();
    SYSTEM_TIME systime;
	DHTIME dhtime;
	SystemGetCurrentTime(&systime);
    timesys2dh(&dhtime, &systime);
    g_Cmos.SetExitTime(&dhtime);
	g_Log.Append(LOG_REBOOT, Flag, &dhtime, sizeof(DHTIME));	

	CFile m_File;
	if (!m_File.Open("/mnt/mtd/exitNormallyFlag", CFile::modeCreate | CFile::modeReadWrite | CFile::modeNoTruncate))
	{
		trace("exitNormallyFlag faild to write!\n");
	}
	else
	{
		m_File.Close();
		trace("exitNormallyFlag create success!\n");
		sync();
	}

#ifdef _FUN_SD_RECORD
	//TF,,
	if (access("/mnt/mtd/AutoMaintailFlag", F_OK) == 0)
	{
		g_SdRecord.SdFileSystemCheck();
	}
#endif

	LOG_ERRPR("OnReboot\n");
    SystemReboot();
}

void CChallenger::RebootForUsbConfig()
{    
    g_Cmos.SetExitState(0);
    g_Record.Stop();
    g_Comm.ResetComm();

	LOG_ERRPR("OnReboot\n");
    SystemReboot();
}

//added by wyf on 091209
void CChallenger::GetAuthority(int logic_num)
{
//	int logic_num = ICaptureManager::instance()->GetLogicChnNum();
    
#ifndef WIN32
	int authNums = (2+COMMON_AUTHORITYNUMS  + logic_num * 3 + 1);
#else
	int authNums = (COMMON_AUTHORITYNUMS  + N_SYS_CH * 4 + 1);
#endif

	void *adminAuth = malloc (authNums * AUTHORITY_STRING_LEN * sizeof (char ));
    if(NULL == adminAuth)
    {
 		LOG_ERRPR("No memory available to program!");
		return ;
	}
	void *userAuth = malloc (authNums * AUTHORITY_STRING_LEN * sizeof (char ));
	if (NULL == userAuth)
	{
		free(adminAuth);
		LOG_ERRPR("No memory available to program!");
		return ;
	}
	memset(adminAuth,'\0',authNums * AUTHORITY_STRING_LEN);
	memset(userAuth,'\0',authNums * AUTHORITY_STRING_LEN);

	const char *generalAdminAuthorityFront[] =
	{
	    "CtrlPanel", "ShutDown"
	};

	const char *generalAdminAuthorityBack[] =
	{
	    "RecordMode", "Backup", 
	    "StorageManager", "PTZControl", "Account", "SysInfo", 
	    "AlarmIO", "QueryLog", "DelLog", "SysUpgrade", 
	    "AutoMaintain","GeneralConfig", "EncodeConfig", "RecordConfig", 
	    "CommConfig", "NetConfig", "VideoConfig", 
	    "PtzConfig", "OutputConfig", "DefaultConfig", "DigitalConfig"
        ,"ChannelTitle", "Talk_01"
	};

	const char *generalUserAuthorityFront[] = 
	{
	    "CtrlPanel"
	};

	const char *generalUserAuthorityBack[] = 
	{
		""
	};

	int iAdminIdx = 1;
	int iUserIdx = 1;
	uint i;

    //
	for(i = 0; i < sizeof(generalAdminAuthorityFront)/sizeof(generalAdminAuthorityFront[0]); i++)
	{
		memcpy_s((char *)adminAuth + iAdminIdx * AUTHORITY_STRING_LEN * sizeof(char),strnlen(generalAdminAuthorityFront[i],DEFAULT_LENGTH), generalAdminAuthorityFront[i], strnlen(generalAdminAuthorityFront[i],DEFAULT_LENGTH));
		iAdminIdx++;
	}
	for (i = 0; i < sizeof(generalUserAuthorityFront) / sizeof (generalUserAuthorityFront[0]); i++ )
	{
		memcpy_s((char *)userAuth + iUserIdx * AUTHORITY_STRING_LEN * sizeof(char),strnlen(generalUserAuthorityFront[i],DEFAULT_LENGTH),  generalUserAuthorityFront[i], strnlen(generalUserAuthorityFront[i],DEFAULT_LENGTH));
		iUserIdx++;
	}

    snprintf((char *)adminAuth + iAdminIdx * AUTHORITY_STRING_LEN * sizeof(char),16,"LocalReplay");
    ++iAdminIdx;
    snprintf((char *)userAuth + iUserIdx * AUTHORITY_STRING_LEN * sizeof(char),12,"LocalReplay");
    ++iUserIdx;

    int iAdminTMP =iAdminIdx;
    int iUserTMP = iUserIdx;

    for(i = 1; i < (uint)(logic_num + 1); i++)
    {
	
        snprintf((char *)adminAuth + iAdminTMP * AUTHORITY_STRING_LEN * sizeof(char),15,"Monitor_%02d",i);
        ++iAdminIdx;
        snprintf((char *)adminAuth + (iAdminTMP+logic_num )* AUTHORITY_STRING_LEN * sizeof(char),15,"Replay_%02d",i);
        ++iAdminIdx;
        snprintf((char *)adminAuth + (iAdminTMP + logic_num*2) * AUTHORITY_STRING_LEN * sizeof(char),15,"NetPreview_%02d",i);
        ++iAdminIdx;

		iAdminTMP ++;

        snprintf((char *)userAuth + iUserTMP * AUTHORITY_STRING_LEN * sizeof(char),15,"Monitor_%02d",i);
        ++iUserIdx;
        snprintf((char *)userAuth + (iUserTMP+logic_num) * AUTHORITY_STRING_LEN * sizeof(char),15,"Replay_%02d",i);
        ++iUserIdx;
        snprintf((char *)userAuth + (iUserTMP + logic_num*2) * AUTHORITY_STRING_LEN * sizeof(char),15,"NetPreview_%02d",i);
        ++iUserIdx;

		iUserTMP ++;
    }

	for(i = 0;  i < sizeof(generalAdminAuthorityBack) / sizeof (generalAdminAuthorityBack[0]); i++)
	{
		memcpy_s((char *)adminAuth+ iAdminIdx* AUTHORITY_STRING_LEN * sizeof(char),strnlen(generalAdminAuthorityBack[i],DEFAULT_LENGTH), generalAdminAuthorityBack[i],strnlen(generalAdminAuthorityBack[i],DEFAULT_LENGTH));
		++iAdminIdx;
	}    
	for(i = 0;  i < sizeof(generalUserAuthorityBack) / sizeof (generalUserAuthorityBack[0]); i++)
	{
		if(strnlen(generalUserAuthorityBack[i],DEFAULT_LENGTH) > 0)
		{
			memcpy_s((char *)userAuth + iUserIdx * AUTHORITY_STRING_LEN * sizeof(char),strnlen(generalUserAuthorityBack[i],DEFAULT_LENGTH),generalUserAuthorityBack[i],strnlen(generalUserAuthorityBack[i],DEFAULT_LENGTH));
			++iUserIdx;
		}
	}

    CUserManager::config(0, 4, CONFIG_DIR"/Account1", CONFIG_DIR"/Account2", DATA_DIR"Account",
                        (char (*)[AUTHORITY_STRING_LEN])adminAuth, iAdminIdx-1,
                        (char (*)[AUTHORITY_STRING_LEN])userAuth, iUserIdx-1);
	
	free(adminAuth);
	free(userAuth);
}
//end added by wyf on 091209

int cmdpopen(const char *cmd)
{
    char result_buf[1024]={0}, command[1024]={0};
    int rc = 0; // 
    FILE *fp = NULL;

	if (NULL == cmd)
	{
		printf("\r Parameter is invalid.\n");
		return -1;
	}
    /*buf*/
    snprintf(command, sizeof(command), cmd);
    /**/
    fp = popen(command, "r");
    if(NULL == fp)
    {
        printf("\r %s popen fail\n", __func__);
        return 1;
    }
   
    while(fgets(result_buf, sizeof(result_buf), fp) != NULL)
    {
		usleep(100*1000);
    }
  
    /**/
    rc = pclose(fp);
   
    if(-1 == rc)
    {
		perror("command close file fail");
        return 1;
    }

    return 0;
}


#if 0
int main(int args, char *argv[])
{
	while (1) sleep (1);
}
#else

//LE0 Logo 20141231
#define LOGOTYPE_NOLOGO 0
#define LOGOTYPE_WJA	1
#define LOGOTYPE_RELONG 2

static int IPCAM_ModLogoPic()
{
#if 0
	SAVENANDINFO_T 	FacInfo;
	memset(&FacInfo, 0, sizeof(FacInfo));
	int iRet = NandRead(&FacInfo, sizeof(SAVENANDINFO_T));
	if (-1 == iRet)
	{
		printf("Read FacInfo Err!!!!!!\n");
	}else if(0 == iRet){
		if (LOGOTYPE_NOLOGO == FacInfo.LogoType)
		{
			cmdpopen("cp /appex/LogoPic/nologo.png /appex/web/logo.png -f");
			cmdpopen("cp /appex/LogoPic/nologo.png /appex/web/logo1.png -f");
			_printd("LogoType = 0 ,Logo is NoLong");
		}else if(LOGOTYPE_WJA == FacInfo.LogoType)
		{
			cmdpopen("cp /appex/LogoPic/wja.png /appex/web/logo.png -f");
			cmdpopen("cp /appex/LogoPic/wja.png /appex/web/logo1.png -f");
			_printd("LogoType = 1 ,Logo is WJA");
		}else if(LOGOTYPE_RELONG == FacInfo.LogoType)
		{
			cmdpopen("cp /appex/LogoPic/relong.png /appex/web/logo.png -f");
			cmdpopen("cp /appex/LogoPic/relong.png /appex/web/logo1.png -f");
			_printd("LogoType = 2 ,Logo is ReLong");
		}
	}
#endif	
	return 0;
}

#define VFWARE_VERSION  "V1.00.000"
extern "C" char * BSP_GetVersion(void);
#ifdef RTSPNEW
extern "C" char * RTSPCodeVersion(void);
#endif


void print_VersionInfo(void)
{
	printf("\nversion info:\n");
	printf("\tvfware :%s\n", VFWARE_VERSION);
//	printf("\tBSP    :%s\n", BSP_GetVersion());
#ifdef RTSPNEW
	printf("\tRtsp   :%s\n", RTSPCodeVersion());
#endif
}
void get_log_set(const char * filename)
{
#if 1
	FILE *f;
	f=fopen(filename,"r");
	if(f==NULL)
	{
		warnf("Open log config failed\n");
		g_wja_log_level=SYSTEM_LOG_WARN;
		g_wja_log_flag=1;
		return ;
	}
	fscanf(f,"%d %d",&g_wja_log_level,&g_wja_log_flag);
	fclose(f);
	if(g_wja_log_level<SYSTEM_LOG_TRC||g_wja_log_level>SYSTEM_LOG_FATAL)
	{
		g_wja_log_level=SYSTEM_LOG_WARN;
	}
	if(g_wja_log_flag<0||g_wja_log_flag>1)
	{
		g_wja_log_flag=1;
	}
	debugf("Open log config ok: log level is:%d, log flag :%d\n",g_wja_log_level,g_wja_log_flag);
#endif
}

void SignalHander(int n,siginfo_t  *siginfo,void *myact)
{
	if (0 == CheckRtcSupport())
	{
		SoftClockSave();	/* no hardware RTC, store the time first, it is restored at next boot */
	}
	printf("main.cpp signal number:%d\n",n);/**  **/
	printf("siginfo signo:%d\n",siginfo->si_signo); /** siginfo **/
	printf("siginfo errno:%d\n",siginfo->si_errno); /**  **/
	printf("siginfo code:%d\n",siginfo->si_code);   /** **/

	printf("Destory Watchdog\n");
	WatchdogDestory();
	#ifdef JIUANYS
	{
		char saveCMD[256];
		int ID = -1;
		for (int i = 0; i < 3; i++)//
		{
			ID = SystemGetPID("iot.Daemon");
			if(ID != -1)
			{
				break;
			}
			sleep(1);
		}
		if(ID != -1)
		{
			memset(&saveCMD, 0, sizeof(saveCMD));
			snprintf(saveCMD, sizeof(saveCMD)-1, "kill -9 %d", ID);
			printf("func:%s line:%d saveCMD:%s \n\033[0m",__func__,__LINE__,saveCMD);
			SystemShell(saveCMD);
		}

	}
	#endif

	//,
	remove("persondet.nbg");
	remove("persondet_ebike.nbg");
	//SystemShell("rm -rf /mnt/custom/voice");
	remove("/var/ntsclientcon");
	remove("/var/daemon");
	printf("remove file success \n");
	sync();
	
#ifdef _FUN_SD_RECORD
	g_Record.Stop();//g_InterVideo,
#endif
	
#ifdef __INTERVIDEO_
	g_InterVideo.Stop(0, NULL);
#endif
	g_Config.saveFile();
    g_Cmos.SetExitState(0);
    g_Record.Stop();
	SYSTEM_TIME systime;
	DHTIME dhtime;
	SystemGetCurrentTime(&systime);
	timesys2dh(&dhtime, &systime);
	g_Cmos.SetExitTime(&dhtime);

	g_Log.Append(LOG_REBOOT, 0, &dhtime, sizeof(DHTIME));

#ifdef _FUN_SD_RECORD
	sync();
	// #if !defined(EDMPCLOUD) && !defined(TUTK)
	#if !defined(EDMPCLOUD) && !defined(TUTK) //&& !defined(HIFOCUS)
	if (umount("/mnt/SDdir/") >= 0){
		printf("umount success \n");
	}else{
		SystemShell("umount -lf /mnt/SDdir/");
	}
	#endif
#endif

	CFile m_File;
	if (!m_File.Open("/mnt/mtd/exitNormallyFlag", CFile::modeCreate | CFile::modeReadWrite | CFile::modeNoTruncate))
	{
		printf("exitNormallyFlag faild to write!\n");
	}
	else
	{
		m_File.Close();
		printf("exitNormallyFlag create success!\n");
		sync();
	}

	
	printf("application will exit by signal:%d, pid:%d\n", siginfo->si_signo, getpid());
	
	/* B024: exit() from a signal handler runs static destructors (CAppEventManager map, pool_allocator,
	 * singletons...) while ~60 worker threads are still running => RtspMediaServic/LibRtmpClient/TimerManager
	 * segfault on destroyed objects during OTA ("CRASH sig=11" right after "application will exit").
	 * Everything needed was already done above; flush logs and leave without destructors. */
	fflush(NULL);
	_exit(0);
}

int main(int argc, char * argv[])
{
	#if 0
	#define FIFO_NAME "/var/output_pipe_file"
	int fd = open(FIFO_NAME, O_WRONLY | O_NONBLOCK);
	// printf("fifo fd:%d \n",fd);
    if (fd == -1)
	{
        perror("open fifo file failed"); 
    }
	else
	{
		// printf("fifo in use \n");
		dup2(fd, STDOUT_FILENO);
		dup2(fd, STDERR_FILENO);
		close(fd);
		setvbuf(stdout, NULL, _IOLBF, 0);  
		setvbuf(stderr, NULL, _IOLBF, 0);
		 
	}
	#endif
	
#if 0
	char cmd[256]={0};
	char cmd_result[384]={0};
	if (argc >= 2){
		if (!strncmp(argv[1], "-V", 3)){
			print_VersionInfo();
		}else{
			printf("usage: %s -V\n", argv[0]);
		}
		exit(0);
	}
#endif
	get_log_set(LOG_CFG_FNAME);
	tracef(" main start \n");
#ifndef WIN32
	signal(SIGPIPE, SIG_IGN);
	sigset_t set;
    sigemptyset(&set);
    sigaddset(&set, SIGALRM);
    sigprocmask(SIG_BLOCK, &set, NULL);
#endif

	IPCAM_ModLogoPic();

    trace("main(%d,", argc);
    for(int i = 0; i < argc; i++)
    {
        trace(" %s", argv[i]);
    }
    trace(")\n");

    //added by billhe at 2009-5-30
    //1970-0-0-0
    memset(&g_StartTime, 0, sizeof(SYSTEM_TIME));
  //  SystemGetCurrentTime(&g_StartTime);

    //printf("\r\n\r\nsofia ver:2009-09-03 11:24\r\n\r\n");
  //  printf("\r\nstart vfware on %d-%d-%d %d:%d:%d\r\n",g_StartTime.year,g_StartTime.month,g_StartTime.day,g_StartTime.hour,g_StartTime.minute,g_StartTime.second);

#ifdef WIN32
    InitApiLib();
#elif defined(LINUX)
#if 1
	//kill
	struct sigaction act;
	sigemptyset(&act.sa_mask);   /**  **/
	act.sa_flags = SA_SIGINFO;	  /** SA_SIGINFO  **/
	act.sa_sigaction = SignalHander;
	if(sigaction(SIGTERM, &act, NULL) < 0)
	{
		printf("install signal error\n");
	}
#else
	//signal(SIGPIPE, SignalFunc); //SIGPIPESignalFunc, signal
	//SIGPIPEModified by billhe at 2009-9-17
	struct sigaction action; //
	action.sa_handler = SignalFunc; //
	sigemptyset(&action.sa_mask);
	action.sa_flags = 0; 
	sigaction(SIGPIPE,&action,NULL); //
#endif
#endif
	//flash
	FlashCheckJffs2();
	/*Add by longyuanbin 20191230*/
	InitSystemTime();
	/*Add by longyuanbin*/

#if  defined(EDMPCLOUD) || defined(TUTK) || defined(HIFOCUS)
	g_Challenger.WriteAesKeyToOTP();
#endif	
	
    g_Challenger.Initialize(argc, argv);

	tracef(" main start ");
	debugf(" main start ");
	infof(" main start ");
	warnf(" main start ");
	errorf(" main start ");
	fatalf(" main start ");
	tracepoint();

	SystemGetCurrentTime(&g_StartTime);
    printf("\r\nstart vfware on %d-%d-%d %d:%d:%d\r\n",g_StartTime.year,g_StartTime.month,g_StartTime.day,g_StartTime.hour,g_StartTime.minute,g_StartTime.second);

#if !defined(WIN32) && !defined(IPC_x86)
    SystemBeep(880,100);
    SystemBeep(622,100);
#endif

	///app/start.sh 
	// add by Le0
	//cmdpopen("kill -9 `ps | grep start.sh | grep -v grep | awk '{print $1}'`");
	//gettimeofday(&end,NULL);
	//timer = end.tv_sec-start.tv_sec;
	//_printd("#########main killall start.sh time=%d \n",timer);
	_printd("###########################have log###########################\n");
	LOG_ERRPR("watchdog main begin,all,set mem 4096,repair socket\n");
	CSemaphore sem;
	sem.Pend();

    return 0;
}
#endif


