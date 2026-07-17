/*----------------------------------------------------------------------------
 * Copyright(c)  :  NPC CORPORTAION All Rights Reserved                       
 * FileName      :  NPC_MON_MpsDef.h
 * Version       :  1.0
 * Author        :  CCH
 * DateTime      :  2013-08-12
 * Description   :  
 *----------------------------------------------------------------------------*/

#ifndef __NPC_MON_MPSDEF_H
#define __NPC_MON_MPSDEF_H

#include "../Head/NPC_TypeDef.h"
#include "../Head/NPC_MON_ConsDef.h"


#pragma pack(1)


typedef struct _NPC_S_MON_MPS_FILE_INFO
{
	NPC_CHAR										sFileFlag[NPC_D_MON_CSD_MAX_FILE_FLAG_LEN];		//
	NPC_INT											iFileType;					//NPC_D_MON_CSD_FILE_TYPE_*
	NPC_INT											iCreateMode;				//NPC_D_MON_CSD_FILE_CREATE_MODE_*
	NPC_INT											iAlarmEvent;				//NPC_D_MON_CSD_ALARM_EVENT_*NPC_D_MON_CSD_FILE_CREATE_MODE_ALARM
	NPC_S_TD_DATE_TIME								tStartTime;					//
	NPC_S_TD_DATE_TIME								tEndTime;					//
	NPC_DWORD										dwFileTimeLen;				//
	NPC_DWORD										dwFileSize;					//KB

	NPC_BOOL										bVideoFlag;					//TRUEFALSE
	NPC_BOOL										bAudioFlag;					//TRUEFALSE
	NPC_BOOL										bPictureFlag;				//TRUEFALSETRUE

	NPC_INT											iVideoCodecId;				//IDNPC_D_MON_CSD_CODEC_ID_VEDIO_*
	NPC_INT											iVideoFrameRate;			//
	NPC_INT											iVideoBitRate;				//kbps
	NPC_USHORT										usVideoWidth;				//
	NPC_USHORT										usVideoHeight;				//

	NPC_INT											iAudioCodecId;				//IDNPC_D_MON_CSD_CODEC_ID_AUDIO_*
	NPC_INT											iAudioBitRate;				//kbps
	NPC_INT											iAudioSampleRate;			//
	NPC_INT											iAudioChNum;				//

	NPC_INT											iPictureFormat;				//NPC_D_MON_CSD_PIC_FORMAT_*

} NPC_S_MON_MPS_FILE_INFO, *PNPC_S_MON_MPS_FILE_INFO;


typedef struct _NPC_S_MON_MPS_FILE_HEAD_INFO
{
	NPC_CHAR										sFileFlag[128];				//
	NPC_USHORT										usChNo;						//
	NPC_BYTE										ucStreamNo;					//
	NPC_BYTE										ucFileType;					//NPC_D_MON_CSD_FILE_TYPE_*
	NPC_BYTE										ucCreateMode;				//NPC_D_MON_CSD_FILE_CREATE_MODE_*
	NPC_BYTE										ucAlarmEvent;				//NPC_D_MON_CSD_ALARM_EVENT_*NPC_D_MON_CSD_FILE_CREATE_MODE_ALARM
	NPC_BYTE										ucReserve1[2];				//1
	NPC_S_TD_DATE_TIME								tStartTime;					//
	NPC_S_TD_DATE_TIME								tEndTime;					//
	NPC_UINT										uiFileTimeLen;				//
	NPC_UINT										uiFileSize;					//KB

	//ucFileTypeNPC_D_MON_CSD_FILE_TYPE_RECORD
	NPC_BYTE										ucVideoFlag;				//10
	NPC_BYTE										ucAudioFlag;				//10

	NPC_BYTE										ucVideoCodecId;				//IDNPC_D_MON_CSD_CODEC_ID_VEDIO_*
	NPC_BYTE										ucVideoFrameRate;			//
	NPC_UINT										uiVideoBitRate;				//kbps
	NPC_USHORT										usVideoWidth;				//
	NPC_USHORT										usVideoHeight;				//

	NPC_USHORT										usAudioCodecId;				//IDNPC_D_MON_CSD_CODEC_ID_AUDIO_*
	NPC_USHORT										usAudioBitRate;				//kbps
	NPC_UINT										uiAudioSampleRate;			//
	NPC_USHORT										usAudioChNum;				//

	//ucFileTypeNPC_D_MON_CSD_FILE_TYPE_PICTRUE
	NPC_BYTE										ucPictureFormat;			//NPC_D_MON_CSD_PIC_FORMAT_*
	NPC_BYTE										ucReserve2;					//2

} NPC_S_MON_MPS_FILE_HEAD_INFO, *PNPC_S_MON_MPS_FILE_HEAD_INFO;


typedef struct _NPC_S_MON_MPS_FILE_RANGE_INFO
{
	NPC_DWORD										dwFileFlag;					//	
	NPC_INT											iCreateMode;				//NPC_D_MON_CSD_FILE_CREATE_MODE_*
	NPC_INT											iAlarmEvent;				//NPC_D_MON_CSD_ALARM_EVENT_*NPC_D_MON_CSD_FILE_CREATE_MODE_ALARM

	NPC_S_TD_DATE_TIME								tStartTime;					//
	NPC_S_TD_DATE_TIME								tEndTime;					//
}NPC_S_MON_MPS_FILE_RANGE_INFO,*PNPC_S_MON_MPS_FILE_RANGE_INFO;


typedef struct _NPC_S_MON_MPS_RECORD_DATE
{
	NPC_INT											iCreateMode;				//NPC_D_MON_CSD_FILE_CREATE_MODE_*
	NPC_INT											iAlarmEvent;				//NPC_D_MON_CSD_ALARM_EVENT_*NPC_D_MON_CSD_FILE_CREATE_MODE_ALARM
	
	NPC_S_TD_DATE									tRecordDate;				//
	
	NPC_BYTE										sRes[16];					//
}NPC_S_MON_MPS_RECORD_DATE,*PNPC_S_MON_MPS_RECORD_DATE;

#pragma pack()

#endif

