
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

#ifdef SHARPI //锐目OTA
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


SYSTEM_CAPS        g_CapsEx;//全局扩展的性能结构
int                    g_ShieldUSBDev;            //是否屏蔽usb设备备份
SYSTEM_TIME         g_StartTime;            //开机时间
extern int                 g_wja_log_level;//全局日志等级
extern int                 g_wja_log_flag;//全局日志保存开关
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
	规避异常断电flash丢失问题:
	异常断电导致的flash丢失问题，目前读写操作都是发生在mnt分区
	主要有三个文件cmos.cfg  Log  Config1 这三个文件操作频繁，也是最容易异常断电导致文件破坏的区域
	**************************************************************************/
	//!原始文件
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
		return 0;
	}

	struct stat state;
	struct tm *ptm = NULL, tresult;
	SYSTEM_TIME SysTime;
	memset(&state,0,sizeof(state));
	memset(&SysTime,0,sizeof(SYSTEM_TIME));
	
	int result = stat("/mnt/mtd/Log/Log",&state);
	if(result == 0)
	{
		ptm = localtime(&state.st_mtime);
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

	return 0;
}
/*Add by longyuanbin*/

int InitLog()
{	
	//开机日志级别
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

//串口打印重定向到TF卡
static int ConsoleRedirect()
{
	//挂载tf卡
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
		BackPart = 1;//如果有两个分区,则使用最后一个分区,有些TF卡第一个是块设备,第二个才是可mount的设备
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
	
	//固定刷新日志,不然要等缓冲满才能刷新出来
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

    //CMOS初始化
//    g_Cmos.Initialize(); //jsk

    OnStartAlive();//challenger一起来就要先喂狗一次，否则机器可能在加载dsp的时候就重启了。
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
	g_WatchDogTime.Start();//wzj-test:针对看门狗可能不生效导致死机，将看门狗提前；
#endif
#endif

#ifdef DEF_CONSOLE_REDIRECT //打开需要同步更新bsp的StorageDevCfg的devinfo[MMC_TYPE]设置为1
	ConsoleRedirect();
#endif

    //setbuf(stdout, NULL);//将标准输出设为0缓冲
    AppConfig * pAppConfig = AppConfig::instance();
	#ifdef _FUN_SD_RECORD
	&g_SdRecord;
	#endif
#if 0
    /* 启动时进行语言校验 */
    int  iLanguage = 1;//SystemGetUILanguage(); 

    int iSupportLan = pAppConfig->getNumber("Global.Language", 0x87);
    int iDefaultLan = pAppConfig->getNumber("Global.LanguageDefault", 0x0);
	printf ("[%s][%d]Start #############################\n", __FILE__, __LINE__);
    /* 设置的语言为不支持的语言，修改成默认的语言 */
    if (!(iSupportLan & (1<<iLanguage)))
    {
        printf("not support the language = %d\r\n",iLanguage);
            
        /* 针对部分产品可能写不成功的问题，多写几次 */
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
	//内存不够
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
    totalsize += increaseSize;//人脸识别图像抓的是主码流，且有缓冲，增大一些buffer。add by hgj@2020.4.13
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
	if((access("/mnt/mtd/web.crt", F_OK) != 0) || (access("/mnt/mtd/web.key", F_OK) != 0) || (access("/mnt/mtd/ca.crt", F_OK) != 0)
	   || (access("/mnt/mtd/WebKeyFlag", F_OK) != 0))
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
		}
	#endif

#endif /*EDMPCLOUD*/
#endif /*WEBSOCKET_SERVER*/
    CPacketManager::config(totalsize, PKT_PAGE_SIZE);
	printf ("################################totalsize = %d\n", totalsize);
	CPacketManager::MemoryDelay(true);
    //!控制packet所使用的内存，是否使用内存延迟策略，对内存较少的产品最好打开，以便于内存合理管理
    //!增加产品的稳定性
#ifdef _DISALBE_PACKET_MEMORY_DELAY
    CPacketManager::MemoryDelay(false);
#endif

    g_strDefaultHostIp  = pAppConfig->getString("Global.DefaultHostIp", DEFAULT_HOST_IP);
    g_strDefaultNetMask = pAppConfig->getString("Global.DefaultNetMask", DEFAULT_SUBMASK);
    g_strDefaultGateway = pAppConfig->getString("Global.DefaultGateway", DEFAULT_GATEWAY);

    g_iFirstUseDefaultIp = (int)pAppConfig->getNumber("Global.UseDefaultIP", 1);

	g_TimerManager.Start();
    g_ThreadManager.RegisterMainThread(ThreadGetID());    // 注册主线程


	ICaptureManager::instance()->start();

// 2021.05.21 先g_DeviceManager.Start();后g_Config.initialize();否则可能出现异常
#if 1 //先启动配置，因为g_DeviceManager里面需要用到参数, modify by hgj@2021.4.29
	g_Config.initialize();        //启动配置	
	//g_DeviceManager.Start();//挪到上面g_Config.initialize中去调用了
	// start set log level
	InitLog();
#else
	g_DeviceManager.Start();

	// start set log level
	InitLog();

	//!将耗时部分挪到后面，让logo先出来
	g_Config.initialize();        //启动配置
#endif

#ifdef DBG_PROXY
	CTelNet* telnet = new CTelNet();
	CZxCCInterface::Instance()->InsertOutList(telnet);
	CTelNet* logtel = new CTelNet();
	DefaultLogger().SetTelnetOut(logtel);
	_LogTrace<<"main init"<<_LogTraceEnd;
	// end set log level
#endif

	/* 目前有时候会修改ID。避免修改ID的时候，权限存在问题，预先按照最大
	通道数进行处理 */
	GetAuthority(N_SYS_CH); //added by wyf on 091208     获得登录用户的权限列表
	g_userManager.start();        // 启动用户管理模块，这里实际上只是用来生成默认配置。
	GetAuthority(ICaptureManager::instance()->GetLogicChnNum()); //added by wyf on 091208     获得登录用户的权限列表
	g_General.Start();            //启动普通功能，主要是读取一些重要配置，设备可能会用到这些配置

#if 0
	//判断是否按了RESET键，如果按了，恢复默认值 ,added by billhe at 2009-8-28
	if (CONFIG_RESUME_YES == SystemGetConfigResume())
	{
	    g_Config.SetDefaultConfig(DEFAULT_CFG_ALL); //全部恢复默认会重启，所以放后面
		g_userManager.setDefaultPwd();
	    Reboot();
	}
#endif

	g_Camera.Start();

	//ICaptureManager::instance();
   	g_Log.Init();
	
    //把用户管理提到前，主要是为了解决开启GUI后登录时无用户信息
    g_userManager.start();        // 启动用户管理模块
	g_localUser.login(INI_DEFAULT_USER_NAME, INI_DEFAULT_USER_PWD, "WEB");	// login as dbg usr

	//有编译
  	g_Encode.Start();            /*!< 启动编码功能 */

	//g_Encode.Start()启动后不管有没有录像,都要启动视频捕获线程,不然底层缓冲满,add by hgj@2022.6.9
	CDevCapture::getManager()->Start();

    //记录启动日志
    SYSTEM_TIME time;
    DHTIME exittime;
    uchar exitstate;

    char version[32];
    //获得版本号
    CVersion::instance()->GetVersion(version, sizeof(version));


    //打印退出状态
    g_Cmos.GetExitTime(&exittime);
    exitstate = g_Cmos.GetExitState();
	if(exitstate==1)
	{
	//!异常关机写日志
		 g_Log.Append(LOG_SHUT, SHUT_ERROR);
	}

    //设置退出状态
    g_Cmos.SetExitState(1);

    g_AudioManager.init();	

    g_DriverManager.Start();            //初始化文件系统;初始化硬盘报警; Add by yuxy 2006-12-18

//    g_Console.Start();            //启动控制台
#ifdef COM_TRANS_PIC
    g_Comm.Start();                //启动显示功能
#endif

	g_AutoMaintain.Start();     //启动自动维护功能
	g_Daylight.Start();            //启动夏令时校正功能


#ifndef SYS_NO_RECORD
	#ifdef _FUN_SD_RECORD
	g_Record.Start();//SD卡录像是fat32,启动录像不会格式掉TF卡
	#else
	if (access("/var/SDConfigFlag", 0) == 0)
	{
		trace("detect /var/SDConfigFlag \n");
		g_Record.Start();
	}
	else
	{
    	g_Record.Start();            //启动录像功能, 必须在报警模块之前，因为报警会调用录像
	}
	#endif
#endif

#ifdef ENC_SUPPORT_SNAPSHOT //此处有编译
    g_Snap.start();
#endif
#ifdef ENC_SUPPORT_CUSTOMTOMSNAP
	g_CustomSnap.Start();
#endif

    g_Alarm.Start();            //启动报警功能

	//IPC也有硬盘报警功能 ilena zhou 2010-06-18
    g_DriverManager.StartHddAlm();        //在报警模块之后启动，初始化硬盘报警;

    g_NetApp.Start();      //网络功能要在所有网络服务前启动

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

    //检查硬盘状态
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

#ifdef SHARPI //锐目OTA
	g_SharpIOTAThread.Start();
#endif


#ifdef TIANYING //天影sd录像检测
	g_tianyvideoThread.Start();
#endif

#ifdef RTMP_CLIENT		
	g_CRtmpClientThread.Start();
#endif

#ifdef AUTOFOUCS_ENABLE
	motor_init_AF();
#endif

#ifdef HSDP2P_CLOUD_OTA
	pthread_t td_upgrade;
	pthread_create(&td_upgrade,NULL,Deal_upgrade_check,NULL);
	pthread_detach(td_upgrade);
#endif

//设备完全启动后，设置一遍
#ifdef FUNC_MUTILINE_TITLE
    for (int i = 0; i < g_nCapture; i++)
    {
        g_Encode.SetTimeChannelTitle(OSD_OVERLAY_TITLE, i);
        g_Encode.SetTimeChannelTitle(OSD_OVERLAY_TIME, i);
        g_Encode.SetTimeChannelTitle(OSD_OVERLAY_MULTINFO, i);
		g_Encode.SetTimeChannelTitle(OSD_OVERLAY_CUSTOM, i);
    }
#endif
    //打印退出状态
    infof("Challenger[%s] Shut Down at Local Time %d/%d/%d %02d:%02d:%02d with state[%d]\n",version,
        exittime.year + 2000, exittime.month, exittime.day, exittime.hour, exittime.minute, exittime.second, exitstate);
	//打印启动信息
    SystemGetCurrentTime(&time);
    infof("Challenger[%s] Launched at Local Time %d/%d/%d %02d:%02d:%02d!\n",version,
        time.year, time.month, time.day, time.hour, time.minute, time.second);

    //停止保活定时器
    m_TimerAlive.Stop();
    g_Challenger.g_UpgradeOK = FALSE;
	
    trace("%s", g_ThreadManager.DumpThreads().c_str());
    
    m_BInitializeState = VD_TRUE;

}


void CChallenger::WriteAesKeyToOTP()
{
    /// XXX holy 2026-03-18
	// 兼容旧接口：实现下沉到 SecureBootManager，并避免每次启动重复写 OTP
    const char *kOtpMarkFile = "/mnt/mtd/CheckOTP";
    const int kOtpSlotId = 3;
    SecureBootManager sbm;
    if (!sbm.openDevice()) {
        printf("[OTP] open device failed, skip otp init\n");
        return;
    }

    OTP_KEY_S otp_key;
    memset(&otp_key, 0, sizeof(otp_key));
    if (!sbm.readOtpKey(kOtpSlotId, &otp_key)) {
        printf("[OTP] read key(id=%d) failed, skip otp write\n", kOtpSlotId);
        return;
    }

    printf("Read OTP key(before write) id=%d value:", otp_key.id);
    bool all_zero = true;
    for (int j = 0; j < 16; ++j) {
        if (((unsigned char)otp_key.key[j]) != 0x00) {
            all_zero = false;
        }
    }
    for (int j = 0; j < 16; ++j) {
        printf("%02x ", (unsigned char)otp_key.key[j]);
    }
    printf("\n");

    // 标记已存在且 key 非 0，直接跳过写入
    if (!all_zero && access(kOtpMarkFile, F_OK) == 0) {
        printf("[OTP] mark exists and key is not zero, skip writing\n");
        return;
    }

    // key 已非 0，即使缺少标记也不再重复写；补一个标记文件
    if (!all_zero) {
        FILE *mark = fopen(kOtpMarkFile, "w");
        if (mark != NULL) {
            fclose(mark);
            printf("[OTP] key already programmed, created mark file\n");
        } else {
            printf("[OTP] key already programmed, create mark file failed\n");
        }
        return;
    }

    if (!sbm.writeRandomOtpKey(kOtpSlotId)) {
        printf("[OTP] write random key failed, keep running without mark\n");
        return;
    }

    memset(&otp_key, 0, sizeof(otp_key));
    if (sbm.readOtpKey(kOtpSlotId, &otp_key)) {
        printf("Read OTP key(after write) id=%d value:", otp_key.id);
        for (int j = 0; j < 16; ++j) {
            printf("%02x ", (unsigned char)otp_key.key[j]);
        }
        printf("\n");
    }

    FILE *mark = fopen(kOtpMarkFile, "w");
    if (mark != NULL) {
        fclose(mark);
        printf("[OTP] write success, created mark file\n");
    } else {
        printf("[OTP] write success, create mark file failed\n");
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

//关机的时候需要停止保活命令，否则机器会不断重启。针对老的前面板程序，新的前面板程序已经解决了这个问题。
void CChallenger::OnStopAlive()
{

}

void CChallenger::Cleanup()
{
	//如果升级成功，则重启时不保存配置
	if (FALSE == g_UpgradeOK)
	{
		g_Config.saveFile();//否则在采用延时保存配置的情况下会丢配置 modified wangqin 20070726
	}
    g_Cmos.SetExitState(0);
    g_Record.Stop();
    g_Comm.ResetComm();

#ifdef _FUN_SD_RECORD
	sync();
	// #ifndef EDMPCLOUD // edmp使用SD卡进行ota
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
    //延时重启
    if (iSec > 0)
    {
        m_timerReboot.Start(this, (VD_TIMERPROC)&CChallenger::onTimerReboot, iSec*1000, 0, 0, 0);
        return;
    }
        
    trace("vfware is rebooting...\n");
#ifdef _FUN_SD_RECORD
	g_Record.Stop();//g_InterVideo平台可能会阻塞,先停止录像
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
	//自动维护前进行修复TF卡,因为这个动作耗内存,会导致内存异常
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

    //将公共的管理员和用户权限分别拷贝到总的管理员和用户权限数组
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
    int rc = 0; // 用于接收命令返回值
    FILE *fp = NULL;

	if (NULL == cmd)
	{
		printf("\r Parameter is invalid.\n");
		return -1;
	}
    /*将要执行的命令写入buf*/
    snprintf(command, sizeof(command), cmd);
    /*执行预先设定的命令，并读出该命令的标准输出*/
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
  
    /*等待命令执行完毕并关闭管道及文件指针*/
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

//LE0 根据厂商信息修改Logo图片 20141231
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
	printf("main.cpp signal number:%d\n",n);/** 打印出信号值 **/
	printf("siginfo signo:%d\n",siginfo->si_signo); /** siginfo结构里保存的信号值 **/
	printf("siginfo errno:%d\n",siginfo->si_errno); /** 打印出错误代码 **/
	printf("siginfo code:%d\n",siginfo->si_code);   /**　打印出出错原因 **/

	printf("Destory Watchdog\n");
	WatchdogDestory();
	#ifdef JIUANYS
	{
		char saveCMD[256];
		int ID = -1;
		for (int i = 0; i < 3; i++)//尝试三次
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

	//升级删除一些文件,防止升级空间不够
	remove("persondet.nbg");
	remove("persondet_ebike.nbg");
	//SystemShell("rm -rf /mnt/custom/voice");
	remove("/var/ntsclientcon");
	remove("/var/daemon");
	printf("remove file success \n");
	sync();
	
#ifdef _FUN_SD_RECORD
	g_Record.Stop();//g_InterVideo平台可能会阻塞,先停止录像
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
	
	exit(0);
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

    //设置系统启动时间，added by billhe at 2009-5-30
    //获取时间放后面一点，防止获取到的时间是1970-0-0-0
    memset(&g_StartTime, 0, sizeof(SYSTEM_TIME));
  //  SystemGetCurrentTime(&g_StartTime);

    //printf("\r\n\r\nsofia ver:2009-09-03 11:24\r\n\r\n");
  //  printf("\r\nstart vfware on %d-%d-%d %d:%d:%d\r\n",g_StartTime.year,g_StartTime.month,g_StartTime.day,g_StartTime.hour,g_StartTime.minute,g_StartTime.second);

#ifdef WIN32
    InitApiLib();
#elif defined(LINUX)
#if 1
	//捕获守护进程升级发出的kill信号
	struct sigaction act;
	sigemptyset(&act.sa_mask);   /** 清空阻塞信号 **/
	act.sa_flags = SA_SIGINFO;	  /** 设置SA_SIGINFO 表示传递附加信息到触发函数 **/
	act.sa_sigaction = SignalHander;
	if(sigaction(SIGTERM, &act, NULL) < 0)
	{
		printf("install signal error\n");
	}
#else
	//signal(SIGPIPE, SignalFunc); //原来是接到SIGPIPE消息后，调用函数SignalFunc, 但signal捕获一次后就不再捕获了，所以不能用
	//直接忽略SIGPIPE消息，Modified by billhe at 2009-9-17
	struct sigaction action; //信号处理结构体
	action.sa_handler = SignalFunc; //产生信号时的处理函数
	sigemptyset(&action.sa_mask);
	action.sa_flags = 0; 
	sigaction(SIGPIPE,&action,NULL); //信号类型
#endif
#endif
	//增加flash自检功能，降低设备启动异常的概率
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

	//为了防止程序在初始化模块中途意外崩溃，在/app/start.sh 中有定时重启
	//如果程序正常执行则停止脚本，系统不重启 add by Le0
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


