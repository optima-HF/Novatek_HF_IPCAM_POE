/*----------------------------------------------------------------------------
 * Copyright(c)  :  NPC CORPORTAION All Rights Reserved                       
 * FileName      :  NPC_PVM_OrderCfgDef.h
 * Version       :  1.0
 * Author        :  CCH
 * DateTime      :  2013-10-04
 * Description   :  
 *----------------------------------------------------------------------------*/

#ifndef __NPC_PVM_ORDERCFGDEF_H
#define __NPC_PVM_ORDERCFGDEF_H

#include "../Head/NPC_TypeDef.h"


//------------------------------------------------------------------------------

#define NPC_D_PVM_CFG_CHECK_TIME_SECT_NUM						6				//
#define NPC_D_PVM_CFG_REC_PLAN_TIME_SECT_NUM					6				//


//------------------------------------------------------------------------------
//ID
#define NPC_D_PVM_CFG_FUNCID_DEV_NAME							1				//
#define NPC_D_PVM_CFG_FUNCID_DEV_IP								2				//IP
#define NPC_D_PVM_CFG_FUNCID_DEV_WIFI							3				//WIFI
#define NPC_D_PVM_CFG_FUNCID_GET_WIFIAP_LIST					4				//WIFIAP
#define NPC_D_PVM_CFG_FUNCID_DEV_CODEC							5				//

#define NPC_D_PVM_CFG_FUNCID_DEV_ALARM_MOTION_DETECT			6				//
#define NPC_D_PVM_CFG_FUNCID_DEV_ALARM_PROBE					7				//
#define NPC_D_PVM_CFG_FUNCID_DEV_ALARM_BLIND_DETECT				8				//
#define NPC_D_PVM_CFG_FUNCID_DEV_ALARM_LOSS_DETECT				9				//

#define NPC_D_PVM_CFG_FUNCID_DEV_SYS_TIME						20				//
#define NPC_D_PVM_CFG_FUNCID_DEV_INFO							21				//
#define NPC_D_PVM_CFG_FUNCID_CH_NAME							22				//

#define NPC_D_PVM_CFG_FUNCID_CAMERA_PARAM						40				//
#define NPC_D_PVM_CFG_FUNCID_CAMERA_VIDEO_COLOR					41				//

#define NPC_D_PVM_CFG_FUNCID_DEV_RECORD_PLAN					50				//
#define NPC_D_PVM_CFG_FUNCID_ALARM_CLOUD_STORAGE				51				//

#define NPC_D_PVM_CFG_FUNCID_STORAGE_QUERY_SIZE					60				//
#define NPC_D_PVM_CFG_FUNCID_STORAGE_FORMAT						61				//

#define NPC_D_DPS_JSON_FUNCID_LIGHTMODE    						110  	///

//------------------------------------------------------------------------------

typedef struct _NPC_S_PVM_IMD_CFG_DEV_NAME
{
	NPC_CHAR									sDevName[64];					//

} NPC_S_PVM_IMD_CFG_DEV_NAME, *PNPC_S_PVM_IMD_CFG_DEV_NAME;

//IP
typedef struct _NPC_S_PVM_IMD_CFG_DEV_IP
{
	NPC_CHAR									sNetcardName[32];				//
	NPC_CHAR									sMac[32];						//MACXX-XX-

	NPC_BOOL									bDhcpEnable;					//DHCP
	NPC_CHAR									sIpaddr[16];					//IP
	NPC_CHAR									sNetmask[16];					//
	NPC_CHAR									sGateway[16];					//

} NPC_S_PVM_IMD_CFG_DEV_IP, *PNPC_S_PVM_IMD_CFG_DEV_IP;

//WIFI
typedef struct _NPC_S_PVM_IMD_CFG_DEV_WIFI
{
	NPC_CHAR									sNetcardName[32];				//
	NPC_CHAR									sMac[32];						//MACWIFIXX-XX-

	NPC_BOOL									bEnable;						//

	NPC_CHAR									sWifiSSID[32];					//WIFI SSID
	NPC_CHAR									sWifiPwd[32];					//WIFI

	NPC_BOOL									bFieldEnable_AuthType;			//TRUEsAuthType
	NPC_BOOL									bFieldEnable_EncrypType;		//
	NPC_BOOL									bFieldEnable_Channel;			//
	NPC_BOOL									bFieldEnable_RSSI;				//

	NPC_CHAR									sAuthType[32];					//
	NPC_CHAR									sEncrypType[32];				//
	NPC_INT										iChannel;						//
	NPC_INT										iRSSI;							//0~1000100

	NPC_BOOL									bIfSetNetParam;					//TRUEFALSE
	NPC_BOOL									bDhcpEnable;					//DHCP
	NPC_CHAR									sIpaddr[16];					//IP
	NPC_CHAR									sNetmask[16];					//
	NPC_CHAR									sGateway[16];					//

} NPC_S_PVM_IMD_CFG_DEV_WIFI, *PNPC_S_PVM_IMD_CFG_DEV_WIFI;

//WIFIAPNPC_S_PVM_IMD_WIFIAP_INFO
typedef struct _NPC_S_PVM_IMD_CFG_GET_WIFIAP_LIST
{
	NPC_INT										iWifiApNum;						//WIFIAP

} NPC_S_PVM_IMD_CFG_GET_WIFIAP_LIST, *PNPC_S_PVM_IMD_CFG_GET_WIFIAP_LIST;

//WIFIAP
typedef struct _NPC_S_PVM_IMD_CFG_WIFIAP_INFO
{
	NPC_CHAR									sSSID[32];						//SSID
	NPC_CHAR									sAuthType[32];					//
	NPC_CHAR									sEncrypType[32];				//
	NPC_INT										iChannel;						//
	NPC_INT										iRSSI;							//0~1000100

} NPC_S_PVM_IMD_CFG_WIFIAP_INFO, *PNPC_S_PVM_IMD_CFG_WIFIAP_INFO;


typedef struct _NPC_S_PVM_IMD_CFG_CODEC_INFO
{
	NPC_BOOL									bVideoEnable;					//
	NPC_BOOL									bAudioEnable;					//

	struct _VideoFormat
	{
		NPC_INT									iCodecId;						//IDNPC_D_MON_CSD_CODEC_ID_VEDIO_*
		NPC_INT									iResolution;					//NPC_D_MON_CSD_VEDIO_RESOLUTION_*
		NPC_INT									iBitRateControl;				//NPC_D_MON_CSD_BITRATECTRL_*"CBR""VBR""MBR"
		NPC_INT									iBitRate;						//kbps
		NPC_INT									iFrameRate;						//-33-5~30
		NPC_INT									iGOP;							//I
		NPC_INT									iQuality;						//1-6

	} tVideoFormat;

	struct _AudioFormat
	{
		NPC_INT									iCodecId;						//IDNPC_D_MON_CSD_CODEC_ID_AUDIO_*
		NPC_INT									iBitRate;						//kbps
		NPC_INT									iSampleRate;					//
		NPC_INT									iMaxVolume;						//

	} tAudioFormat;

} NPC_S_PVM_IMD_CFG_CODEC_INFO, *PNPC_S_PVM_IMD_CFG_CODEC_INFO;


typedef struct _NPC_S_PVM_IMD_CFG_DEV_CODEC
{
	NPC_INT										iChNo;							//

	NPC_INT										iCodecNum;						//
	NPC_S_PVM_IMD_CFG_CODEC_INFO				tCodecInfo[5];					//12

} NPC_S_PVM_IMD_CFG_DEV_CODEC, *PNPC_S_PVM_IMD_CFG_DEV_CODEC;


typedef struct _NPC_S_PVM_IMD_CFG_DEV_ALARM_MOTION_DETECT
{
	NPC_INT										iChNo;							//
	NPC_BOOL									bIfEnable;						//

	NPC_BOOL									bFuncEnable_Level;				//TRUEFALSE
	NPC_BOOL									bFuncEnable_Region;				//
	NPC_BOOL									bFuncEnable_Photo;				//
	NPC_BOOL									bFuncEnable_Record;				//
	NPC_BOOL									bFuncEnable_AlarmOut;			//
	NPC_BOOL									bFuncEnable_Beep;				//
	NPC_BOOL									bFuncEnable_WeekSect;			//

	NPC_INT										iLevel;							//
	NPC_DWORD									dwRegion[32];					//01323232*32
	NPC_BOOL									bPhotoEnable;					//
	NPC_BOOL									bRecordEnable;					//
	NPC_INT										iRecordDelayedTime;				//
	NPC_BOOL									bAlarmOutEnable;				//
	NPC_INT										iAlarmOutDelayedTime;			//
	NPC_BOOL									bBeepEnable;					//


	struct _WeekSect{
		struct _TimeSect{
			NPC_BOOL							bIfEnable;						//
			NPC_S_TD_TIME						tBeginTime;						//
			NPC_S_TD_TIME						tEndTime;						//
		} tTimeSect[NPC_D_PVM_CFG_CHECK_TIME_SECT_NUM];
	} tWeekSect[7];

} NPC_S_PVM_IMD_CFG_DEV_ALARM_MOTION_DETECT, *PNPC_S_PVM_IMD_CFG_DEV_ALARM_MOTION_DETECT;


typedef struct _NPC_S_PVM_IMD_CFG_DEV_ALARM_PROBE
{
	NPC_INT										iChNo;							//
	NPC_BOOL									bIfEnable;						//

	NPC_BOOL									bFuncEnable_SensorType;			//TRUEFALSE
	NPC_BOOL									bFuncEnable_Photo;				//
	NPC_BOOL									bFuncEnable_Record;				//
	NPC_BOOL									bFuncEnable_AlarmOut;			//
	NPC_BOOL									bFuncEnable_Beep;				//
	NPC_BOOL									bFuncEnable_WeekSect;			//

	NPC_INT										iSensorType;					//01
	NPC_BOOL									bPhotoEnable;					//
	NPC_BOOL									bRecordEnable;					//
	NPC_INT										iRecordDelayedTime;				//
	NPC_BOOL									bAlarmOutEnable;				//
	NPC_INT										iAlarmOutDelayedTime;			//
	NPC_BOOL									bBeepEnable;					//


	struct _WeekSect{
		struct _TimeSect{
			NPC_BOOL							bIfEnable;						//
			NPC_S_TD_TIME						tBeginTime;						//
			NPC_S_TD_TIME						tEndTime;						//
		} tTimeSect[NPC_D_PVM_CFG_CHECK_TIME_SECT_NUM];
	} tWeekSect[7];

} NPC_S_PVM_IMD_CFG_DEV_ALARM_PROBE, *PNPC_S_PVM_IMD_CFG_DEV_ALARM_PROBE;


typedef struct _NPC_S_PVM_IMD_CFG_DEV_ALARM_BLIND_DETECT
{
	NPC_INT										iChNo;							//
	NPC_BOOL									bIfEnable;						//

	NPC_BOOL									bFuncEnable_Level;				//TRUEFALSE
	NPC_BOOL									bFuncEnable_Photo;				//
	NPC_BOOL									bFuncEnable_Record;				//
	NPC_BOOL									bFuncEnable_AlarmOut;			//
	NPC_BOOL									bFuncEnable_Beep;				//
	NPC_BOOL									bFuncEnable_WeekSect;			//

	NPC_INT										iLevel;							//
	NPC_BOOL									bPhotoEnable;					//
	NPC_BOOL									bRecordEnable;					//
	NPC_INT										iRecordDelayedTime;				//
	NPC_BOOL									bAlarmOutEnable;				//
	NPC_INT										iAlarmOutDelayedTime;			//
	NPC_BOOL									bBeepEnable;					//


	struct _WeekSect{
		struct _TimeSect{
			NPC_BOOL							bIfEnable;						//
			NPC_S_TD_TIME						tBeginTime;						//
			NPC_S_TD_TIME						tEndTime;						//
		} tTimeSect[NPC_D_PVM_CFG_CHECK_TIME_SECT_NUM];
	} tWeekSect[7];

} NPC_S_PVM_IMD_CFG_DEV_ALARM_BLIND_DETECT, *PNPC_S_PVM_IMD_CFG_DEV_ALARM_BLIND_DETECT;


typedef struct _NPC_S_PVM_IMD_CFG_DEV_ALARM_LOSS_DETECT
{
	NPC_INT										iChNo;							//
	NPC_BOOL									bIfEnable;						//

	NPC_BOOL									bFuncEnable_AlarmOut;			//
	NPC_BOOL									bFuncEnable_Beep;				//
	NPC_BOOL									bFuncEnable_WeekSect;			//

	NPC_INT										iRecordDelayedTime;				//
	NPC_BOOL									bAlarmOutEnable;				//
	NPC_INT										iAlarmOutDelayedTime;			//
	NPC_BOOL									bBeepEnable;					//


	struct _WeekSect{
		struct _TimeSect{
			NPC_BOOL							bIfEnable;						//
			NPC_S_TD_TIME						tBeginTime;						//
			NPC_S_TD_TIME						tEndTime;						//
		} tTimeSect[NPC_D_PVM_CFG_CHECK_TIME_SECT_NUM];
	} tWeekSect[7];

} NPC_S_PVM_IMD_CFG_DEV_ALARM_LOSS_DETECT, *PNPC_S_PVM_IMD_CFG_DEV_ALARM_LOSS_DETECT;



typedef struct _NPC_S_PVM_IMD_CFG_DEV_SYS_TIME
{
	NPC_S_TD_DATE_TIME							tDevTime;						//

} NPC_S_PVM_IMD_CFG_DEV_SYS_TIME, *PNPC_S_PVM_IMD_CFG_DEV_SYS_TIME;


typedef struct _NPC_S_PVM_IMD_CFG_DEV_INFO
{
	NPC_CHAR									sDevType[8];					//
	NPC_CHAR									sDevVer[36];					//
	NPC_CHAR									sDevModel[32];					//
	NPC_CHAR									sDeviceName[36];				//
	NPC_CHAR									sMacAddr[32];					//MAC

	NPC_INT										iVideoChNum;					//
	NPC_INT										iAudioChNum;					//
	NPC_INT										iPtzChNum;						//PTZ
	NPC_INT										iAlarmInputNum;					//
	NPC_INT										iAlarmOutputNum;				//
	NPC_INT										iDiskNum;						//
	NPC_INT										iSubProtoNum;					//

} NPC_S_PVM_IMD_CFG_DEV_INFO, *PNPC_S_PVM_IMD_CFG_DEV_INFO;


typedef struct _NPC_S_PVM_IMD_CFG_CH_NAME
{
	NPC_INT										iChNo;							//
	NPC_CHAR									sChName[64];					//

} NPC_S_PVM_IMD_CFG_CH_NAME, *PNPC_S_PVM_IMD_CFG_CH_NAME;


typedef struct _NPC_S_PVM_IMD_CFG_CAMERA_PARAM
{
	NPC_INT										iChNo;							//

	NPC_BOOL									bIfPictureFlip;					//
	NPC_BOOL									bIfPictureMirror;               //

} NPC_S_PVM_IMD_CFG_CAMERA_PARAM, *PNPC_S_PVM_IMD_CFG_CAMERA_PARAM;


typedef struct _NPC_S_PVM_IMD_CFG_CAMERA_VIDEO_COLOR
{
	NPC_INT										iChNo;							//

	NPC_INT										iBrightness;					//
	NPC_INT										iContrast;						//
	NPC_INT										iGain;							//
	NPC_INT										iHue;							//
	NPC_INT										iSaturation;					//
	NPC_INT										iWhitebalance;					//

} NPC_S_PVM_IMD_CFG_CAMERA_VIDEO_COLOR, *PNPC_S_PVM_IMD_CFG_CAMERA_VIDEO_COLOR;


//-----------------------------------------------------------------------------------------

typedef struct _NPC_S_PVM_IMD_CFG_DEV_RECORD_PLAN
{
	NPC_INT										iChNo;							//

	NPC_INT										iRecState;						//012

	NPC_INT										iPacketLength;					//
	NPC_INT										iPreRecord;						//
	NPC_BOOL									bOpenAudio;						//
	NPC_INT										iRecStream;						//01


	NPC_BOOL									bOpenGeneral;					//
	NPC_BOOL									bOpenCheckAlarm;				//
	NPC_BOOL									bOpenInputAlarm;				//


	struct _WeekSect{
		struct _TimeSect{
			NPC_BOOL							bOpenGeneral;					//
			NPC_BOOL							bOpenCheckAlarm;				//
			NPC_BOOL							bOpenInputAlarm;				//

			NPC_S_TD_TIME						tBeginTime;						//
			NPC_S_TD_TIME						tEndTime;						//
		} tTimeSect[NPC_D_PVM_CFG_REC_PLAN_TIME_SECT_NUM];
	} tWeekSect[7];

} NPC_S_PVM_IMD_CFG_DEV_RECORD_PLAN, *PNPC_S_PVM_IMD_CFG_DEV_RECORD_PLAN;


typedef struct _NPC_S_PVM_IMD_CFG_ALARM_CLOUD_STORAGE
{
	NPC_INT										iChNo;							//
	NPC_INT										iAlarmType;						//NPC_D_MON_CSD_ALARM_EVENT_*


	NPC_BOOL									bOpenAlarmRecord;				//
	NPC_INT										iPreRecordTime;					//N
	NPC_INT										iTotalRecordTime;				//

	NPC_BOOL									bOpenAlarmPhotos;				//
	NPC_INT										iPhotosIntervalTime;			//
	NPC_INT										iPhotosPicNum;					//

} NPC_S_PVM_IMD_CFG_ALARM_CLOUD_STORAGE, *PNPC_S_PVM_IMD_CFG_ALARM_CLOUD_STORAGE;


//-----------------------------------------------------------------------------------------

typedef struct _NPC_S_PVM_IMD_CFG_STORAGE_QUERY_SIZE
{
	NPC_INT										iStorageNum;					//
	struct _Storage{
		NPC_INT									iSerialNo;						//
		NPC_DWORD								dwStorageSize;					//M
		NPC_DWORD								dwRemainSize;					//M
	} tStorage[16];

} NPC_S_PVM_IMD_CFG_STORAGE_QUERY_SIZE, *PNPC_S_PVM_IMD_CFG_STORAGE_QUERY_SIZE;


typedef struct _NPC_S_PVM_IMD_CFG_STORAGE_FORMAT
{
	NPC_INT										iSerialNo;						//

} NPC_S_PVM_IMD_CFG_STORAGE_FORMAT, *PNPC_S_PVM_IMD_CFG_STORAGE_FORMAT;



//-----------------------------------------------------------------------------------------

typedef struct _NPC_S_PVM_IMD_CFG_ABILITY_HEAD
{
	NPC_USHORT									usAbVerNo;						//
	NPC_USHORT									usAbDataLen;					//

} NPC_S_PVM_IMD_CFG_ABILITY_HEAD, *PNPC_S_PVM_IMD_CFG_ABILITY_HEAD;


typedef struct _NPC_S_PVM_IMD_CFG_ABILITY_DATA_V1
{
	struct _Net{
		NPC_BOOL								bIfCableNet;					//
		NPC_BOOL								bIfWifiNet;						//WIFI
	} tNet;

	NPC_INT										iCodecSchemeNum;				//
	struct _CodecScheme{
		NPC_BOOL								bSupportAudio;					//
		NPC_INT									iStreamNum;						//5

		struct _SubCh{
			NPC_BYTE							ucVedioCodecTable[4];			//0NPC_D_MON_CSD_CODEC_ID_VEDIO_*
			NPC_BYTE							ucResolutionTable[16];			//0NPC_D_MON_CSD_VEDIO_RESOLUTION_*
			NPC_USHORT							usBitRateStart;					//kbps
			NPC_USHORT							usBitRateEnd;					//kbps
			NPC_BYTE							ucFrameRateStart;				//
			NPC_BYTE							ucFrameRateEnd;					//
			NPC_BYTE							ucGOPStart;						//I
			NPC_BYTE							ucGOPEnd;						//I
		} tSubCh[5];															//

		NPC_BYTE								ucUseChTable[32];				//
		NPC_INT									iUseChNum;						//
	} tCodecScheme[8];															//

	struct _Alarm{
		NPC_BOOL								bMotionDetect;					//
		NPC_BOOL								bProbeInput;					//
		NPC_BOOL								bBlindDetect;					//
		NPC_BOOL								bLossDetect;					//
	} tAlarm;

} NPC_S_PVM_IMD_CFG_ABILITY_DATA_V1, *PNPC_S_PVM_IMD_CFG_ABILITY_DATA_V1;



#endif




