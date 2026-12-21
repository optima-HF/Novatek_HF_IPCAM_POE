/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: rtmpdump_api.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __RTMPDUMP_API_H__
#define __RTMPDUMP_API_H__

#include <stdbool.h>

typedef enum
{
	LIBRTMP_LOGCRIT = 0, LIBRTMP_LOGERROR, LIBRTMP_LOGWARNING, LIBRTMP_LOGINFO,
	LIBRTMP_LOGDEBUG, LIBRTMP_LOGDEBUG2, LIBRTMP_LOGALL
} LIBRTMP_LOG_LEVEL;

#ifdef __cplusplus
extern "C"
{
#endif
	/* "rtmp://192.168.3.51:1935/live/stream" */
	/* "rtmps://192.168.3.51:19350/live/stream" */
	void* LibRtmpStart(unsigned char log_level);

	void LibRtmpStop(void *handle);

	int LibRtmpConnect(void* handle, char* url);

	int LibRtmpSendVideo(void *handle, bool key_frame, bool stream_h265,const unsigned char *buf, unsigned int len, unsigned int dts_ms);

	int LibRtmpSendAudio(void *handle, bool sample_rate_16k, const unsigned char *buf, unsigned int len, unsigned int dts_ms);

	int LibRtmpSendAudioHeader(void *handle, const unsigned char *buf, unsigned int len);

	int LibRtmpSendAudioPacket(void *handle, const unsigned char *buf, unsigned int len, unsigned int dts_ms);

#ifdef __cplusplus
};
#endif


#endif

