#ifndef __HSD_P2P_CAM_TYPE_H__
#define __HSD_P2P_CAM_TYPE_H__

typedef struct _NPC_AV_FORMAT
{
	unsigned int							bVedioFlag;												//TRUEFALSE
	unsigned int							bAudioFlag;												//TRUEFALSE

	int								iVedioCodecId;											//01H2642MPEG43H263
	unsigned short							usVedioWidth;											//
	unsigned short							usVedioHeight;											//
	int								iVedioBitRate;											//0
	int								iVedioFrameRate;										//0
	char							sVedioParams[64];	//BASE64H264SPSPPS

	int								iAudioCodecId;											//0116PCM2G711A3G711U4G721
	int								iAudioSampleRate;										//
	int								iAudioChNum;											//12
	char							sAudioParams[64];	//

} AV_FORMAT, *PAV_AV_FORMAT;

typedef struct _TD_DATE_TIME
{
	unsigned short									usYear;						//
	unsigned short									usMonth;					//
	unsigned char									ucDay;						//
	unsigned char									ucHour;						//
	unsigned char									ucMinute;					//
	unsigned char									ucSecond;					//
	unsigned int									dwMinsecond;				//

} NPC_TD_DATE_TIME, *PNPC_TD_DATE_TIME;

typedef struct _NPC_FILE_HEAD_INFO
{
	char										sFileFlag[128];				//
	unsigned short											usChNo;						//
	unsigned char									ucStreamNo;					//
	unsigned char										ucFileType;					//NPC_D_MON_CSD_FILE_TYPE_*
	unsigned char										ucCreateMode;				//NPC_D_MON_CSD_FILE_CREATE_MODE_*
	unsigned char										ucAlarmEvent;				//NPC_D_MON_CSD_ALARM_EVENT_*NPC_D_MON_CSD_FILE_CREATE_MODE_ALARM
	unsigned char										ucReserve1[2];				//1
	NPC_TD_DATE_TIME								tStartTime;					//
	NPC_TD_DATE_TIME								tEndTime;					//
	unsigned int										uiFileTimeLen;				//
	unsigned int										uiFileSize;					//KB

	//ucFileTypeNPC_D_MON_CSD_FILE_TYPE_RECORD
	unsigned char											ucVideoFlag;				//10
	unsigned char											ucAudioFlag;				//10

	unsigned char											ucVideoCodecId;				//IDNPC_D_MON_CSD_CODEC_ID_VEDIO_*
	unsigned char											ucVideoFrameRate;			//
	unsigned int										uiVideoBitRate;				//kbps
	unsigned short											usVideoWidth;				//
	unsigned short											usVideoHeight;				//

	unsigned short											usAudioCodecId;				//IDNPC_D_MON_CSD_CODEC_ID_AUDIO_*
	unsigned short											usAudioBitRate;				//kbps
	unsigned int										uiAudioSampleRate;			//
	unsigned short											usAudioChNum;				//

	//ucFileTypeNPC_D_MON_CSD_FILE_TYPE_PICTRUE
	unsigned char										ucPictureFormat;			//NPC_D_MON_CSD_PIC_FORMAT_*
	unsigned char										ucReserve2;					//2

} NPC_FILE_HEAD_INFO, *PNPC_FILE_HEAD_INFO;

#endif

