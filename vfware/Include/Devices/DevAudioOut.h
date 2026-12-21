/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: DevAudioOut.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __DEV_AUDIO_H__
#define __DEV_AUDIO_H__

#include "APIs/Audio.h"
#include "MultiTask/Mutex.h"
#include "System/Object.h"

/*enum voicetype
{
	VOICE_NONE = 0,
	VOICE_TALK,
	VOICE_TIP,
	VOICE_TYPE_NUM
};*/
		
class CDevAudio
{
public:
	CDevAudio();
	virtual ~CDevAudio();

public:
	PATTERN_SINGLETON_DECLARE(CDevAudio);
	VD_BOOL Switch(uint dwType, uint dwChannel);	
	VD_BOOL Start();
	VD_BOOL Stop();	
	int  SetFormat(int type);
	int  PutBuf(uchar *data, int length);
	int  ClearBuf();
	int  SetType(int type);
	//void Lock();
	//void UnLock();
	//BOOL PlayVoice(BYTE *data, int length, int type);
private:		

public:
	//int m_VoiceType;
	//CMutex m_VoiceMutex;
};

#endif// __DEV_AUDIO_H__

