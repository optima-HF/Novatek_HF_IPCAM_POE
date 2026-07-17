/*----------------------------------------------------------------------------
 * Copyright(c)  :  NPC CORPORTAION All Rights Reserved                       
 * FileName      :  NPC_FILECAM_Sdk.h
 * Version       :  1.1
 * Author        :  CCH
 * DateTime      :  2011-08-24
 * Description   :  NPC
 *----------------------------------------------------------------------------*/

#ifndef __NPC_FILECAM_SDK_H
#define __NPC_FILECAM_SDK_H

#include "../Head/NPC_TypeDef.h"



typedef void(*fNPC_F_FILECAM_SDK_RealDataCallBack)(
	IN		NPC_INT			in_iMediaType,				//01
	IN		PNPC_BYTE		in_pMediaDataBuf,			//
	IN		NPC_INT			in_iMediaDataLen,			//
	IN		NPC_DWORD		in_dwUserData				//
	);



typedef struct _NPC_S_FILECAM_SDK_CH_PARAM
{
	NPC_HANDLE				hFileCam;					//NPC_F_FILECAM_SDK_ConnectFilecam
	NPC_INT					iChNo;						//

	NPC_INT					iFrameRate;					//
	NPC_BOOL				bIfSupportAudio;			//

} NPC_S_FILECAM_SDK_CH_PARAM, *PNPC_S_FILECAM_SDK_CH_PARAM;



//--------------------------------------------------------------------------------
#ifdef __cplusplus
extern "C"
{
#endif

#if 0
//SDK
NPC_API_INTER	NPC_BOOL	NPC_F_FILECAM_SDK_InitSdk();

//SDK
NPC_API_INTER	NPC_VOID	NPC_F_FILECAM_SDK_UninitSdk();


NPC_API_INTER	NPC_HANDLE	NPC_F_FILECAM_SDK_ConnectFilecam(
	IN		PNPC_CHAR						in_pDirName,				//
	OUT		PNPC_INT						out_pChNum					//
	);


NPC_API_INTER	NPC_VOID	NPC_F_FILECAM_SDK_DisconnectFilecam(
	IN		NPC_HANDLE						in_hFileCam					//NPC_F_FILECAM_SDK_ConnectFilecam
	);


NPC_API_INTER	NPC_BOOL	NPC_F_FILECAM_SDK_RealPlay(
	IN		NPC_HANDLE						in_hFileCam,				//NPC_F_FILECAM_SDK_ConnectFilecam
	IN		NPC_INT							in_iChNo,					//
	IN		fNPC_F_FILECAM_SDK_RealDataCallBack		in_cbRealDataCallBack,		//
	IN		NPC_DWORD						in_dwUserData,				//
	OUT		PNPC_S_FILECAM_SDK_CH_PARAM		out_pCamParam				//
	);


NPC_API_INTER	NPC_BOOL	NPC_F_FILECAM_SDK_StopRealPlay(
	IN		NPC_HANDLE						in_hFileCam,				//NPC_F_FILECAM_SDK_ConnectFilecam
	IN		NPC_INT							in_iChNo					//
	);


NPC_API_INTER	NPC_BOOL	NPC_F_FILECAM_SDK_StartTalk(
	IN		NPC_HANDLE						in_hFileCam,				//NPC_F_FILECAM_SDK_ConnectFilecam
	IN		NPC_INT							in_iChNo					//
	);


NPC_API_INTER	NPC_VOID	NPC_F_FILECAM_SDK_StopTalk(
	IN		NPC_HANDLE						in_hFileCam,				//NPC_F_FILECAM_SDK_ConnectFilecam
	IN		NPC_INT							in_iChNo					//
	);


NPC_API_INTER	NPC_BOOL	NPC_F_FILECAM_SDK_InputTalkAudioData(
	IN		NPC_HANDLE						in_hFileCam,				//NPC_F_FILECAM_SDK_ConnectFilecam
	IN		NPC_INT							in_iChNo,					//
	IN		PNPC_BYTE						in_pAudioDataBuf,			//
	IN		NPC_INT							in_iAudioDataLen			//
	);

//I
NPC_API_INTER	NPC_VOID	NPC_F_FILECAM_SDK_RequestForceIFrame(
	IN		NPC_HANDLE						in_hFileCam,				//NPC_F_FILECAM_SDK_ConnectFilecam
	IN		NPC_INT							in_iChNo					//
	);
#endif

#ifdef __cplusplus
}
#endif


#endif

