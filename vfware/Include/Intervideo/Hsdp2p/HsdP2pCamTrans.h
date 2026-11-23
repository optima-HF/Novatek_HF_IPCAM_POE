#ifndef __HSD_P2P_CAM_TRANS_H__
#define __HSD_P2P_CAM_TRANS_H__

#include <sys/prctl.h>
#include "System/BaseTypedef.h"
#include "System/Object.h"
#include "HsdP2pCamVideo.h"
#include "HsdP2pCamRecord.h"
#include "APIs/Net.h"
#include "APIs/System.h"
#include "Configs/ConfigEncode.h"
#include "HsdP2pcamType.h"
#include "HsdP2pCamAudio.h"
#include "../Intervideo/hsd/Head/NPC_UMSP_HttpAPI.h"

#include "../Intervideo/hsd/Head/NPC_UMSP_DataDef.h"
#define SET_THREAD_NAME(name) (prctl(PR_SET_NAME, (unsigned long)name))

using std::string;

class CHsdP2pCamTrans: public CThread
{
public:
	PATTERN_SINGLETON_DECLARE(CHsdP2pCamTrans);
	CHsdP2pCamTrans();
	~CHsdP2pCamTrans();
	typedef struct _VideoRecord
	{
		int ifused;
		uint fileid;
		CHsdP2pCamRecord *RecordObj;
	}VideoRecord;
	
public:
	VD_INT32 Start();
	VD_INT32 Stop();

	void ThreadProc();


	//
	int StartVideo(int Channel, int StreamType,bool WithAudio, int nNetType,unsigned int	 in_dwUserData);
	int StopVideo(int Channel, int StreamType,int Type);		
	int StartAudio(int Channel);
	int StopAudio(int Channel);
	int QueryLocalFileslist(int ChNo,int streamNo,SYSTEM_TIME sBeginTime,SYSTEM_TIME sEndTime,int &fileNumber,FILE_INFO* io_pFileInfo);
	int startRecord(uint fileid,uchar DataSize,unsigned char *msgDate,int msglen,void *hUmspProSrv,unsigned int dwTransId);
	int stopRecord(uint fileid,bool flag=false);
	int stopAllRecord();
	
	int getFormatInfo(uint fileid,PAV_AV_FORMAT		out_pRecFormat,unsigned int &dwRecTimeLen);
	int initRecord(uint fileid,int channel,SYSTEM_TIME StartTime,SYSTEM_TIME EndTime,int playMode);
	int GetFramePacket(uint fileid,CPacket **pPacket, int * DateLen,int *MediaType,int *Endflag,uint *offtime,char *frametype);
	int seekRecord(uint fileid,uint OffsetTimePos);
	int seekRecord(uint fileid,NPC_S_TD_DATE_TIME	 i_tOffsetTimePos);
	int GetRecordTime();
	int closeRecord(uint fileid);
	int StartAlarm();
	int StopAlarm();

	int SetQrcodeInfo(string &wifiSSID, string &wifiPW, int iRandom);

	int RestartHsdServer();

	int Get4GConnectState();
	
	CHsdP2pCamRecord * GetRecordOBj(uint fileid);

	int SetSdStatus(int sdStatus);

private:
	void onAppEvent(appEventCode code, int index, appEventAction action,EVENT_HANDLER *param, const CConfigTable* data=NULL);

	void onConfigCamera(CConfigCameraADD* cConfigCamera, int& ret);

	void OnTimer(uint par);
	
private:
	CPacket         	*pSnapBuffer;	

	CHsdP2pCamVideo 	*m_VideoWanTran; //
	CHsdP2pAudio       *m_VideoAudio;
	
	std::vector<VideoRecord>	m_VideoRecordVec;

	CConfigCameraADD	m_cfgCamera;
	
	CMutex				m_mutex;
	int             	HsdRunFlag;
	
public:
	uint				m_dwState;

	int					   m_sdStatusCount;//TF
	unsigned long long	   m_VoicePromptsLockTimetick;//TF,		
	
};

#define g_HsdP2pCamTrans  (*CHsdP2pCamTrans::instance())

#endif























