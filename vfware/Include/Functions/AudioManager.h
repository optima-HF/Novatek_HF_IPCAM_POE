/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: AudioManager.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __AUDIOMANAGER_H__
#define __AUDIOMANAGER_H__

#include "config-x.h"
#include "Devices/DevAudioOut.h"
#include "Devices/DeviceManager.h"
#include "System/Signals.h"
#include "System/AppEvent.h"
#include "System/File.h"
#include "Configs/ConfigEncode.h"//audio qjwang 091029

//:->->->
enum Audio_Type
{
	AUDIO_TALK_TYPE = 0,	//
	AUDIO_TIP_TYPE, 		//
	AUDIO_PLAY_TYPE,		//
	AUDIO_MONITOR_TYPE, 	//
};
typedef struct _StartAudioInfo{
	int iChannel;
	VD_BOOL   bMute;
	}StartAudioInfo;

class CAudioManager : public CObject
{
public:
	PATTERN_SINGLETON_DECLARE(CAudioManager);
	CAudioManager();
	~CAudioManager();
	void 	init(void);	
	VD_BOOL	StartAudio(int iAudioType, int iPlayChannel, VD_BOOL bMute=FALSE);			//
	void	StopAudio(int iAudioType);												//	
	void 	Lock();
	void 	UnLock();
	int 	PlayVoice(uchar *data, int length, int type, int format = 0);
	void 	onAppEvent(appEventCode code, int index, appEventAction action, EVENT_HANDLER *param, const CConfigTable* data = NULL);

	/// XXX holy 2026-04-24
	/*
	 * format  Em_AUDIO_FORMAT:
	 * 1=AUDIO_FORMAT_PCM8, 2=AUDIO_FORMAT_G711a, 3=AUDIO_FORMAT_AMR,
	 * 4=AUDIO_FORMAT_G711u, 5=AUDIO_FORMAT_G726, 6=AUDIO_FORMAT_IMAADPCM,
	 * 7=AUDIO_FORMAT_PCM8K, 8=AUDIO_FORMAT_PCM16K
	 */
	int 	customAudioTip(char *fileName,int format = 7,int bForce = 0);

	bool	SetAudioInFormat(int iChannel, int iFormat);
	int 	getAuidioInFormate(int iChannel);

private:
	void	SetAudioState(int iAudioType);
	void	ResetAudioState(int iAudioType);
	VD_BOOL	IsAudioRunning(int iAudioType); 
	void 	onAudioTip(void);					//	
	void 	testAudioTip(void);					//
	void	onConfigAudio(CConfigAudioInFormat* pConfig, int& ret);		// 
	
private:
	CFile	m_FileAudioTip;						//
	uint	m_dwAudioState;						//
	int		m_VoiceType;
	int		m_VoiceFormat;

	CMutex	m_AudioMutex;						//
	CMutex	m_TipTalkMutex;						//Mutex
	CDevAudio *m_pDevAudio;
	//
	StartAudioInfo m_StartAudioInfo[AUDIO_MONITOR_TYPE+1];	

	CConfigAudioInFormat m_CcfgAudio;//audio qjwang 091029
};
#define g_AudioManager (*CAudioManager::instance())
#endif //__AUDIOMANAGER_H__

