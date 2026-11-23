
#define MAX_PLAYBACK_COUNT	3
typedef struct _RTMP_STREAM_THREAD_
{
	int PB_Index;					// 0,1,2..	  MAX_PLAYBACK_COUNT
	int Enable_Stream_Index;		 // 0:disable all. 1: video only, 2: audio only, 3:video+audio
	int Timeout_Seconds;
	unsigned long Start_Time;
	int Resolution;					// 0: main, 1: sub
	int Thread_Exist;
	char Stream_Push_Url[128];		
	int PlayStatus;				// 0: stop, 1: play, 2: pause
	int SetProgress;	
	int pauseSaveIframe;
	int playback_file_ready;
	int RtmpLinkConnected;			// 0: no link, 1: linked
	int RtmpSendFailedCnt;			// 0: success,   >60 : failed		  RtmpSendDataFailed			
}RTMP_STREAM_THREAD;
