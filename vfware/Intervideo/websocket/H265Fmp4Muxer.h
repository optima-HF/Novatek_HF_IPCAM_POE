/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: H265Fmp4Muxer.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __H265_FMP4_MUXER_H__
#define __H265_FMP4_MUXER_H__

#include <vector>

class H265Fmp4Muxer
{
public:
	H265Fmp4Muxer();
	void Reset();

	bool AppendVideoFrame(const unsigned char *annexb, int len, bool isKeyFrame, int width, int height, unsigned int frameRate, unsigned long long ptsMs, std::vector<unsigned char> &outSegment);
	const std::vector<unsigned char> &GetInitSegment() const;
	bool HasInitSegment() const;

private:
	struct NalUnit
	{
		int type;
		const unsigned char *data;
		int size;
	};

private:
	bool ParseAnnexbNalUnits(const unsigned char *data, int len, std::vector<NalUnit> &nals);
	bool UpdateParameterSets(const std::vector<NalUnit> &nals);
	bool BuildInitSegment();
	void BuildMoofMdat(const std::vector<NalUnit> &nals, bool isKeyFrame, unsigned int duration90k, std::vector<unsigned char> &outSegment);
	void BuildLengthPrefixedSample(const std::vector<NalUnit> &nals, bool isKeyFrame, std::vector<unsigned char> &sample);

private:
	std::vector<unsigned char> m_vps;
	std::vector<unsigned char> m_sps;
	std::vector<unsigned char> m_pps;
	std::vector<unsigned char> m_initSegment;
	unsigned int m_trackId;
	unsigned int m_sequenceNumber;
	unsigned long long m_baseDecodeTime;
	unsigned long long m_lastPtsMs;
	bool m_hasLastPts;
	int m_width;
	int m_height;
};

#endif

