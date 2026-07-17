#ifndef __TUTK_PLAYBACK_H__
#define __TUTK_PLAYBACK_H__

#include <unistd.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

#include "Main.h"
#include "System/Object.h"
#include "System/Packet.h"
#include "System/AppEvent.h"			/**/
#include "Functions/Record.h"
#include "Functions/Snap.h"
#include "Functions/DriverManager.h"
#include "MultiTask/Thread.h"
#include "Configs/ConfigManager.h"
#include "Configs/ConfigEvents.h"
#include "APIs/Ptz.h"
#include "APIs/Backup.h"

#include "Devices/DevHDiskReader.h"
#include "Configs/ConfigRecord.h"
#include "System/ABuffer.h"

//#include "tutk_manager.h"
#include "IOTCAPIs.h"
#include "AVAPIs.h"
#include "P2PCam/AVFRAMEINFO.h"
#include "P2PCam/AVIOCTRLDEFs.h"


typedef enum tutk_play_speed
{
	TUTK_SPEED_NORMAL = 4,
	TUTK_SPEED_FAST_1 = 5,
	TUTK_SPEED_FAST_2 = 6,
	TUTK_SPEED_FAST_3 = 7,
	TUTK_SPEED_FAST_4 = 8,
	TUTK_SPEED_SLOW_1 = 3,
	TUTK_SPEED_SLOW_2 = 2,
	TUTK_SPEED_SLOW_3 = 1,
	TUTK_SPEED_SLOW_4 = 0,
	TUTK_SPEED_NUM = 9
}TUTK_PLAY_SPEED;

typedef enum tutk_play_status
{
	TUTK_STATUS_START,
	TUTK_STATUS_PAUSE,
	TUTK_STATUS_RESUME,
	TUTK_STATUS_STOP,
	TUTK_STATUS_NR
}TUTK_PLAY_STATUS;

typedef enum tutk_play_mode
{
	TUTK_MODE_NAME,
	TUTK_MODE_TIME,
	TUTK_MODE_NR
}PTUTK_PLAY_MODE;

class TUTKPlayBack//: public CThread
{
public:
	TUTKPlayBack();
	~TUTKPlayBack();
	static TUTKPlayBack *getInstance();
	int TUTK_Api_GetExistRecordDays(int SID, int av_index, char *buf);
	int TUTK_Api_GetDeviceEventList(int SID, int av_index, char *buf);
	int TUTK_Api_SetRecordPlayControl(int SID, int av_index, char *buf);
	int TUTK_Api_SetRecordProgress(int SID, int av_index, char *buf);
	int TUTK_Api_DownloadRecordList(int SID, int av_index, char *buf);

private:	
	unsigned short GetTimeInterval(SYSTEM_TIME &start, SYSTEM_TIME &end);

	int GetDaysOfMonth(int year,int month);

	void GetNextDay(SYSTEM_TIME *pDateCur, SYSTEM_TIME *pDateNext, int iDays);
private:
	static TUTKPlayBack *m_Instance;
	static CMutex m_mutex;
	
	FILE_INFO				m_fileInfo;

};

class TUTKPlayBackCli:  public CThread
{	

public:
	TUTKPlayBackCli();
	~TUTKPlayBackCli();

	bool Start(int chn, SYSTEM_TIME startTime, int SID);
	bool StartReadDisk();
	
	bool ReStart(int chn, SYSTEM_TIME startTime, int SID);
	bool Stop(bool bWaited = false);
	bool SetPlayControl(int type);

private:
	void ThreadProc();
	bool GetFirstRecord(uint hint = 0, uint driver_type = 3);
	bool StartDiskReader(int channel = 0);
	bool StopDiskReader(int channel = 0);
	void OnPlayback(int iCMD, CPacket *pPacket, int iCh);
	void sendVideoFrame(int FrameType, uchar *buf, int size);
	uint GetTimeStamp(uchar *datebuf);
	bool Finish();
	bool PlayNextRecord();
	
private:
	int m_chn;
	int m_SID;
	int m_avIndex;
	
	int						m_iFPS;
	uint					m_iMaxFPS;
	int m_mediacodecid;

	unsigned long long int	m_VideoTimeStamp;//,
	unsigned long long int	m_AudioTimeStamp;//,

	int						m_playStatus;	//
	int						m_playSpeed;	//
	int						m_playMode; 	//
	int						m_exitFlag;
	
	CDevHDiskReader			*m_pHDiskReader;
	bool					m_bIFrame;//I
	bool					m_bFinish; //

	FILE_INFO				m_fileInfo;
	SYSTEM_TIME				m_startTime;//
	SYSTEM_TIME				m_endTime;//

	SYSTEM_TIME				m_searchEndTime;//
	
	CABuffer				m_videoParsePtk;//
	CABuffer				m_audioParsePtk;//
};

class TUTKRecordDownloadCli:  public CThread
{	
public:
	TUTKRecordDownloadCli();
	~TUTKRecordDownloadCli();

	int Start(int chn, SYSTEM_TIME startTime, int SID, int av_index = 0);
	bool StartReadDisk();
	bool Stop(bool bWaited = false);
	
private:
	void ThreadProc();
	bool GetFirstRecord(uint hint = 0, uint driver_type = 3);
	bool StartDiskReader(int channel = 0);
	bool StopDiskReader(int channel = 0);
	void OnPlayback(int iCMD, CPacket *pPacket, int iCh);
	void sendVideoFrame(int FrameType, uchar *buf, int size);
	uint GetTimeStamp(uchar *datebuf);
	bool Finish();

private:
	int m_chn;
	int m_SID;
	int m_avIndex;
	int						m_exitFlag;

	int						m_iFPS;
	uint					m_iMaxFPS;
	int m_mediacodecid;

	unsigned long long int	m_VideoTimeStamp;//,
	unsigned long long int	m_AudioTimeStamp;//,
	
	int						m_playMode; 	//
	CDevHDiskReader			*m_pHDiskReader;

	bool					m_bIFrame;//I
	bool					m_bFinish; //

	FILE_INFO				m_fileInfo;
	SYSTEM_TIME				m_startTime;//
	SYSTEM_TIME				m_endTime;//

	SYSTEM_TIME				m_searchEndTime;//

	CABuffer				m_videoParsePtk;//
	CABuffer				m_audioParsePtk;//
};
#endif
