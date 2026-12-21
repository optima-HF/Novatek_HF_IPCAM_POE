/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Main.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __APPS_MAIN_H__
#define __APPS_MAIN_H__

#include "System/Object.h"
#include "config-x.h"
#include "MultiTask/Timer.h"
extern "C"
{
#include "APIs/sysConfig.h"
#include "safeclib/safec.h"
}
#define COMMON_AUTHORITYNUMS 25

/*
 * / /mnt/mtd/devmodeHTTP /CGI/NetService/factory
 *  IVN JSON  SETFACTORY/GETFACTORYTLS 
 *  -DENABLE_FACTORY_DEVMODE_REMOTE_SWITCH=1  1
 */
#ifndef ENABLE_FACTORY_DEVMODE_REMOTE_SWITCH
#define ENABLE_FACTORY_DEVMODE_REMOTE_SWITCH 0
#endif

class CChallenger : public CObject
{
public:
    PATTERN_SINGLETON_DECLARE(CChallenger);

    CChallenger();
    ~CChallenger();

	void GetProductInfo(int &productCode, int &customCode);
    void Initialize(int argc, char * argv[]);
    void Cleanup();
    void Restart();
    void Exit();
    void Shutdown();
    void Reboot(int iSec =0,int Flag=0);  //
    void RebootForUsbConfig();

    void OnKeepAlive(uint wParam);
    void OnStopAlive();
    void OnStartAlive();

    void onNetStatus(uint wParam);
    VD_BOOL GetInitializeState(void);
    void onTimerReboot(uint arg);

    VD_BOOL g_UpgradeOK;

    void GetAuthority(int logic_num);//added by wyf on 091209

    void WriteAesKeyToOTP(); // AESotp
    int GetDevMode();   // 
    int SetDevMode(int mode); // 

private:
	CTimer m_cTimer;    //
    CTimer          m_TimerAlive;     
    CTimer          m_timerNetStatus;
    VD_BOOL       m_BInitializeState;
    CTimer          m_timerReboot;
    CMutex          m_Mutex;

	int m_productCode;
	int m_customCode;
    int m_DeviceMode; 
};

extern "C" int cmdpopen(const char *cmd);

#define g_Challenger (*CChallenger::instance())

#endif //__CHALLENGER_H__
