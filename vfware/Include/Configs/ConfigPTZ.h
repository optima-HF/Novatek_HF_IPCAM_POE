/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: ConfigPTZ.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __CONFIG_PTZ__
#define __CONFIG_PTZ__

#include "ConfigBase.h"
#include "ConfigComm.h"
#include "System/BaseTypedef.h"

#define PTZ_CHANNELS 8

#ifdef DEF_SOFT_TOUR
#define	PTZ_PRESETNUM 255
#else
#define	PTZ_PRESETNUM 80
#endif

#define	PTZ_PRESET_IN_TOUR_NUM 64

#define MAX_PTZ_PROTOCOL_LENGTH 32

//!
typedef struct tagCONFIG_PTZ_X
{
	char strProtocolName[MAX_PTZ_PROTOCOL_LENGTH];	/*!<  */	
	int	ideviceNo;				/*!<  */	
	int	iNuberInMatrixs;		/*!< 	*/		
	int iPortNo;				/*!< 	[1, 4] */	
	COMMATTRI dstComm;			/*!<  */	
} CONFIG_PTZ;

#ifdef FUNTION_PRESET_TITLE
typedef struct tagCONFIG_PRESET_TITLE
{   
	/**/
	uint Enable;	
	/*X*/
	uint x;
	/*Y*/
       uint y;
	uint res[5]; //

} CONFIG_PRESET;
typedef TConfig<CONFIG_PRESET, N_SYS_CH, 4, CFG_PRESET_TITLE> CConfigPreset;
#endif
enum config_ptz_t
{
	CONFIG_PTZ_LOCAL,
	CONFIG_PTZ_ALARM,
	CONFIG_PTZ_PRESETINFO,
	CONFIG_PTZ_TOURINFO,
};

//!
typedef struct tagCONFIG_PRESET_INFOR
{
	unsigned int uiPresetId;
	char szPresetName[NAME_LEN];
    int iSpeed;
    int iDWellTime;
}CONFIG_PRESET_INFOR;

typedef struct tagSCONFIG_PRESET_INFOR
{
	CONFIG_PRESET_INFOR	strPresetInfor[PTZ_PRESETNUM]; /*  */
}SCONFIG_PRESET_INFOR;

//!|TLV
typedef struct tagNET_PRESET_INFOR
{
	unsigned char ucChannel;//
    unsigned char ucPresetId; //
    unsigned char ucSpeed;   // :1~15
	unsigned char ucDWellTime; // : 1~255s
	char cPresetName[NAME_LEN]; //
}NET_PRESET_INFOR; 

typedef struct tagSNET_PRESET_INFOR
{
	NET_PRESET_INFOR	strPresetInfor[PTZ_PRESETNUM]; /*  */
}SNET_PRESET_INFOR;

//
typedef struct tagCONFIG_TOUR_INFOR
{
    int iTourIndex;
	unsigned int uiDwellTime;//
	unsigned int uiPresetCnt;//
	unsigned int uiPresetNum[PTZ_PRESETNUM];//
}CONFIG_TOUR_INFOR;

typedef struct tagSCONFIG_TOUR_INFOR
{
	CONFIG_TOUR_INFOR	strTourInfor[PTZ_CHANNELS]; /*  */
}SCONFIG_TOUR_INFOR;

//|TLV
typedef struct tagNET_TOUR_INFOR
{
	unsigned char ucTourIndex;//
	unsigned char ucDwellTime;//
	unsigned char ucPresetCnt;// 0~128
	unsigned char ucRes2;//
	unsigned char ucPresetNum[PTZ_PRESET_IN_TOUR_NUM];//
}NET_TOUR_INFOR;

typedef struct tagSNET_TOUR_INFOR
{
	NET_TOUR_INFOR	strTourInfor[PTZ_CHANNELS]; /*  */
}SNET_TOUR_INFOR;

typedef struct tagCONFIG_PTZREGRESS
{
	unsigned short usEnableRegress;
	unsigned short usRegressTime;
	unsigned short usPresetIndex;
	char szPresetName[NAME_LEN];
}CONFIG_PTZREGRESS;
typedef struct tagDefaultPreset
{
    char ResetTime[20];
	int PresetId;
}DefaultPreset;


typedef TConfig<CONFIG_PTZ, N_SYS_CH, 4, CONFIG_PTZ_LOCAL> CConfigPTZ;

typedef TConfig<CONFIG_PTZ, N_SYS_CH, 4, CONFIG_PTZ_ALARM> CConfigPTZAlarm;

typedef TConfig<SNET_PRESET_INFOR, N_SYS_CH, 4, CFG_NET_PRESET> CConfigPresetInfor;
template<> void exchangeTable<SNET_PRESET_INFOR>(CConfigExchange& xchg, CConfigTable& table, SNET_PRESET_INFOR& config, int index, int app);

typedef TConfig<SNET_TOUR_INFOR, N_SYS_CH, 4, CFG_NET_TOUR> CConfigTourInfor;
template<> void exchangeTable<SNET_TOUR_INFOR>(CConfigExchange& xchg, CConfigTable& table, SNET_TOUR_INFOR& config, int index, int app);

typedef TConfig<CONFIG_PTZREGRESS, N_SYS_CH, 4, CFG_CONFIG_PTZREGRESS> CConfigPtzRegress;
template<> void exchangeTable<CONFIG_PTZREGRESS>(CConfigExchange& xchg, CConfigTable& table, CONFIG_PTZREGRESS& config, int index, int app);



#endif //__CONFIG_PTZ__
