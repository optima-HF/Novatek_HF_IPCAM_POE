/*----------------------------------------------------------------------------
 * Copyright(c)  :  NPC CORPORTAION All Rights Reserved                       
 * FileName      :  NPC_HLS_TsServer.h 
 * Version       :  1.1
 * Author        :  Johnny
 * DateTime      :  2020-04-09
 * Description   :  HLS
 *----------------------------------------------------------------------------*/

#ifndef __NPC_HLS_TSSERVER_H
#define __NPC_HLS_TSSERVER_H

#include "../Head/NPC_TypeDef.h"

//--------------------------------------------------------------------------------

#ifdef _WIN32
	#ifdef _NPC_HLS_EXPORTS
		#define NPC_HLS_API __declspec(dllexport)
	#else
		#ifdef _NPC_HLS_IMPORT
			#define NPC_HLS_API __declspec(dllimport)
		#else
			#define NPC_HLS_API
		#endif
	#endif
#else
	#define NPC_HLS_API
#endif



typedef struct _S_MEDIA_INFO{
	NPC_INT									bEnaVideo;				//
	NPC_INT									iVideoRate;				//
	NPC_INT									iVideoCode;				//: NPC_D_MON_CSD_CODEC_ID_VEDIO_*

	NPC_BOOL								bEnaAudio;				//
	NPC_INT									iAudioCode;				//NPC_D_MON_CSD_CODEC_ID_AUDIO_*
	NPC_INT									iAudioSample;			//	
	NPC_INT									iAudioChnl;				//  = 1  = 2
	NPC_INT									iAudioRate;				//
}S_MEDIA_INFO,*LPS_MEDIA_INFO;


//---------------------------------------------------------------------
#ifdef __cplusplus
extern "C"
{
#endif

//TS
typedef		NPC_INT	(*PF_HlsMediaCallback)(
	IN		PNPC_VOID						in_pUserData,				//
	IN		PNPC_BYTE						in_pMediaDataBuf,			//
	IN		NPC_DWORD						in_dwMediaDataLen,			//
	IN		NPC_INT64						in_nPts,					//
	IN		NPC_INT64						in_nDts,					//
	IN		NPC_INT							in_iDoType,					//ts0=1=
	IN		NPC_INT64						in_nDuration				//
	);

	
//HLS:TS
NPC_HLS_API NPC_HANDLE	F_HSL_MediaCreate(
	IN	NPC_INT								in_iDoType,					//ts0=1=
	IN	NPC_INT								in_iDuration,				//tsin_iDoType = 1  s
	IN	PF_HlsMediaCallback					in_pHlsMediaCB,				//TS
	IN	PNPC_VOID							in_pHlsMediaUserData,		//TS
	IN	LPS_MEDIA_INFO						in_pMediaInfo				//
	);

//HLS:TS
NPC_HLS_API NPC_VOID	F_HSL_MediaDestroy(
	IN	NPC_HANDLE							in_hHlsHdl					//HLS
	);


//HLS:()
NPC_HLS_API NPC_INT	F_HSL_InputMedia(
	IN	NPC_HANDLE							in_hHlsHdl,					//HLS
	IN	NPC_INT								in_iMediaType,				//:0=1=
	IN	NPC_BOOL							in_bKeyFrame,				//I=TRUE
	IN	NPC_BOOL							in_bEndFlag,				//=TRUE
	IN	PNPC_BYTE							in_pMediaData,				//
	IN	NPC_DWORD							in_dwDataLen,				//
	IN	NPC_ULONG							in_nTimestamp=0				//0
	);

//HLS:, 0=
//PS:I
NPC_HLS_API NPC_INT	F_HSL_SetWorkModel(
	IN	NPC_HANDLE							in_hHlsHdl,					//HLS
	IN	NPC_INT								in_iWorkModel,				//0=1=2=
	IN	NPC_INT								in_iValue					//in_iWorkModel=2
	);

//HLS:, 0=
NPC_HLS_API NPC_INT		F_HSL_GetWorkModel(
	IN	NPC_HANDLE							in_hHlsHdl,					//HLS
	IN	PNPC_INT							out_pWorkModel,				//0=1=2=
	IN	PNPC_INT							out_pValue					//in_iWorkModel=2
	);




#ifdef __cplusplus
}
#endif

#endif
