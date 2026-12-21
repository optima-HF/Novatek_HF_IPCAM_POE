/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Audio.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __PAL_AUDIO_H__
#define __PAL_AUDIO_H__

#ifdef __cplusplus
extern "C" {
#endif
	
/// \defgroup AudioOutAPI API Audio Output 
/// 
/// \n :
/// \code
///    ===============================================
///               |
///          AudioCreate
///               |------------+------------------+
///               |            |                  |  
///               |      AudioOutSetFormat        | 
///               |            |                  |
///               |      AudioOutStart            |	
///        AudioSwitch         |--------------+   |
///               |      AudioOutPutBuf       |   |
///               |            |--------------+   |
///               |        AudioOutStop           |
///               |            |                  |
///               |------------+------------------+
///          AudioDestory
///               |
///    ===============================================
/// \endcode
/// @{

/// 
enum audio_switch_t{
	AUDIO_SWITCH_MONITOR,	///< 
	AUDIO_SWITCH_PLAY,		///< 
	AUDIO_SWITCH_MUTE		///< 
};

/// 
///
/// \param 
/// \retval <0 
/// \retval 0 
int AudioCreate(void);

/// 
///
/// \param 
/// \retval <0 
/// \retval 0 
int AudioDestory(void);


/// 
///
/// \param [in] dwType 
/// \param [in] dwChannel 
/// \retval 0  
/// \retval <0  
int AudioSwitch(unsigned int dwType, unsigned int dwChannel);

/// 
///
/// \param 
/// \return>0 
/// \retval 0 
int AudioOutStart(void);

/// 
///
/// \param 
/// \return>0 
/// \retval 0 
int AudioOutStop(void);

/// 
///
/// \param [in] src 
/// \param [in] size 
/// \return>=0 
/// \retval <0 -2-
int AudioOutPutBuf(unsigned char *src, int size);

/// 
///
/// \param [in] coderType 
/// \return>0 
/// \retval 0 
int AudioOutSetFormat(int coderType);

///< /,state 0-,1- setOrGet 0-,1-, mark: 0- 1-
int AudioOutSetOrGetState(int state, int setOrGet, int mark);

///<  /, mode 0-, 1-,AudioOutSetOrGetState
int AudioOutSetSwitch(int mode);

///< ,volume 0-100
int AudioOutSetVolume(int volume);

///<  / , mode 0-, 1-
int AudioInSetSwitch(int mode);

///< / mic, state 0-, 1-
int AudioInSetState(int state);

///< 
int AudioInIsEnabled(void);

///< 
int AudioOutClearBuffer();

///< ,0-,1-
int AudioOutSetType(int type);

/// @}

enum audio_encode_type
{
	NONE = 0,
	G729_8KBIT,
	G726_16KBIT,
	G726_24KBIT,
	G726_32KBIT,
	G726_40KBIT,
	PCM_8TO16BIT,
	PCM_ALAW,
	PCM_ULAW,
	ADPCM8K16BIT,
	ADPCM16K16BIT,
	G711_ALAW,
	MPEG2_LAYER1,
	AMR8K16BIT,
	G711_ULAW,
	IMA_ADPCM_8K16BIT,
	PCM_8K16BIT,
	PCM_16K16BIT,
	AAC_ADTS
};

typedef struct tagAUDIOIN_FORMAT
{
	unsigned int	BitRate;		///< kbps192kbps128kbps
	unsigned int	SampleRate;		///< Hz44100Hz
	unsigned int	SampleBit;		///< 
	int		EncodeType;		///< audio_encode_type
} AUDIOIN_FORMAT;


typedef struct tagAUDIOIN_CAPS
{
       /* 
       1line in 2 mic in */
       unsigned char ucAudioInType;
       //!, ucRes[2]
       //!1- 0-
       unsigned char  ucRes[3];
} AUDIOIN_CAPS;

/// 
/// \param [in] pFormat 
/// \param [in] iMax 
/// \return 0 
/// \return < 0 
int AudioGetFormat(AUDIOIN_FORMAT* pFormat, int iMax);


//////////////////////////////////////////////////////////////////////////////
/// \defgroup AudioInAPI API Audio Input
/// 
/// \n :
/// \code
///    =========================================
///                   |                         
///      *AudioInGetChannels,AudioInGetCaps      
///                   |                         
///              AudioInCreate                  
///       +-----------|----------------+        	 
///       |     AudioInSetFormat       |        	
///       +-----------|                |        	 
///       |      AudioInStart          |        	 
///       | +---------|         AudioInSetVolume
///       | |  AudioInGetBuffer        |        	 
///       | +---------|                |           	
///       |      AudioInStop           |         	
///       +-----------|----------------+         	
///             AudioInDestroy                  
///                   |                         
///    =========================================
/// \endcode
/// @{

/// , AudioIn
///
/// \param 
/// \return
int AudioInGetChannels(void);


/// 
///
/// \param [in] iChannel 
/// \retval <0 
/// \retval 0 
int AudioInCreate(int iChannel);


/// 
///
/// \param [in] iChannel 
/// \retval <0 
/// \retval 0 
int AudioInDestroy(int iChannel);


/// 
///
/// \param [in] iChannel 
/// \retval <0 
/// \retval 0 
int AudioInStart(int iChannel);


/// 
///
/// \param [in] iChannel 
/// \retval <0 
/// \retval 0 
int AudioInStop(int iChannel);


/// 
/// 
///
/// \param [in] iChannel -1
/// \param [in] pBuffer 
/// \param [in,out] pdwCount 
/// \param [in] dwTimeout 0
/// \return>=0 -1
/// \retval 0  
/// \retval <0  
int AudioInGetBuffer(int iChannel, unsigned char* pBuffer, unsigned int* pdwCount, unsigned int dwTimeout,int raw);

/// G711a/u
///
/// \retval  HD_AUDIO_CODEC
int AudioGetEncFormatType(void);

/// 
///
/// \param [in] iChannel 
/// \param [in] pFormat AUDIOIN _FORMAT
/// \retval 0  
/// \retval <0  
int AudioInSetFormat(int iChannel, AUDIOIN_FORMAT * pFormat);

/// 
///
/// \param [in] iChannel 
/// \param [in] pFormat AUDIOIN _FORMAT
/// \retval 0  
/// \retval <0  
int AudioInGetFormat(int iChannel, AUDIOIN_FORMAT * pFormat);

/// 
///
/// \param [in] iChannel 
/// \param [in] dwLVolume 0-100
/// \param [in] dwRVolume 0-100
/// \retval 0  
/// \retval <0  
int AudioInSetVolume(int iChannel, unsigned int dwLVolume, unsigned int dwRVolume);


/// 
///
/// \param [out] pCaps AUDIOIN_CAPS
/// \retval 0  
/// \retval <0  
int AudioInGetCaps(AUDIOIN_CAPS * pCaps);

///< ,
///< bufIn:,,inLength-
///< bufOut:,,outLength-
///< formatMode:0-pcm_2_g711A, 1-pcm_2_g711U, 2-g711A_2_pcm, 3-g711U_2_pcm
///< retval 
///< retval <0  
int AudioConvertFormat(unsigned char *bufIn, int inLength, unsigned char *bufOut, int outLength, int formatMode);

///< ,
///< iChannel -1
///< bufOut 
///< outLength ,2560
///< retval 
///< retval <0  
int AudioInGetRawBuffer(int iChannel, unsigned char *bufOut, int outLength);

/// @} end of group

#ifdef __cplusplus
}
#endif

#endif
