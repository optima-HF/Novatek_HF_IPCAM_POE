/*----------------------------------------------------------------------------
 * Copyright(c)  :  NPC CORPORTAION All Rights Reserved                       
 * FileName      :  NPC_CS_DevCloudServer.h
 * Version       :  1.1
 * Author        :  Johnny
 * DateTime      :  2019-07-15
 * Description   :  
 *----------------------------------------------------------------------------*/

#ifndef __NPC_CS_DEVCLOUDSERVER_H
#define __NPC_CS_DEVCLOUDSERVER_H

#include "NPC_TypeDef.h"
#include "NPC_CS_DevCloudServerDef.h"

//--------------------------------------------------------------------------------

#ifdef _WIN32
	#ifdef _NPC_CLOUD_EXPORTS
		#define NPC_CLOUD_API __declspec(dllexport)
	#else
		#ifdef _NPC_CLOUD_IMPORT
			#define NPC_CLOUD_API __declspec(dllimport)
		#else
			#define NPC_CLOUD_API
		#endif
	#endif
#else
	#define NPC_CLOUD_API
#endif

/*
JSON 

"color":1,
 "tag":"",
 "id_card":"",
 "brand":"", 
 "name":"",
 "alias":"",
 "phone":"",
 "sex":1,// 1:23
 "addr":"xxxxxx", // 
 "birthday":1637550811, // 
 "car_type":1, // 
 "count":1, // 
 "duration":1 // 
 "time": 1637550811 // -
 "area_id":12 // id
 "temperature":25.5 //float ℃
*/
//---------------------------------------------------------------------

typedef struct _NPC_S_CS_DEVICE_INFO
{
	NPC_CHAR										sDevId[64];					//ID UMID
	NPC_INT											iChnlNum;					//
	NPC_CHAR										sDevFlag[64];				//MAC:XX-XX-XX-XX-XX

	NPC_CHAR										sRes1[256];					//1

	//---------------------------------------------------------------------

	NPC_CHAR										sSysId[64];					//ID
	NPC_CHAR										sAuthKey[128];				//Key

	NPC_INT											iPFType;					//, CSPF
	NPC_CHAR										sRes2[252];					//2
} NPC_S_CS_DEVICE_INFO, *PNPC_S_CS_DEVICE_INFO;



typedef struct _NPC_S_CS_FILE_INFO{
	NPC_INT											iFileType;					//CSFT
	NPC_INT											iFileCode;					//CSFC
	NPC_UINT										uiFileSize;					//

	NPC_CHAR										sStartTime[32];				//iFileType=1"2021-01-01 00:00:00"
	NPC_CHAR										sEndTime[32];				//iFileType=1"2021-01-01 00:00:00"
	NPC_UINT										uiFileTime;					//iFileType=14

	//iFileCode=CSFC_HLS
	NPC_INT											iHlsFileFlag;				//HLS0=1=2=3=4=
	NPC_INT											iHlsFileNum;				//HLS1

	NPC_INT											iAction;					//0=1=2=
	NPC_UINT										uiLinkId;					//IDiAction=2

	NPC_CHAR										sRes[128];					//
}NPC_S_CS_FILE_INFO,*PNPC_S_CS_FILE_INFO;



typedef struct _NPC_S_PUSH_ALARM_INFO{
	NPC_CHAR										sDevId[128];				//IDumid
	NPC_INT											iDevChnl;					//0IPC0

	NPC_CHAR										sAlarmId[128];				//ID
	NPC_INT											iAlarmType;					//
	NPC_CHAR										sAlarmTime[32];				//"2021-01-01 00:00:00"
	NPC_INT											iMsgType;					//0=1=
	NPC_CHAR										sAlarmMsg[2048];			//iMsgType=1
}NPC_S_PUSH_ALARM_INFO,*PNPC_S_PUSH_ALARM_INFO;




//---------------------------------------------------------------------
#ifdef __cplusplus
extern "C"
{
#endif
	

NPC_CLOUD_API NPC_INT	NP_F_CS_StartServer(
	IN	PNPC_S_CS_DEVICE_INFO			in_pDevInfo,			//			
	IN	PNPC_CHAR						in_pSrvIpaddr,			//IP
	IN	NPC_INT							in_iSrvPort,			//
	OUT NPC_HANDLE						*out_pCSHdl				//
	);



NPC_CLOUD_API NPC_INT	NP_F_CS_StartServerEx(
	IN	PNPC_S_CS_DEVICE_INFO			in_pDevInfo,			//			
	IN	PNPC_CHAR						in_pSrvIpaddr,			//IP  119.
	IN	NPC_INT							in_iSrvPort,			//
	OUT NPC_HANDLE						*out_pCSHdl				//
	);

//NP_F_CS_StartServerEx
NPC_CLOUD_API NPC_INT	NP_F_CS_GetFindState(
	IN	NPC_HANDLE						in_hCSHdl,				//
	OUT PNPC_INT						out_pState				//, 2=
	);


NPC_CLOUD_API NPC_INT	NP_F_CS_StopServer(
	IN	NPC_HANDLE						in_hCSHdl				//
	);

//()
NPC_CLOUD_API NPC_INT	NP_F_CS_RefreshPop(
	IN	NPC_HANDLE						in_hCSHdl				//
	);

//NP_F_CS_RefreshPop
NPC_CLOUD_API NPC_INT	NP_F_CS_QuerPop(
	IN	NPC_HANDLE						in_hCSHdl,				//
	IN	NPC_INT							in_iChnl,				//0IPC0
	IN	NPC_INT							in_iEventType,			//CSET
	OUT	PNPC_BOOL						in_pEnable				//0=FALSE 1=TRUE
	);

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//ID	0::
NPC_CLOUD_API NPC_INT  NP_F_CS_GenerateEnentId(
	IN  NPC_HANDLE						in_hCSHdl,				//
	IN  NPC_INT							in_iChnl,				//0IPC0
	IN  NPC_INT							in_iEventType,			//CSET
	IN  NPC_INT							in_iAlarmType,			//, CSAT
	IN	NPC_INT							in_iDuration,			//
	IN	NPC_INT							in_iPFType,				//, CSPF
	IN  NPC_CHAR						in_StartTime[32],		//iFileType=1
	IN  NPC_CHAR						in_EndTime[32],			//iFileType=1
	OUT PNPC_ULONG						out_pEventId,			//ID
	IN	NPC_INT							in_iIsVideo	= 1,		// 1, 2
	IN	NPC_INT							in_iIsThumb = 1,			// 1, 2
	IN	PNPC_CHAR						in_pParam = NULL			//JSON
	);

//ID
NPC_CLOUD_API NPC_INT  NP_F_CS_DeleteEnentId(
	IN  NPC_HANDLE						in_hCSHdl,				//
	IN	NPC_ULONG						in_uEventId				//ID
	);


NPC_CLOUD_API NPC_INT	NP_F_CS_CreateUploadTask(
	IN	NPC_HANDLE						in_hCSHdl,				//
	IN	NPC_ULONG						in_uEventId,			//ID
	IN	NPC_INT							in_iFileType,			//CSFT
	IN	NPC_INT							in_iFileCode,			//CSFC	
	IN	NPC_BOOL						in_bThumbFlag,			//
	OUT PNPC_UINT						out_pTaskId				//ID
	);


NPC_CLOUD_API NPC_INT	NP_F_CS_CloseUploadTask(
	IN	NPC_HANDLE						in_hCSHdl,				//
	IN	NPC_UINT						in_uiTaskId				//ID
	);


//OSS: 
//AWS_S3: 
NPC_CLOUD_API NPC_INT	NP_F_CS_Upload(
	IN	NPC_HANDLE						in_hCSHdl,				//
	IN	NPC_UINT						in_uiTaskId,			//ID
	IN	PNPC_BYTE						in_pSendData,			//
	IN	NPC_UINT						in_uiDataLen,			//
	IN	NPC_INT							in_iTimeOut=6000		//
	);


NPC_CLOUD_API NPC_INT	NP_F_CS_UploadFileInfoToCloud(
	IN	NPC_HANDLE						in_hCSHdl,				//
	IN	NPC_UINT						in_uiTaskId,			//ID(ID)
	IN	PNPC_S_CS_FILE_INFO				in_pFileInfo,			//
	IN	PNPC_CHAR						in_pRemark,				//,
	OUT PNPC_BYTE						out_pFileId,			//ID
	OUT	PNPC_BYTE						out_pFileURL,			//URL1URL
	IN	NPC_INT							in_iTimeOut=6000,		//
	IN	NPC_ULONG						in_uEventId=0		//ID
	);

//////////////////////////////////////////////////////////////////////////


//ID
//1 0 = 1 = ID
//20 = 1=  2 = 
//1.2.0
NPC_CLOUD_API NPC_INT	NP_F_CS_BindLinkFile(
	IN	NPC_HANDLE						in_hCSHdl,				//
	IN	PNPC_BYTE						in_pFileId,				//ID
	IN	PNPC_BYTE						in_pLinkFileId[5]		//ID
	);

//////////////////////////////////////////////////////////////////////////

NPC_CLOUD_API NPC_INT	NP_F_CS_PushAlarmMsg(
	IN	NPC_HANDLE						in_hCSHdl,				//
	IN	PNPC_S_PUSH_ALARM_INFO			in_pAlarmInfo,			//
	IN	NPC_ULONG						in_uEventId				//ID
	);

//////////////////////////////////////////////////////////////////////////

NPC_CLOUD_API NPC_INT	NPC_F_CS_Debug(
	IN	NPC_HANDLE						in_hCSHdl,				//
	IN	NPC_BOOL						in_bIfOpen				//
	);

//////////////////////////////////////////////////////////////////////////

NPC_CLOUD_API NPC_INT	NPC_F_CS_CtrlLive(
	IN	NPC_HANDLE						in_hCSHdl,				//
	IN	NPC_BOOL						in_bIfOpen,				//
	IN	NPC_INT							in_iPFType=CSPF_ALFS	//, CSPF,CSPF_ALFS
	);

//ts
NPC_CLOUD_API NPC_INT	NP_F_CS_LivePush(
	IN	NPC_HANDLE						in_hCSHdl,				//
	IN  NPC_INT							in_iChnl,				//0IPC0
	IN	PNPC_S_CS_FILE_INFO				in_pFileInfo,			//
	IN	PNPC_BYTE						in_pSendData,			//
	IN	NPC_UINT						in_uiDataLen,			//
	IN	NPC_INT							in_iTimeOut=6000		//
	);

#ifdef __cplusplus
}
#endif

#endif