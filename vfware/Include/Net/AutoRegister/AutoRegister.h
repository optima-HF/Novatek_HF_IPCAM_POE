/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: AutoRegister.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef _AUTOREGISTER_H__
#define _AUTOREGISTER_H__

#ifdef NET_AUTO_REGISTER
#include "Net/NetCore.h"
#include "Configs/ConfigBase.h"
#include "MultiTask/Timer.h"
#include "Configs/ConfigNet.h"

//
typedef struct tagNetCONFIG_REG_SERVER
{
	int      iEnable;   //

	int      iConnectType; //0
	//1 

	char	strServerIp[16]; //ip
	int     iServerPort;   //

	char     strUsr[64];    //
	char     strPwd[64];   //

	char     strPuId[32];   //32

/*

32
Xx          yy          zz                    a      				b
2		2       2					1     			1
               01		
cccccccc cccccccc ccccccccc
24 

 01 DVR 02 IPC 03NVS  04 05DVR
*/
}NET_CONFIG_REG_SERVER;


//
typedef struct tagNetCONFIG_AUTOREG_EX{
int      iEnable;   //
int      iConnectType; //0
//1 
char strServerIp[128]; //ip128128
int     iServerPort;   //
char     strUsr[64];    //
char     strPwd[64];   //
char     strPuId[32];   //32
/*

32
Xx          yy          zz                    a       b
2 2       2 1      1
               01 
cccccccc cccccccc ccccccccc
24 
 01 DVR 02 IPC 03NVS  04 05DVR
*/
char strRes[128];//
}NET_CONFIG_AUTOREG_EX;
//!
typedef struct __Net_sysattr_t
{
	unsigned char iVideoInCaps;     // 
	unsigned char iVideoOutCaps;     //
	unsigned char iAudioInCaps;     // 
	unsigned char iAudioOutCaps;     // 

	unsigned char iAlarmInCaps;     // 
	unsigned char iAlarmOutCaps;    // 
	unsigned char iDiskNum;          //  sdkbyDiskNum
	unsigned char iAetherNetPortNum;// sdkiIsMutiEthIf

	unsigned char iUsbPortNum;          // USB
	unsigned char iDecodeChanNum;     // ()
	unsigned char iComPortNum;      // 
	unsigned char iParallelPortNum;   // 

	unsigned char iSpeechInCaps;     // 
	unsigned char iSpeechOutCaps;     // 
	unsigned char bRes[2];   // 
}NET_SYSATTR_T;


int NetCoreRegisterConn( struct NetCoreContext *ctx );

class CAutoReg : public CObject
{
public:
	PATTERN_SINGLETON_DECLARE(CAutoReg);
	void Start();
	void Stop();
	int CreateSocket(char *strIp,char *strPort,struct usa	*sa);
	int TestForWrite(int sockfd,struct timeval tv);
	int RegConn(struct NetCoreContext *ctx,int sockfd,struct usa *sa);
	int	 RegNetFuns(struct NetCoreContext *ctx );
	//void RegSucess(const struct tagMsgHdr *);
	void RegTestAutoSerial(struct conn *c);

    void TryConnect(uint wParam);

    int OnConsoleAutoReg(int argc, char **argv);
    void OnHelp(const char* opr, const char* value1, const char* value2);
public:
    CAutoReg();
    CTimer m_AutoReg;
    int m_sock;
    CMutex m_Mutex;
    struct usa sa;

};

//int GetRegisterInfo(char * strIp, char * strPort,char *deviceID);
int GetRegisterInfo(ServerInfo *serverinfo , char *deviceID);

#define g_AutoReg (*CAutoReg::instance())
#endif	//!NET_AUTO_REGISTER

#endif


