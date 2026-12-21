/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: ConfigEncode.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __CONFIG_ENCODE__
#define __CONFIG_ENCODE__

#include "ConfigBase.h"
#include "APIs/Capture.h"

//#define ENCODE_MAX_BITRATE 7200 //720030
//LE0 20150205 8k 32M
// Main stream: all resolutions allow up to 7168kbps (H.264/H.265).
// 6MP(3200x1800) factory default: H.264 7168kbps, H.265 5120kbps; other resolutions keep their own defaults.
#define ENCODE_MAX_BITRATE 7168
#define ENCODE_MAX_BITRATE_DFT 7168
#define ENCODE_MAX_BITRATE_6M 7168

#define ENCODE_DFT_BITRATE_6M 5120
#define ENCODE_DFT_BITRATE_6M_H264 7168

#define ENCODE_DFT_BITRATE 512

static ENUM_MAP emVideoCompression[] = 
{
	{"MPEG4", CAPTURE_COMP_DIVX_MPEG4},
	{"MPEG2", CAPTURE_COMP_MPEG2},
	{"MPEG1", CAPTURE_COMP_MPEG1},
	{"MJPG", CAPTURE_COMP_MJPG},
	{"H.263", CAPTURE_COMP_H263},
	{"H.264", CAPTURE_COMP_H264},
	{"H.265", CAPTURE_COMP_H265},
	{"H.264+", CAPTURE_COMP_H264H},
	{"H.265+", CAPTURE_COMP_H265H},
	{NULL, }
};
static ENUM_MAP emVideoResolution[] = 
	{
		{"D1", CAPTURE_SIZE_D1},
		{"HD1", CAPTURE_SIZE_HD1},
		{"1080N", CAPTURE_SIZE_H1080P},
		{"CIF", CAPTURE_SIZE_CIF},
		{"QCIF", CAPTURE_SIZE_QCIF},
		{"VGA", CAPTURE_SIZE_VGA},
		{"QVGA", CAPTURE_SIZE_QVGA},
		{"H3M", CAPTURE_SIZE_H3M},
		{"H4M",CAPTURE_SIZE_H4M},
		{"ND1",CAPTURE_SIZE_ND1},
		{"960H",CAPTURE_SIZE_960H},
		{"720P",CAPTURE_SIZE_720P},
		{"960P",CAPTURE_SIZE_1_3M},
		{"UXGA",CAPTURE_SIZE_UXGA},
		{"1080P",CAPTURE_SIZE_1080P},
		{"WUXGA",CAPTURE_SIZE_WUXGA},
		//{"400W", CAPTURE_SIZE_4M},
		{"4M", CAPTURE_SIZE_4M},
		//{"300W", CAPTURE_SIZE_3M},
		{"3M", CAPTURE_SIZE_3M},
		//{"500W", CAPTURE_SIZE_5M},
		{"5M", CAPTURE_SIZE_5M},
		//{"600W", CAPTURE_SIZE_6M},
		{"6M", CAPTURE_SIZE_6M},
		//{"QFHD", CAPTURE_SIZE_8M},
		{"8M", CAPTURE_SIZE_8M},
		//{"UHD", CAPTURE_SIZE_4K},
		{"4K", CAPTURE_SIZE_4K},
		{"8K", CAPTURE_SIZE_8K},
		{"2880x1600", CAPTURE_SIZE_2880_1620},
		{"2688x1520", CAPTURE_SIZE_2688_1520},
		{"3200x1800", CAPTURE_SIZE_3200_1800},
		{"360P", CAPTURE_SIZE_360P},
		{NULL, }
	};


static ENUM_MAP emVideoBitRateControl[] = 
{
	{"CBR", CAPTURE_BRC_CBR},
	{"VBR",	CAPTURE_BRC_VBR},
	{"MBR",	CAPTURE_BRC_MBR},
	{"CVBR",CAPTURE_BRC_C_VBR},
	{NULL, }
};



//! 
enum ENCODE_TYPE_BY_RECORD
{
	ENCODE_TYPE_TIM = 0,
	ENCODE_TYPE_MTD = 1,
	ENCODE_TYPE_ALM = 2,
	ENCODE_TYPE_NUM = 3,
	ENCODE_TYPE_SNAP_TIMER = 0,
	ENCODE_TYPE_SNAP_TRIGGER = 1,
};

#define EXTRATYPES 3 //

typedef struct  tagVIDEO_FORMAT
{
	int		iCompression;			/*!<  */	
	int		iResolution;			/*!<  capture_size_t(DVRAPI.H) */	
	int		iBitRateControl;		/*!<  capture_brc_t(DVRAPI.H) */	
	int		iQuality;				/*!<  1-6	*/	
	int		nFPS;					/*!< NTSC/PAL,*/		
	int		nBitRate;				/*!< 0-4096k,*/
	int		iGOP;					/*!< I2-12 */
} VIDEO_FORMAT;

typedef struct  tagAUDIO_FORMAT
{
	int		nBitRate;				/*!< kbps*/	
	int		nFrequency;				/*!< */	
	unsigned char ucLAudioVolumn;   //
	unsigned char ucRAudioVolumn;   //
	unsigned char ucRes[2];
} AUDIO_FORMAT;

//!
typedef struct  tagMEDIA_FORMAT
{
	VIDEO_FORMAT vfFormat;			/*!<  */			
	AUDIO_FORMAT afFormat;			/*!<  */
	VD_BOOL	bVideoEnable;			/*!<  */
	VD_BOOL	bAudioEnable;			/*!<  */	
} MEDIA_FORMAT;

//!
typedef struct tagNET_ENCODE
{
	int  iChannel;
	int iSteamIndex;   
	/*!< 
	 ENCODE_TYPE_BY_RECORD 0
	  ENCODE_TYPE_BY_SUBSTREAM40
	  ENCODE_TYPE_BY_SUBSTREAM4
	*/	
	MEDIA_FORMAT dstFmt;		/*!< */	

} NET_ENCODE;


//!
typedef struct tagCONFIG_ENCODE
{
	MEDIA_FORMAT dstMainFmt[ENCODE_TYPE_NUM];		/*!<  */	
	MEDIA_FORMAT dstExtraFmt[EXTRATYPES];	/*!<  */
	MEDIA_FORMAT dstSnapFmt[ENCODE_TYPE_NUM];		/*!<  */
} CONFIG_ENCODE;

#define MAX_SNAP_NUM 4
/**/
typedef struct tagCONFIG_SNAP
{   
	/**/
	int Enable;
	
	/*6 1  2  3 4 5 6*/
	int SnapQuality;

	/*!< 100
	 500ms5~Max */
       int SnapInterval;
	
	/**/
	int SnapCount;

	/* 0: 1:*/
	int SnapTimerMode;

	/**/
	int TimingInterval;

} CONFIG_SNAP;

typedef TConfig<CONFIG_ENCODE, N_SYS_CH, 32> CConfigEncode;
typedef TConfig<CONFIG_SNAP,N_SYS_CH,32> CConfigSnap;

int getMaxFrame();
int getResolutionMaxFrame(int imgIndex);

int getMaxDefaultFrame(MEDIA_FORMAT& dftFormat);
int getRealCompress(int iCompress);
int getRealImageSize(int imgSize);
int GetImageSize(VD_SIZE *pSize, int imgtype);
int GetImageType(const VD_SIZE *pSize);

int getImageBitRate(int imageType, int frames, int &minBitRate, int&maxBitRate);
int getEncodeMaxBitRate(int resolution, int compression);

uint calculatePower(uchar imgtype, uchar frame);

uint getChannelPower(CONFIG_ENCODE* pConfig);

int GetStreamPower(CONFIG_ENCODE* pConfig, uint type);

//DSP.
uint getChannelRemainedPower(CONFIG_ENCODE *pConfig, int iChannel);

int VD_round(int value, int divisor);


// 
typedef struct tagCONFIG_AUDIOIN_FORMAT
{
	uint BitRate;			/**< kbps192kbps128kbps*/
	uint SampleRate; 		/**< Hz44100Hz*/
	uint SampleBit;  		/*!<  */
	int  EncodeType;  		/*!< audio_encode_type */
	uint AudioSourceType;  	/*!< 01mic *///audio qjwang 091029
	uint Silence;			///<  1-- 0--
	int	 PlayAudioEnable;	///< 
	int  DisplayAudioEnable;///< 
	uint LAudioVolumn;   //
	uint RAudioVolumn;   //
	uint LongtimeBeepEnable;///
	uint AudioOutVolumn;   //
	uint AudioOutEnable;     // 0-- 1--
	uint AudioInEnable;      // 0-- 1--
	uint AudioOutExternal;   // 0-- 1--  //false: Internal true:  external
	uint AudioInExternal;    // 0-- 1--
	uint AudioInVolumn;   //
} CONFIG_AUDIOIN_FORMAT;
typedef TConfig<CONFIG_AUDIOIN_FORMAT, 2, 4> CConfigAudioInFormat;


enum AudioOutMode
{
	AO_INTERNAL=0,		//0-
	AO_EXTERNAL,	    //1-
	AUDIOOUT_MAX
};

static ENUM_MAP em_AudioOut[] = 
{
	{"Internal Connection", AO_INTERNAL},
	{"External Connection",  AO_EXTERNAL},
	{NULL, },
};

enum AudioInMode
{
	AI_INTERNAL=0,		//0-
	AI_EXTERNAL,	    //1-
	AUDIOIN_MAX
};

static ENUM_MAP em_AudioIn[] = 
{
	{"Internal Connection", AI_INTERNAL},
	{"External Connection",  AI_EXTERNAL},
	{NULL, },
};


// 
typedef struct tagCONFIG_VOICE_PROMPTS
{
    int     Enable;             ///< 
    char    WelcomeName[64];    ///< 
    char    AlarmName[64];      ///<     
} CONFIG_VOICE_PROMPTS;
typedef TConfig<CONFIG_VOICE_PROMPTS, 1, 4> CConfigVoicePrompts;


typedef struct
{
	unsigned short usTotal;  //total channel number []
	unsigned short usIndex;  //which channel's information []
}RV_DEV_CHANNEL;

typedef struct
{
    int type;
	int len;
}sSubType;

#ifdef _2761_EXCEPTION_CHK_
typedef  struct _encoder_detecte_   
{
	unsigned char bEnable;
	unsigned char Res[15] ;
}ENCODER_DETCETE;
typedef TConfig<ENCODER_DETCETE, 1, 4> CConfigEncoderDetect;

#endif


#endif //__CONFIG_GROUP__

