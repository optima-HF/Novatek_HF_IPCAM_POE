/*----------------------------------------------------------------------------
 * Copyright(c)  :  NPC CORPORTAION All Rights Reserved                       
 * FileName      :  NPC_DPS_DevProtocolDef.h
 * Version       :  1.0
 * Author        :  CCH
 * DateTime      :  2013-07-16
 * Description   :  UMSP
 *----------------------------------------------------------------------------*/

#ifndef __NPC_DPS_DEVPROTOCOLDEF_H
#define __NPC_DPS_DEVPROTOCOLDEF_H

#include "../Head/NPC_TypeDef.h"
#include "../Head/NPC_MON_ConsDef.h"
#include "../Head/NPC_MON_MpsDef.h"
#include "../Head/NPC_PVM_OrderCfgDef.h"


//-------------------------------------------------------------------------------

#define NPC_D_DPS_MSG_TYPE_REQUEST								0					//
#define NPC_D_DPS_MSG_TYPE_RESPONSION							1					//


//-------------------------------------------------------------------------------
//ID
#define NPC_D_DPS_MSGID_EVENT_E2_OPEN_MEDIA_STREAM				0x0201				//
#define NPC_D_DPS_MSGID_EVENT_E2_CLOSE_MEDIA_STREAM				0x0202				//
#define NPC_D_DPS_MSGID_EVENT_E2_PTZ_CTRL						0x0203				//
#define NPC_D_DPS_MSGID_EVENT_E2_FORCE_I_FRAME					0x0204				//I
#define NPC_D_DPS_MSGID_EVENT_E2_MODIFY_CODEC					0x0205				//SDK
#define NPC_D_DPS_MSGID_EVENT_E2_GET_VIDEO_QUALITY_CAP			0x0206				//
#define NPC_D_DPS_MSGID_EVENT_E2_GET_VIDEO_QUALITY_LEVEL		0x0207				//
#define NPC_D_DPS_MSGID_EVENT_E2_SET_VIDEO_QUALITY_LEVEL		0x0208				//

#define NPC_D_DPS_MSGID_EVENT_E2_FILE_QUERY						0x0211				//
#define NPC_D_DPS_MSGID_EVENT_E2_NSP_FILE_QUERY					0x0212				//
#define NPC_D_DPS_MSGID_EVENT_E2_FILE_RANGE_QUERY				0x0213				//
#define NPC_D_DPS_MSGID_EVENT_E2_FILE_DATA_QUERY				0x0214				//

#define NPC_D_DPS_MSGID_EVENT_E2_FILE_OPEN						0x0221				//
#define NPC_D_DPS_MSGID_EVENT_E2_FILE_CLOSE						0x0222				//
#define NPC_D_DPS_MSGID_EVENT_E2_FILE_READ						0x0223				//
#define NPC_D_DPS_MSGID_EVENT_E2_FILE_SEEK						0x0224				//
#define NPC_D_DPS_MSGID_EVENT_E2_FILE_QVIDEO					0x0225				//
#define NPC_D_DPS_MSGID_EVENT_E2_FILE_ONLY_IFRAME				0x0226				//I
#define NPC_D_DPS_MSGID_EVENT_E2_FILE_RECOVER_ALLFRAME			0x0227				//
#define NPC_D_DPS_MSGID_EVENT_E2_FILE_OPEN_BY_TIME				0x0228				//,
#define NPC_D_DPS_MSGID_EVENT_E2_FILE_SEEK_BY_TIME				0x0229				//,
#define NPC_D_DPS_MSGID_EVENT_E2_FILE_SPEED_CTL					0x022A				//()

#define NPC_D_DPS_MSGID_EVENT_E2_TALK_START						0x0231				//
#define NPC_D_DPS_MSGID_EVENT_E2_TALK_STOP						0x0232				//
#define NPC_D_DPS_MSGID_EVENT_E2_TALK_START_EX					0x0233				//
#define NPC_D_DPS_MSGID_EVENT_E2_TALK_STOP_EX					0x0234				//

#define NPC_D_DPS_MSGID_EVENT_E2_GUARD							0x0241				//
#define NPC_D_DPS_MSGID_EVENT_E2_UNGUARD						0x0242				//
#define NPC_D_DPS_MSGID_EVENT_E2_ALARM_INFO						0x0243				//
#define NPC_D_DPS_MSGID_EVENT_E2_EX_ALARM_INFO					0x0244				//

#define NPC_D_DPS_MSGID_EVENT_E3_MODIFY_USER_PWD				0x0301				//
#define NPC_D_DPS_MSGID_EVENT_E3_GET_CONFIG						0x0302				//
#define NPC_D_DPS_MSGID_EVENT_E3_SET_CONFIG						0x0303				//
#define NPC_D_DPS_MSGID_EVENT_E3_GET_DEF_CONFIG					0x0304				//
#define NPC_D_DPS_MSGID_EVENT_E3_IEC_IMP_CONFIG					0x0305				//
#define NPC_D_DPS_MSGID_EVENT_E3_IEC_EXP_CONFIG					0x0306				//

#define NPC_D_DPS_MSGID_EVENT_E3_QUERY_NET_INFO					0x0311				//
#define NPC_D_DPS_MSGID_EVENT_E3_MODIFY_NET_ADDR				0x0312				//

#define NPC_D_DPS_MSGID_EVENT_E3_COM_OPEN						0x0321				//
#define NPC_D_DPS_MSGID_EVENT_E3_COM_CLOSE						0x0322				//
#define NPC_D_DPS_MSGID_EVENT_E3_COM_SEND_DATA					0x0323				//()
#define NPC_D_DPS_MSGID_EVENT_E3_COM_SUBS_DATA					0x0324				//()()

#define NPC_D_DPS_MSGID_EVENT_E3_UNS_ADD_USER					0x0331				//
#define NPC_D_DPS_MSGID_EVENT_E3_UNS_DEL_USER					0x0332				//
#define NPC_D_DPS_MSGID_EVENT_E3_UNS_GET_USER_POP				0x0333				//
#define NPC_D_DPS_MSGID_EVENT_E3_UNS_SET_USER_POP				0x0334				//

#define NPC_D_DPS_MSGID_EVENT_E7_CUSTOM							0x0701				//
#define NPC_D_DPS_MSGID_EVENT_E7_TRANS_DATA						0x0702				//

#define NPC_D_DPS_MSGID_EVENT_E7_RMY_QUERY_ABILITY				0x0721				//
#define NPC_D_DPS_MSGID_EVENT_E7_RMY_REBOOT						0x0722				//()()
#define NPC_D_DPS_MSGID_EVENT_E7_RMY_STOP						0x0723				//()()

#define NPC_D_DPS_MSGID_EVENT_E7_DUP_QUERY_DEV_VER_INFO			0x0731				//
#define NPC_D_DPS_MSGID_EVENT_E7_DUP_REQU_UPGRADE				0x0732				//
#define NPC_D_DPS_MSGID_EVENT_E7_DUP_QUERY_PROGRESS				0x0733				//
#define NPC_D_DPS_MSGID_EVENT_E7_DUP_QUERY_TRANS_POS			0x0734				//
#define NPC_D_DPS_MSGID_EVENT_E7_DUP_UPGRADE_DATA				0x0735				//

#define NPC_D_DPS_MSGID_MEDIA_E8_VIDEO_FRAME					0x0801				//
#define NPC_D_DPS_MSGID_MEDIA_E8_AUDIO_FRAME					0x0802				//
#define NPC_D_DPS_MSGID_MEDIA_E8_VIDEO_FRAME_EX					0x0811				//
#define	NPC_D_DPS_MSGID_MEDIA_E8_AUDIO_FRAME_EX					0x0812				//
#ifdef NPC_D_TDKS
#define NPC_D_DPS_MSGID_MEDIA_QV_PACKET                         0x0813              //CPacket
#endif
#define NPC_D_DPS_MSGID_EVENT_E9_CHS_TIMER_SNAPSHOT				0x0901				//

//------------------------------------------------------------------------------

#define NPC_D_DPS_PB_DEFAULT									0x0000			//
#define NPC_D_DPS_PB_FAST_TWO									0x0001			//2
#define NPC_D_DPS_PB_FAST_FOUR									0x0002			//4
#define NPC_D_DPS_PB_FAST_EIGTH									0x0003			//8
#define NPC_D_DPS_PB_FAST_SIXTEEN								0x0004			//16
#define NPC_D_DPS_PB_FAST_THIRTYTWO								0x0005			//32

#define NPC_D_DPS_PB_SLOW_TWO									0x0011			//2
#define NPC_D_DPS_PB_SLOW_FOUR									0x0012			//4
#define NPC_D_DPS_PB_SLOW_EIGTH									0x0013			//8
#define NPC_D_DPS_PB_SLOW_SIXTEEN								0x0014			//16
#define NPC_D_DPS_PB_SLOW_THIRTYTWO								0x0015			//32


#define NPC_D_DPS_PB_BACK_DEFAULT								0x0020			//
#define NPC_D_DPS_PB_BACK_TWO									0x0021			//2
#define NPC_D_DPS_PB_BACK_FOUR									0x0022			//4
#define NPC_D_DPS_PB_BACK_EIGTH									0x0023			//8
#define NPC_D_DPS_PB_BACK_SIXTEEN								0x0024			//16
#define NPC_D_DPS_PB_BACK_THIRTYTWO								0x0025			//32

//-------------------------------------------------------------------------------

#define NPC_D_DPS_ZERO_CHANNEL_VALUE							10000			//
#define NPC_D_DPS_CHNL_TALK_TYPE_IPC_START						20000			//NVR/DVRIPC
#define NPC_D_DPS_CHNL_TALK_TYPE_IPC_END						20063			//NVR/DVRIPC
#define NPC_D_DPS_CHNL_TALK_TYPE_RADIO_START					30000			//NVR/DVR
#define NPC_D_DPS_CHNL_TALK_TYPE_RADIO_END						30063			//NVR/DVR

//-------------------------------------------------------------------------------

typedef struct _NPC_S_DPS_MSG_HEAD
{
	NPC_INT											iMsgFuncId;						//IDNPC_D_DPS_MSGID_*
	NPC_BYTE										ucMsgType;						//NPC_D_DPS_MSG_TYPE_*
	NPC_BYTE										ucResult;						//0NPC_D_MON_CSD_DPS_ERROR_CODE_*
	NPC_BYTE										ucReserve[2];					//
	NPC_DWORD										dwTransId;						//IDID
	NPC_INT											iMsgBodyLen;					//

} NPC_S_DPS_MSG_HEAD, *PNPC_S_DPS_MSG_HEAD;

//-------------------------------------------------------------------------------


typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E2_OPEN_MEDIA_STREAM
{
	NPC_INT											i_iChNo;						//
	NPC_INT											i_iStreamNo;					//01

	NPC_BOOL										o_bVideoFlag;					//TRUEFALSE
	NPC_BOOL										o_bAudioFlag;					//TRUEFALSE

	NPC_INT											o_iVideoCodecId;				//IDNPC_D_MON_CSD_CODEC_ID_*
	NPC_INT											o_iVideoFrameRate;				//
	NPC_INT											o_iVideoBitRate;				//kbps
	NPC_USHORT										o_usVideoWidth;					//
	NPC_USHORT										o_usVideoHeight;				//

	NPC_INT											o_iAudioCodecId;				//IDNPC_D_MON_CSD_CODEC_ID_*
	NPC_INT											o_iAudioBitRate;				//kbps64
	NPC_INT											o_iAudioSampleRate;				//8000
	NPC_INT											o_iAudioChNum;					//1

} NPC_S_DPS_MSG_BODY_EVENT_E2_OPEN_MEDIA_STREAM, *PNPC_S_DPS_MSG_BODY_EVENT_E2_OPEN_MEDIA_STREAM;


typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E2_CLOSE_MEDIA_STREAM
{
	NPC_INT											i_iChNo;						//
	NPC_INT											i_iStreamNo;					//01

} NPC_S_DPS_MSG_BODY_EVENT_E2_CLOSE_MEDIA_STREAM, *PNPC_S_DPS_MSG_BODY_EVENT_E2_CLOSE_MEDIA_STREAM;


typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E2_PTZ_CTRL
{
	NPC_INT											i_iChNo;						//
	NPC_INT											i_iPtzCmd;						//PTZNPC_D_MON_CSD_PTZ_CMD_*
	NPC_DWORD										i_dwPtzData;					//PTZ
	NPC_DWORD										i_dwPtzExtParam1;				//PTZ1
	NPC_DWORD										i_dwPtzExtParam2;				//PTZ2

} NPC_S_DPS_MSG_BODY_EVENT_E2_PTZ_CTRL, *PNPC_S_DPS_MSG_BODY_EVENT_E2_PTZ_CTRL;

//I
typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E2_FORCE_I_FRAME
{
	NPC_INT											i_iChNo;						//
	NPC_INT											i_iStreamNo;					//01

} NPC_S_DPS_MSG_BODY_EVENT_E2_FORCE_I_FRAME, *PNPC_S_DPS_MSG_BODY_EVENT_E2_FORCE_I_FRAME;


typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E2_MODIFY_CODEC
{
	NPC_INT											i_iChNo;						//
	NPC_INT											i_iStreamNo;					//01

	NPC_BOOL										i_bVideoFlag;					//TRUEFALSE
	NPC_BOOL										i_bAudioFlag;					//TRUEFALSE

	NPC_INT											i_iVideoCodecId;				//IDNPC_D_MON_CSD_CODEC_ID_*
	NPC_INT											i_iVideoFrameRate;				//
	NPC_INT											i_iVideoBitRate;				//kbps
	NPC_USHORT										i_usVideoWidth;					//
	NPC_USHORT										i_usVideoHeight;				//

	NPC_INT											i_iAudioCodecId;				//IDNPC_D_MON_CSD_CODEC_ID_*
	NPC_INT											i_iAudioBitRate;				//kbps64
	NPC_INT											i_iAudioSampleRate;				//8000
	NPC_INT											i_iAudioChNum;					//1

} NPC_S_DPS_MSG_BODY_EVENT_E2_MODIFY_CODEC, *PNPC_S_DPS_MSG_BODY_EVENT_E2_MODIFY_CODEC;


typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E2_GET_VIDEO_QUALITY_CAP
{
	NPC_USHORT										i_usChNo;						//
	NPC_USHORT										i_usStreamNo;					//01


	NPC_INT											o_iLevelNum;					//
	struct _LevelTable{
		NPC_CHAR									sLevelName[16];					//
		NPC_INT										iLevelValue;					//0
		NPC_USHORT									usWidth;						//
		NPC_USHORT									usHeight;						//
		NPC_USHORT									usFrameRate;					//
		NPC_USHORT									usBitRate;						//kbps
	} o_tLevelTable[8];

} NPC_S_DPS_MSG_BODY_EVENT_E2_GET_VIDEO_QUALITY_CAP, *PNPC_S_DPS_MSG_BODY_EVENT_E2_GET_VIDEO_QUALITY_CAP;


typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E2_GET_VIDEO_QUALITY_LEVEL
{
	NPC_USHORT										i_usChNo;						//
	NPC_USHORT										i_usStreamNo;					//01

	NPC_INT											o_iLevelValue;					//-1

} NPC_S_DPS_MSG_BODY_EVENT_E2_GET_VIDEO_QUALITY_LEVEL, *PNPC_S_DPS_MSG_BODY_EVENT_E2_GET_VIDEO_QUALITY_LEVEL;


typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E2_SET_VIDEO_QUALITY_LEVEL
{
	NPC_USHORT										i_usChNo;						//
	NPC_USHORT										i_usStreamNo;					//01
	NPC_INT											i_iLevelValue;					//0-1-1

} NPC_S_DPS_MSG_BODY_EVENT_E2_SET_VIDEO_QUALITY_LEVEL, *PNPC_S_DPS_MSG_BODY_EVENT_E2_SET_VIDEO_QUALITY_LEVEL;


//-------------------------------------------------------------------------------
//NPC_S_MON_MPS_FILE_INFO
typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E2_FILE_QUERY
{
	NPC_INT											i_iChNo;						//-1
	NPC_INT											i_iFileType;					//NPC_D_MON_CSD_FILE_TYPE_*
	NPC_INT											i_iCreateMode;					//NPC_D_MON_CSD_FILE_CREATE_MODE_*
	NPC_INT											i_iAlarmEvent;					//NPC_D_MON_CSD_ALARM_EVENT_*NPC_D_MON_CSD_FILE_CREATE_MODE_ALARM
	NPC_S_TD_DATE_TIME								i_tStartTime;					//
	NPC_S_TD_DATE_TIME								i_tEndTime;						//

	NPC_INT											o_iFileNum;						//

} NPC_S_DPS_MSG_BODY_EVENT_E2_FILE_QUERY, *PNPC_S_DPS_MSG_BODY_EVENT_E2_FILE_QUERY;

//NPC_S_MON_MPS_FILE_HEAD_INFO
typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E2_NSP_FILE_QUERY
{
	NPC_INT											i_iChNo;						//-1
	NPC_INT											i_iStreamNo;					//-1
	NPC_INT											i_iFileType;					//NPC_D_MON_CSD_FILE_TYPE_*
	NPC_INT											i_iCreateMode;					//NPC_D_MON_CSD_FILE_CREATE_MODE_*
	NPC_BYTE										i_ucAlarmEventTable[16];		//NPC_D_MON_CSD_ALARM_EVENT_*NPC_D_MON_CSD_FILE_CREATE_MODE_ALARM
	NPC_INT											i_iAlarmEventNum;				//
	NPC_S_TD_DATE_TIME								i_tStartTime;					//
	NPC_S_TD_DATE_TIME								i_tEndTime;						//

	NPC_INT											o_iFileNum;						//

} NPC_S_DPS_MSG_BODY_EVENT_E2_NSP_FILE_QUERY, *PNPC_S_DPS_MSG_BODY_EVENT_E2_NSP_FILE_QUERY;

//NPC_S_MON_MPS_FILE_RANGE_INFO
typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E2_FILE_RANGE_QUERY
{
	NPC_INT											i_iChNo;						//-1
	NPC_INT											i_iStreamNo;					//-1
	NPC_INT											i_iCreateMode;					//NPC_D_MON_CSD_FILE_CREATE_MODE_*
	NPC_BYTE										i_ucAlarmEventTable[16];		//NPC_D_MON_CSD_ALARM_EVENT_*NPC_D_MON_CSD_FILE_CREATE_MODE_ALARM
	NPC_INT											i_iAlarmEventNum;				//
	NPC_S_TD_DATE_TIME								i_tStartTime;					//
	NPC_S_TD_DATE_TIME								i_tEndTime;						//
	
	NPC_INT											o_iFileNum;						//
	
} NPC_S_DPS_MSG_BODY_EVENT_E2_FILE_RANGE_QUERY, *PNPC_S_DPS_MSG_BODY_EVENT_E2_FILE_RANGE_QUERY;


//NPC_S_MON_MPS_RECORD_DATA
typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E2_FILE_DATA_QUERY
{
	NPC_INT											i_iChNo;						//-1
	NPC_INT											i_iStreamNo;					//-1
	NPC_INT											i_iCreateMode;					//NPC_D_MON_CSD_FILE_CREATE_MODE_*
	NPC_BYTE										i_ucAlarmEventTable[16];		//NPC_D_MON_CSD_ALARM_EVENT_*NPC_D_MON_CSD_FILE_CREATE_MODE_ALARM
	NPC_INT											i_iAlarmEventNum;				//
	NPC_S_TD_DATE									i_tStartData;					//(
	NPC_S_TD_DATE									i_tEndData;						//
	
	NPC_INT											o_iFileNum;						//
	
} NPC_S_DPS_MSG_BODY_EVENT_E2_FILE_DATA_QUERY, *PNPC_S_DPS_MSG_BODY_EVENT_E2_FILE_DATA_QUERY;

//-------------------------------------------------------------------------------

typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E2_FILE_OPEN
{
	NPC_CHAR										i_sFileFlag[NPC_D_MON_CSD_MAX_FILE_FLAG_LEN];		//
	NPC_DWORD										i_dwStartOffsetDataPos;			//
	NPC_DWORD										i_dwStartOffsetTimePos;			//


	NPC_DWORD										o_dwFileReadId;					//ID
	NPC_S_MON_MPS_FILE_INFO							o_tFileInfo;					//

} NPC_S_DPS_MSG_BODY_EVENT_E2_FILE_OPEN, *PNPC_S_DPS_MSG_BODY_EVENT_E2_FILE_OPEN;


typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E2_FILE_OPEN_BY_TIME
{
	NPC_INT											i_iChNo;						//-1
	NPC_INT											i_iStreamNo;					//-1
	NPC_INT											i_iFileType;					//NPC_D_MON_CSD_FILE_TYPE_*
	NPC_INT											i_iCreateMode;					//NPC_D_MON_CSD_FILE_CREATE_MODE_*
	NPC_BYTE										i_ucAlarmEventTable[16];		//NPC_D_MON_CSD_ALARM_EVENT_*NPC_D_MON_CSD_FILE_CREATE_MODE_ALARM
	NPC_INT											i_iAlarmEventNum;				//
	NPC_S_TD_DATE_TIME								i_tStartTime;					//
	NPC_S_TD_DATE_TIME								i_tEndTime;						//,
	
	NPC_DWORD										o_dwFileReadId;					//ID
	NPC_S_MON_MPS_FILE_INFO							o_tFileInfo;					//
	
} NPC_S_DPS_MSG_BODY_EVENT_E2_FILE_OPEN_BY_TIME, *PNPC_S_DPS_MSG_BODY_EVENT_E2_FILE_OPEN_BY_TIME;


typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E2_FILE_CLOSE
{
	NPC_DWORD										i_dwFileReadId;					//ID

} NPC_S_DPS_MSG_BODY_EVENT_E2_FILE_CLOSE, *PNPC_S_DPS_MSG_BODY_EVENT_E2_FILE_CLOSE;


typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E2_FILE_READ
{
	NPC_DWORD										i_dwFileReadId;					//ID
	NPC_DWORD										i_dwRequId;						//ID
	NPC_BYTE										i_ucReqDataType;				//0123100
	NPC_BYTE										i_ucReqDataSize;				//K
																					//0
																					//10K

	NPC_BYTE										o_ucRetDataType;				//123
	NPC_BYTE										o_ucFrameType:4;				//NPC_D_MON_CSD_VIDEO_FRAME_TYPE_*
	NPC_BYTE										o_ucIfDataEnd:2;				//012
	NPC_BYTE										o_ucReserve1:2;					//1
	NPC_BYTE										o_ucMediaCodecId;				//NPC_D_MON_CSD_CODEC_ID_*
	NPC_BYTE										o_ucVideoFrameRate;				//
	NPC_SHORT										o_nPBSpeed;						//NPC_D_DPS_PB_*
	NPC_DWORD										o_dwOffsetDataPos;				//
	NPC_DWORD										o_dwOffsetTimePos;				//
	NPC_S_TD_DATE_TIME								o_tDataTime;					//
	NPC_DWORD										o_dwDataLen;					//

} NPC_S_DPS_MSG_BODY_EVENT_E2_FILE_READ, *PNPC_S_DPS_MSG_BODY_EVENT_E2_FILE_READ;



typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E2_FILE_SEEK
{
	NPC_DWORD										i_dwFileReadId;					//ID
	NPC_DWORD										i_dwOffsetTimePos;				//0

} NPC_S_DPS_MSG_BODY_EVENT_E2_FILE_SEEK, *PNPC_S_DPS_MSG_BODY_EVENT_E2_FILE_SEEK;

//()
typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E2_FILE_SEEK_BY_TIME
{
	NPC_DWORD										i_dwFileReadId;					//ID
	NPC_S_TD_DATE_TIME								i_tOffsetTimePos;				//

} NPC_S_DPS_MSG_BODY_EVENT_E2_FILE_SEEK_BY_TIME, *PNPC_S_DPS_MSG_BODY_EVENT_E2_FILE_SEEK_BY_TIME;

//())
typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E2_FILE_SPEED_CTL
{
	NPC_DWORD										i_dwFileReadId;					//ID
	NPC_INT											i_iCtlType;						//0=1-1
	NPC_INT											i_iCtlLevel;					//NPC_D_MON_CSD_PLAYBACK_*
} NPC_S_DPS_MSG_BODY_EVENT_E2_FILE_SPEED_CTL, *PNPC_S_DPS_MSG_BODY_EVENT_E2_FILE_SPEED_CTL;


typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E2_FILE_QVIDEO
{
	NPC_DWORD										i_dwFileReadId;					//ID

	NPC_INT											o_iVideoFrameRate;				//
	NPC_INT											o_iVideoGop;					//GOP

} NPC_S_DPS_MSG_BODY_EVENT_E2_FILE_QVIDEO, *PNPC_S_DPS_MSG_BODY_EVENT_E2_FILE_QVIDEO;

//IPI
typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E2_FILE_ONLY_IFRAME
{
	NPC_DWORD										i_dwFileReadId;					//ID
	NPC_INT											i_iDiscardIFrame;				//I0I11I1I22I

	NPC_INT											o_iVideoFrameRate;				//
	NPC_INT											o_iVideoGop;					//GOP

} NPC_S_DPS_MSG_BODY_EVENT_E2_FILE_ONLY_IFRAME, *PNPC_S_DPS_MSG_BODY_EVENT_E2_FILE_ONLY_IFRAME;


typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E2_FILE_RECOVER_ALLFRAME
{
	NPC_DWORD										i_dwFileReadId;					//ID

} NPC_S_DPS_MSG_BODY_EVENT_E2_FILE_RECOVER_ALLFRAME, *PNPC_S_DPS_MSG_BODY_EVENT_E2_FILE_RECOVER_ALLFRAME;


//-------------------------------------------------------------------------------

typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E2_TALK_START
{
	NPC_INT											i_iTalkChNo;					//

	NPC_INT											o_iDevAudioCodecId;				//IDNPC_D_MON_CSD_CODEC_ID_AUDIO_*
	NPC_INT											o_iDevAudioBitRate;				//
	NPC_INT											o_iDevAudioSampleRate;			//
	NPC_INT											o_iDevAudioChNum;				//

} NPC_S_DPS_MSG_BODY_EVENT_E2_TALK_START, *PNPC_S_DPS_MSG_BODY_EVENT_E2_TALK_START;


typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E2_TALK_START_EX
{
	NPC_INT											i_iTalkChNo;					//

/*	NPC_INT											i_iAudioCodecId;				//IDNPC_D_MON_CSD_CODEC_ID_*
	NPC_INT											i_iAudioBitRate;				//
	NPC_INT											i_iAudioSampleRate;				//
	NPC_INT											i_iAudioChNum;					//

	NPC_INT											i_iVideoCodecId;				//IDNPC_D_MON_CODEC_ID_*
	NPC_INT											i_iVideoWidth;					//
	NPC_INT											i_iVideoHeight;					//
	NPC_INT											i_iVideoBitRate;				//
	NPC_INT											i_iVideoFrameRate;				//
	*/
	NPC_INT											o_iDevAudioCodecId;				//IDNPC_D_MON_CSD_CODEC_ID_*
	NPC_INT											o_iDevAudioBitRate;				//
	NPC_INT											o_iDevAudioSampleRate;			//
	NPC_INT											o_iDevAudioChNum;				//
	
	NPC_INT											o_iDevVideoCodecId;				//IDNPC_D_MON_CODEC_ID_*
	NPC_INT											o_iDevVideoWidth;				//
	NPC_INT											o_iDevVideoHeight;				//
	NPC_INT											o_iDevVideoBitRate;				//
	NPC_INT											o_iDevVideoFrameRate;			//
	
	NPC_BYTE										o_ucReserve[96];				//
} NPC_S_DPS_MSG_BODY_EVENT_E2_TALK_START_EX, *PNPC_S_DPS_MSG_BODY_EVENT_E2_TALK_START_EX;


typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E2_TALK_STOP
{
	NPC_INT											i_iTalkChNo;					//

} NPC_S_DPS_MSG_BODY_EVENT_E2_TALK_STOP, *PNPC_S_DPS_MSG_BODY_EVENT_E2_TALK_STOP;


typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E2_TALK_STOP_EX
{
	NPC_INT											i_iTalkChNo;					//
	
} NPC_S_DPS_MSG_BODY_EVENT_E2_TALK_STOP_EX, *PNPC_S_DPS_MSG_BODY_EVENT_E2_TALK_STOP_EX;

//-------------------------------------------------------------------------------

typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E2_ALARM_INFO
{
	NPC_INT											i_iChNo;						//
	NPC_INT											i_iAlarmEvent;					//NPC_D_MON_CSD_ALARM_EVENT_*
	NPC_INT											i_iAlarmState;					//01
	NPC_CHAR										i_sAlarmInfo[128];				//

} NPC_S_DPS_MSG_BODY_EVENT_E2_ALARM_INFO, *PNPC_S_DPS_MSG_BODY_EVENT_E2_ALARM_INFO;


typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E2_EX_ALARM_INFO
{
	NPC_CHAR										i_sAlarmId[32];					//ID+20150301091022001
//	NPC_INT											i_iChNo;						//
	NPC_USHORT										i_iChNo;						//
	NPC_USHORT										i_usExVerNo;					//NPC_S_ALARM_PUSH_EX_INFO_V*
	NPC_INT											i_iAlarmEvent;					//NPC_D_MON_CSD_ALARM_EVENT_*
	NPC_CHAR										i_sAlarmInfo[128];				//
#ifndef NPC_D_TDKS
	NPC_S_TD_DATE_TIME								i_tAlarmTime;					//
#endif
} NPC_S_DPS_MSG_BODY_EVENT_E2_EX_ALARM_INFO, *PNPC_S_DPS_MSG_BODY_EVENT_E2_EX_ALARM_INFO;

//-------------------------------------------------------------------------------

typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E3_MODIFY_USER_PWD
{
	NPC_CHAR										i_sUserName[32];				//
	NPC_CHAR										i_sOldPwd[32];					//
	NPC_CHAR										i_sNewPwd[32];					//

} NPC_S_DPS_MSG_BODY_EVENT_E3_MODIFY_USER_PWD, *PNPC_S_DPS_MSG_BODY_EVENT_E3_MODIFY_USER_PWD;

//NPC_PVM_OrderCfgDef.h
typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E3_GET_CONFIG
{
	NPC_INT											i_iCfgFuncId;					//IDNPC_D_PVM_CFG_FUNCID_*

	NPC_INT											io_iCfgDataLen;					//

} NPC_S_DPS_MSG_BODY_EVENT_E3_GET_CONFIG, *PNPC_S_DPS_MSG_BODY_EVENT_E3_GET_CONFIG;

//NPC_PVM_OrderCfgDef.h
typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E3_SET_CONFIG
{
	NPC_INT											i_iCfgFuncId;					//IDNPC_D_PVM_CFG_FUNCID_*
	NPC_INT											i_iCfgDataLen;					//

} NPC_S_DPS_MSG_BODY_EVENT_E3_SET_CONFIG, *PNPC_S_DPS_MSG_BODY_EVENT_E3_SET_CONFIG;

//NPC_PVM_OrderCfgDef.h
typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E3_GET_DEF_CONFIG
{
	NPC_INT											i_iCfgFuncId;					//IDNPC_D_PVM_CFG_FUNCID_*
	NPC_INT											i_iChNo;						//

	NPC_INT											io_iCfgDataLen;					//

} NPC_S_DPS_MSG_BODY_EVENT_E3_GET_DEF_CONFIG, *PNPC_S_DPS_MSG_BODY_EVENT_E3_GET_DEF_CONFIG;

//XML
typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E3_IEC_IMP_CONFIG
{
	NPC_INT											i_iCfgDataLen;					//XML

} NPC_S_DPS_MSG_BODY_EVENT_E3_IEC_IMP_CONFIG, *PNPC_S_DPS_MSG_BODY_EVENT_E3_IEC_IMP_CONFIG;

//XML
typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E3_IEC_EXP_CONFIG
{
	NPC_INT											o_iCfgDataLen;					//XML

} NPC_S_DPS_MSG_BODY_EVENT_E3_IEC_EXP_CONFIG, *PNPC_S_DPS_MSG_BODY_EVENT_E3_IEC_EXP_CONFIG;


//-------------------------------------------------------------------------------

typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E3_QUERY_NET_INFO
{
	NPC_INT											o_iNetCardNum;					//

} NPC_S_DPS_MSG_BODY_EVENT_E3_QUERY_NET_INFO, *PNPC_S_DPS_MSG_BODY_EVENT_E3_QUERY_NET_INFO;


typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E3_NET_CARD_INFO
{
	NPC_CHAR										sNetCardName[32];				//
	NPC_BYTE										sMac[6];						//MAC
	NPC_BOOL										bIfOpenDhcp;					//DHCPTRUE
	NPC_CHAR										sIpaddr[16];					//IP
	NPC_CHAR										sSubmask[16];					//
	NPC_CHAR										sGateway[16];					//

} NPC_S_DPS_MSG_BODY_EVENT_E3_NET_CARD_INFO, *PNPC_S_DPS_MSG_BODY_EVENT_E3_NET_CARD_INFO;


typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E3_MODIFY_NET_ADDR
{
	NPC_CHAR										i_sNetCardName[32];				//
	NPC_BYTE										i_sMac[6];						//MAC
	NPC_BOOL										i_bIfOpenDhcp;					//DHCPTRUE
	NPC_CHAR										i_sIpaddr[16];					//IP
	NPC_CHAR										i_sSubmask[16];					//
	NPC_CHAR										i_sGateway[16];					//

} NPC_S_DPS_MSG_BODY_EVENT_E3_MODIFY_NET_ADDR, *PNPC_S_DPS_MSG_BODY_EVENT_E3_MODIFY_NET_ADDR;


//------------------------------------------------------------------------------

typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E3_COM_OPEN
{
	NPC_DWORD										i_dwClientConnId;				//ID
	NPC_INT											i_iComType;						//0RS2321RS485
	NPC_INT											i_iPortNo;						//
	NPC_INT											i_iBaudRate;					//4800144002880036600
	NPC_INT											i_iDataBit;						//8
	NPC_INT											i_iStopBit;						//1
	NPC_INT											i_iCheckBit;					//

} NPC_S_DPS_MSG_BODY_EVENT_E3_COM_OPEN, *PNPC_S_DPS_MSG_BODY_EVENT_E3_COM_OPEN;


typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E3_COM_CLOSE
{
	NPC_DWORD										i_dwClientConnId;				//ID
	NPC_BOOL										i_bIfCloseAllCom;				//ID
	NPC_INT											i_iComType;						//0RS2321RS485
	NPC_INT											i_iPortNo;						//

} NPC_S_DPS_MSG_BODY_EVENT_E3_COM_CLOSE, *PNPC_S_DPS_MSG_BODY_EVENT_E3_COM_CLOSE;

//()
typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E3_COM_SEND_DATA
{
	NPC_DWORD										i_dwClientConnId;				//ID
	NPC_INT											i_iComType;						//0RS2321RS485
	NPC_INT											i_iPortNo;						//
	NPC_INT											i_iDataLen;						//

} NPC_S_DPS_MSG_BODY_EVENT_E3_COM_SEND_DATA, *PNPC_S_DPS_MSG_BODY_EVENT_E3_COM_SEND_DATA;

//()
typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E3_COM_SUBS_DATA
{
	NPC_DWORD										i_dwClientConnId;				//ID
	NPC_INT											i_iComType;						//0RS2321RS485
	NPC_INT											i_iPortNo;						//
	NPC_INT											i_iDataLen;						//

} NPC_S_DPS_MSG_BODY_EVENT_E3_COM_SUBS_DATA, *PNPC_S_DPS_MSG_BODY_EVENT_E3_COM_SUBS_DATA;


//------------------------------------------------------------------------------

typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E3_UNS_ADD_USER
{
	NPC_CHAR										i_sUserName[32];				//
	NPC_CHAR										i_sUserPwd[32];					//
	NPC_DWORD										i_dwGlobalPop;					//NPC_D_DPS_POP_*
	NPC_INT											i_iChNum;						//44NPC_D_DPS_POP_*
	NPC_DWORD										i_dwChPopTable[64];				//NPC_D_DPS_POP_*

} NPC_S_DPS_MSG_BODY_EVENT_E3_UNS_ADD_USER, *PNPC_S_DPS_MSG_BODY_EVENT_E3_UNS_ADD_USER;


typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E3_UNS_DEL_USER
{
	NPC_CHAR										i_sUserName[32];				//

} NPC_S_DPS_MSG_BODY_EVENT_E3_UNS_DEL_USER, *PNPC_S_DPS_MSG_BODY_EVENT_E3_UNS_DEL_USER;


typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E3_UNS_GET_USER_POP
{
	NPC_CHAR										i_sUserName[32];				//

	NPC_DWORD										o_dwGlobalPop;					//NPC_D_DPS_POP_*
	NPC_INT											o_iChNum;						//44NPC_D_DPS_POP_*
	NPC_DWORD										o_dwChPopTable[64];				//NPC_D_DPS_POP_*

} NPC_S_DPS_MSG_BODY_EVENT_E3_UNS_GET_USER_POP, *PNPC_S_DPS_MSG_BODY_EVENT_E3_UNS_GET_USER_POP;


typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E3_UNS_SET_USER_POP
{
	NPC_CHAR										i_sUserName[32];				//
	NPC_DWORD										i_dwGlobalPop;					//NPC_D_DPS_POP_*
	NPC_INT											i_iChNum;						//44NPC_D_DPS_POP_*
	NPC_DWORD										i_dwChPopTable[64];				//NPC_D_DPS_POP_*

} NPC_S_DPS_MSG_BODY_EVENT_E3_UNS_SET_USER_POP, *PNPC_S_DPS_MSG_BODY_EVENT_E3_UNS_SET_USER_POP;


//-------------------------------------------------------------------------------

typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E7_CUSTOM
{
	NPC_INT											i_iCusFuncId;					//ID
	NPC_INT											i_iBodyLen;						//

} NPC_S_DPS_MSG_BODY_EVENT_E7_CUSTOM, *PNPC_S_DPS_MSG_BODY_EVENT_E7_CUSTOM;


typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E7_TRANS_DATA
{
	NPC_INT											i_iFuncId;						//ID
	NPC_INT											i_iDataLen;						//
	
} NPC_S_DPS_MSG_BODY_EVENT_E7_TRANS_DATA, *PNPC_S_DPS_MSG_BODY_EVENT_E7_TRANS_DATA;

//-------------------------------------------------------------------------------

typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E7_RMY_QUERY_ABILITY
{
	NPC_INT											i_iRequVerNo;					//

	NPC_INT											o_iAbilityDataLen;				//,,NPC_PVM_OrderCfgDef.h

} NPC_S_DPS_MSG_BODY_EVENT_E7_RMY_QUERY_ABILITY, *PNPC_S_DPS_MSG_BODY_EVENT_E7_RMY_QUERY_ABILITY;


//------------------------------------------------------------------------------

typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E7_DUP_QUERY_DEV_VER_INFO
{
	NPC_USHORT										o_usModuleType[4];				//,0:,1:UI,2:SYS,3:UI&SYS
	NPC_UINT										o_uiModuleVerNo[4];				//,,:x.x.x.x,

} NPC_S_DPS_MSG_BODY_EVENT_E7_DUP_QUERY_DEV_VER_INFO, *PNPC_S_DPS_MSG_BODY_EVENT_E7_DUP_QUERY_DEV_VER_INFO;


typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E7_DUP_REQU_UPGRADE
{
	NPC_USHORT										i_usModuleType;					//,0:,1:UI,2:SYS,3:UI&SYS
	NPC_USHORT										i_usCheckSum;					//
	NPC_INT											i_iFileSize;					//()

	NPC_UINT										o_uiUpgradeId;					//ID

} NPC_S_DPS_MSG_BODY_EVENT_E7_DUP_REQU_UPGRADE, *PNPC_S_DPS_MSG_BODY_EVENT_E7_DUP_REQU_UPGRADE;


typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E7_DUP_QUERY_PROGRESS
{
	NPC_UINT										i_uiUpgradeId;					//ID

	NPC_INT											o_iUpgProgress;					//,0~100,FLASH

} NPC_S_DPS_MSG_BODY_EVENT_E7_DUP_QUERY_PROGRESS, *PNPC_S_DPS_MSG_BODY_EVENT_E7_DUP_QUERY_PROGRESS;

//()
typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E7_DUP_QUERY_TRANS_POS
{
	NPC_UINT										i_uiUpgradeId;					//ID

	NPC_INT											o_iTransPos;					//0

} NPC_S_DPS_MSG_BODY_EVENT_E7_DUP_QUERY_TRANS_POS, *PNPC_S_DPS_MSG_BODY_EVENT_E7_DUP_QUERY_TRANS_POS;


typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E7_DUP_UPGRADE_DATA
{
	NPC_UINT										i_uiUpgradeId;					//ID
	NPC_INT											i_iUpgDataLen;					//,

} NPC_S_DPS_MSG_BODY_EVENT_E7_DUP_UPGRADE_DATA, *PNPC_S_DPS_MSG_BODY_EVENT_E7_DUP_UPGRADE_DATA;


typedef struct _NPC_S_DPS_MSG_BODY_EVENT_E9_CHS_TIMER_SNAPSHOT
{
	NPC_DWORD									i_dwSnapshotId;						//ID
	NPC_INT										i_iChNo;							//
	
	NPC_CHAR									o_sPicUrl[256];						//URL	
	NPC_CHAR									o_sThumUrl[256];					//URL
	
	NPC_BYTE									io_sReserve[256];					//	
} NPC_S_DPS_MSG_BODY_EVENT_E9_CHS_TIMER_SNAPSHOT, *PNPC_S_DPS_MSG_BODY_EVENT_E9_CHS_TIMER_SNAPSHOT;

//-------------------------------------------------------------------------------

typedef struct _NPC_S_DPS_MSG_BODY_MEDIA_E8_VIDEO_FRAME
{
	NPC_USHORT										i_usChNo;						//
	NPC_USHORT										i_usStreamNo;					//01
	NPC_USHORT										i_usFrameType;					//NPC_D_MON_CSD_VIDEO_FRAME_TYPE_*
	NPC_BYTE										i_ucReserve[2];					//

} NPC_S_DPS_MSG_BODY_MEDIA_E8_VIDEO_FRAME, *PNPC_S_DPS_MSG_BODY_MEDIA_E8_VIDEO_FRAME;


typedef struct _NPC_S_DPS_MSG_BODY_MEDIA_E8_AUDIO_FRAME
{
	NPC_USHORT										i_usChNo;						//
	NPC_USHORT										i_usStreamNo;					//01

} NPC_S_DPS_MSG_BODY_MEDIA_E8_AUDIO_FRAME, *PNPC_S_DPS_MSG_BODY_MEDIA_E8_AUDIO_FRAME;



typedef struct _NPC_S_DPS_MSG_BODY_MEDIA_E8_VIDEO_FRAME_EX
{
	NPC_USHORT										i_usChNo;						//
	NPC_USHORT										i_usStreamNo;					//01
	NPC_USHORT										i_usFrameType;					//NPC_D_MON_CSD_VIDEO_FRAME_TYPE_*
	NPC_BYTE										i_ucReserve[2];					//
	NPC_DWORD										i_dwTimestamp;					//
	NPC_BYTE										i_ucReserve2[16];				//2
	
} NPC_S_DPS_MSG_BODY_MEDIA_E8_VIDEO_FRAME_EX, *PNPC_S_DPS_MSG_BODY_MEDIA_E8_VIDEO_FRAME_EX;


typedef struct _NPC_S_DPS_MSG_BODY_MEDIA_E8_AUDIO_FRAME_EX
{
	NPC_USHORT										i_usChNo;						//
	NPC_USHORT										i_usStreamNo;					//01
	NPC_DWORD										i_dwTimestamp;					//
	NPC_BYTE										i_ucReserve[16];				//	
} NPC_S_DPS_MSG_BODY_MEDIA_E8_AUDIO_FRAME_EX, *PNPC_S_DPS_MSG_BODY_MEDIA_E8_AUDIO_FRAME_EX;

#ifdef NPC_D_TDKS
//-------------------------------------------------------------------------------
///
typedef struct _NPC_S_DPS_MSG_BODY_MEDIA_QV_PACKET
{
	NPC_USHORT										i_usChNo;						//
	NPC_USHORT										i_usStreamNo;					//01
    PNPC_VOID                                       i_pPacket;
} NPC_S_DPS_MSG_BODY_MEDIA_QV_PACKET, *PNPC_S_DPS_MSG_BODY_MEDIA_QV_PACKET;
#endif

#endif

