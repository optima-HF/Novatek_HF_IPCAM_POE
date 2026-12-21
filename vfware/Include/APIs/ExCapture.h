/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: ExCapture.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __EXPANDED_CAPTURE_API_H__
#define __EXPANDED_CAPTURE_API_H__


#ifdef __cplusplus
extern "C" {
#endif

/// \defgroup ExcaptureAPI API Excapture
/// 
///	\n :
/// \code
///    =================================
///                   |                 
///            *ExCaptureGetCaps        
///                   |                 
///             ExCaptureCreate         
///       +-----------|     
///       |      ExCaptureSetVstd       
///       |     ExCaptureSetEncode      
///       |      ExCaptureSetSize       
///       |    ExCaptureSetQuality      
///       |      ExCaptureSetFrame      
///       |           |          	 
///       |     ExCaptureStart    
///       | +---------|          
///       | |  ExCaptureGetBuffer 
///       | | ExCaptureGetBufferSize 
///       | +---------|                 
///       |      ExCaptureStop          
///       +-----------|
///           ExCaptureDestory          
///                   |                 
///    =================================
/// \endcode
/// @{



/// 
/// 
/// \param [in] channel 
/// \retval <0 
/// \retval 0 
int ExCaptureCreate(int channel);


/// 
/// 
/// \param [in] channel 
/// \retval <0 
/// \retval 0 
int ExCaptureDestory(int channel);


/// 
/// 
/// \param [in] dwFlags capture_start_t
/// \retval 0  
/// \retval <0  
int ExCaptureStart(unsigned int dwFlags);


/// 
/// 
/// \param 
/// \retval 0  
/// \retval <0  
int ExCaptureStop(void);


/// 
/// 
/// \param [in]  dwStandard video_standard_t
/// \retval 0  
/// \retval <0  
int ExCaptureSetVstd(unsigned int dwStandard);	


/// 
/// 
/// \param [out]  pCount 
/// \retval 0  
/// \retval <0  
int ExCaptureGetBufferSize (unsigned int * pCount);


/// 
/// 
/// \param [in] pBuffer 
/// \param [in] dwCount 
/// \retval 0  
/// \retval <0  
int ExCaptureGetBuffer (unsigned char * pBuffer, unsigned int dwCount);


/// 
typedef struct EXCAPTURE_CAPS
{
	int Enable;			///< 
} EXCAPTURE_CAPS;

/// 
/// 
/// \param [out]  pCaps EXCAPTURE_CAPS
/// \retval 0  
/// \retval <0  
int ExCaptureGetCaps(EXCAPTURE_CAPS * pCaps);


/// I
int ExCaptureForceIFrame(int channel);


/// 
int ExCaptureSetEncode(int iChannel, int iEncode);
 

/// 
int ExCaptureSetSize(int iChannel, int iSize);


///   	1-6 
int ExCaptureSetQuality(int iChannel, int iQuality);


///   	1 2 3 6 12 25
int ExCaptureSetFrame(int iChannel, int iFrame);

/// @} end of group

#ifdef __cplusplus
}
#endif

#endif //__EXPANDED_CAPTURE_API_H__

