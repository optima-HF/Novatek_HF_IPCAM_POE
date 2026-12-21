/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Alarm.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __ALARM_H__
#define __ALARM_H__

#include "MultiTask/Thread.h"
#include "System/File.h"
#include "System/Signals.h"
#include "MultiTask/Timer.h"
#include "config-x.h"
#include "Configs/ConfigEvents.h"
#include "System/AppEvent.h"
#include "Linkage.h"

#include "Configs/ConfigCamera.h"

class CDevAlarm;
class CDevTripWireDetect;
class CDevRegionDetect;
class CDevMotionDetect;
class CDevLossDetect;
class CDevBlindDetect;

#ifdef _SUVA
class CDevSuvaAnalyse;
#endif

#ifdef FUNCTION_SAVIA_INTELLIGENT  //add langzi 2009-12-17 savia
class CDevIntelligentDetect;
#endif
#ifdef FUNCTION_INTELLIGENT  //add langzi 2009-12-17 savia
class CDevAnalyse;
#endif
class CDevHumanoidDetect;
class CDevVehicleDetect;
class CDevCryDetect;
class CDevEbikeDetect;
class CDevFaceDetect;
class CDevFlameDetect;
class CDevAbnormalSoundDetect;

#define ALARMOUT_USER_MAX 128
typedef struct {
	int 	iEvent;						/*! */
	int		index;						/*!  */
	int		iDelay[N_ALM_OUT];			/*! , 0, -1, >0 */
	VD_BOOL	bUsed;						/*! */
} ALARM_OUT_USER;

typedef enum _alarm_type
{
	TYPE_ALARM,
	TYPE_MOTION,
	TYPE_LOSS,
	TYPE_BLIND,
	TYPE_ALARM_PTZ,
	TYPE_NETALARM,
	TYPE_DECALARM,
#ifdef FUNCTION_SAVIA_INTELLIGENT  //add langzi 2009-12-17 savia
	TYPE_INTELLIGENT,   //add langzi 2009-12-12
#endif //end langzi
	TYPE_NONE,//
}ALART_TYPE;

enum _alarm_out_ctrl
{
	ALARM_OUT_CLOSED = 0,
	ALARM_OUT_AUTO,
	ALARM_OUT_MANUAL,
	ALARM_OUT_ALL
};

enum
{
	ALARM_CORRELATION_TIP = 1,
	ALARM_CORRELATION_OUTPUT,	
};

typedef enum _alarm_net_event_
{
	ALARM_NET_RETICLE = 0,		/*!<  */ 
	ALARM_NET_ARP,				/*!< IP */
	ALARM_NET_ALL,				/*!<  */
}ALARM_NET_EVENT;

typedef TSignal2<uint, int>::SigProc SIG_ALARM_BUFFER;
class CAlarmManager;
class CAlarm : public CThread
{
public:
	PATTERN_SINGLETON_DECLARE(CAlarm);
	CAlarm();
	virtual ~CAlarm();
	VD_BOOL Start();
	VD_BOOL Stop();
	void onAppEvent(appEventCode code, int index, appEventAction action, EVENT_HANDLER *param, const CConfigTable* data = NULL);

	VD_BOOL IsMailer(int iChannel, int iType);
	
	uint GetAlarmState();
	uint GetNetAlarmState();//add by yanjun 20061218
	uint GetAlarmPtzState(int index);
	uint GetMotionDetectState();
	uint GetLossDetectState();
	uint GetBlindDetectState();
	uint GetTripWireDetectState();
	uint GetRegionDetectState();
#ifdef _SUVA
	uint GetLineHitState();
	uint GetRectHitState();
	uint GetFlostState();
	uint GetShakeState();
	uint GetLightState();
	uint GetDarkState();
	uint GetSimpleState();
#endif	
#ifdef FUNCTION_SAVIA_INTELLIGENT  //add langzi 2009-12-17 savia
	uint GetIntelligentDetectState();   //add langzi 2009-12-12
#endif //end langzi 
	uint GetNetShowState(ALARM_NET_EVENT type     );

	void Alarm(uint dwState, int iEventType, char *pContext = NULL);
	void Motion(uint dwState);
	void Loss(uint dwState);
	void Blind(uint dwState);
	void ApplyBlindDetectToDevice();
#ifdef FACE_CAPTURE //add by longyuanbin
	void FaceSnap(uint Startflag,char *pContext)
;
#endif
#ifdef _SUVA
	void SuvaDetect(uint dwState, int iEventType);
#endif
#ifdef FUNCTION_SAVIA_INTELLIGENT  //add langzi 2009-12-17 savia
	void follow(uint dwState);  
	void Crossline(uint dwState); 
	void Crossnet(uint dwState); 
	void Wanderdetect(uint dwState);  
	void Conversedetect(uint dwState);
	void Staticdetect(uint dwState);
	void Lostdetect(uint dwState);
	void Damagedetect(uint dwState);	
#endif //end langzi	
#ifdef FUNCTION_INTELLIGENT  
	void Analysedetect(uint dwState, uint level);
#endif
	void TripWireDetect(uint dwState);
	void RegionDetect(uint dwState);
	void HumanDetect(uint dwState);
	void VehicleDetect(uint dwState);
	void DoorBellDetect(uint dwState);
	void CryDetect(uint dwState);
	void EbikeDetect(uint dwState);
	void FaceDetect(uint dwState);
	void FlameDetect(uint dwState);
	void AbnormalSoundDetect(uint dwState);

	VD_BOOL Attach(CObject * pObj, SIG_ALARM_BUFFER pProc);
	VD_BOOL Detach(CObject * pObj, SIG_ALARM_BUFFER pProc);
	
	VD_BOOL VD_SendMessage (uint msg, uint wpa = 0, uint lpa = 0, uint priority = 0);
	void SetAlarmOut(uint dwState, int iType = ALARM_OUT_AUTO);		// 
	uint GetAlarmOut();

	void Dump();

	//! 
	uint GetTimeValid(int alarmtype, int type);

	uint 	GetAlarmOutType();
	void 	SetAlarmOutType(uint dwMod);

	int GetWireConnectState();//GetNetState
	VD_BOOL CheckOneKeyDisarming(CONFIG_ONEKEY_DISARM &cfgOneKeyDisarm);
	
private:
	void ThreadProc();	
	void onConfigAlarm(CConfigAlarm& config, int& ret);
	void onConfigNetAlarm(CConfigNetAlarm &config, int &ret);
	void onConfigTripWire(CConfigTripWireDetect &config, int &ret);
	void onConfigRegion(CConfigRegionDetect &config, int &ret);
	void onConfigMotion(CConfigMotionDetect &config, int &ret);
	void onConfigLoss(CConfigLossDetect &config, int &ret);
	void onConfigDecAlm(CConfigDecoderAlarm &config, int &ret);

	void onConfigBlind(CConfigBlindDetect &config, int &ret);
#ifdef _SUVA
	void onConfigSuva(CConfigSuvaDetect &config, int &ret);
#endif
#ifdef FUNCTION_SAVIA_INTELLIGENT  //add langzi 2009-12-17 savia
	void onConfigIntelligent(CConfigIntelligentDetect &config, int &ret); //add langzi 2009-12-12
#endif
#ifdef FUNCTION_INTELLIGENT  //add langzi 2009-12-17 savia
	void onConfigRedDetect(CConfigRedDetect &config, int &ret);
#endif //end langzi
	void onConfigNetAbort(CConfigNetAbort &config, int &ret);
	void onConfigNetArp(CConfigNetArp &config, int &ret);
	void onConfigFaceSnap(CConfigFaceSnap &config, int &ret);
	
	void onConfigOneKeyDisarm(CConfigOneKeyDisarm &config, int &ret);
	
	void GetReticleState(uint param);
	void VGAAlarmTip(uint param);/* VGA */
	void GetNetState(int type);

	void OnLightLed(uint arg);
	void OnAlarmAudio(uint arg);
	VD_BOOL IsCurrentTimeInRange(SYSTEM_TIME &start_time, SYSTEM_TIME &end_time, VD_BOOL check_date = FALSE);
	VD_BOOL CheckTimePeriod(TIMESECTION (*sch)[6], unsigned sizeSch);

private:
	CDevAlarm 		* m_pDevAlarm;
	CDevTripWireDetect* m_pDevTripWireDetect;
	CDevRegionDetect* m_pDevRegionDetect;
	CDevMotionDetect* m_pDevMotionDetect;
	CDevLossDetect	* m_pDevLossDetect;
	CDevBlindDetect	* m_pDevBlindDetect;
	CDevHumanoidDetect	*m_pDevHumanoidDetect;
	CDevVehicleDetect	*m_pDevVehicleDetect;
	CDevCryDetect	*m_pDevCryDetect;
	CDevAbnormalSoundDetect	*m_pDevAbnormalSoundDetect;
	CDevEbikeDetect	*m_pDevEbikeDetect;
	CDevFaceDetect	*m_pDevFaceDetect;
	CDevFlameDetect	*m_pDevFlameDetect;
#ifdef _SUVA	
	CDevSuvaAnalyse *m_pDevSuvaAnalyse;
#endif
	
#ifdef FUNCTION_SAVIA_INTELLIGENT  //add langzi 2009-12-17 savia	
	CDevIntelligentDetect * m_pDevIntelligentDetect;  //add langzi 2009-12-12
#endif //end langzi 
#ifdef FUNCTION_INTELLIGENT 
	CDevAnalyse*  m_pDevAnalyse;  
#endif //end langzi 
	uint m_dwAlarmState;							//
	uint m_dwManualAlarmState;
	uint m_dwNetAlarmState;
	uint m_dwMotionDetectState;					//	
	uint m_dwHumanDetectState;					//	
	uint m_dwVehicleDetectState;					//
	uint m_dwLossDetectState;						//	
	uint m_dwBlindDetectState;						//	
	uint m_dwDecAlmState;
	uint m_dwDoorBellDetectState;					//
	uint m_dwCryDetectState;					//
	uint m_dwEbikeDetectState;					//
	uint m_dwFaceDetectState;					//
	uint m_dwFlameDetectState;					//
	uint m_dwAbnormalSoundDetectState;			//
	uint m_dwRegionDetectState;					//
	uint m_dwTripWireDetectState;				//
#ifdef _SUVA
	uint m_dwLineHitState;
	uint m_dwRectHitState;
	uint m_dwShakeState;
	uint m_dwFlostState;
	uint m_dwLightState;
	uint m_dwdarkState;
	uint m_dwSimpleState;
#endif	
#ifdef FUNCTION_SAVIA_INTELLIGENT  //add langzi 2009-12-17 savia	
	//uint m_dwIntelligentDetectState;               //add langzi 2009-12-12
	uint m_dwFollowState;
	uint m_dwCorsslineState;
	uint m_dwCorssnetState;
	uint m_dwWanderdetectState;
	uint m_dwConversedetectState;
	uint m_dwStaticdetectState;
	uint m_dwLostdetectState;
	uint m_dwDamagedetectState;
#endif //end langzi
#ifdef FUNCTION_INTELLIGENT  
	uint m_dwRedDetectState;
#endif 
	uint m_dwAlarmPtzState[N_PTZ_ALARM];
	uint m_dwOldLossState;
	uint m_dwAlarmOutState;
	CLinkage m_cAlarmOutLinkage[N_ALM_OUT];				

	VD_BOOL  m_bNetState[ALARM_NET_ALL];
	CTimer m_cTimer;								// 
	CTimer m_cReticleTimer;
	CTimer m_cVGATipTimer;

	uint	m_dwAlarmOutType;						//
	uint64_t m_iAlarmLatchDelay[N_ALM_IN];				//,
	uint64_t m_iMotionLatchDelay[N_SYS_CH];				//
	uint64_t m_iHumanBeginTime[N_SYS_CH];				//
	uint64_t m_iHumanLatchDelay[N_SYS_CH];				//
	uint64_t m_iVehicleBeginTime[N_SYS_CH];
	uint64_t m_iVehicleLatchDelay[N_SYS_CH];
	uint64_t m_iCryBeginTime[N_SYS_CH];					//
	uint64_t m_iCryLatchDelay[N_SYS_CH];				//
	uint64_t m_iEbikeBeginTime[N_SYS_CH];				//
	uint64_t m_iEbikeLatchDelay[N_SYS_CH];				//
	uint64_t m_iFaceBeginTime[N_SYS_CH];				//
	uint64_t m_iFaceLatchDelay[N_SYS_CH];				//
	uint64_t m_iFlameBeginTime[N_SYS_CH];				//
	uint64_t m_iFlameLatchDelay[N_SYS_CH];				//
	uint64_t m_iAbnormalSoundBeginTime[N_SYS_CH];		//
	uint64_t m_iAbnormalSoundLatchDelay[N_SYS_CH];		//
	uint64_t m_iRegionLatchDelay[N_SYS_CH];				//
	uint64_t m_iTripWireLatchDelay[N_SYS_CH];			//
#ifdef _SUVA
	uint64_t m_iLineHitLatchDelay[N_SYS_CH];
#endif	
#if defined(FUNCTION_SUPPORT_BLIND_LATCHDELAY)
	uint64_t m_iBlindLatchDelay[N_SYS_CH];				//
#endif//FUNCTION_SUPPORT_BLIND_LATCHDELAY

#ifdef FUNCTION_SAVIA_INTELLIGENT  //add langzi 2009-12-17 savia
    uint64_t m_iFollowLatchDelay[N_SYS_CH];
	uint64_t m_iCorsslineLatchDelay[N_SYS_CH];
	uint64_t m_iCorssnetLatchDelay[N_SYS_CH];
	uint64_t m_iWanderdetectLatchDelay[N_SYS_CH];
	uint64_t m_StaticdetectLatchDelay[N_SYS_CH];
	uint64_t m_iLostdetectLatchDelay[N_SYS_CH];
	uint64_t m_iDamagedetectLatchDelay[N_SYS_CH];
	uint64_t m_iConversedetectLatchDelay[N_SYS_CH];
#endif //end langzi
#ifdef FUNCTION_INTELLIGENT  
	uint64_t m_iReddetectLatchDelay[N_SYS_CH];
#endif 
	uint64_t m_iBeepstate[N_SYS_CH];
	unsigned char m_ucVgaStd;
	VD_BOOL m_BVgaStdFlag;
    VD_BOOL m_BVGAAlarmTip;

	int		m_wireConnectStatus;//,0-,-1-,-2-
        
	//
	CConfigAlarm		m_CCfgAlarm;
	//
	CConfigNetAlarm 	m_CCfgNetAlarm;
	//
	CConfigTripWireDetect m_CCfgTripWire;
	//
	CConfigRegionDetect m_CCfgRegion;
	//
	CConfigMotionDetect	m_CCfgMotion;
	//
	CConfigLossDetect	m_CCfgLoss;
	//
	CConfigBlindDetect	m_CCfgBlind;
	//
	CConfigDecoderAlarm		m_CDecAlarm;	
#ifdef _SUVA
	CConfigSuvaDetect  m_CCfgSuva;
#endif	

#ifdef FUNCTION_SAVIA_INTELLIGENT  //add langzi 2009-12-17 savia	
	//
	CConfigIntelligentDetect  m_CCfgIntelligent;        //add langzi 2009-12-12
#endif //end langzi
#ifdef FUNCTION_INTELLIGENT  
	CConfigRedDetect	m_CCfgRedDetect;
#endif 
	//
	CConfigNetAbort		m_CCfgNetAbort;	
	//IP
	CConfigNetArp		m_CCfgNetArp;	

	CConfigFaceSnap 	m_CCfgFaceSnap;

	/*  */
	CConfigOneKeyDisarm m_CCfgOneKeyDisarm;

	/*  */
    CTimer m_lightLed;
    CTimer m_audioAlarm;

	CMutex	m_Mutex;										// 
	TSignal2<uint, int> m_sigBuffer;						// 
public:
	CAlarmManager* m_alarmManager;					// 
};

class CAlarmManager : public CThread
{
public:
	
	CAlarmManager();
	virtual ~CAlarmManager();
	VD_BOOL Start();
	VD_BOOL Stop();
	void SetAlarmFxn(VD_BOOL bAlarm);//added by wangq 060530
	
private:
	void ThreadProc();
	VD_BOOL Dispatch(VD_MSG &msg);
	VD_BOOL bAlarmOut;
};

#define g_Alarm (*CAlarm::instance())

#endif// __ALARM_H__


