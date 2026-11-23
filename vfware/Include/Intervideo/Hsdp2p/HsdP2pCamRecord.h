#ifndef __HSD_P2P_CAM_RECORD_H__
#define __HSD_P2P_CAM_RECORD_H__
#include<stdio.h>

#include <string.h>


#include "HsdP2pcamType.h"

#include "Devices/DevHDiskReader.h"
#include "Configs/ConfigRecord.h"

#include "System/ABuffer.h"
#include "NPC_Hsd_Server_API.h"
#include "../Intervideo/hsd/Head/NPC_UMSP_McServer.h"



class CDevHDiskReader;
class CHsdP2pCamRecord:public CObject
{
public:
	
	typedef enum hsd_play_status
	{
		HSD_STATUS_STOP,
		HSD_STATUS_START,
		HSD_STATUS_PAUSE,
		HSD_STATUS_NR
	}HSD_PLAY_STATUS;
	
	typedef enum hsd_play_mode
	{
		HSD_MODE_NAME,
		HSD_MODE_TIME,
		HSD_MODE_NR
	}HSD_PLAY_MODE;

	
	CHsdP2pCamRecord(int     _QueryID,int channel,SYSTEM_TIME StartTime,SYSTEM_TIME EndTime,int playMode);
	~CHsdP2pCamRecord();
	
	bool startDiskReader(unsigned char *msgDate,int msglen,unsigned int fileID,uchar DataSize,void *hUmspProSrv,unsigned int dwTransId);
	bool stopDiskReader(bool flag = false);
	void OnPlayback(int iCMD, CPacket *pPacket, int iCh);

	void initRecord();
	
	bool seekDiskReader(uint OffsetTimePos);
	bool seekDiskReader(NPC_S_TD_DATE_TIME     i_tOffsetTimePos);
	
	void saveRecordFrame(uchar FrameType,uchar *buf,int size,int Endflag,uint offtime,int isaudio=FALSE);

	int Time2Second(SYSTEM_TIME _time);
	void Second2Time(SYSTEM_TIME &_time, int second);
	uint GetTimeStamp(uchar *datebuf);

	
	void getFormat(PAV_AV_FORMAT out_pRecFormat,unsigned int &dwRecTimeLen);
	
private:
	
	void GetConfigEncode();
	bool ClearListBuffer();
	bool GetFirstRecord(uint hint = 0, uint driver_type = 3);
	bool PlayNextRecord();
	void setFormat();
	bool Finish();

private:

	CDevHDiskReader			*m_pHDiskReader;

	int						m_iChannel;
	int						m_iFPS;
	uint					m_iMaxFPS;
	int						m_bAudioOn;
	int						m_mediacodecid;//
	
	int						m_playStatus;	//
	int						m_playMode; 	////0:; 1:
	int						m_exitFlag;
		
	FILE_INFO				m_fileInfo;
	SYSTEM_TIME				m_startTime;//
	SYSTEM_TIME				m_endTime;//
	SYSTEM_TIME 			m_initTime;//,APP0,
	
		
	bool					m_bIFrame;//I
	bool					m_bFinish; //
	
	CABuffer				m_videoParsePtk;//
	CABuffer				m_audioParsePtk;//

	uint					m_begintimeStamp;	//0,
	int 					m_RecTimeOff;        //

    int						m_Resolution ;
	int						m_iVideoFrameNum;//


	unsigned char 			*m_msgDate;
	void 					*m_hUmspProSrv;
	
	int						m_msglen;
	unsigned int			m_fileID;//SDK
	
	int						m_readDataSize;//SDK

	CMutex					m_mutex_Ref;
};
#endif

