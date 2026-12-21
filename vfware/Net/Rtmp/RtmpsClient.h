/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: RtmpsClient.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef _RTMPS_CLIENT_H_
#define _RTMPS_CLIENT_H_

#include "MultiTask/Thread.h"
#include "System/Object.h"
#include "Configs/ConfigManager.h"
#include "System/DevSearch.h"
#include "Functions/Snap.h"
#include "System/ABuffer.h"

#ifdef LIBACC
#include "faac.h"
#define SAMPLE_RATE 16000
#endif

typedef struct {
    uint32_t audio_timestamp;  // 
    uint32_t video_timestamp;  // 
    uint32_t base_timestamp;   // 
    int64_t start_time;        // 
} sync_context_t;

// 
typedef struct {
	int64_t pts;           // ()
	int64_t elapsed_time;  // 
} AudioTimestampResult;

typedef struct {
	int64_t pts;           // ()
	int64_t elapsed_time;  // 
	int64_t frame_based_pts; // 
} VideoTimestampResult;

typedef struct {
	int is_synced;
	int64_t av_diff_ms;
	int64_t audio_frames;
	int64_t video_frames;
	int64_t dropped_frames;
} SyncCheckResult;

typedef struct {
	// 
	int64_t start_time_ms;
	int64_t audio_base_pts;
	int64_t video_base_pts;
	int64_t last_audio_pts;
	int64_t last_video_pts;

	// 
	int audio_sample_rate;        // 16kHz
	int audio_samples_per_frame;  // AAC

	// 
	double video_frame_rate;      // 30fps

	// ()
	int64_t sync_threshold_ms;

	// 
	int64_t audio_frame_count;
	int64_t video_frame_count;
	int64_t video_drop_count;

	//  PCM 
	int64_t audio_total_samples;

	// 
	pthread_mutex_t mutex;

} RTMPTimestampManager;

// 
RTMPTimestampManager* rtmp_timestamp_manager_create();
void rtmp_timestamp_manager_destroy(RTMPTimestampManager* manager);
void rtmp_timestamp_manager_reset(RTMPTimestampManager* manager);
void rtmp_timestamp_manager_update_config(RTMPTimestampManager* manager, double video_fps,
	int audio_sample_rate, int audio_samples_per_frame);
int64_t get_current_time_ms();
AudioTimestampResult calculate_audio_timestamp(RTMPTimestampManager* manager, int64_t pcm_samples_this_packet);
VideoTimestampResult calculate_video_timestamp(RTMPTimestampManager* manager, int is_key_frame);
SyncCheckResult check_sync_status(RTMPTimestampManager* manager);
void print_statistics(RTMPTimestampManager* manager);
void detect_frame_drops(RTMPTimestampManager* manager, int64_t current_pts);


class LibRtmpsClient:public CThread
{
public:
	PATTERN_SINGLETON_DECLARE(LibRtmpsClient);
	LibRtmpsClient();
	~LibRtmpsClient();

	bool Start(char *url, uint dwStreamType = CHL_MAIN_T);
	bool Stop(bool bWaited = false, uint dwStreamType = CHL_MAIN_T);

	void OnCapture(int iChannel, uint iStreamType, CPacket *pPacket);

	bool GetConnectStatus();

	void SetConnectAgain();
	
private:
	bool StartMedia(uint dwStreamType = CHL_MAIN_T);
	bool StopMedia(uint dwStreamType = CHL_MAIN_T);
	void ThreadProc();
	void onConfigEncode(CConfigEncode& cConfigEncode, int& iRet);

	int SendAudioData(uchar *pData, unsigned int iLen, unsigned char iChannel, bool sample_rate_16k);
	int SendVideoData(uchar *pData, unsigned int iLen, unsigned char iChannel, unsigned char iStreamType, unsigned char FrameType);
	void OnVideoData(int iChannel, uint iCodeType, CPacket *pPacket);
	int ClearPacketList();

	uint64_t get_boot_time_us();
	uint64_t get_boot_time_ms_monotonic();
	unsigned int  generate_timestamp(sync_context_t* ctx, int is_audio);
#ifdef LIBACC
	void g711a_to_pcm(const uint8_t* g711a_data, int16_t* pcm_data, int samples);
	void g711u_to_pcm(const uint8_t* g711u_data, int16_t* pcm_data, int samples);
	void resample_8k_to_16k(const int16_t* input_8k, int16_t* output_16k, int input_samples);
	void high_quality_resample_8k_to_16k(const int16_t* input_8k, int16_t* output_16k, int input_samples);
	int convert_g711_to_aac(bool is_alaw, unsigned int input_sample_rate, unsigned char* g711_buf, unsigned int g711_len,
		unsigned char* aac16k_buf, const unsigned int aac16k_buf_len, short* pcm_inbuf, const unsigned int pcm_inbuf_len,
		short* pcm16k_buf, const unsigned int pcm16k_buf_len);
#endif

public:
	unsigned int m_RtmpIsConnect;
	RTMPTimestampManager* m_time_manager;
	
private:
	
	CABuffer 	m_ptkBufAudio;
	CABuffer	m_ptkBufVideo;
	
	typedef struct PACKET_CAPTURE {
			int chn;
			CPacket* pPacket;
			uint dwStreamType;
	}PACKET_CAPTURE;
	typedef std::list<PACKET_CAPTURE> PACKET_LIST;
	uint		m_packet_count;
	PACKET_LIST m_packet_list;
	CMutex		m_mutex_list;
	
	bool m_status;
	bool m_waitIFreamFlag;
	volatile bool m_resync; /* B251: capture queue overflowed -> drop half frames, wait for the next I frame */

	#if defined(LIBRTMP) || defined(LIBRTMPS)
	CConfigLIBRTMP m_LIBRTMPTable;
	#endif
	CConfigEncode	m_cCfgEncode;

	int m_StreamType;

	int m_MainFps;  //
	int	m_MainAudio;//

	int	m_SubFps;  //
	int	m_SubAudio;//

	int m_VideoFormat;
	int AEncodeType;	//
	int	m_SampleRate; 	//

    unsigned int m_VideoTimestamp;
    unsigned int m_AudioTimestamp;

	char m_RtmpUrl[512];
	void *m_RtmpHandle;
	unsigned int m_RtmpTime;
	unsigned int m_RtmpTimeout;
	unsigned int m_RtmpDelayed;
	sync_context_t m_time_sync;
#ifdef LIBACC
	faacEncHandle faacHandle;
	unsigned long faacInSamples;
	unsigned long faacMaxOutBytes;

	unsigned char* m_FaacBuff;
	unsigned int m_FaacBuffLen;
	short* m_PcmInBuff;
	unsigned int m_PcmInBuffLen;
	short* m_Pcm16kBuff;
	unsigned int m_Pcm16kBuffLen;
#endif	
};

#define g_CLibRtmps (*LibRtmpsClient::instance())



class LibRtmpClient:public CThread
{
public:
	PATTERN_SINGLETON_DECLARE(LibRtmpClient);
	LibRtmpClient();
	~LibRtmpClient();

	bool Start(char *url, uint dwStreamType = CHL_MAIN_T);
	bool Stop(bool bWaited = false, uint dwStreamType = CHL_MAIN_T);

	void OnCapture(int iChannel, uint iStreamType, CPacket *pPacket);

	bool GetConnectStatus();

	void SetConnectAgain();
	
private:
	bool StartMedia(uint dwStreamType = CHL_MAIN_T);
	bool StopMedia(uint dwStreamType = CHL_MAIN_T);
	void ThreadProc();
	void onConfigEncode(CConfigEncode& cConfigEncode, int& iRet);
	
	int SendAudioData(uchar *pData, unsigned int iLen, unsigned char iChannel, bool sample_rate_16k);
	int SendVideoData(uchar *pData, unsigned int iLen, unsigned char iChannel, unsigned char iStreamType, unsigned char FrameType);
	void OnVideoData(int iChannel, uint iCodeType, CPacket *pPacket);
	int ClearPacketList();

	uint64_t get_boot_time_us();
	uint64_t get_boot_time_ms_monotonic();
	unsigned int  generate_timestamp(sync_context_t* ctx, int is_audio);
#ifdef LIBACC
	void g711a_to_pcm(const uint8_t* g711a_data, int16_t* pcm_data, int samples);
	void g711u_to_pcm(const uint8_t* g711u_data, int16_t* pcm_data, int samples);
	void resample_8k_to_16k(const int16_t* input_8k, int16_t* output_16k, int input_samples);
	void high_quality_resample_8k_to_16k(const int16_t* input_8k, int16_t* output_16k, int input_samples);
	int convert_g711_to_aac(bool is_alaw, unsigned int input_sample_rate, unsigned char* g711_buf, unsigned int g711_len,
		unsigned char* aac16k_buf, const unsigned int aac16k_buf_len, short* pcm_inbuf, const unsigned int pcm_inbuf_len,
		short* pcm16k_buf, const unsigned int pcm16k_buf_len);
#endif

public:
	unsigned int m_RtmpIsConnect;
	RTMPTimestampManager* m_time_manager;

private:

	CABuffer 	m_ptkBufAudio;
	CABuffer	m_ptkBufVideo;
	
	typedef struct PACKET_CAPTURE {
			int chn;
			CPacket* pPacket;
			uint dwStreamType;
	}PACKET_CAPTURE;
	typedef std::list<PACKET_CAPTURE> PACKET_LIST;
	uint		m_packet_count;
	PACKET_LIST m_packet_list;
	CMutex		m_mutex_list;
	
	bool m_status;
	bool m_waitIFreamFlag;
	volatile bool m_resync; /* B251: capture queue overflowed -> drop half frames, wait for the next I frame */

	#if defined(LIBRTMP) || defined(LIBRTMPS)
	CConfigLIBRTMP m_LIBRTMPTable;
	#endif
	CConfigEncode	m_cCfgEncode;

	int m_StreamType;
	
	int m_MainFps;  //
	int	m_MainAudio;//

	int	m_SubFps;  //
	int	m_SubAudio;//

	int m_VideoFormat;
	int AEncodeType;	//
	int	m_SampleRate; 	//

    unsigned int m_VideoTimestamp;
    unsigned int m_AudioTimestamp;
	unsigned int m_AudioInterval;

	char m_RtmpUrl[512];
	void *m_RtmpHandle;
	unsigned int m_RtmpTime;
	unsigned int m_RtmpTimeout;
	unsigned int m_RtmpDelayed;
	sync_context_t m_time_sync; 
#ifdef LIBACC
	faacEncHandle faacHandle;
	unsigned long faacInSamples;
	unsigned long faacMaxOutBytes;

	unsigned char* m_FaacBuff;
	unsigned int m_FaacBuffLen;
	short* m_PcmInBuff;
	unsigned int m_PcmInBuffLen;
	short* m_Pcm16kBuff;
	unsigned int m_Pcm16kBuffLen;
#endif

};

#define g_CLibRtmp (*LibRtmpClient::instance())

#endif
