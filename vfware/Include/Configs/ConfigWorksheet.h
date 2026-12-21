/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: ConfigWorksheet.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __CONFIG_WORKSHEET__
#define __CONFIG_WORKSHEET__

#include "ConfigBase.h"

/*! 
	
	N_SYS_CH
	N_SYS_CH+1~2*N_SYS_CH
	2*N_SYS_CH+1~3*N_SYS_CH
	3*N_SYS_CH+1~4*N_SYS_CH
*/
enum WorksheetName
{
	WSNameREC = 0,
	WSNameALM = 1,
	WSNameMTD = 2,
	WSNameBLD = 3,
	WSNameVLT = 4,
#ifdef FUNCTION_SAVIA_INTELLIGENT  //add langzi 2009-12-17 savia
	WSNameINT = 5,	 //add langzi 2009-12-9 
#endif
	WSNameSnap = 6,
	
#ifdef FUNCTION_INTELLIGENT  
	WSNameRed = 7,	 //
#endif
	WSNameDecAlm = 8,
	WSNameSuva = 9,
	WSNameALMNet = 10,
	WSNameRegion = 11,
	WSNameTripWire = 12,
	WSNameHuman = 13,

	WSNaneNum,
};

typedef struct tagWORKSHEET
{
	int			iName;							/*!<  */	
	TIMESECTION	tsSchedule[N_WEEKS][N_TSECT];	/*!<  */
}CONFIG_WORKSHEET;

/**/
typedef struct tagUI_WORKSHEET_SCHEDULE
{
	TIMESECTION	tsSchedule[N_WEEKS][N_UI_TSECT];	/*!<  */
}UI_WORKSHEET_SCHEDULE;

/**/
typedef struct tagUI_WORKSHEET
{
    int			iName;
	TIMESECTION	tsSchedule[N_WEEKS][N_UI_TSECT];	/*!<  */
}UI_WORKSHEET;

typedef struct tagRECState
{
	VD_BOOL	recstate[N_WEEKS][N_TSECT];	/*!0 1(01)*/
}CONFIG_RECSTATE;

#define SNAP_TIMING_MAX 12
typedef struct tagCONFIG_SNAP_TIMING
{
	VD_BOOL Enable;
	uint TimingList;
	SYSTEM_TIME timing[SNAP_TIMING_MAX];
}CONFIG_SNAP_TIMING;

typedef TConfig<CONFIG_RECSTATE, N_SYS_CH, 4, 0>CConfigRECState;
typedef TConfig<CONFIG_WORKSHEET, N_SYS_CH, 4, WSNameREC> CConfigRECWorksheet;
typedef TConfig<CONFIG_WORKSHEET, N_ALM_IN, 4, WSNameALM> CConfigALMWorksheet; 
typedef TConfig<CONFIG_WORKSHEET, N_SYS_CH, 4, WSNameMTD> CConfigMTDWorksheet;
typedef TConfig<CONFIG_WORKSHEET, N_SYS_CH, 4, WSNameBLD> CConfigBLDWorksheet;
typedef TConfig<CONFIG_WORKSHEET, N_SYS_CH, 4, WSNameVLT> CConfigVLTWorksheet;
typedef TConfig<CONFIG_WORKSHEET, N_SYS_CH, 4, WSNameSnap> CConfigSnapWorksheet;
typedef TConfig<CONFIG_WORKSHEET, N_SYS_CH, 4, WSNameDecAlm> CConfigDecAlmWorksheet;
typedef TConfig<CONFIG_WORKSHEET, N_ALM_IN, 4, WSNameRegion> CConfigRIWorksheet; 
typedef TConfig<CONFIG_WORKSHEET, N_SYS_CH, 4, WSNameTripWire> CConfigTWWorksheet;
typedef TConfig<CONFIG_WORKSHEET, N_SYS_CH, 4, WSNameHuman> CConfigHumanWorksheet;
#ifdef _SUVA
typedef TConfig<CONFIG_WORKSHEET, N_SYS_CH, 4, WSNameSuva> CConfigSuvaWorksheet;
#endif
#ifdef FUNCTION_SAVIA_INTELLIGENT  //add langzi 2009-12-17 savia
typedef TConfig<CONFIG_WORKSHEET, N_SYS_CH, 4, WSNameINT> CConfigINTWorksheet; //add langzi 2009-12-9
#endif
#ifdef FUNCTION_INTELLIGENT 
typedef TConfig<CONFIG_WORKSHEET, N_SYS_CH, 4, WSNameRed> CConfigREDWorksheet; 
#endif
typedef TConfig<CONFIG_WORKSHEET, N_ALM_IN, 4, WSNameALMNet> CConfigNetAlmWorksheet; 

typedef TConfig<CONFIG_SNAP_TIMING, N_SYS_CH, 4> CConfigSnapTiming;

void exchangeTimeSection(CConfigExchange& configExchange, CConfigTable& table, TIMESECTION& timesection);
void exchangeTime(CConfigExchange& configExchange, CConfigTable& table, SYSTEM_TIME& time);

bool SetConfigWSSchedule(CONFIG_WORKSHEET *pConfigWS,UI_WORKSHEET_SCHEDULE *pUISh);
bool GetUIWSSchedule(CONFIG_WORKSHEET *pConfigWS,UI_WORKSHEET_SCHEDULE *pUISh);

#endif
