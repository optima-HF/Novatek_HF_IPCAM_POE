/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: VoicePrompts.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __VOICE_PROMPTS_H__
#define __VOICE_PROMPTS_H__

#ifdef VOICE_PROMPTS

#include "System/Packet.h"
 #ifdef __cplusplus
extern "C" {
#include "libavutil/cpu.h"
#include "libavutil/opt.h"
#include "libavutil/channel_layout.h"
#include "libavutil/samplefmt.h"
#include "libswresample/swresample.h"
}
#endif
#include "MultiTask/Thread.h"
#include "Net/INet/GMsgQueue.h"

#define VOICE_DEFAULT_PATH  "/mnt/custom/"	//
#define VOICE_DEFAULT_WELCOME_NAME	"welcome.mp3"	//
#define VOICE_DEFAULT_ALARM_NAME	"alarm.mp3"		//

#define VOICE_PATH  "/mnt/mtd/Config/"	//	
#define VOICE_TEMP_PATH  "/mnt/custom/temperature/"

#define G711_FRAME_SIZE 320
#define VOICE_TEMP_LENGTH   1024*64
#define VOICE_PROMPTS_OUT_SAMPLE_RATE 8000   //8K
#define MAX_VOICE_SIZE  1024*1024  //

///< 
typedef struct _VOICE_RE_SAMPLE
{
	uchar*          pSrcBuffer;		    ///< 
	ulong           iSrcLength;         ///< 
	int             iSrcChannels;       ///< ,0-
    uint            iSrcSampleRate;	    ///>  (Hz),0-
    unsigned short  iSrcFrameSize;      ///> ,number of samples per channel
    AVSampleFormat  iSrcSampleFormat;	///> 
	uchar*          pDstBuffer;		    ///< 
	ulong           iDstSize;           ///< 
	ulong           iDstLength;         ///< 
	int             iDstChannels;       ///< , 0-1-2-
    uint            iDstSampleRate;	    ///>  (Hz), 0-
    AVSampleFormat  iDstSampleFormat;	///> 
}sVoiceReSample;

///< 
typedef enum {
    VOICE_PROMPTS_WELCOME,	        ///> 
    VOICE_PROMPTS_ALARM,            ///> 
    VOICE_PROMPTS_TEMPERATURE,      ///> 
    VOICE_PROMPTS_MAX
}VOICE_PROMPTS_TYPE_E;

typedef struct _VOICE_MSG
{
	CPacket*    pPacket;
	uint        iPacketLength;
	char        fileName[64];
    int         iType;
}sVoicePromptsMsg;


typedef struct _WAV_HEAD
{
    char            ChunkID[4];         // "RIFF"
    unsigned int    ChunkSize;          // (WAVE, 8)
    char            Format[4];          // "WAVE"
    char            SubChunk1ID[4];     // "fmt "
    unsigned int    SubChunk1Size;      /*
                                         * ()
                                         * 16 for PCM. This is the size of the rest of the
                                         * Subchunk which follows this number.
                                        */
    unsigned short  AudioFormat;        /*
                                         * (10HPCM)
                                         * PCM=1 (i.e. Linear quantization)
                                         * Values other than 1 indicate some form of compression.
                                        */
    unsigned short  NumChannels;        // (1, 2)
    unsigned int    SampleRate;         // (), 
    unsigned int    ByteRate;           /*
                                         * ,  = SampleRate * NumChannels * BitsPerSample / 8
                                         * 
                                        */
    unsigned short  BlockAlign;         /*
                                         *  = NumChannels * BitsPerSample / 8
                                         * , 
                                        */
    unsigned short  BitsPerSample;      /*
                                         * bit88bit1616bit3232bit
                                         * ,, 
                                        */
    char            SubChunk2ID[4];     // "data"
    unsigned int    SubChunk2Size;      // 
}sWaveFormHead;

typedef CGMsgQueue<sVoicePromptsMsg > CVoiceMsgQueue;

class VoicePrompts : public CThread
{
public:
    
   	PATTERN_SINGLETON_DECLARE(VoicePrompts);
    
    ///< 
    int VoicePlay(VOICE_PROMPTS_TYPE_E voiceType);

    ///< 
    int TemperatureVoicePlay(double temperature);

    ///< MP3G711
    int MP3ToG711(uchar *mp3Buffer, int mp3Length, char *mp3FileName, VOICE_PROMPTS_TYPE_E voiceType);

    ///< WAVG711
    int WAVToG711(uchar *wavBuffer, int wavLength, char *wavFileName, VOICE_PROMPTS_TYPE_E voiceType);

    ///< 
    int reSampleAudio(sVoiceReSample *sVoice);

    ///< PCMG711
    int PCMToG711(sVoiceReSample *sVoice, char *fileName, int format = 0);

    void onConfigVoicePrompts(CConfigVoicePrompts& cConfigVoicePrompts, int& iRet);

    ///< 
    int VoicePlay(sVoicePromptsMsg *sVoiceMsg, char *subDir = NULL);
    
private:

	VoicePrompts();
	~VoicePrompts();

    void ThreadProc();

    CConfigVoicePrompts                     m_VoicePrompts;
    CVoiceMsgQueue*                         m_pVoiceMsgQueue;

    std::map<VOICE_PROMPTS_TYPE_E, std::string> m_voiceNameMap;                 ///> 
};

#define g_VoicePrompts (*VoicePrompts::instance())

#endif
#endif //__VOICE_PROMPTS_H__
