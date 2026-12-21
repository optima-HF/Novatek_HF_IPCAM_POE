/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: DevSearch.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef _DEVSEARCH_CPP
#define _DEVSEARCH_CPP

#include "System/BaseTypedef.h"
#include "System/Object.h"
#include "sys/types.h"
#include "System/DVRDEF.H"
#include "DevSearchGlobal.h"
typedef enum{
	TESTSOCKET_READ		= 0,	
	TESTSOCKET_WRITE	= 1
}TESTCTRL;


#define FACINFONANDDEVPATH		"/mnt/mtd/FacInfo"

#define IPCAM_HOME_DIR					"/app"
#define APP_PTHNAME						IPCAM_HOME_DIR
#define WEB_BACKUPPTHNAME				IPCAM_HOME_DIR"/backup"
#define PTZ_PTHNAME						IPCAM_HOME_DIR"/ptz"
#define WEB_UPDATE_TMPDIR				"/appex/upgrade/webupdate"
#define WEB_UPDATE_BACKUPDIR			"/appex/upgrade/backup"
#define WEB_UPDATE_FILENAME				"_tmpupdate.tar.gz"


#define COMMAND_UPDATE_DEL		 		"rm -rf "
#define COMMAND_UPDATE_DEL_TMPFILE 		"rm -rf " WEB_UPDATE_TMPDIR "/" WEB_UPDATE_FILENAME

#define CLEANUP_DEL_REBOOT				0X01
#define CLEANUP_DEL 					0X02
#define RECV_IPNCPATH					"/app/ipnc"
#define IPNCPATH						"/appex/"

#define APP_DEVNAODE 					"/dev/mtd4"
#define APP_DEVBLOCK 					"/dev/mtd4block"

typedef struct {
	UINT        devNo;                      //
	CHAR       devModel[20];                //
	CHAR       devSerialNumb[64];           //
	CHAR       devRegcode[26];              //
	CHAR        devName[24];                //
	CHAR		szFactoryName[32];			//
	CHAR		NetMacAddr[24];				//MAC addr

	UCHAR 		LogoType;					//logo 
	ULONG 		FactoryTime;				//
	INT			WifiOFF;
	INT			SDOFF;
	INT			AudioInOFF;
	INT			AudioOutOFF;
	INT			IOOFF;						//IO
	INT			ThreeMachineSupport;	//
	CHAR 		PTPUUID[32];           	    //  		// //tutk UID
	CHAR		sensor[32];                 //
	INT			nChannel;					// NVR
	CHAR 		PTPCMEI[32];           	    //device CMEI
	CHAR        PTPDevKey[76];                //yd  72
	CHAR		ChipID[32];					//ID
	CHAR		Triplet[128];				//JDMP  				//tutk Account
	CHAR		EncryptionData[800];		//,681
	CHAR   		ProductId[32]; 			//edmpid
	CHAR		DeviceSecret[48];		//edmp				//tutk Authkey
	CHAR 		QrCode[128];			//edmp
	CHAR		NgwDomain[128]; 		//edmp ngw
	CHAR   		DeviceCode[16]; 		//edmp 
	CHAR 		PTPIMEI[32];           	//device IMEI (hifocus4g)
}SAVENANDINFO_T;


typedef struct 
{
	UINT                client_sock;				        //acceptsocket
	CHAR                client_ip[16];			            //IP
	UINT                client_port;				        //client_port
	INT               	DTChannelID;
	CHAR                enable;
	CHAR                videoType;                          //IPCNDVR
	BOOL                IsPS;                               //PS PS
	pthread_mutex_t     DTMutex;
	CHAR 				client_name[16];
} CLINETNETINFO,*LPCLIENTNETINFO;

class CDevTools: public CObject
{

	public:
		PATTERN_SINGLETON_DECLARE(CDevTools);
		CDevTools();
		~CDevTools();
		int Start();
		int Stop();
	private:
		int DevUpdateService();
		int DevGetSearchInfo();
		int DevGetNetInfo();
		int DevSetNetInfo();
		int DevGetFacInfo();
		int DevSetFacInfo();
		
	private:
		unsigned short m_selfcode;
		
};

#define g_DevTools (*CDevTools::instance())
#endif


