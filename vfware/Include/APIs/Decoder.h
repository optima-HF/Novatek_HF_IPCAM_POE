//
//  "$Id$"
//
//  Copyright (c)1992-2007, Shanghai VisionDigi Technology CO.LTD.
//  All Rights Reserved.
//
//	Description:	
//	Revisions:		2010-01-12 eric.yu created.
//

#ifndef __DECODER_API_H__
#define __DECODER_API_H__

#include "Types.h"

#ifdef __cplusplus
extern "C" {
#endif
	/// \defgroup DecoderAPI API Capture
	/// Memory
	///	\n :
	/// \code
	///    ============================================
	///                   	|   
	///			    DecoderGetChannels
	///									       |                         
	///                DecoderCreate           |  
	///       +-------------|------------------+         
	///       | DecoderSetAudioVideoEnable     |
	///       |           	|           	   |	 
	///       |        DecoderStart     	   |   
	///       | +-----------|                  |   
	///       | |  DigitCaputurePutBuffer  	   |  
	///       | +-----------|                  |         
	///       |        DecoderStop             |         
	///       +-------------|------------------+         
	///               DecoderDestroy                       
	///                     |                            
	///    ============================================	

/*
/// ,
enum DECODER_POLICY
{
	decoderPolicyMoreRealTime	= -2,	///< 
	decoderPolicyRealTime		= -1,	///< 
	decoderPolicyDefault		= 0,	///< 
	decoderPolicyFluency		= 1,	///< 
	decoderPolicyMoreFluency	= 2,	///< 
};
*/

/// dsp 
typedef struct DECODER_DSPINFO 
{
		int   iChannel;					//
		char sVideoType[8];				//        “MPG4” “ H.264" 4
		int   iVideoWidth;				//
		int   iVideoHeight;				//
		int   iVideoFramesPerSecond;    //
		int   iFramesType;				//   D101
		char sAudioType[8];				//       "NONE" "ADPM" "G711"  
		int   iAudioSampleKRate;		//        8K 16K,816
		int   iKBPS;

}DECODER_DSPINFO, *PDECODER_DSPINFO;

//dsp00
int DecoderGetDspInfo(int iChannel, DECODER_DSPINFO *pDspInfo);

/// 
/// \retval 0
int DecoderGetChannels(void);

///
/// \param [in] iChannel 
/// \retval 0  
/// \retval !=0  
int DecoderCreate(int iChannel);

/// 
int DecoderDestroy(int iChannel);

/// 
/// \param [in] iChannel 
/// \param[in] iPolicy 
/// \		   5(-2 -1 0 1 2),
/// \		   -220
/// \retval 0  
/// \retval !=0  
int DecoderSetPolicy(int iChannel, int iPolicy);

/// 
///int DecoderSetFormat(int iChannel, int imagesize);

/// 
/// \param [in] iChannel 
/// \retval capture_size_t
int DecoderGetImageSize(int iChannel);

/// 
/// \param [in] iChannel 
/// \retval 0  
/// \retval !=0  
int DecoderStart(int iChannel);

///
/// \param [in] iChannel 
/// \retval 0  
/// \retval !=0  
int DecoderStop(int iChannel);

/// 
/// \param [in] iChannel 
/// \param [in] pBuffer	
/// \param [in] iLength	
/// \param [in] iTimeOut ms
/// \retval 0  
/// \retval !=0  
int DecoderPutBuffer(int iChannel, void* pBuffer, int iLength, int iTimeOut);

typedef struct DECODER_BUF_GROUP
{
    uchar   *pu8Addr[32];
    uint   u32Len[32];
    int 	count;	//!
} DECODER_BUF_GROUP;

//!0
int DecodePutMultiBuf(int iChannel, DECODER_BUF_GROUP* pDecoderBuf, int iTimeOut);

/// 
typedef struct DECODER_BLOCK
{
	/// 
	uint		length;
}DECODER_BLOCK;

int DecoderGetBuffer(int channel, DECODER_BLOCK *pBlock);

/// 
/// \param[in] iChannel 0~DecoderGetChannels()
/// \param[in] targetDisplayChannel0~15
/// \retval 0  
/// \retval !=0  
int DecoderMapChannel(int iChannel, int targetDisplayChannel);

/// 
/// \param[in] iChannel 0~DecoderGetChannels()
/// \retval 0  
/// \retval !=0  
int DecoderUnmapChannel(int iChannel);

/// map-1
/// (>=0)
/// \param[in] iChannel 0~DecoderGetChannels()
/// \return -1
int DecoderGetMappedChannel(int iChannel);

//
/// \param [in] iChannel  0~DecoderGetChannels()-1
/// \param [in] iAudioEnable	
/// \param [in] iVideoEnable	
/// \retval 0  
/// \retval !=0  
////create
int  DecoderSetAVEnable(int iChannel,int iAudioEnable,int iVideoEnable);

//
/// \param [in] iChannel  0~DecoderGetChannels()-1
/// \param [out] piAEnable	
/// \param [out] piVEnable	
/// \retval 0  
/// \retval !=0  
int  DecoderGetAVEnable(int iChannel,int *piAEnable,int *piVEnable);

/// I
/// 
/// \param [in] channel 
/// \retval 0  
/// \retval <0  
int DecoderFlush(int iChannel);

#ifdef __cplusplus
}
#endif
#endif//__DECODER_API_H__

