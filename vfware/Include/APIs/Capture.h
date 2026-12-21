/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Capture.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __PAL_CAPTURE_H__
#define __PAL_CAPTURE_H__

#include "Types.h"
#ifdef __cplusplus
extern "C" {
#endif

/// \defgroup CaptureAPI API Capture
/// Memory
///	\n :
/// \code
///    ============================================
///                   	|                            
///             CaptureCreate             
///       +-----------|------------------+         
///       |     CaptureSetVstd         CaptureGetChannels
///		  |				|                CaptureGetDspInfo,
///       |   	CaptureSetFormat		CaptureGetCaps,
///    	  |	CaptureSetPacketPolicy	CaptureGetExtCaps      
///       |           	|           	CaptureSetTime   	 
///       |     CaptureStart     		CaptureSetTitle   
///       | +---------|          		CaptureSetCover   
///       | |  CaptureGetBuffer  		CaptureSetVolume  
///       | | CaptureForceIFrame 	CaptureSynchronize
///       | |  CaptureGetVolume          |         
///       | +---------|                  |         
///       |      CaptureStop             |         
///       +-----------|------------------+         
///           CaptureDestroy                       
///                   |                            
///    ============================================


/// 
enum capture_channel_t {
	CHL_MAIN_T = 0,		///< 		1 
	CHL_2END_T = 1,		///< 		2 
	CHL_3IRD_T = 2,		///< 		3 
	CHL_4RTH_T = 3,		///< 		4 
	CHL_JPEG_T = 4,		///< 		JPEG 
	CHL_FUNCTION_NUM
};

/// 
enum capture_start_t {
	CAPTURE_START_VIDEO = 1,	///< 
	CAPTURE_START_AUDIO = 2		///< 
};

/// 
enum capture_comp_t {
	CAPTURE_COMP_DIVX_MPEG4,	///< DIVX MPEG4
	CAPTURE_COMP_MS_MPEG4,		///< MS MPEG4
	CAPTURE_COMP_MPEG2,			///< MPEG2
	CAPTURE_COMP_MPEG1,			///< MPEG1
	CAPTURE_COMP_H263,			///< H.263
	CAPTURE_COMP_MJPG,			///< MJPG
	CAPTURE_COMP_FCC_MPEG4,		///< FCC MPEG4
	CAPTURE_COMP_H264,			///< H.264
	CAPTURE_COMP_H265,
	CAPTURE_COMP_H264H,  //<H.264+
	CAPTURE_COMP_H265H,  //<H.265+
	CAPTURE_COMP_NR				///< 
};

/// 
enum capture_brc_t {
	CAPTURE_BRC_CBR,			///< 
	CAPTURE_BRC_VBR,			///< 
	CAPTURE_BRC_MBR,			///< 
	CAPTURE_BRC_C_VBR,
	CAPTURE_BRC_NR				///< 
};

/// 
/// \noteRecord.cpp
#if 0
enum capture_size_t {
	CAPTURE_SIZE_D1,		///< 704*576(PAL)	704*480(NTSC)
	CAPTURE_SIZE_HD1,		///< 704*288(PAL)	704*240(NTSC)
	CAPTURE_SIZE_H1080P,	///< 944*1080
	CAPTURE_SIZE_CIF,		///< 352*288(PAL)	352*240(NTSC)
	CAPTURE_SIZE_QCIF,		///< 176*144(PAL)	176*120(NTSC)
	CAPTURE_SIZE_VGA = 5,	///< 640*480(PAL)	640*480(NTSC)
	CAPTURE_SIZE_QVGA,		///< 320*240(PAL)	320*240(NTSC)
	CAPTURE_SIZE_H3M,		///< 960*1440
	CAPTURE_SIZE_H4M,		///< 1280*1440
	CAPTURE_SIZE_NR = 9,	///< 
	CAPTURE_SIZE_ND1 = 9,	///< 240*192
	CAPTURE_SIZE_960H,		///< 928*576
	CAPTURE_SIZE_720P,		///< 1280*720
	CAPTURE_SIZE_1_3M,		///< 1280*960
	CAPTURE_SIZE_UXGA,		///< 1600*1200
	CAPTURE_SIZE_1080P,		///< 1920*1080
	CAPTURE_SIZE_WUXGA = 15,///< 1920*1200
	CAPTURE_SIZE_4M,		///< 2560*1440
	CAPTURE_SIZE_3M,		///< 2304*1296
	CAPTURE_SIZE_5M,		///< 2592x1944
	CAPTURE_SIZE_6M,		///< 3072x2048
	CAPTURE_SIZE_8M = 20,	///< 3840*2160
	CAPTURE_SIZE_4K,		//4096*2160
	CAPTURE_SIZE_8K,		//7680*4320
	CAPTURE_SIZE_2880_1620, //2880*1620
	CAPTURE_SIZE_360P,	//640*360
	CAPTURE_SIZE_EXT_NR = 26,//CAPTURE_SIZE_WJA_NR
};
#else
enum capture_size_t {
	CAPTURE_SIZE_D1,		///< 704*576(PAL)	704*480(NTSC)
	CAPTURE_SIZE_HD1,		///< 704*288(PAL)	704*240(NTSC)
	CAPTURE_SIZE_H1080P,	///< 944*1080
	CAPTURE_SIZE_CIF,		///< 352*288(PAL)	352*240(NTSC)
	CAPTURE_SIZE_QCIF,		///< 176*144(PAL)	176*120(NTSC)
	CAPTURE_SIZE_VGA = 5,	///< 640*480(PAL)	640*480(NTSC)
	CAPTURE_SIZE_QVGA,		///< 320*240(PAL)	320*240(NTSC)
	CAPTURE_SIZE_H3M,		///< 960*1440
	CAPTURE_SIZE_H4M,		///< 1280*1440
	CAPTURE_SIZE_NR = 9,	///< 
	CAPTURE_SIZE_ND1 = 9,	///< 240*192
	CAPTURE_SIZE_960H,		///< 928*576
	CAPTURE_SIZE_720P,		///< 1280*720
	CAPTURE_SIZE_1_3M,		///< 1280*960
	CAPTURE_SIZE_UXGA,		///< 1600*1200
	CAPTURE_SIZE_1080P,		///< 1920*1080
	CAPTURE_SIZE_WUXGA = 15,///< 1920*1200
	CAPTURE_SIZE_4M,		///< 2560*1440
	CAPTURE_SIZE_3M,		///< 2304*1296
	CAPTURE_SIZE_5M,		///< 2592x1944
	CAPTURE_SIZE_6M,		///< 3072x2048
	CAPTURE_SIZE_8M = 20,	///< 3840*2160
	CAPTURE_SIZE_H5M,		///< 1296*1944
	CAPTURE_SIZE_4K,		//4096*2160
	CAPTURE_SIZE_8K,		//7680*4320
	CAPTURE_SIZE_2560_1536, //2560*1536
	CAPTURE_SIZE_2560_1920, //2560*1920
	CAPTURE_SIZE_2880_1620, //2880*1620
	CAPTURE_SIZE_360P,	//640*360	
	CAPTURE_SIZE_2688_1520,	//2688*1520
	CAPTURE_SIZE_3200_1800,	//3200*1800 SC635HAI
	CAPTURE_SIZE_EXT_NR,//CAPTURE_SIZE_WJA_NR
};


#endif
/// 
typedef struct CAPTURE_CAPS
{
	/// capture_comp_t
	/// 10
	unsigned int Compression;

	/// capture_brc_t
	/// 10
	unsigned int BitRateControl;

	/// capture_size_t
	/// 10
	unsigned int ImageSize;

	/// capture_start_t
	/// 10
	unsigned int Media;

	/// 
	int CoverBlocks;

	/// 
	int Reserved;

	/// 
	int	TitleCount;

	///  0-1- 
	///  2-
	///   
	int	RegionCover;
} CAPTURE_CAPS;

/// 
typedef struct CAPTURE_FORMAT
{
	unsigned char	Compression;		///< capture_comp_t 
	unsigned char	BitRateControl; 	///< capture_brc_t 
	unsigned char	ImageSize; 			///< capture_size_t 
	unsigned char	ImageQuality;		///< 1-6,
	unsigned char	FramesPerSecond;	///< PAL1-25/NTSC1-30/ 
	unsigned char	AVOption;			///<  
	unsigned short	BitRate;			///< Kbps
	unsigned int	GOP; 				///< 4999
	unsigned char	FramesPerMinute;	///< 
	unsigned char	reserved[2]; 		///< 
} CAPTURE_FORMAT;


/// 
typedef struct CAPTURE_TITLE_PARAM
{
	/// CaptureGetCaps0
	/// width height raster
	int		index;

	/// 0-1-
	int		enable;

	/// x8(CIF)
	unsigned short	x;		

	/// y(CIF)
	unsigned short	y;
	
	/// 8					
	unsigned short	width;		

	/// 
	unsigned short	height;		

	/// 160xAABBGGRRA(Alpha)
	/// text color, rgba 8:8:8:8	
	unsigned int	fg_color;
	
	/// 160xAABBGGRRA(Alpha)
	/// background color, rgba 8:8:8:8	
	unsigned int	bg_color;

	/// 018
	/// 8
	/// 
	unsigned char	*raster;
}CAPTURE_TITLE_PARAM;
typedef struct CAPTURE_TITLE_PARAM_V2
{
	//0123
	int		index;

	/// 0-1-
	int		enable;

	/// x8(CIF)
	unsigned short	x;		

	/// y(CIF)
	unsigned short	y;

	/// 8
	unsigned short	width;		

	/// 8
	unsigned short	height;	

	/// 160xAABBGGRRA(Alpha)
	/// text color, rgba 8:8:8:8	
	unsigned int	fg_color;

	/// 160xAABBGGRRA(Alpha)
	/// background color, rgba 8:8:8:8	
	unsigned int	bg_color;

	//GraphicsColorFormat
	unsigned int    color_format;

	/// color_formatgraphicsColorRGB555
	/// pixel
	///  (width * height * 2)
	/// pixelNULLindex0
	unsigned char	pixel[64];

}CAPTURE_TITLE_PARAM_V2;


/// 
typedef struct CAPTURE_DSPINFO 
{
	unsigned int	nMaxEncodePower;	///< DSP 
	unsigned short	nMaxSupportChannel;	///< DSP 
	unsigned short	bChannelMaxSetSync;	///< DSP  0-, 1 -
}CAPTURE_DSPINFO, *PCAPTURE_DSPINFO;

/// 
///  
/// 2: 1 - uiImageSizePerChannel 2 - uiMaxPowerPerChannel
/// 
/// 3: 1 - uiExImageSizePerChannel 2 - uiMaxPowerPerChannel
/// 3 - uiExImageSizePerChannelEx
/// iChannelMaxSetSync 1 - 
typedef struct CAPTURE_CHANNEL_ABILITY
{
	unsigned int uiMaxPower;  ///< 
	unsigned int uiImageSize;  ///< 
	unsigned int uiExImageSize;  ///< 
	unsigned int uiExImageSizeEx[CAPTURE_SIZE_EXT_NR]; ///< 
	unsigned int uiResverd[8];
}CAPTURE_CHANNEL_ABILITY;

typedef struct CAPTURE_DSPINFO_V2
{
	CAPTURE_CAPS Caps;          ///< 
	unsigned int uiMaxEncodePower;      ///< 
	unsigned int uiMaxBps;              ///< Kbps
	int  iChannelMaxSetSync;    ///<  0-, 1 -
	int	 nMaxSupportChannel;	    ///< DSP 
	unsigned int uiMaxDecodePower;    ///< DSP 
	unsigned int uiStream;           ///< 
	CAPTURE_CHANNEL_ABILITY DspAbility[32];
	unsigned int uiResverd[16];
}CAPTURE_DSPINFO_V2;

/// 
typedef struct CAPTURE_EXT_STREAM
{
	unsigned int ExtraStream;						///< channel_t
	unsigned int CaptureSizeMask[CAPTURE_SIZE_EXT_NR];	///< 
}CAPTURE_EXT_STREAM, *pCAPTURE_EXT_STREAM;	

/// 
typedef struct CAPTURE_CHNINFO 
{
	unsigned int	nOrgChannel;	///< 
	unsigned int	nCustomChannel;	///< 
	unsigned int    nRes[8];
}CAPTURE_CHNINFO, *PCAPTURE_CHNINFO;

struct VIDEO_COVER_PARAM;

/// DSPGBELB2.0
///
int CaptureGetDspInfo(CAPTURE_DSPINFO *pDspInfo);

//! 
int CaptureGetDspInfoV2(CAPTURE_DSPINFO_V2 *pDspInfo);


/// 1
/// 
/// \return
int CaptureGetChannels(void);


/// 
/// 
/// \param [out] pCaps CAPTURE_CAPS
/// \retval 0  
/// \retval 0  
int CaptureGetCaps(CAPTURE_CAPS * pCaps);


/// CaptureGetCaps
///  
/// 
/// \param [out] pCaps CAPTURE_CAPS
/// \retval 0  
/// \retval 0  
int CaptureGetExtCaps(CAPTURE_EXT_STREAM *pCaps);


/// 
/// 
/// \param [in] channel 
/// \retval 0 
/// \retval 0 
int CaptureCreate(int channel);


/// 
/// 
/// \param [in] channel 
/// \retval 0 
/// \retval 0 
int CaptureDestroy(int channel);


///     
/// 
void CaptureSynchronize(void);


/// 
/// 
/// \param [in]  channel 
/// \param [in]  dwStandard video_standard_t
/// \retval 0  
/// \retval 0  
int CaptureSetVstd(int channel,unsigned int dwStandard);	


/// 
/// 
/// \param [in] channel 
/// \param [in] pTime SYSTEM_TIME
/// \param [in] datefmt date_fmt
/// \param [in] datespc date_spec
/// \param [in] timefmt time_fmt
/// \retval 0  
/// \retval 0  
int CaptureSetTime(int channel, const SYSTEM_TIME * pTime, int datefmt,int datespc,int timefmt);


/// 
/// 
/// \param [in] channel 
/// \param [in] pParam CAPTURE_TITLE_PARAM
/// \retval 0  
/// \retval 0  
int CaptureSetTitle(int channel, CAPTURE_TITLE_PARAM *pParam);

int CaptureSetTitleV2(int channel, int streamType, CAPTURE_TITLE_PARAM_V2 *pParam);

/// 
/// 
/// \param [in] channel 
/// \param [in] pParam VIDEO_COVER_PARAM
/// \retval 0  
/// \retval 0  
int CaptureSetCover(int channel,int index, struct VIDEO_COVER_PARAM *pParam);



/// 
/// 
/// \param [in] channel 
/// \param [in] dwLVolume 0-100
/// \param [in] dwRVolume 0-100
/// \retval 0  
/// \retval 0  
int CaptureSetVolume(int channel, unsigned int dwLVolume, unsigned int dwRVolume);


/// I 
/// 
/// \param [in] channel 
/// \param [in] dwType
/// \retval 0  
/// \retval 0  
int CaptureForceIFrame(int  channel, unsigned int dwType);

/// 
/// 
/// \param [in] channel 
/// \param [in] dwType
/// \param [in] pFormat CAPTURE_FORMAT
/// \retval 0  
/// \retval 0  
int CaptureSetFormat(int channel, unsigned int dwType, CAPTURE_FORMAT * pFormat);

int CaptureSetEncInfo(int channel, unsigned int dwType, CAPTURE_FORMAT * pFormat);


/// 
/// 
/// 
/// \param [in] channel 
/// \param [in] dwType capture_start_t
/// \retval 0  
/// \retval 0  
int CaptureStart(int  channel, unsigned int dwType);


/// 
/// 
/// \param [in]  channel 
/// \param [in]  dwType
/// \retval 0  
/// \retval 0  
int CaptureStop(int  channel, unsigned int dwType);

///  SD 
/// 
/// \retval 0  
/// \retval <0 
int CapturePausePreview(int channel);

/// 
/// \retval 0  
/// \retval <0 
int CaptureResumePreview(int channel);

#if defined(PLAT_NT98560)
int CaptureFlushList(int channel, unsigned int dwType);
int CaptureSetLivePreview(int channel, int on);
#endif

/// 
/// 
/// 
/// 
/// \param [in] pchannel -1
///        
/// \param [in] pdwType
/// \param [out] phMemory 
///        
/// \return>=0 -1
/// \retval 0  
/// \retval 0  
int CaptureGetBuffer(int *pchannel, unsigned int *pdwType, void* *phMemory);

/// nodes/bytes  NULL
int CaptureListHold(int *nodes, int *bytes);
/// 
void CaptureListDump(void);
/// 
int CaptureShedLists(void);


/// 
/// 
/// \param [in] channel 
/// \param [in] dwMode splitt
/// \param [in] dwIndex 
/// \retval 0  
/// \retval <0  
int CaptureCombine(int channel, unsigned int dwMode, unsigned int dwIndex);

int AI_FaceCaptureCreate(int alg_type);
int AI_FaceCaptureDestroy(int alg_type);
int AI_GetFaceResult(char *state);
int AI_SetFaceReslut(char *state);
int AI_FaceCaptruePosDis(int enable);
///< 
typedef struct 
{
	char   alg_type;    ///<  AI_FACE_ALG_TYPE_E
	char   face_enable; ///< 
	char   panorame_en;  ///< 
	char   cap_type;   ///< : [0-Face; 1-HeadShoulder; 2-Humanoid]
	char   face_rgn_en; ///< 
	char   hs_rgn_en;   ///< 
	char   human_rgn_en; ///< 
	
    int    width_min;
    int    width_max;
    int    height_min;
    int    height_max;
    
    int    yaw_max;
    int    yaw_min;
    int    tilt_max;
    int    tilt_min;
    int    pitch_max;
    int    pitch_min;

    int    optimize_frame; ///< 
    float  expansion;  ///< 
}AI_FACE_CAP_PARAM_S;

int AI_FaceCaptureSetParams(int alg_type, AI_FACE_CAP_PARAM_S * params);


int CaptureSetRoimap(int channel, void *roi_cfg);
void CaptureReapplyRoimap(int channel);

int CaptureJPEGCreate(int channel);

int CaptureHumanDetectCreate(int channel);

int CaptureHumanTrack(int enable);

int CaptureHumanFrame(int enable);

int CaptureHumanFilter(int enable);
int CaptureHumanDetectSetRule(int level, const unsigned int *region, int rows);
int CaptureFaceFrame(int enable);

int CaptureHumanDetectGetState(unsigned int* pData);

/* 98560 BSP  0 */
int CaptureVehicleDetectGetState(unsigned int* pData);

int CaptureHumanConfidence(int confidence);
int CaptureRegionSetParams(int rule_idex, void *invasion);

int CaptureRegionGetParams(int rule_idex, void *invasion);

int CaptureRegionDetectGetState(int rule_idex, unsigned int* pData);

int CaptureRegionSetEnable(unsigned char enable);

int CaptureTripwireSetParams(int rule_idex, void *tripwire);
int CaptureTripwireGetParams(int rule_idex, void *tripwire);
int CaptrueTripwireSetEnable(unsigned char enable);

int CaptureTripwireDetectGetState(int rule_idex, unsigned int* pData);

int CaptureBlindSetParams(void *blind_cfg);

int CaptureBlindGetParams(void *blind_cfg);

int CaptureBlindDetectGetState(unsigned int* pData);

int CaptureCryDetect(int enable);

int CaptureCryDetectGetState(unsigned int* pData);

int CaptureAbnormalSoundDetect(int enable, int level);

int CaptureAbnormalSoundDetectGetState(unsigned int* pData);

int CaptureEbikeDetectGetState(unsigned int* pData);

int CaptureFaceDetectGetState(unsigned int* pData);
int CaptureFaceDetectSetEnable(int enable);
int CaptureFaceRegionSetParams(void *pt4);

int CaptureFlameDetectGetState(unsigned int* pData);

int CaptureGetVpuFrame(const char* outputName);

/* On-demand JPEG. Caller owns one ref and must JpegSnapRelease. max_age_ms 0 forces a new shot. */
typedef struct JpegSnapImage JpegSnapImage;
JpegSnapImage *JpegSnapAcquire(int channel, int max_age_ms, int timeout_ms);
const unsigned char *JpegSnapImageBytes(const JpegSnapImage *img, unsigned int *len);
void JpegSnapRelease(JpegSnapImage *img);

#ifdef __cplusplus
}
#endif

#endif

