/*----------------------------------------------------------------------------
 * Copyright(c)  :  NPC CORPORTAION All Rights Reserved                       
 * FileName      :  NPC_DPS_PRO_NI_Custom.h
 * Version       :  1.0
 * Author        :  CCH
 * DateTime      :  2013-10-14
 * Description   :  MP3
 *----------------------------------------------------------------------------*/

#ifndef __NPC_DPS_PRO_NI_CUSTOM_H
#define __NPC_DPS_PRO_NI_CUSTOM_H

#include "../Head/NPC_TypeDef.h"


//------------------------------------------------------------------------------

#define NPC_D_DPS_CUSTOM_NI_MAX_MP3_FILENAME_LEN					256				//MP3


//------------------------------------------------------------------------------
//ID
#define NPC_D_DPS_CUSTOM_NI_FUNCID_QUERY_MP3_FILE_LIST				0x0101			//MP3
#define NPC_D_DPS_CUSTOM_NI_FUNCID_DELETE_MP3_FILE					0x0102			//MP3
#define NPC_D_DPS_CUSTOM_NI_FUNCID_START_PLAY_MP3_FILE				0x0103			//MP3
#define NPC_D_DPS_CUSTOM_NI_FUNCID_STOP_PLAY_MP3_FILE				0x0104			//MP3
#define NPC_D_DPS_CUSTOM_NI_FUNCID_CTRL_VOLUME						0x0105			//
#define NPC_D_DPS_CUSTOM_NI_FUNCID_START_UPLOAD_MP3_FILE			0x0106			//
#define NPC_D_DPS_CUSTOM_NI_FUNCID_STOP_UPLOAD_MP3_FILE				0x0107			//
#define NPC_D_DPS_CUSTOM_NI_FUNCID_UPLOAD_FILE_DATA					0x0108			//


//------------------------------------------------------------------------------
//MP3
typedef struct _NPC_S_DPS_CUSTOM_NI_BODY_QUERY_MP3_FILE_LIST
{
	NPC_INT											o_iFilNum;						//

} NPC_S_DPS_CUSTOM_NI_BODY_QUERY_MP3_FILE_LIST, *PNPC_S_DPS_CUSTOM_NI_BODY_QUERY_MP3_FILE_LIST;

//MP3
typedef struct _NPC_S_DPS_CUSTOM_NI_BODY_MP3_FILE_INFO
{
	NPC_CHAR										sFileName[NPC_D_DPS_CUSTOM_NI_MAX_MP3_FILENAME_LEN];	//
	NPC_BOOL										bIfPlaying;												//

} NPC_S_DPS_CUSTOM_NI_BODY_MP3_FILE_INFO, *PNPC_S_DPS_CUSTOM_NI_BODY_MP3_FILE_INFO;

//MP3
typedef struct _NPC_S_DPS_CUSTOM_NI_BODY_DELETE_MP3_FILE
{
	NPC_CHAR										sFileName[NPC_D_DPS_CUSTOM_NI_MAX_MP3_FILENAME_LEN];	//

} NPC_S_DPS_CUSTOM_NI_BODY_DELETE_MP3_FILE, *PNPC_S_DPS_CUSTOM_NI_BODY_DELETE_MP3_FILE;

//MP3
typedef struct _NPC_S_DPS_CUSTOM_NI_BODY_START_PLAY_MP3_FILE
{
	NPC_CHAR										sFileName[NPC_D_DPS_CUSTOM_NI_MAX_MP3_FILENAME_LEN];	//

} NPC_S_DPS_CUSTOM_NI_BODY_START_PLAY_MP3_FILE, *PNPC_S_DPS_CUSTOM_NI_BODY_START_PLAY_MP3_FILE;

//MP3
typedef struct _NPC_S_DPS_CUSTOM_NI_BODY_STOP_PLAY_MP3_FILE
{
	NPC_CHAR										sFileName[NPC_D_DPS_CUSTOM_NI_MAX_MP3_FILENAME_LEN];	//

} NPC_S_DPS_CUSTOM_NI_BODY_STOP_PLAY_MP3_FILE, *PNPC_S_DPS_CUSTOM_NI_BODY_STOP_PLAY_MP3_FILE;


typedef struct _NPC_S_DPS_CUSTOM_NI_BODY_CTRL_VOLUME
{
	NPC_CHAR										i_sFileName[NPC_D_DPS_CUSTOM_NI_MAX_MP3_FILENAME_LEN];	//
	NPC_INT											i_iVolumeSize;											//0~20

} NPC_S_DPS_CUSTOM_NI_BODY_CTRL_VOLUME, *PNPC_S_DPS_CUSTOM_NI_BODY_CTRL_VOLUME;


typedef struct _NPC_S_DPS_CUSTOM_NI_BODY_START_UPLOAD_MP3_FILE
{
	NPC_CHAR										i_sFileName[NPC_D_DPS_CUSTOM_NI_MAX_MP3_FILENAME_LEN];	//
	NPC_DWORD										i_dwFileSize;											//

	NPC_DWORD										o_dwUploadId;											//ID
	NPC_CHAR										o_sSaveFileName[NPC_D_DPS_CUSTOM_NI_MAX_MP3_FILENAME_LEN];	//

} NPC_S_DPS_CUSTOM_NI_BODY_START_UPLOAD_MP3_FILE, *PNPC_S_DPS_CUSTOM_NI_BODY_START_UPLOAD_MP3_FILE;


typedef struct _NPC_S_DPS_CUSTOM_NI_BODY_STOP_UPLOAD_MP3_FILE
{
	NPC_DWORD										i_dwUploadId;											//ID

} NPC_S_DPS_CUSTOM_NI_BODY_STOP_UPLOAD_MP3_FILE, *PNPC_S_DPS_CUSTOM_NI_BODY_STOP_UPLOAD_MP3_FILE;


typedef struct _NPC_S_DPS_CUSTOM_NI_BODY_UPLOAD_FILE_DATA
{
	NPC_DWORD										i_dwUploadId;											//ID
	NPC_INT											i_iDataLen;												//

} NPC_S_DPS_CUSTOM_NI_BODY_UPLOAD_FILE_DATA, *PNPC_S_DPS_CUSTOM_NI_BODY_UPLOAD_FILE_DATA;


#endif


