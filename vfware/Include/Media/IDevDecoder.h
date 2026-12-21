/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: IDevDecoder.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef _DEV_IDECODER_H_
#define _DEV_IDECODER_H_

#include "APIs/Decoder.h"


/// \defgroup IDevDecoder
/// \code
///    ===========================================
///	
///		GetDecoderChannels
///	
///		IDevDecoder::instance(iChannel)->Start() 
///    ===========================================

/// 
/// \return 0
int GetDecoderChannels(void);

class IDevDecoder
{
public:

    /// 
    /// \param[in] iChannel ,0~GetDecoderChannels()
    /// \return 
    static IDevDecoder* instance(int iChannel);

    /// 
    virtual ~IDevDecoder();

    /// 
    /// \return 0-1
    virtual int Start(void) = 0;

    /// 
    /// \return 0-1
    virtual int Stop(void) = 0;

    /// 
    /// \return capture_size_t
    virtual int GetImageSize(void) = 0;

    /// 
    /// \param[in] iPolicy 
    /// \		   5(-2 -1 0 1 2),
    /// \		   -220
    /// \return0-1
    virtual int SetPolicy(int iPolicy) = 0;

    /// ,
    /// \param[in] pvData 
    /// \param[in] iLength 
    /// \param[in] iTimeOut ,5ms
    /// \return 0-1
    virtual int PutBuffer(void *pvData, int iLength, int iTimeOut = 5) = 0;

    virtual int PutMultiBuf(DECODER_BUF_GROUP* pDecoderBuf, int iTimeOut) = 0;
    /// 
    /// \param[in] iTimeOut ,5ms
    /// \return 0
    virtual int GetPutLength() = 0;

    /// 
    /// \param[in] channel 0~DecoderGetChannels()
    /// \param[in] targetDisplayChannel0~15
    /// \retval 0  
    /// \retval !=0  
    virtual int MapChannel(int channel, int targetDisplayChannel) = 0;

    /// 
    /// \param[in] channel 0~DecoderGetChannels()
    /// \retval 0  
    /// \retval !=0  
    virtual int UnmapChannel(int channel) = 0;

    /// map-1
    /// (>=0)
    /// \param[in] channel 0~DecoderGetChannels()
    /// \return -1
    virtual int GetMappedChannel(int channel) = 0;

    /// I
    /// 
    /// \param [in] channel 
    /// \retval 0  
    /// \retval <0  
    virtual int Flush(int iChannel) = 0;
};

#endif//_DEV_IDECODER_H_

