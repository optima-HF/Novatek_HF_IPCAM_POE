/*----------------------------------------------------------------------------
 * Copyright(c)  :  NPC CORPORTAION All Rights Reserved                       
 * FileName      :  NPC_PT_Server.h
 * Version       :  1.0
 * Author        :  CCH
 * DateTime      :  2012-08-10
 * Description   :  
 *----------------------------------------------------------------------------*/

#ifndef __NPC_PT_SERVER_H
#define __NPC_PT_SERVER_H

#include "System/AppEvent.h"
#include "HsdP2pCamRecord.h"


//
#ifdef _NPC_PT_EXPORTS
	#define NPC_PT_API __declspec(dllexport)
#else
	#define NPC_PT_API __declspec(dllimport)
#endif

typedef struct _PACKET_INFO {

	int fileID;
	char cFrameType;
	int isaudio;
	int iFileVideoFrameRate;
	int iVedioCodecId;
	int offtime;
}PACKET_INFO;


//--------------------------------------------------------------------------------
#ifdef __cplusplus
extern "C"
{
#endif

//

bool NPC_SR_StartService();

//
void NPC_SR_StopService();

void NPC_SR_SendFrame(int in_iMediaType,unsigned char *in_pMediaDataBuf, int in_iMediaDataLen,unsigned int		in_dwUserData);
bool SendModifyCodecMsg(unsigned int	in_dwUserData);
int SendRecordFrame(unsigned char * MsgDataBuf,int MsgDataLen,unsigned char *pMediaDataBuf, int  iMediaDataBufSize,int iEndFlag,PACKET_INFO *info);
void SendAlarmInfo(appEventCode code,int index);
void SendDeviceStatus(int signal);


#ifdef __cplusplus
}
#endif


#endif

