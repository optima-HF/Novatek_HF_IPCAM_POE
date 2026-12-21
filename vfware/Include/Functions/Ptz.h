/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Ptz.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __PTZ_H__
#define __PTZ_H__

#include "System/File.h"
#include "Devices/DevPtz.h"
#include "MultiTask/Timer.h"
#include "System/Log.h"
#include "AuxLibs/Lua/ScriptEngine.h"
#include "Configs/ConfigPTZ.h"
#include "Configs/ConfigEvents.h"
#include "System/AppEvent.h"
#include "APIs/PtzCmd.h"

struct PTZ_HDR {			//
	ushort cmd_len  : 5;		//.==+1
	ushort bit_rate : 3;		//1200,2400,4800,9600,19200,38400,...
	ushort send_num : 3;		//
	ushort parity   : 2;		// (0:  1:  2:)
	//	WORD ab_spec  : 1;		
	ushort reverse  : 3;		////AB ,parity  0 000B: 
	//001B:A/D1 010B:A/D1
}
#ifdef LINUX
__attribute__ ((packed)) 
#endif
; 

enum MJ_Ptz_Param
{
	AUTO_REVERSE =1, //
	TELEPHOOT_SPEED,	//
	PRESCAN_FREEZE,//
	NORTH_SET,//
	FAN_START_TEMPERATURE,//
	LOW_POWER,//
	RESET_CTRL_PANEL,//
	
	DIGITAL_ZOOM = 21,//
	CARMERA_OSD,         //OSD
	CARMERA_MENU,        //
	ILLUMINATION, // 
	BACKLIGHT , //
	AUTO_SHUTTER,//
	
	SHUTTER_ADJUST = 29,//
	WHITE_BAANCE, // 
	WHITE_BAANCE_R,//
	WHITE_BAANCE_B,
	EXPOSURE_COMP, // 
	EXPOSURE_COMP_VALUE,
	
	AUTO_FOCUS = 36,
	EXPOSURE, // 
	APERTURE_ADJUST, // 
	SHARP_ADJUST, //
	WIDE_DYNAMIC, //
	DIGIT_NOISE_REDUCTION, // 
	
	WIPER_CTRL=61 , // 
	INFRARED_CTRL  //
};	

enum MJ_WHITE_BALANCE
{
	 MJ_WHITE_BALANCE_MANUA, //white balance
	 MJ_WHITE_BALANCE_AUTO,  //white balance
	 MJ_WHITE_BALANCE_INDOOR, //
	 MJ_WHITE_BALANCE_OUTDOOR, //
	 MJ_WHITE_BALANCE_ATW,//
	 MJ_WHITE_BALANCE_ONEPUSH,//
	 MJ_WHITE_BALANCE_NR,
};
enum MJ_EXPOSURE_MODE
{
	MJ_EXPOSURE_AUTO = 0,  //
	MJ_EXPOSURE_MANUAL = 1, //
	MJ_EXPOSURE_SHUTTER = 2, //
	MJ_EXPOSURE_APERTURE,   //
};


typedef struct {
	uint HighMask;					/*!<  */
	uint LowMask;					/*!<  */
	char Name[NAME_MAX_LEN];		/*!<  */
	ushort CamAddrMin;				/*!<  */
	ushort CamAddrMax;				/*!<  */
	ushort MonAddrMin;				/*!<  */
	ushort MonAddrMax;				/*!<  */
	uchar PresetMin;					/*!<  */
	uchar PresetMax;					/*!<  */
	uchar TourMin;					/*!<  */
	uchar TourMax;					/*!<  */
	uchar PatternMin;				/*!<  */
	uchar PatternMax;				/*!<  */
	uchar TileSpeedMin;				/*!<  */
	uchar TileSpeedMax;				/*!<  */
	uchar PanSpeedMin;				/*!<  */
	uchar PanSpeedMax;				/*!<  */
	uchar AuxMin;					/*!<  */
	uchar AuxMax;					/*!<  */
	int	Internal;					/*!<  */
	char Type;						/*!<  */
	char AlarmLen;					/*!<  */ 
	char Reserved[2];
		/*!<
	LowAuxMask32
	*/
	uint LowAuxMask;			
}PTZ_OPT_ATTR;

typedef struct 
{
	int cmd;						/*!<  */
	int value;						/*!<  */
	appEventCode code;				/*!<  */
	int index;						/*!<  */
	int leftTime;						/*!s */
}PTZ_LINK_STRUCT;

class CPtz : public CObject
{
public:
	PATTERN_SINGLETON_DECLARE(CPtz);
	CPtz();
	virtual ~CPtz();

	//! 
	void ReadConfig();

	//! 
	VD_BOOL LoadLuaScript();

	//! 
	void Init();

	//! 
	void StartSemiduplex();

	//! 
	int GetIndex(const char * name);

	//! 
	int GetProtocolCount();

	//! 
	void GetProtocolAttr(PTZ_OPT_ATTR *pAttr, int index);	

	//! 
	VD_BOOL Start(int iChannel, PTZ_OPT_STRUCT *pPTZStruct);

	//! 
	VD_BOOL Stop(int iChannel, PTZ_OPT_STRUCT *pPTZStruct);

	//485,485
	void WritePtz(uchar * pData, uint  length,int iChannel);

    //485
    void WritePtzRawData(uchar * pData, uint length,int iChannel);

	//!
	void Send(int iChannel, int len, int Group ,uchar *buffer, uchar *lenBuffer);

#ifdef FUNTION_PRESET_TITLE
	bool PTZ_SetPresetName(int iChannel,char *pPresetName,int enable,int x,int y);
#endif
	//!;
	bool PTZ_AddPreset(int iChannel,NET_PRESET_INFOR *pszPresetInfo);

	//!ID0,
	NET_PRESET_INFOR* PTZ_GetPreset(int iChannel,int iPresetIndex = -1);
    
	//!iPresetId
	bool PTZ_DeletePreset(int iChannel,int iPresetId = -1);

	//!
	bool PTZ_ModifyPreset(int iChannel,NET_PRESET_INFOR *pszPresetInfo,bool bSetPreset=false);

	//!
	NET_PRESET_INFOR &PTZ_QueryPreset(int iChannel,int iPresetId);

	//,
	int PTZ_OnPtzTour(PTZ_OPT_STRUCT szPtzOpt,int iChannel);
	
	//
	int PTZ_GetTourNumber(int iChannel);

	//
	int PTZ_GetTourPresetNumbers(int iChannel,int iTourNumber);

	//
	NET_TOUR_INFOR *PTZ_GetTourInfo(int iChannel, int iTourNumber = -1); 
	
	//0-1,
	int PTZ_SetTourDwellTime(int iChannel, int iTourNumber, int iDwellTime);

	//
	int PTZ_GetTourDwellTime(int iChannel, int iTourNumber);

	//
	void PTZ_TourExecute(uint uiArg);

    //!
    bool PTZ_SavePresetInfoFile(int iChannel = -1);

    //!
    bool PTZ_SaveTourInfoFile(int iChannel = -1);

    //!
    bool PTZ_LoadPresetInfoFile(void);

    //!
    bool PTZ_LoadTourInfoFile(void);
	bool PTZ_DefaultPreset(DefaultPreset *prest,int iChn,int flag);

private:
	//! 
	VD_BOOL PtzValid(CONFIG_PTZ *pConfig);

	//! 
	void AppPtzConfig(CONFIG_PTZ *pConfig, int iChannel);

	void onAppEvent(appEventCode code, int index, appEventAction action, EVENT_HANDLER *param, const CConfigTable* data);

	//! LUA
	void GetProtocolAttr();

	//! 
	//void CheckName();
	
	//! 
	VD_BOOL SetProtocol(int iChannel, uchar type = PTZ_WITH_VIDEO);

	//! LUA
	int Operate(uchar opttype, PTZ_OPT_STRUCT *pPTZStruct, uchar *buffer,uchar *lenBuffer);
	
	//! 
	void SendSemiduplexCMD(void *pData, int length);

	//! 
	void OnClearTitle(uint arg);

	//! pData
	int ParseDHCC440Data(uchar *pData, int length, int iChannel);

	//! 
	void DHCC440Proc(uchar *pData, int length, int iChannel);

	//! pDataLTM8230C
	int ParseLTM8230CData(uchar *pData, int length, int iChannel);
	
	//! LTM8230C
	void LTM8230CProc(uchar *pData, int length, int iChannel);

	//! pData
	int ParseBanknoteData(uchar *pData, int length, int iChannel);

	//! 
	void BanknoteProc(uchar *pData, int length, int iChannel);

	//! 
	void SendAlarmOut(uint arg);

#ifdef FUNTION_PRESET_TITLE
	void onConfigPresetSet(CConfigPreset* pConfig, int & ret);
#endif
	//!
	void onConfigPTZSet(CConfigPTZ	*pConfig, int &ret);

	//!
	void onConfigPTZAlarmSet(CConfigPTZAlarm *pConfig, int &ret);

	void stopLinkPtz(int iChannel);

	void ptzLinkOperate(uint arg);
	
	void Write(uchar *buffer, int length, int iChannel);


#ifdef VN_IPC
	void SetDomeAddr(char Addr);
#endif
	
private:
	CFile			  m_FilePtz;				/*!<  */
	CFile			  m_FilePtzAlarm;

#ifdef FUNTION_PRESET_TITLE
	CConfigPreset       m_CConfigPreset;
#endif
	CConfigPTZ			m_CConfigPtz;			/*!<*/
	CConfigPTZAlarm		 m_CConfigPtzAlarm;		/*!<*/
	
	CONFIG_PTZ			m_ConfigPtz[N_SYS_CH];		/*!<*/

	CONFIG_PTZ		m_ConfigPtzAlarm[N_SYS_CH];	/*!<*/


	CMutex			m_Mutex;				/*!<  */

	CDevPtz			*m_pDevPtz;				/*!<  */

	LuaWrap         *m_luaEngine;			/*!< Lua Engine */
	int				m_ptzCtrlRef;			/* LUAGlobal.PtzCtrl */

	PTZ_HDR			m_HDR;					/*!<  */

	PTZ_OPT_ATTR	*m_pPtz_Opt_Attr;		/*!<  */
	int				m_ProtocolCount;		/*!<  */

	CTimer			MJPtzTimer;                     /**/

	CTimer			m_Timers;				/*!<  */

	CTimer			m_PtzLinkTimer;			/*!<,
												,,,
												*/
	CMutex			m_MutexLink;			/*!<  */	

	PTZ_LINK_STRUCT	m_ptzLinkCmd[ALARM_PTZLINK_NUMS][N_SYS_CH];//added by wyf on 20100919

	/**/
	NET_PRESET_INFOR m_szPresetInfor[N_SYS_CH][PTZ_PRESETNUM]; //
	int m_iPresetNum[N_SYS_CH]; //
#ifdef FUN_ALARMIN_LINKER_PTZ
	int     m_iTourPause[N_SYS_CH];  //
	int     m_iPrePreset[N_SYS_CH];
#endif	
	/**/
	int     m_iTourGroup; //
	int 	m_iTourGroupArray[N_SYS_CH];////added by wyf on 20100511
	int     m_iTourPosition[N_SYS_CH]; //
	int     m_iTourNum[N_SYS_CH]; //
#ifdef FUNTION_PRESET_TITLE
	int    m_iExit[N_SYS_CH];
	CONFIG_PRESET m_ConfigPreset[N_SYS_CH];
#endif
	CTimer  *m_pTimerTour[N_SYS_CH]; //
	NET_TOUR_INFOR m_szTourInfor[N_SYS_CH][PTZ_CHANNELS]; //
	DefaultPreset m_szDefaultPreset[N_SYS_CH];//
};
int getStandardType(int hor = PTZ_OPT_NONE, int ver = PTZ_OPT_NONE, int zoom = PTZ_OPT_NONE, int focus = PTZ_OPT_NONE, int iris = PTZ_OPT_NONE);
#define g_Ptz (*CPtz::instance())

#endif// __PTZ_H__
