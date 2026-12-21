/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: nal_decode.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __NAL_DECODE_H__
#define __NAL_DECODE_H__

//#include "Infra/Types.h"

typedef unsigned int uint;
typedef unsigned char uchar;
typedef unsigned short ushort;

// H.264
//nal unit type 
//h.264
#define NUT_NOT_IDR	1	//IDR
#define NUT_IDR		5	//IDR
#define NUT_SPS		7	//
#define NUT_SEI		6
#define NUT_PPS		8	//
#define NUT_AUD		9
//rtp for h.264 extend
#define NUT_FU_A	28	//0x1c ()
#define NUT_FU_B	29	//

#define H264_FUI_SIZE 1

#define NAL_MAX 8

/*
+---------------+
|0|1|2|3|4|5|6|7|
+-+-+-+-+-+-+-+-+
|F|NRI|  Type   |
+---------------+
*/
////////////////////////////

// H.265
#ifndef CORE_OS_FAMILY_WINDOWS
#if __BYTE_ORDER == __BIG_ENDIAN   // big endian
#define RTP_BIG_ENDIAN
#elif __BYTE_ORDER == __LITTLE_ENDIAN // little endian
#define RTP_LITTLE_ENDIAN
#endif
#else
#define RTP_LITTLE_ENDIAN
#endif

/* NAL types from https://www.itu.int/rec/dologin_pub.asp?lang=e&id=T-REC-H.265-201304-I!!PDF-E&type=items */
enum nal_unit_type_e
{
    H265_TRAIL_N    = 0,
    H265_TRAIL_R    = 1,
    H265_TSA_N      = 2,
    H265_TSA_R      = 3,
    H265_STSA_N     = 4,
    H265_STSA_R     = 5,
    H265_RADL_N     = 6,
    H265_RADL_R     = 7,
    H265_RASL_N     = 8,
    H265_RASL_R     = 9,
    /* 10 to 15 reserved */
    /* Key frames */
    H265_BLA_W_LP   = 16,
    H265_BLA_W_RADL = 17,
    H265_BLA_N_LP   = 18,
    H265_IDR_W_RADL = 19,
    H265_IDR_N_LP   = 20,
    H265_CRA        = 21,
    /* 22 to 31 reserved */
    /* Non VCL NAL*/
    H265_VPS        = 32,
    H265_SPS        = 33,
    H265_PPS        = 34,
    H265_AUD        = 35, /* Access unit delimiter */
    H265_EOS        = 36, /* End of sequence */
    H265_EOB        = 37, /* End of bitstream */
    H265_FD         = 38, /* Filler data*/
    H265_PREF_SEI   = 39, /* Prefix SEI */
    H265_SUFF_SEI   = 40, /* Suffix SEI */
    H265_UNKNOWN_NAL
};
#define H265_NUT_FU		49	//0x31 ()

/*
 * create the HEVC payload header and transmit the buffer as fragmentation units (FU)
 *
 *	  0 				  1
 *	  0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5
 *	 +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *	 |F|   Type    |  LayerId  | TID |
 *	 +-------------+-----------------+
 *
 *		F		= 0
 *		Type	= 49 (fragmentation unit (FU))
 *		LayerId = 0
 *		TID 	= 1
 */
typedef struct _H265NalUnitType
{
#ifdef RTP_BIG_ENDIAN   // big endian
	unsigned char forbidden_zero_bit:1; //F
	unsigned char nal_unit_type:6;		//Type
	unsigned char nuh_layer_id:6;
	unsigned char nuh_temporal_id_plus1:3;
#else
	unsigned char nuh_temporal_id_plus1:3;
	unsigned char nuh_layer_id:6;
	unsigned char nal_unit_type:6;
	unsigned char forbidden_zero_bit:1;
#endif
}H265NalUnitType;

typedef H265NalUnitType H265FU_Indicator;
#define H265_FUI_SIZE 2

/*
 *	   create the FU header
 *
 *	   0 1 2 3 4 5 6 7
 *	  +-+-+-+-+-+-+-+-+
 *	  |S|E|  FuType   |
 *	  +---------------+
 *
 *		 S		 = variable
 *		 E		 = variable
 *		 FuType  = NAL unit type
 */
typedef struct _H265FU_Header
{
#ifdef RTP_BIG_ENDIAN   // big endian
	unsigned char start_bit:1;		
	unsigned char end_bit:1;	
	unsigned char nal_unit_type:6;
#else
	unsigned char nal_unit_type:6;
	unsigned char end_bit:1;	
	unsigned char start_bit:1;		
#endif
}H265FU_Header;
////////////////////////////

#ifndef NULL
#define NULL 0
#endif

typedef struct tagNalInfo{
	int iNr;/*nal*/
	unsigned char* pucAddress[NAL_MAX];
	int iSize[NAL_MAX];
	int iType[NAL_MAX];/**/
}NAL_INFO;



void analyze_nal(unsigned char* pcSrc, int* piConsumed, int iLength, int* piType);
int decode_nal_info(unsigned char* pcBuf, int iBufSize, NAL_INFO *pszNalInfo);
#endif

