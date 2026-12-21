/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: ConfigRecord.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __CONFIG_RECORD__
#define __CONFIG_RECORD__

#include "ConfigBase.h"

//!
typedef struct tagCONFIG_RECORD
{
	int iPreRecord;			/*!<  */	
	VD_BOOL bRedundancy;		/*!<  */
	VD_BOOL bSnapShot;			/*!<  */	
	int iWsName;			/*!<  */
	int iPacketLength;			/*!< [1, 255] */
	int bSdRecordSwitch;	//,SDK,
	int bRecordSwitch;	//,
} CONFIG_RECORD;

typedef TConfig<CONFIG_RECORD, N_SYS_CH, 4> CConfigRecord;

#ifdef _FUN_RECORD_MULTISTREAM
typedef struct tagCONFIG_RECORD_MULTI_STREAM
{
	uint streammain;	/*!32 */		
	uint stream2snd;    /*!32 */
	uchar resv[32];
}CONFIG_RECORD_MULTI_STREAM;

typedef TConfig<CONFIG_RECORD_MULTI_STREAM, 1, 4> CConfigRecordMultiStream;

#endif

#endif //__CONFIG_RECORD__

