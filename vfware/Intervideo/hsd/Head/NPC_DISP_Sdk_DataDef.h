/*----------------------------------------------------------------------------
 * Copyright(c)  :  NPC CORPORTAION All Rights Reserved                       
 * FileName      :  NPC_DISP_Sdk_DataDef.h
 * Version       :  1.1
 * Author        :  CCH
 * DateTime      :  2011-08-29
 * Description   :  SDK
 *----------------------------------------------------------------------------*/

#ifndef __NPC_DISP_SDK_DATADEF_H
#define __NPC_DISP_SDK_DATADEF_H

#include "../Head/NPC_TypeDef.h"
#include "../Head/NPC_DEF_CM_DataDef.h"


//--------------------------------------------------------------------------------
//ID
#define NPC_D_DISP_SDK_DEVMAINTYPE_SERVER					1								/////
#define NPC_D_DISP_SDK_DEVMAINTYPE_DEV						3								//DVR/IPC/
#define NPC_D_DISP_SDK_DEVMAINTYPE_CAMERA					5								//
#define NPC_D_DISP_SDK_DEVMAINTYPE_CLIENT					6								//


//ID

#define NPC_D_DISP_SDK_DEVSUBTYPE_SR_DISP					1								//
#define NPC_D_DISP_SDK_DEVSUBTYPE_SR_GATEWAY				2								//
#define NPC_D_DISP_SDK_DEVSUBTYPE_SR_STORE					3								//
#define NPC_D_DISP_SDK_DEVSUBTYPE_SR_MEDIA					4								//


#define NPC_D_DISP_SDK_DEVSUBTYPE_DV_DVR					1								//DVR
#define NPC_D_DISP_SDK_DEVSUBTYPE_DV_IPC					2								//IPC
#define NPC_D_DISP_SDK_DEVSUBTYPE_DV_FLAT					3								//


#define NPC_D_DISP_SDK_DEVSUBTYPE_CL_REC					1								//
#define NPC_D_DISP_SDK_DEVSUBTYPE_CL_SIG					2								//
#define NPC_D_DISP_SDK_DEVSUBTYPE_CL_INTER					6								//
#define NPC_D_DISP_SDK_DEVSUBTYPE_CL_USER					8								//


//--------------------------------------------------------------------------------

#define NPC_D_DISP_SDK_RECFILE_FILE_FLAG					0x4143504E						//NPCA
#define NPC_D_DISP_SDK_RECFILE_FIELD_FLAG					0x01000000						//
#define NPC_D_DISP_SDK_RECFILE_FRAME_HEAD_TYPE				0xEC							//
#define NPC_D_DISP_SDK_RECFILE_INDEX_HEAD_TYPE				0xED							//
#define NPC_D_DISP_SDK_RECFILE_INDEX_TABLE_SIZE				8192							//
#define NPC_D_DISP_SDK_RECFILE_CACHE_MEDIA_SIZE				1024*1024*4						//

//--------------------------------------------------------------------------------
//RTSP
#define NPC_D_DISP_SDK_RTSP_VEDIO_SDP_ID					96								//SDPID
#define NPC_D_DISP_SDK_RTSP_AUDIO_SDP_ID					97								//SDPID

#define NPC_D_DISP_SDK_RTSP_NAV_VEDIO_SDP_ID				180								//SDPID
#define NPC_D_DISP_SDK_RTSP_NAV_AUDIO_SDP_ID				181								//SDPID

#define NPC_D_DISP_SDK_RTSP_DEF_VEDIO_TIMESTAMP				90000							//

#define NPC_D_DISP_SDK_RTSP_VEDIO_TRACK_ID					0								//TRACKID
#define NPC_D_DISP_SDK_RTSP_AUDIO_TRACK_ID					1								//TRACKID

//--------------------------------------------------------------------------------

#define NPC_D_DISP_SDK_VEDIO_CODEC_H264						0x0101							//H264
#define NPC_D_DISP_SDK_VEDIO_CODEC_MPEG4					0x0102							//MPEG4
#define NPC_D_DISP_SDK_VEDIO_CODEC_H263						0x0103							//H263


#define NPC_D_DISP_SDK_AUDIO_ENCODE_PCM_S16					0x0201							//16PCM
#define NPC_D_DISP_SDK_AUDIO_ENCODE_PCM_ALAW				0x0202							//8APCMG711A
#define NPC_D_DISP_SDK_AUDIO_ENCODE_PCM_ULAW				0x0203							//8UPCMG711U
#define NPC_D_DISP_SDK_AUDIO_ENCODE_G721					0x0204							//G721
#define NPC_D_DISP_SDK_AUDIO_ENCODE_G723_1					0x0205							//G723.1
#define NPC_D_DISP_SDK_AUDIO_ENCODE_G726					0x0206							//G726
#define NPC_D_DISP_SDK_AUDIO_ENCODE_G729					0x0207							//G729
#define NPC_D_DISP_SDK_AUDIO_ENCODE_AAC						0x0208							//AAC
#define NPC_D_DISP_SDK_AUDIO_ENCODE_AMR						0x0209							//AMR


#define NPC_D_DISP_SDK_RECFILE_MEDIATYPE_VEDIO				0								//
#define NPC_D_DISP_SDK_RECFILE_MEDIATYPE_AUDIO				1								//


//--------------------------------------------------------------------------------

#define NPC_D_DISP_SDK_REALPLAY_CTRLCODE_STOP				1								//
#define NPC_D_DISP_SDK_REALPLAY_CTRLCODE_PAUSE				2								//
#define NPC_D_DISP_SDK_REALPLAY_CTRLCODE_CONTINUE			3								//
#define NPC_D_DISP_SDK_REALPLAY_CTRLCODE_START_AUDIO		4								//
#define NPC_D_DISP_SDK_REALPLAY_CTRLCODE_STOP_AUDIO			5								//

//--------------------------------------------------------------------------------

#define NPC_D_DISP_SDK_PLAYBACK_CTRLCODE_STOP				1								//
#define NPC_D_DISP_SDK_PLAYBACK_CTRLCODE_PAUSE				2								//
#define NPC_D_DISP_SDK_PLAYBACK_CTRLCODE_CONTINUE			3								//
#define NPC_D_DISP_SDK_PLAYBACK_CTRLCODE_FAST_FORWARD		4								//
#define NPC_D_DISP_SDK_PLAYBACK_CTRLCODE_SLOW_FORWARD		5								//
#define NPC_D_DISP_SDK_PLAYBACK_CTRLCODE_FAST_BACK			6								//
#define NPC_D_DISP_SDK_PLAYBACK_CTRLCODE_SLOW_BACK			7								//
#define NPC_D_DISP_SDK_PLAYBACK_CTRLCODE_RESUME				8								//
#define NPC_D_DISP_SDK_PLAYBACK_CTRLCODE_FRAME_FORWARD		9								//
#define NPC_D_DISP_SDK_PLAYBACK_CTRLCODE_FRAME_BACK			10								//
#define NPC_D_DISP_SDK_PLAYBACK_CTRLCODE_SEEK				11								//
#define NPC_D_DISP_SDK_PLAYBACK_CTRLCODE_SET_FRAMERATE		12								//

//--------------------------------------------------------------------------------

#define NPC_D_DISP_SDK_RECDOWN_CTRLCODE_STOP				1								//
#define NPC_D_DISP_SDK_RECDOWN_CTRLCODE_PAUSE				2								//
#define NPC_D_DISP_SDK_RECDOWN_CTRLCODE_CONTINUE			3								//

//--------------------------------------------------------------------------------

#define NPC_D_DISP_SDK_PTZPRESET_SET_PRESET					0								// 
#define NPC_D_DISP_SDK_PTZPRESET_CLE_PRESET					1								// 
#define NPC_D_DISP_SDK_PTZPRESET_GOTO_PRESET				2								// 

//--------------------------------------------------------------------------------

typedef struct _NPC_S_DISP_SDK_MN_AV_FORMAT
{
	NPC_BOOL							bVedioFlag;											//TRUEFALSE
	NPC_BOOL							bAudioFlag;											//TRUEFALSE

	NPC_INT								iVedioCodecId;										//01H2642MPEG43H263
	NPC_USHORT							usVedioWidth;										//
	NPC_USHORT							usVedioHeight;										//
	NPC_INT								iVedioBitRate;										//0
	NPC_INT								iVedioFrameRate;									//0
	NPC_CHAR							sVedioParams[NPC_D_DEF_CM_VEDIO_PARAMS_BUFSIZE];	//BASE64H264SPSPPS

	NPC_INT								iAudioCodecId;										//0116PCM2G711A3G711U4G721
	NPC_INT								iAudioSampleRate;									//
	NPC_INT								iAudioChNum;										//12
	NPC_CHAR							sAudioParams[NPC_D_DEF_CM_AUDIO_PARAMS_BUFSIZE];	//

} NPC_S_DISP_SDK_MN_AV_FORMAT, *PNPC_S_DISP_SDK_MN_AV_FORMAT;


typedef struct _NPC_S_DISP_SDK_GW_INFO
{
	NPC_CHAR							sGwId[NPC_D_DEF_CM_DEVID_BUFSIZE];					//ID
	NPC_CHAR							sGwName[NPC_D_DEF_CM_DEVNAME_BUFSIZE];				//
	NPC_CHAR							sGwIpAddr[NPC_D_DEF_CM_IPADDR_BUFSIZE];				//IP
	NPC_USHORT							usGwRtspPort;										//RTSP
	NPC_INT								iDevNum;											//

} NPC_S_DISP_SDK_GW_INFO, *PNPC_S_DISP_SDK_GW_INFO;


typedef struct _NPC_S_DISP_SDK_DEV_INFO
{
	NPC_CHAR							sDevId[NPC_D_DEF_CM_DEVID_BUFSIZE];					//ID
	NPC_INT								iDevVendor;											//
	NPC_INT								iDevType;											//
	NPC_CHAR							sDevName[NPC_D_DEF_CM_DEVNAME_BUFSIZE];				//
	NPC_CHAR							sDevIpAddr[NPC_D_DEF_CM_IPADDR_BUFSIZE];			//IP
	NPC_USHORT							usDevPort;											//
	NPC_CHAR							sDevUserName[NPC_D_DEF_CM_USERNAME_BUFSIZE];		//
	NPC_CHAR							sDevPwd[NPC_D_DEF_CM_USERPWD_BUFSIZE];				//
	NPC_CHAR							sExtendParam[NPC_D_DEF_CM_EXTEND_PARAM_BUFSIZE];	//
	NPC_INT								iCameraNum;											//
	NPC_CHAR							sGwId[NPC_D_DEF_CM_DEVID_BUFSIZE];					//ID

} NPC_S_DISP_SDK_DEV_INFO, *PNPC_S_DISP_SDK_DEV_INFO;


typedef struct _NPC_S_DISP_SDK_CAMERA_INFO
{
	NPC_CHAR							sCameraId[NPC_D_DEF_CM_DEVID_BUFSIZE];				//ID
	NPC_INT								iChNo;												//
	NPC_INT								iState;												//01
	NPC_BOOL							bIfRecing;											//
	NPC_CHAR							sExtId[NPC_D_DEF_CM_DEVID_BUFSIZE];					//ID
	NPC_CHAR							sAtDevId[NPC_D_DEF_CM_DEVID_BUFSIZE];				//ID

} NPC_S_DISP_SDK_CAMERA_INFO, *PNPC_S_DISP_SDK_CAMERA_INFO;


typedef struct _NPC_S_DISP_SDK_UNIT_HEAD
{
	NPC_INT								iUnitType;											//012

} NPC_S_DISP_SDK_UNIT_HEAD, *PNPC_S_DISP_SDK_UNIT_HEAD;


typedef struct _NPC_S_DISP_SDK_RECFILE_INFO
{
	NPC_CHAR							sCameraId[NPC_D_DEF_CM_DEVID_BUFSIZE];				//ID
	NPC_CHAR							sRecFileName[NPC_D_DEF_CM_FILENAME_BUFSIZE];		//
	NPC_CHAR							sRecBeginTime[20];									//YYYY-MM-DD HH:MM:SS
	NPC_CHAR							sRecEndTime[20];									//YYYY-MM-DD HH:MM:SS
	NPC_INT								iDevVendor;											//
	NPC_INT								iRecCodecFormat;									//0tRecFormatSDK
	NPC_S_DISP_SDK_MN_AV_FORMAT			tRecFormat;											//
	NPC_INT								iRecPosType;										//012
	NPC_CHAR							sRecPosDevId[NPC_D_DEF_CM_DEVID_BUFSIZE];			//ID

} NPC_S_DISP_SDK_RECFILE_INFO, *PNPC_S_DISP_SDK_RECFILE_INFO;


//--------------------------------------------------------------------------------

typedef struct _NPC_S_DISP_SDK_REC_FILE_HEAD
{
	NPC_DWORD							dwFileFlag;											//"NPCA"NPC_D_DISP_SDK_RECFILE_FILE_FLAG

	NPC_INT								iDevVendor;											//
	NPC_INT								iRecCodecFormat;									//0tRecFormatSDK
	NPC_S_DISP_SDK_MN_AV_FORMAT			tRecFormat;											//

	NPC_DWORD							dwTimestampRef;										//90000

	NPC_CHAR							sRecBeginTime[20];									//YYYY-MM-DD HH:MM:SS
	NPC_CHAR							sRecEndTime[20];									//YYYY-MM-DD HH:MM:SS
	NPC_DWORD							dwRecTimeLen;										//

	NPC_DWORD							dwFirstIndexOffset;									//

} NPC_S_DISP_SDK_REC_FILE_HEAD, *PNPC_S_DISP_SDK_REC_FILE_HEAD;


typedef struct _NPC_S_DISP_SDK_REC_FIELD_HEAD
{
	NPC_DWORD							dwFieldFlag;										//NPC_D_DISP_SDK_RECFILE_FIELD_FLAG
	NPC_BYTE							ucFieldType;										//NPC_D_DISP_SDK_RECFILE_FRAME_HEAD_TYPENPC_D_DISP_SDK_RECFILE_INDEX_HEAD_TYPE
	NPC_BYTE							ucReserve;											//
	NPC_USHORT							usReserve;											//
	NPC_DWORD							dwFieldDataLen;										//

} NPC_S_DISP_SDK_REC_FIELD_HEAD, *PNPC_S_DISP_SDK_REC_FIELD_HEAD;


typedef struct _NPC_S_DISP_SDK_REC_FRAME_HEAD
{
	NPC_BYTE							ucFrameType;										//‘I’‘P’‘B’
	NPC_BYTE							ucReserve;											//
	NPC_USHORT							usMediaType;										//01NPC_D_DISP_SDK_RECFILE_MEDIATYPE_*
	NPC_DWORD							dwTimestamp;										//
	NPC_DWORD							dwRecOffsetTime;									//

} NPC_S_DISP_SDK_REC_FRAME_HEAD, *PNPC_S_DISP_SDK_REC_FRAME_HEAD;


typedef struct _NPC_S_DISP_SDK_REC_INDEX_TABLE_HEAD
{
	NPC_DWORD							dwIndexTableSize;									//819264K
	NPC_DWORD							dwValidityIndexItemNum;								//
	NPC_DWORD							dwBeginOffsetTime;									//
	NPC_DWORD							dwNextIndexOffset;									//0

} NPC_S_DISP_SDK_REC_INDEX_TABLE_HEAD, *PNPC_S_DISP_SDK_REC_INDEX_TABLE_HEAD;


typedef struct _NPC_S_DISP_SDK_REC_INDEX_ITEM
{
	NPC_DWORD							dwRecDataOffset;									//

} NPC_S_DISP_SDK_REC_INDEX_ITEM, *PNPC_S_DISP_SDK_REC_INDEX_ITEM;


//--------------------------------------------------------------------------------

typedef struct _NPC_S_DISP_COM_BODY_EXPAND_DATA
{
	NPC_CHAR							sDestDevId[NPC_D_DEF_CM_DEVID_BUFSIZE];				//IDIDIDIDDVRIDID
	NPC_CHAR							sSrcDevId[NPC_D_DEF_CM_DEVID_BUFSIZE];				//IDIDIDIDDVRIDID
	NPC_BOOL							bIfReturnResp;										//
	NPC_INT								iDataLen;											//

	NPC_INT								iRespResult;										//bIfWaitRespTRUE

} NPC_S_DISP_COM_BODY_EXPAND_DATA, *PNPC_S_DISP_COM_BODY_EXPAND_DATA;


//--------------------------------------------------------------------------------

typedef struct _NPC_S_DISP_COM_BODY_BILL_DATA
{
	NPC_CHAR							sBillId[NPC_D_DEF_CM_BILLID_BUFSIZE];				//ID
	NPC_CHAR							sClientIpAddr[NPC_D_DEF_CM_IPADDR_BUFSIZE];			//IP
	NPC_CHAR							sMediaName[NPC_D_DEF_CM_FILENAME_BUFSIZE];			//ID 
	NPC_CHAR							sBeginTime[20];										//YYYY-MM-DD HH:MM:SS
	NPC_CHAR							sEndTime[20];										//YYYY-MM-DD HH:MM:SS
	NPC_INT								iTimeLen;											//

} NPC_S_DISP_COM_BODY_BILL_DATA, *PNPC_S_DISP_COM_BODY_BILL_DATA;


typedef struct _NPC_S_DISP_COM_BODY_LOG_DATA
{
	NPC_CHAR							sLogId[NPC_D_DEF_CM_BILLID_BUFSIZE];				//ID
	NPC_CHAR							sDevId[NPC_D_DEF_CM_DEVID_BUFSIZE];					//ID
	NPC_CHAR							sLogTime[20];										// YYYY-MM-DD HH:MM:SS
	NPC_INT								iLogType;											//0123
	NPC_CHAR							sLogInfo[256];										//'\0'

} NPC_S_DISP_COM_BODY_LOG_DATA, *PNPC_S_DISP_COM_BODY_LOG_DATA;


typedef struct _NPC_S_DISP_COM_BODY_ALARM_DATA
{
	NPC_CHAR							sAlarmId[NPC_D_DEF_CM_BILLID_BUFSIZE];				//ID
	NPC_CHAR							sAlarmTime[20];										// YYYY-MM-DD HH:MM:SS
	NPC_INT								iAlarmType;											//
	NPC_INT								iAlarmLevel;										//
	NPC_CHAR							sAlarmInfo[256];									//'\0'

} NPC_S_DISP_COM_BODY_ALARM_DATA, *PNPC_S_DISP_COM_BODY_ALARM_DATA;


typedef struct _NPC_S_DISP_COM_BODY_PLAYBACK_DATA
{
	NPC_DWORD							dwMnId;												//ID
	NPC_DWORD							dwPlaybackId;										//ID
	NPC_CHAR							sRecFileName[NPC_D_DEF_CM_FILENAME_BUFSIZE];		//
	NPC_DWORD							dwPlayPos;											//
	NPC_INT								iPlayFrameRate;										//

} NPC_S_DISP_COM_BODY_PLAYBACK_DATA, *PNPC_S_DISP_COM_BODY_PLAYBACK_DATA;


typedef struct _NPC_S_DISP_COM_BODY_RECCOMPLETE_DATA
{
	NPC_DWORD							dwMnId;												//ID
	NPC_S_DISP_SDK_RECFILE_INFO			tRecFileInfo;										//

} NPC_S_DISP_COM_BODY_RECCOMPLETE_DATA, *PNPC_S_DISP_COM_BODY_RECCOMPLETE_DATA;


//--------------------------------------------------------------------------------

#define NPC_D_DISP_SDK_ERROR_CODE_SUCCESS							0						//

#define NPC_D_DISP_SDK_ERROR_CODE_GENERAL							1						//
#define NPC_D_DISP_SDK_ERROR_CODE_SYS_ERROR							2						//
#define NPC_D_DISP_SDK_ERROR_CODE_PARAM_ERROR						3						//
#define NPC_D_DISP_SDK_ERROR_CODE_DB_ACC_FAIL						4						//
#define NPC_D_DISP_SDK_ERROR_CODE_USERORPWD_ERROR					5						//
#define NPC_D_DISP_SDK_ERROR_CODE_SEND_MSG_FAIL						6						//
#define NPC_D_DISP_SDK_ERROR_CODE_CLIENT_NO_LOGIN					1000					//
#define NPC_D_DISP_SDK_ERROR_CODE_DEV_ID_EXIST						1001					//ID
#define NPC_D_DISP_SDK_ERROR_CODE_GW_ID_EXIST						1002					//ID
#define NPC_D_DISP_SDK_ERROR_CODE_GW_ID_NOT_FIND					1003					//ID
#define NPC_D_DISP_SDK_ERROR_CODE_DEV_ID_NOT_FIND					1004					//ID
#define NPC_D_DISP_SDK_ERROR_CODE_NOT_IDLE_GW						1005					//
#define NPC_D_DISP_SDK_ERROR_CODE_ADD_DEV_FAIL						1006					//
#define NPC_D_DISP_SDK_ERROR_CODE_DEL_DEV_FAIL						1007					//
#define NPC_D_DISP_SDK_ERROR_CODE_ADD_CAMERA_FAIL					1008					//
#define NPC_D_DISP_SDK_ERROR_CODE_DEL_CAMERA_FAIL					1009					//
#define NPC_D_DISP_SDK_ERROR_CODE_CAMERA_ID_EXIST					1010					//ID
#define NPC_D_DISP_SDK_ERROR_CODE_CAMERA_ID_NOT_FIND				1011					//ID
#define NPC_D_DISP_SDK_ERROR_CODE_CH_DEV_PARAM_FAIL					1012					//
#define NPC_D_DISP_SDK_ERROR_CODE_PTZ_LOCKED						1013					//
#define NPC_D_DISP_SDK_ERROR_CODE_NO_FIND_DEST_ID					1014					//ID
#define NPC_D_DISP_SDK_ERROR_CODE_GW_NOT_ONLINE						1015					//ID




#endif

