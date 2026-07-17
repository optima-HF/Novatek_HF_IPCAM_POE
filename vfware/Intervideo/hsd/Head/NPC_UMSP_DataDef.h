/*----------------------------------------------------------------------------
 * Copyright(c)  :  NPC CORPORTAION All Rights Reserved                       
 * FileName      :  NPC_UMSP_DataDef.h
 * Version       :  1.0
 * Author        :  CCH
 * DateTime      :  2013-08-10
 * Description   :  UMSP
 *----------------------------------------------------------------------------*/

#ifndef __NPC_UMSP_DATADEF_H
#define __NPC_UMSP_DATADEF_H

#include "../Head/NPC_TypeDef.h"
#include "../Head/NPC_SYS_Thread.h"
#include "../Head/NPC_SYS_FuncShare.h"
#include "../Head/NPC_MEM_Manager.h"
#include "../Head/NPC_TOOLS_Queue.h"
#include "../Head/NPC_LOG_Server.h"
#include "../Head/NPC_FILECAM_Sdk.h"
#include "../Head/NPC_NAV_File.h"
#include "../Head/NPC_DPS_DevProNetServer.h"
#include "../Head/NPC_DPS_PRO_NI_Custom.h"
#include "../Head/NPC_TOOLS_Md5.h"


//-------------------------------------------------------------------------------

//#define NPC_D_UMSP_MC_MAX_CAMERA_NUM						32				//
#define NPC_D_UMSP_MC_MAX_FILE_WORK_NUM						32				//
#define NPC_D_UMSP_MC_MAX_MP3_FILE_NUM						32				//MP3
//#define NPC_D_UMSP_MC_MAX_CAMERA_STREAM_NUM					2				//


//-------------------------------------------------------------------------------

typedef struct _NPC_S_UMSP_CONFIG_DATA
{
	NPC_BOOL									bIfDebug;					//
	NPC_BOOL									bIfShowStreamLog;			//
	NPC_BOOL									bIfWriteLogToFile;			//
	NPC_CHAR									sLogDir[256];				//Log.txt
	NPC_USHORT									usLogPort;					//00
	NPC_BOOL									bIfSwitchVideo;				//
	NPC_BOOL									bPwdIfMd5;					//MD5TRUEMD5FALSE
	NPC_BOOL									bIfSendAlarmMsg;			//
	NPC_INT										iSendAlarmIntervalTime;		//
	NPC_INT										iMaxFileConnNum;			//NPC_D_UMSP_MC_MAX_FILE_WORK_NUM

} NPC_S_UMSP_CONFIG_DATA, *PNPC_S_UMSP_CONFIG_DATA;


typedef struct _NPC_S_UMSP_CAMERA_DATA
{
	NPC_BOOL									bIfUsed;					//
	NPC_HANDLE									hWorkLock;					//

	NPC_INT										iChNo;						//
	NPC_INT										iFrameRate;					//
	NPC_BOOL									bIfSupportAudio;			//
	NPC_CHAR									sChName[64];				//
	NPC_BOOL									bIfPictureFlip;				//

	NPC_BOOL									iStreamNo;					//

	NPC_BOOL									bMainStreamOpenFlag;		//
	NPC_BOOL									bSubStreamOpenFlag;			//
	NPC_BOOL									bThirdStreamOpenFlag;		//3

	PNPC_VOID									pMcSrvData;					//

	NPC_HANDLE									hNavFile;					//NAV
	NPC_TIME_T									tRecStartTime;				//
	NPC_DWORD									dwRecvFrameNum;				//
	NPC_BOOL									bIfWriteIFrame;				//I

	NPC_BOOL									bTalkIfOpen;				//

	NPC_INT										iMainVideoLevel;			//
	NPC_INT										iSubVideoLevel;				//

	NPC_TIME_T									tPrecSendAlarmMsgTime;		//
	NPC_INT										iAlarmState;				//

	NPC_S_PVM_IMD_CFG_DEV_CODEC					tDevCodec;					//
	NPC_S_PVM_IMD_CFG_DEV_ALARM_MOTION_DETECT	tMotionDetect;				//
	NPC_S_PVM_IMD_CFG_DEV_ALARM_PROBE			tProbe;						//
	NPC_S_PVM_IMD_CFG_DEV_RECORD_PLAN			tDevRecordPlan;				//
	NPC_S_PVM_IMD_CFG_ALARM_CLOUD_STORAGE		tAlarmCloudStorage;			//

	NPC_TIME_T									tPrecShowCacheTime;			//

} NPC_S_UMSP_CAMERA_DATA, *PNPC_S_UMSP_CAMERA_DATA;


typedef struct _NPC_S_UMSP_FILE_WORK_DATA
{
	NPC_BOOL									bIfUsed;					//
	NPC_DWORD									dwFileReadId;				//ID
	//NPC_HANDLE									hNavFile;					//NAV
	NPC_DWORD									dwFileTimeLen;				//
	NPC_INT										iFileVideoFrameRate;		//
	time_t										tFileBeginRecTime;			//
	NPC_BOOL									bIfOnlySendIFrame;			//I
	NPC_INT										iDiscardIFrame;				//I0I11I1I22I
	NPC_INT                                     iVedioCodecId;              //

} NPC_S_UMSP_FILE_WORK_DATA, *PNPC_S_UMSP_FILE_WORK_DATA;

//MP3
typedef struct _NPC_S_UMSP_MP3_FILE_DATA
{
	NPC_BOOL									bIfUsed;					//
	NPC_CHAR									sFileName[128];				//
	NPC_BOOL									bIfPlaying;					//
	NPC_INT										iVolumeSize;				//
	NPC_DWORD									dwUpFileId;					//ID

	FILE*										pSaveFile;					//

} NPC_S_UMSP_MP3_FILE_DATA, *PNPC_S_UMSP_MP3_FILE_DATA;


typedef struct _NPC_S_UMSP_MCSRV_DATA
{
	NPC_BOOL									bRunFlag;					//
	NPC_HANDLE									hThread;					//

	NPC_S_UMSP_CONFIG_DATA						tConfig;					//

	NPC_HANDLE									hUmspProSrv;				//UMSP
	NPC_HANDLE									hFileCamera;				//
	NPC_INT										iChNum;						//

	NPC_S_DPS_DEV_CAP_INFO						tDevCapInfo;				//
	NPC_S_PVM_IMD_CFG_DEV_IP					tDevIp;						//IP
	NPC_S_PVM_IMD_CFG_DEV_WIFI					tDevWifi;					//WIFI
	NPC_TIME_T									tDevTime;					//

	NPC_S_UMSP_CAMERA_DATA						tCameraTable[NPC_D_DPS_MAX_CHANNEL_NUM+1];			//
	NPC_S_UMSP_FILE_WORK_DATA					tFileWorkTable[NPC_D_UMSP_MC_MAX_FILE_WORK_NUM];	//

	NPC_BOOL									bAlarmIfOpen;				//

	NPC_S_UMSP_MP3_FILE_DATA					tMp3FileTable[NPC_D_UMSP_MC_MAX_MP3_FILE_NUM];	//MP3
	NPC_INT										iMp3FileNum;									//MP3

	NPC_TIME_T									tPrecReadAlarmStateTime;	//
	NPC_TIME_T									tPrecReadConfigTime;		//

	NPC_UINT									uiAlarmSeqNo;				//
	NPC_CHAR									sImportCfgBuf[128];			//

} NPC_S_UMSP_MCSRV_DATA, *PNPC_S_UMSP_MCSRV_DATA;



#endif

