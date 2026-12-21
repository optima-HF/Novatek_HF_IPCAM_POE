/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Daylight.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __DAYLIGHTN_H__
#define __DAYLIGHTN_H__

#include "APIs/System.h"
#include "System/CMOS.h"
#include "MultiTask/Timer.h"
#include "Configs/ConfigLocation.h"
class CDaylight : CObject
{
public:
    PATTERN_SINGLETON_DECLARE(CDaylight);
    CDaylight();
    ~CDaylight();
    void Start();

private:
    void onConfigLocation(CConfigLocation* pConfig, int& ret);
    void onConfigLocationChange(CConfigLocation* pConfig, int& ret);
    
    void OnTimer(uint par);
    int PrepareTime(int year);
    void prepareDSTtime(SYSTEM_TIME* pDesTime, DST_POINT* pDST, int year);

protected:
private:
    SYSTEM_TIME m_LastTime;        //
    SYSTEM_TIME m_DecreasingTime;    //
    SYSTEM_TIME m_IncreasingTime;    //
    SYSTEM_TIME m_DecreasedTime;    //
    SYSTEM_TIME m_IncreasedTime;    //
    CTimer m_Timer;                //
    int    m_iType;                //
    VD_BOOL m_bTuned;                //
    VD_BOOL m_bNorth;                //
    CConfigLocation    m_CcfgLocation;
};

#define g_Daylight (*CDaylight::instance())

#endif
