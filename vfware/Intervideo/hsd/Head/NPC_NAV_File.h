/*----------------------------------------------------------------------------
 * Copyright(c)  :  NPC CORPORTAION All Rights Reserved                       
 * FileName      :  NPC_NAV_File.h
 * Version       :  1.1
 * Author        :  CCH
 * DateTime      :  2012-02-21
 * Description   :  NAV
 *----------------------------------------------------------------------------*/

#ifndef __NPC_NAV_FILE_H
#define __NPC_NAV_FILE_H

#include "../Head/NPC_TypeDef.h"


//--------------------------------------------------------------------------------

#define NPC_D_NAV_DEF_CM_VEDIO_PARAMS_BUFSIZE					64								//
#define NPC_D_NAV_DEF_CM_AUDIO_PARAMS_BUFSIZE					64								//


//--------------------------------------------------------------------------------

typedef struct _NPC_S_NAV_AV_FORMAT
{
	NPC_BOOL							bVedioFlag;												//TRUEFALSE
	NPC_BOOL							bAudioFlag;												//TRUEFALSE

	NPC_INT								iVedioCodecId;											//01H2642MPEG43H263
	NPC_USHORT							usVedioWidth;											//
	NPC_USHORT							usVedioHeight;											//
	NPC_INT								iVedioBitRate;											//0
	NPC_INT								iVedioFrameRate;										//0
	NPC_CHAR							sVedioParams[NPC_D_NAV_DEF_CM_VEDIO_PARAMS_BUFSIZE];	//BASE64H264SPSPPS

	NPC_INT								iAudioCodecId;											//0116PCM2G711A3G711U4G721
	NPC_INT								iAudioSampleRate;										//
	NPC_INT								iAudioChNum;											//12
	NPC_CHAR							sAudioParams[NPC_D_NAV_DEF_CM_AUDIO_PARAMS_BUFSIZE];	//

} NPC_S_NAV_AV_FORMAT, *PNPC_S_NAV_AV_FORMAT;


//--------------------------------------------------------------------------------
#ifdef __cplusplus
extern "C"
{
#endif

#if 0
//NAV
NPC_API_INTER	NPC_HANDLE	NPC_F_NAV_CreateFile(
	IN		PNPC_CHAR						in_pFileName,				//
	IN		NPC_INT							in_iDevVendor,				//
	IN		NPC_INT							in_iRecCodecFormat,			//0tRecFormatSDK
	IN		PNPC_S_NAV_AV_FORMAT			in_pRecFormat,				//
	IN		NPC_DWORD						in_dwTimestampRef,			//90000
	IN		PNPC_CHAR						in_pRecBeginTime			//YYYY-MM-DD HH:MM:SS
	);

//NAV
NPC_API_INTER	NPC_HANDLE	NPC_F_NAV_OpenFile(
	IN		PNPC_CHAR						in_pFileName,				//
	OUT		PNPC_INT						out_pDevVendor,				//
	OUT		PNPC_INT						out_pRecCodecFormat,		//0tRecFormatSDK
	OUT		PNPC_S_NAV_AV_FORMAT			out_pRecFormat,				//
	OUT		PNPC_DWORD						out_pTimestampRef,			//90000
	OUT		PNPC_CHAR						out_pRecBeginTime,			//YYYY-MM-DD HH:MM:SS
	OUT		PNPC_CHAR						out_pRecEndTime,			//YYYY-MM-DD HH:MM:SS
	OUT		PNPC_DWORD						out_pRecTimeLen				//
	);

//NAV
NPC_API_INTER	NPC_VOID	NPC_F_NAV_CloseFile(
	IN		NPC_HANDLE						in_hNavFile					//NAV
	);


NPC_API_INTER	NPC_BOOL	NPC_F_NAV_AddMediaData(
	IN		NPC_HANDLE						in_hNavFile,				//NAV
	IN		NPC_INT							in_iMediaType,				//01
	IN		NPC_CHAR						in_cFrameType,				//‘I’‘P’‘B’
	IN		NPC_DWORD						in_dwTimestamp,				//
	IN		NPC_DWORD						in_dwRecOffsetTime,			//
	IN		PNPC_BYTE						in_pMediaDataBuf,			//
	IN		NPC_INT							in_iMediaDataLen			//
	);


NPC_API_INTER	NPC_BOOL	NPC_F_NAV_ReadMediaData(
	IN		NPC_HANDLE						in_hNavFile,				//NAV
	OUT		PNPC_INT						out_pMediaType,				//01
	OUT		PNPC_CHAR						out_pFrameType,				//‘I’‘P’‘B’
	OUT		PNPC_DWORD						out_pTimestamp,				//
	OUT		PNPC_DWORD						out_pRecOffsetTime,			//
	OUT		PNPC_BYTE*						out_ppMediaDataBuf,			//
	OUT		PNPC_INT						out_pMediaDataBufSize,		//
	OUT		PNPC_INT						out_pMediaDataLen			//
	);


NPC_API_INTER	NPC_BOOL	NPC_F_NAV_JumpCurPos(
	IN		NPC_HANDLE						in_hNavFile,				//NAV
	IN		NPC_DWORD						in_dwRecOffsetTime			//
	);


NPC_API_INTER	NPC_BOOL	NPC_F_NAV_UpdateFileHead_RecEndTime(
	IN		NPC_HANDLE						in_hNavFile,				//NAV
	IN		PNPC_CHAR						in_pRecEndTime,				//YYYY-MM-DD HH:MM:SS
	IN		NPC_DWORD						in_dwRecTimeLen				//
	);

//TRUEFALSE
NPC_API_INTER	NPC_BOOL	NPC_F_NAV_CheckFileIfEnd(
	IN		NPC_HANDLE						in_hNavFile					//NAV
	);


NPC_API_INTER	NPC_VOID	NPC_F_NAV_ReleaseBuf(
	INOUT	PNPC_BYTE*						inout_ppDataBuf				//
	);
#endif

#ifdef __cplusplus
}
#endif


#endif

