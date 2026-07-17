/*----------------------------------------------------------------------------
 * Copyright(c)  :  NPC CORPORTAION All Rights Reserved                       
 * FileName      :  NPC_DPS_DevProNetServer.h
 * Version       :  1.0
 * Author        :  CCH
 * DateTime      :  2013-07-16
 * Description   :  UMSP
 *----------------------------------------------------------------------------*/

#ifndef __NPC_DPS_DEVPRONETSERVER_H
#define __NPC_DPS_DEVPRONETSERVER_H

#include "../Head/NPC_TypeDef.h"
#include "../Head/NPC_MON_ConsDef.h"
#include "../Head/NPC_DPS_DevProtocolDef.h"
#include "../Head/NPC_PUSH_AlarmInfo.h"


#ifdef _WIN32
	#ifdef _NPC_DPS_DEVPRO_EXPORTS
		#define NPC_DPS_DEVPRO_API __declspec(dllexport)
	#else
		#ifdef _NPC_DPS_DEVPRO_NON
			#define NPC_DPS_DEVPRO_API
		#else
			#define NPC_DPS_DEVPRO_API __declspec(dllimport)
		#endif
	#endif
#else
	#define NPC_DPS_DEVPRO_API
#endif


//-------------------------------------------------------------------------------

#define NPC_D_DPS_MAX_CHANNEL_NUM						64						//
#define NPC_D_DPS_MAX_CH_STREAM_NUM						5						//

//-------------------------------------------------------------------------------

#define NPC_D_DPS_POP_REALPLAY							0x00000001				//
#define NPC_D_DPS_POP_PTZ_CTRL							0x00000002				//
#define NPC_D_DPS_POP_TALK								0x00000004				//
#define NPC_D_DPS_POP_QUERY_FILE						0x00000008				//
#define NPC_D_DPS_POP_BACKPLAY							0x00000010				//
#define NPC_D_DPS_POP_ALARM								0x00000020				//
#define NPC_D_DPS_POP_GET_CONFIG						0x00000040				//
#define NPC_D_DPS_POP_SET_CONFIG						0x00000080				//


//-------------------------------------------------------------------------------

typedef struct _NPC_S_DPS_USER_INFO
{
	NPC_CHAR										sUserName[32];				//
	NPC_CHAR										sUserPwd[32];				//
	NPC_BYTE										ucPopTable[8];				//

	NPC_DWORD										dwGlobalPop;				//NPC_D_DPS_POP_*
	NPC_DWORD										dwChPopTable[NPC_D_DPS_MAX_CHANNEL_NUM];	//NPC_D_DPS_POP_*

} NPC_S_DPS_USER_INFO, *PNPC_S_DPS_USER_INFO;


typedef struct _NPC_S_DPS_DEV_CAP_INFO
{
	NPC_CHAR										sDevType[12];				//DEVIPC
	NPC_CHAR										sDevModel[32];				//
	NPC_CHAR										sSerialNumber[32];			//
	NPC_INT											iVideoChanNum;				//
	NPC_INT											iAudioChanNum;				//
	NPC_INT											iPtzChNum;					//PTZ
	NPC_INT											iAlarmInPortNum;			//
	NPC_INT											iAlarmOutPortNum;			//
	NPC_INT											iDiskNum;					//
	NPC_INT											iSubProtoNum;				//0
	NPC_BOOL										bIfSupportZeroChannel;		//

	NPC_BOOL										bIfSupportRecordBytime;		//
	NPC_BOOL										bIfSupportFileRange;		//

	NPC_BOOL										bIfOpenDoConnCallback;		//
	PNPC_VOID										pDoConnCallback;			//	
	PNPC_VOID										pDoConnUserData;			//	
	
	NPC_CHAR										bEnableSpeedCtl;			//
	NPC_CHAR										bEnableAlarmPushCallback;	//ID
																				//NPC_D_DPS_MSGID_EVENT_E2_GUARD
																				//NPC_D_DPS_MSGID_EVENT_E2_UNGUARD

	NPC_BYTE										bEnableCloudStore;			//
	NPC_BYTE										ucEnableFileDate;			//
	NPC_CHAR										sReserve[56];				//

	///////////////////////////////////////////////////////////////////////////
	// 2.5.4.1JSON
	//JSON=TRUE
	//JSON
	//bIfSupportRecordBytime;		//
	//bIfSupportFileRange;			//	
	//bEnableSpeedCtl;				//	
	//bEnableCloudStore;			//
	//ucEnableFileDate;				//
	NPC_BOOL										bIfResCapReqJson;			//JSON
} NPC_S_DPS_DEV_CAP_INFO, *PNPC_S_DPS_DEV_CAP_INFO;


typedef struct _NPC_S_DPS_CONNECT_INFO
{
	NPC_DWORD										dwLoginID;					//ID
	NPC_INT											iChNo;						//
	NPC_INT											iStreamNo;					//
	
	NPC_INT											iType;						//0=1=
	NPC_INT											iRet;						//0=iType = 0
} NPC_S_DPS_CONNECT_INFO, *PNPC_S_DPS_CONNECT_INFO;
//-------------------------------------------------------------------------------

typedef		NPC_VOID	(*PNPC_F_DPS_ProEventCallback)(
	IN		PNPC_VOID								in_pUserData,				//
	IN		PNPC_BYTE								in_pMsgDataBuf,				//NPC_S_DPS_MSG_HEAD+
	IN		NPC_INT									in_iMsgDataLen				//
	);


typedef		NPC_BOOL	(*PNPC_F_DPS_QueryUserInfoCallback)(
	IN		PNPC_VOID								in_pUserData,				//
	IN		PNPC_CHAR								in_pUserName,				//
	OUT		PNPC_S_DPS_USER_INFO					out_pUserInfo				//
	);

//()
//0:1:2:3:
typedef		NPC_INT	(*PNPC_F_DPS_UserCallbackByCustom)(
	IN		PNPC_VOID								in_pUserData,				//
	IN		PNPC_CHAR								in_pUserName,				//
 	IN		NPC_INT									in_iCltCumNum,				//
 	IN		NPC_INT									in_iCltCumStrLen,			//
 	IN		PNPC_CHAR								in_pCltCumStr,				//
	OUT		PNPC_S_DPS_USER_INFO					out_pUserInfo				//
	);



typedef		NPC_BOOL	(*PNPC_F_DPS_DoConnectCallback)(
	IN		PNPC_VOID								in_pUserData,				//
	OUT		PNPC_S_DPS_CONNECT_INFO					out_pDoConnInfo				//
	);

//-------------------------------------------------------------------------------
#ifdef __cplusplus
extern "C"
{
#endif



NPC_DPS_DEVPRO_API		NPC_HANDLE	NPC_F_DPS_StartDevProNetServer(
	IN		NPC_USHORT								in_usMediaTcpPort,			//TCP
	IN		PNPC_S_DPS_DEV_CAP_INFO					in_pDevCapInfo,				//
	IN		PNPC_F_DPS_ProEventCallback				in_pProEventCallback,		//
	IN		PNPC_VOID								in_pProEventUserData,		//
	IN		PNPC_F_DPS_QueryUserInfoCallback		in_pQueryUserInfoCallback,	//
	IN		PNPC_VOID								in_pQueryUserInfoUserData,	//
	IN		NPC_BOOL								in_bIfDebug=FALSE,			//
	IN		NPC_BOOL								in_bIfShowStreamLog=FALSE,	//
	IN		NPC_BOOL								in_bIfWriteLogToFile=FALSE,	//
	IN		PNPC_CHAR								in_pLogDir=NULL,			//Log.txt
	IN		NPC_USHORT								in_usLogPort=0,				//00
	IN		NPC_INT									in_iPwdMode=0				//SDK01MD5
	);


NPC_DPS_DEVPRO_API		NPC_VOID	NPC_F_DPS_StopDevProNetServer(
	IN		NPC_HANDLE								in_hDevProNetSrv			//
	);


NPC_DPS_DEVPRO_API		NPC_BOOL	NPC_F_DPS_SetUserCallbackByCustom(
	IN		NPC_HANDLE								in_hDevProNetSrv,			//
	IN		PNPC_F_DPS_UserCallbackByCustom			in_pUserCallbackByCustom,	//
	IN		PNPC_VOID								in_pUserByCustomUserData	//
	);

#ifdef NPC_D_ENC
//: 0=1=2=
NPC_DPS_DEVPRO_API		NPC_INT	NPC_F_DPS_SetTransEnc(
	IN		NPC_HANDLE								in_hDevProNetSrv,			//[IN]
	IN		NPC_BOOL								in_bEnableEnc,				//[IN]FALSE=TRUE=
	IN		NPC_INT									in_iTransEncType=0			//[IN]0=,2
	);
#endif
//-------------------------------------------------------------------------------

NPC_DPS_DEVPRO_API		NPC_BOOL	NPC_F_DPS_SendDevProData(
	IN		NPC_HANDLE								in_hDevProNetSrv,			//
	IN		PNPC_BYTE								in_pDevProDataBuf,			//NPC_S_DPS_MSG_HEAD
	IN		NPC_INT									in_iDevProDataLen			//
	);

//512kbps~30Mbps
NPC_DPS_DEVPRO_API		NPC_BOOL	NPC_F_DPS_SetMediaDataBufSize(
	IN		NPC_HANDLE								in_hDevProNetSrv,			//
	IN		NPC_INT									in_iMediaDataBufSize		//
	);

//32kbps~30Mbpsin_iMediaDataBufSize = 0
NPC_DPS_DEVPRO_API		NPC_BOOL	NPC_F_DPS_SetMediaDataBufSizeByCh(
	IN		NPC_HANDLE								in_hDevProNetSrv,			//
	IN		NPC_INT									in_iChNo,					//
	IN		NPC_INT									in_iStreamNo,				//01
	IN		NPC_INT									in_iMediaDataBufSize		//
	);


NPC_DPS_DEVPRO_API		NPC_BOOL	NPC_F_DPS_SetShowRunState(
	IN		NPC_HANDLE								in_hDevProNetSrv,			//
	IN		NPC_BOOL								in_bIfShowRunState			//TRUEFALSETRUE
	);

//I
NPC_DPS_DEVPRO_API		NPC_BOOL	NPC_F_DPS_SetOnlySendIFrameTimeLen(
	IN		NPC_HANDLE								in_hDevProNetSrv,			//
	IN		NPC_INT									in_iIFrameTimeLen			//I60
	);


NPC_DPS_DEVPRO_API		NPC_BOOL	NPC_F_DPS_SetMaxRealplayClientNum(
	IN		NPC_HANDLE								in_hDevProNetSrv,			//
	IN		NPC_INT									in_iMaxClientNum			//641~1024
	);

//-------------------------------------------------------------------------------
//NPC_D_DPS_MSGID_MEDIA_E8_VIDEO_FRAME
NPC_DPS_DEVPRO_API		NPC_BOOL	NPC_F_DPS_InputVideoStream(
	IN		NPC_HANDLE								in_hDevProNetSrv,			//
	IN		NPC_INT									in_iChNo,					//
	IN		NPC_INT									in_iStreamNo,				//01
	IN		NPC_INT									in_iFrameType,				//NPC_D_DPS_VIDEO_FRAME_TYPE_*
	IN		PNPC_BYTE								in_pMediaDataBuf,			//
	IN		NPC_INT									in_iMediaDataLen			//
	);

//NPC_D_DPS_MSGID_MEDIA_E8_AUDIO_FRAME
NPC_DPS_DEVPRO_API		NPC_BOOL	NPC_F_DPS_InputAudioStream(
	IN		NPC_HANDLE								in_hDevProNetSrv,			//
	IN		NPC_INT									in_iChNo,					//
	IN		NPC_INT									in_iStreamNo,				//01
	IN		PNPC_BYTE								in_pMediaDataBuf,			//
	IN		NPC_INT									in_iMediaDataLen			//
	);

//NPC_D_DPS_MSGID_MEDIA_E8_VIDEO_FRAME_EX
NPC_DPS_DEVPRO_API		NPC_BOOL	NPC_F_DPS_InputVideoStreamEx(
	IN		NPC_HANDLE								in_hDevProNetSrv,			//
	IN		NPC_INT									in_iChNo,					//
	IN		NPC_INT									in_iStreamNo,				//01
	IN		NPC_INT									in_iFrameType,				//NPC_D_DPS_VIDEO_FRAME_TYPE_*
	IN		NPC_DWORD								in_dwTimeStamp,				//32
	IN		PNPC_BYTE								in_pMediaDataBuf,			//
	IN		NPC_INT									in_iMediaDataLen			//
	);

//NPC_D_DPS_MSGID_MEDIA_E8_AUDIO_FRAME_EX
NPC_DPS_DEVPRO_API		NPC_BOOL	NPC_F_DPS_InputAudioStreamEx(
	IN		NPC_HANDLE								in_hDevProNetSrv,			//
	IN		NPC_INT									in_iChNo,					//
	IN		NPC_INT									in_iStreamNo,				//01
	IN		NPC_DWORD								in_dwTimeStamp,				//32
	IN		PNPC_BYTE								in_pMediaDataBuf,			//
	IN		NPC_INT									in_iMediaDataLen			//
	);

//NPC_D_DPS_MSGID_EVENT_E2_MODIFY_CODEC
NPC_DPS_DEVPRO_API		NPC_BOOL	NPC_F_DPS_ModifyCodec(
	IN		NPC_HANDLE								in_hDevProNetSrv,			//
	IN		NPC_INT									in_iChNo,					//
	IN		NPC_INT									in_iStreamNo,				//01
	IN		NPC_BOOL								in_bVideoFlag,				//TRUEFALSE
	IN		NPC_BOOL								in_bAudioFlag,				//TRUEFALSE
	IN		NPC_INT									in_iVideoCodecId,			//IDNPC_D_MON_CSD_CODEC_ID_*
	IN		NPC_INT									in_iVideoFrameRate,			//
	IN		NPC_INT									in_iVideoBitRate,			//kbps
	IN		NPC_USHORT								in_usVideoWidth,			//
	IN		NPC_USHORT								in_usVideoHeight,			//
	IN		NPC_INT									in_iAudioCodecId,			//IDNPC_D_MON_CSD_CODEC_ID_*
	IN		NPC_INT									in_iAudioBitRate,			//kbps64
	IN		NPC_INT									in_iAudioSampleRate,		//8000
	IN		NPC_INT									in_iAudioChNum				//1
	);


NPC_DPS_DEVPRO_API		NPC_BOOL	NPC_F_DPS_UpAlarmMsg(
	IN		NPC_HANDLE								in_hDevProNetSrv,			//
	IN		NPC_INT									in_iChNo,					//
	IN		NPC_INT									in_iAlarmEvent,				//NPC_D_MON_CSD_ALARM_EVENT_*
	IN		NPC_INT									in_iAlarmState,				//01
	IN		PNPC_CHAR								in_pAlarmInfo				//
	);

#ifndef NPC_D_TDKS

NPC_DPS_DEVPRO_API		NPC_BOOL	NPC_F_DPS_SendAlarmMsg(
	IN		NPC_HANDLE								in_hDevProNetSrv,			//
	IN		PNPC_CHAR								in_pAlarmId,				//ID+20150301091022001
	IN		NPC_INT									in_iChNo,					//
	IN		NPC_INT									in_iAlarmEvent,				//NPC_D_MON_CSD_ALARM_EVENT_*
	IN		PNPC_CHAR								in_pAlarmInfo,				//
	IN		PNPC_S_TD_DATE_TIME						in_pAlarmTime=NULL			//
	);

//(V1)
NPC_DPS_DEVPRO_API		NPC_BOOL	NPC_F_DPS_SendAlarmMsgV1(
	IN		NPC_HANDLE								in_hDevProNetSrv,			//
	IN		PNPC_CHAR								in_pAlarmId,				//ID+20150301091022001
	IN		NPC_INT									in_iChNo,					//
	IN		NPC_INT									in_iAlarmEvent,				//NPC_D_MON_CSD_ALARM_EVENT_*
	IN		PNPC_CHAR								in_pAlarmInfo,				//
	IN		PNPC_S_TD_DATE_TIME						in_pAlarmTime,				//
	IN		PNPC_S_ALARM_PUSH_EX_INFO_V1			in_pAlarmExInfo				//V1
	);
#else

NPC_DPS_DEVPRO_API		NPC_BOOL	NPC_F_DPS_SendAlarmMsg(
	IN		NPC_HANDLE								in_hDevProNetSrv,			//
	IN		PNPC_CHAR								in_pAlarmId,				//ID+20150301091022001
	IN		NPC_INT									in_iChNo,					//
	IN		NPC_INT									in_iAlarmEvent,				//NPC_D_MON_CSD_ALARM_EVENT_*
	IN		PNPC_CHAR								in_pAlarmInfo				//
	);
#endif


NPC_DPS_DEVPRO_API		NPC_INT		NPC_F_DPS_QueryCacheVideoFrameNum(
	IN		NPC_HANDLE								in_hDevProNetSrv,			//
	IN		NPC_INT									in_iChNo,					//
	IN		NPC_INT									in_iStreamNo				//01
	);


NPC_DPS_DEVPRO_API		NPC_BOOL		NPC_F_DPS_QuerySendMediaDataLen(
	IN		NPC_HANDLE								in_hDevProNetSrv,			//
	IN		NPC_INT									in_iChNo,					//
	IN		NPC_INT									in_iStreamNo,				//01
	OUT		PNPC_DWORD								out_pMediaLen,				//
	OUT		PNPC_INT								out_pSendTime				//
	);

//--------------------------------------------------------------------------------

NPC_DPS_DEVPRO_API		NPC_BOOL	NPC_F_DPS_ControlMediaResource(
	IN		NPC_HANDLE								in_hDevProNetSrv,			//
	IN		NPC_BOOL								in_bIfOpenMediaResourceCtl,	//
	IN		NPC_FLOAT								in_fMaxMediaResource,		//:1
	IN		NPC_FLOAT								in_fMainMediaResourceLoss,	//
	IN		NPC_FLOAT								in_fReplayResourceLoss		//
	);


NPC_DPS_DEVPRO_API		NPC_BOOL	NPC_F_DPS_GetFreeMediaResourceNum(
	IN		NPC_HANDLE								in_hDevProNetSrv,			//
	IN		PNPC_FLOAT								in_pMaxMediaResource,		//:1
	IN		PNPC_FLOAT								in_pFreeMediaResource		//
	);


//------------------------------------------------------------------------------

NPC_DPS_DEVPRO_API		NPC_BOOL	NPC_F_DPS_SendCusFuncToOrderChnl(
	IN		NPC_HANDLE								in_hDevProNetSrv,			//
	IN		NPC_INT									in_iCusFuncId,				//ID
	IN		PNPC_BYTE								in_pBodyDataBuf,			//
	IN		NPC_INT									in_iBodyDataLen				//
	);

//ID
NPC_DPS_DEVPRO_API		NPC_BOOL	NPC_F_DPS_QueryUserInfoByTransId(
	IN		NPC_HANDLE								in_hDevProNetSrv,			//[IN]
	IN		NPC_DWORD								in_dwTransId,				//[IN]ID
	OUT		PNPC_S_DPS_USER_INFO					out_pUserInfo				//[OUT]	
	);

//ID
NPC_DPS_DEVPRO_API		NPC_BOOL	NPC_F_DPS_QueryWaitSendDataSize(
	IN		NPC_HANDLE								in_hDevProNetSrv,			//[IN]
	IN		NPC_DWORD								in_dwTransId,				//[IN]ID
	OUT		PNPC_DWORD								out_pDataSize				//[OUT]	
	);

#ifdef NPC_D_TDKS
//////////////////////////////////////////////////////////////////////////////////
//2017/03/09, QV
//NPC_D_DPS_MSGID_MEDIA_QV_PACKET
NPC_DPS_DEVPRO_API		NPC_BOOL	NPC_F_DPS_InputPacket(
	IN		NPC_HANDLE								in_hDevProNetSrv,			//
	IN		NPC_INT									in_iChNo,					//
	IN		NPC_INT									in_iStreamNo,				//01
	IN      PNPC_VOID                               in_pPacket
	);
#endif
#ifdef __cplusplus
}
#endif

#endif

