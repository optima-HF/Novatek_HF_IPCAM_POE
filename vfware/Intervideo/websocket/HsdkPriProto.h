/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: HsdkPriProto.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

/************************************************************
 * HSDK private header (36 bytes) + payload ¡ª shared by preview & playback WS.
 * Must match hsdk-player PriProtoDemux (NVR/IPC) and browser lsPriProto path.
 ************************************************************/
#ifndef __HSDK_PRI_PROTO_H__
#define __HSDK_PRI_PROTO_H__

#include <vector>
#include <cstring>

static const unsigned int HSDK_PRI_STREAM_HEAD = 1;
static const unsigned int HSDK_PRI_STREAM_TYPE = 36;

/** byte 28: H.264 = 0, HEVC = 1 (matches WebsocketVideoMonitor comment). */
inline unsigned char HsdkPriVideoEncodeType(int nEncodeType, unsigned char negotiated)
{
	if(nEncodeType == 4) // streamTypeH265
	{
		return 1;
	}
	if(nEncodeType == 2) // streamTypeH264
	{
		return 0;
	}
	return negotiated;
}

inline void FillHsdkPriVideoHeader(
	unsigned char *pkt,
	unsigned int ts,
	unsigned int fps,
	unsigned int width,
	unsigned int height,
	unsigned char encodeType,
	unsigned char frameFlag)
{
	memcpy(pkt, &HSDK_PRI_STREAM_HEAD, 4);
	pkt[4] = 1; // mediaType: video
	pkt[5] = 0; // motion
	memcpy(pkt + 12, &ts, 4);
	memcpy(pkt + 16, &fps, 4);
	memcpy(pkt + 20, &width, 4);
	memcpy(pkt + 24, &height, 4);
	pkt[28] = encodeType;
	pkt[29] = frameFlag;
	memcpy(pkt + 32, &HSDK_PRI_STREAM_TYPE, 4);
}

inline bool BuildHsdkPriVideoPacket(
	std::vector<unsigned char> &out,
	const unsigned char *raw,
	int rawLen,
	unsigned int ts,
	unsigned int fps,
	unsigned int width,
	unsigned int height,
	unsigned char encodeType,
	bool isIFrame)
{
	if(!raw || rawLen <= 0)
	{
		return false;
	}
	out.resize(36 + (size_t)rawLen, 0);
	FillHsdkPriVideoHeader(
		&out[0],
		ts,
		fps,
		width,
		height,
		encodeType,
		isIFrame ? (unsigned char)0 : (unsigned char)1);
	memcpy(&out[36], raw, (size_t)rawLen);
	return true;
}

#endif
