/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: RtsBle.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef _RTS_BLE_H
#define _RTS_BLE_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "System/Object.h"

#ifdef RTSBLE_CONFIG_WIFI

#if defined(TUTK)
#include "nimbleCtr.h"
#endif

enum BLUETOOTH_STAT
{
    BLUETOOTH_UNINIT,
    BLUETOOTH_INITED,
    BLUETOOTH_START,
    BLUETOOTH_STOP,
};


class CRtsBle
{
public:
	PATTERN_SINGLETON_DECLARE(CRtsBle);
	CRtsBle();
	~CRtsBle();

    void setRtsBleEnable(int enable);
    int initRtsBle();

private:
    static int ble_scanCb(struct ble_Ctl_param* param);
    static void* BlueToothProc(void *arg);
    int startRtsBle();
    int stopRtsBle();
	
	#if defined(TUTK)
	static int nimble_access_cb(nimble_access_t* param);
	#endif
	
    int m_BlueStat;
    int m_BlueEnable;
	CMutex	m_Mutex; 
};

#define g_RtsBle (*CRtsBle::instance())

#endif

#endif //_RTS_BLE_H
