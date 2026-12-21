/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Bluetooth.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __BLUETOOTH_H__
#define __BLUETOOTH_H__


#include "System/Object.h"

#ifdef BLUETOOTH_CONFIG_WIFI
enum BLUETOOTH_STAT
{
    BLUETOOTH_UNINIT,
    BLUETOOTH_INITED,
    BLUETOOTH_START,
    BLUETOOTH_GETDATA,
    BLUETOOTH_STOP,
};

class CBlueTooth
{
public:
	PATTERN_SINGLETON_DECLARE(CBlueTooth);
	CBlueTooth();
	~CBlueTooth();

    int blueToothInit();
    int startBlueTooth();
    int stopBlueTooth();
    int getBlueToothState();
    int getBlueToothConfigData(char * pData);
    int cleanBlueToothConfigData();
    int wifiConfigState(int state);

private:
    static void* BlueToothProc(void *arg);
    static void client_queue_msg_callback(uint8_t *data, uint16_t length);
    int m_RunStat;
    int m_BlueStat;
    char m_recv[256];
	CMutex	m_Mutex;
    

};

#endif // BLUETOOTH_CONFIG_WIFI
#endif//__BLUETOOTH_H__