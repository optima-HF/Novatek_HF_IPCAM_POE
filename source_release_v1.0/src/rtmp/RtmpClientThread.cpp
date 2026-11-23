#ifdef RTMP_CLIENT

#include "RtmpClientThread.h"
#include <unistd.h>
#include "Main.h"

#if defined(CONNECT_NETWORK_MOBILE) && defined(_USB_JIMI_4G_MODULE)
#include "Functions/JiMiMobileNetworkManageThread.h"
#endif


void *g_RtmpSendHandle = NULL;

PATTERN_SINGLETON_IMPLEMENT(CRtmpClientThread);

CRtmpClientThread::CRtmpClientThread():CThread("CRtmpClientThread", 20, g_nLogicNum)
{
	m_status = false;
	m_waitIFreamFlag = true;
	m_packet_count = 0;

	m_cCfgEncode.update();
	m_cCfgEncode.attach(this, ((TCONFIG_PROC)&CRtmpClientThread::onConfigEncode));
	CONFIG_ENCODE& ConfigEncode = m_cCfgEncode.getConfig(0);
	m_MainFps = ConfigEncode.dstMainFmt[0].vfFormat.nFPS;
}

CRtmpClientThread::~CRtmpClientThread()
{

}


bool CRtmpClientThread::Start()
{
	if(!CreateThread())
	{
		printf("CreateThread failed\n");
		return false;
	}

	trace("######Start Rtmp Client Thread######\n");
	return true;
}

bool CRtmpClientThread::Stop(bool bWaited)
{
	m_bLoop = false;
	ICapture *pCapture = ICapture::instance(CHL_MAIN_T);
	if (NULL != pCapture)
	{
		_printd("Icapture::instance Stop");
		VD_BOOL bRet = pCapture->Stop(this, (CDevCapture::SIG_DEV_CAP_BUFFER)&CRtmpClientThread::OnCapture, DATA_MONITOR, CHL_MAIN_T);
		if (bRet == VD_TRUE)
		{

		}		
	}else{
		_printd("Icapture::instance ERror");
		return -1;
	}
	
	m_bLoop = false;
	trace("######Stop Rtmp Client Thread######\n");

	return DestroyThread(bWaited);
}

bool CRtmpClientThread::GetConnectStatus()
{
	return m_status;
}

void CRtmpClientThread::SetConnectAgain()
{

}

void CRtmpClientThread::OnCapture(int iChannel, uint iStreamType, CPacket *pPacket)
{
	if(!m_status)
	{
		return;
	}

	if(pPacket==NULL)
		return;
	PACKET_CAPTURE packet_capture;
	packet_capture.chn = iChannel;
	packet_capture.pPacket = pPacket;
	packet_capture.dwStreamType = iStreamType;
		
	int iCount = g_nLogicNum;
	if (m_packet_count > (uint)(iCount*50)) 
	{
#if 0	
		if(NULL != g_RtmpSendHandle)
		{
			rtmp_sender_stop_publish(g_RtmpSendHandle);
			rtmp_sender_free(g_RtmpSendHandle);
			g_RtmpSendHandle = NULL;

			m_status = false;
		}
#endif		
		debugf("CRtmpClientThread capture list is too large discard it, size:%d, chn:%d!type:%d\n", m_packet_count, iChannel, iStreamType);
		ClearPacketList();
		return ;
	}

	m_mutex_list.Enter();
	pPacket->AddRef();
	m_packet_list.push_back(packet_capture);
	m_packet_count++;
	m_mutex_list.Leave();
}



void CRtmpClientThread::ThreadProc()
{
	unsigned long long timetick = 0;
	// Ensure device IP is stable before connect; stale sockets may send to the wrong host after IP changes
#if defined(CONNECT_NETWORK_MOBILE) && defined(_USB_JIMI_4G_MODULE)
	if(get_support_4G() == 1)
	{
		int tvalue = g_JiMiMobileNetworkManage.GetNetworkStatus();
		timetick = sys_getTimeTick();
		while(sys_checkLostMscTime(timetick) < 2*60*1000)
		{
			tvalue = g_JiMiMobileNetworkManage.GetNetworkStatus();
			if(tvalue == 1)
				break;
			printf("tvalue = %d\n", tvalue);
			sleep(2);
		}

	}
	else
#else	
	{
		sleep(60);
	}
#endif

	CONFIG_RTMP_CLIENT cfg;

	char url[512];	
	ICapture *pCapture = ICapture::instance(CHL_MAIN_T);

 memset(url, 0x0, sizeof(url));
 	//sprintf(url, "%s", "rtmp://192.168.3.51:1935/live/11");
 	//sprintf(url, "%s", "rtmp://192.168.3.131:8899/live/11");
#if 0
	m_RTMPClientTable.update();
	CONFIG_RTMP_CLIENT &cfg = m_RTMPClientTable.getConfig();	
 	snprintf(url, sizeof(url), "%s", cfg.rtmpServerUrl);

 printf(">>>>>>>>>>>>>>>>RTMP Address : %s\n", url);
 
 m_srs_rtmp = srs_rtmp_create(url);
 srs_human_trace("create rtmp success");
#endif
 int avx_success = -1;
	if (NULL != pCapture)
	{
		_printd("Icapture::instance ok");
		pCapture->SetIFrame(CHL_MAIN_T);
		VD_BOOL bRet = pCapture->Start(this, (CDevCapture::SIG_DEV_CAP_BUFFER)&CRtmpClientThread::OnCapture, DATA_MONITOR, CHL_MAIN_T);
		if (bRet == VD_TRUE)
		{
			
		}
	}else{
		_printd("Icapture::instance Error");
		return;
	}

	m_pts = 0;
 m_dts = 0;
	m_waitIFreamFlag = true;

	while(m_bLoop)
	{
		
		if(sys_checkLostMscTime(timetick) > 3 *1000)
		{
			m_RTMPClientTable.update();
			cfg = m_RTMPClientTable.getConfig();
			timetick = sys_getTimeTick();			
		}
		
		if(cfg.enable == 1)
		{
			if(!m_status)
			{
				m_RTMPClientTable.update();
				cfg = m_RTMPClientTable.getConfig();
		
				memset(url, 0x0, sizeof(url));
				snprintf(url, sizeof(url), "%s", cfg.rtmpServerUrl);
				g_RtmpSendHandle = rtmp_sender_alloc(url);

				if(NULL == g_RtmpSendHandle)
				{
					usleep(100000);
					continue;
				}

				if(rtmp_sender_start_publish(g_RtmpSendHandle, 0, 0) != 0)
				{
					if(NULL != g_RtmpSendHandle)
					{
						rtmp_sender_free(g_RtmpSendHandle);
						g_RtmpSendHandle = NULL;
					}

					printf("connect live url %s fail", url);
					usleep(100000);
					continue;
				}

				
			 printf("\n -------Live rtmp connect succeed---------!\n");
				m_status = true;
			}

			if(m_status)
			{
				if (-1 == SendVideoToServer()) 
				{
					usleep(10*1000); 
				}
			}
		}
		else
		{
			m_status = false;

			if(NULL != g_RtmpSendHandle)
			{
				rtmp_sender_stop_publish(g_RtmpSendHandle);
				rtmp_sender_free(g_RtmpSendHandle);
				g_RtmpSendHandle = NULL;
			}

			usleep(1000*100);
		}
		usleep(100);
	}
	
	if(NULL != g_RtmpSendHandle)
	{
		rtmp_sender_stop_publish(g_RtmpSendHandle);
		rtmp_sender_free(g_RtmpSendHandle);
		g_RtmpSendHandle = NULL;
	}

	m_status = false;
	ClearPacketList();
	
}

int CRtmpClientThread::ClearPacketList()
{
	CPacket* pPacket = NULL;
	
	m_mutex_list.Enter();
	while(1)
	{
		PACKET_LIST::iterator it = m_packet_list.begin();
		if (it == m_packet_list.end())
		{
			break;
		}
		pPacket = it->pPacket;
		m_packet_list.pop_front();
		pPacket->Release();
	}
	
	m_mutex_list.Leave();

	
	m_packet_count = 0;
	return 0;
}

int CRtmpClientThread::SendVideoToServer()
{
	if (m_packet_count > 0) 
	{
		CPacket* pPacket = NULL;
		uint dwStreamType = 0;
		int chn;

		m_mutex_list.Enter();
		PACKET_LIST::iterator it = m_packet_list.begin();
		pPacket = it->pPacket;
		dwStreamType = it->dwStreamType;
		chn = it->chn;
		m_packet_list.pop_front();
		m_packet_count--;
		m_mutex_list.Leave();

		OnVideoData(chn, dwStreamType, pPacket);
		pPacket->Release();

		return 0;
	}
	
	return -1;
}

int CRtmpClientThread::OnVideoData(int iChannel, uint iCodeType, CPacket *pPacket)
{
	if (!pPacket) 
	{
 _printd("%s:pPacket is NULL\n",__FUNCTION__);
	 return -1;
	}
	PKT_HEAD_INFO *pPacketHead = (PKT_HEAD_INFO *)(pPacket->GetHeader());

	unsigned char * pBufSend = NULL;
	unsigned char ucFrameType = PACK_TYPE_FRAME_NULL; /* */
	unsigned char ucFrameFlag = 0; /* */
	int usFramePos = 0; /* */
	uint usCFrameLength = 0; /* */ 
	uint usFrameLength = 0;
	pBufSend = pPacket->GetBuffer();
	
	for ( int iIndex = 0; iIndex < FRAME_MAX_NUM; iIndex++)
	{ 
		ucFrameType = pPacketHead->FrameInfo[iIndex].FrameType;
		ucFrameFlag = pPacketHead->FrameInfo[iIndex].FrameFlag;
		usFramePos = pPacketHead->FrameInfo[iIndex].FramePos;
		usCFrameLength = pPacketHead->FrameInfo[iIndex].DataLength;
		usFrameLength = pPacketHead->FrameInfo[iIndex].FrameLength; 
		if (ucFrameType == PACK_TYPE_FRAME_NULL)
		{
			break;
		}

		if(PACK_TYPE_FRAME_AUDIO == ucFrameType)
		{
			continue;
		}
		
		//printf("iCodeType=%d,ucFrameType=%d,ucFrameFlag=%d,usFramePos=%d,usCFrameLength=%d,usFrameLength=%d\n",iCodeType,ucFrameType,ucFrameFlag,usFramePos,usCFrameLength,usFrameLength);
		if (CHL_MAIN_T == iCodeType)
		{
			if (PACK_CONTAIN_FRAME_HEADTRAIL == ucFrameFlag)
			{
				m_ptkBufMain.Reset();
				m_ptkBufMain.Append(pBufSend + usFramePos, usCFrameLength);
				if (-2 == SendVideoData((unsigned char *)(m_ptkBufMain.Buf()),m_ptkBufMain.Size(), iChannel, iCodeType,ucFrameType)) {
					_printd("add Err=== addr[0x%s] len[%d] FrameType[%d]", pBufSend + usFramePos, m_ptkBufMain.Size() ,ucFrameType);
				}
				m_ptkBufMain.Reset();
				continue;
			}
			else if (PACK_CONTAIN_FRAME_HEAD == ucFrameFlag)
			{
				m_ptkBufMain.Reset();
				m_ptkBufMain.Append(pBufSend + usFramePos, usCFrameLength);
				//_printd("Head addr[0x%X] len[%d] FrameType[%d]", pBufSend + usFramePos, m_ptkBufMain.Size() ,ucFrameType);
				continue;
			}
			else if (PACK_CONTAIN_FRAME_TRAIL == ucFrameFlag)
			{
				if (m_ptkBufMain.Size() > 0) {
 	m_ptkBufMain.Append(pBufSend + usFramePos, usCFrameLength);
					if (-2 == SendVideoData((unsigned char *)(m_ptkBufMain.Buf()),m_ptkBufMain.Size(), iChannel, iCodeType,ucFrameType)) {
						_printd("Tail Err=== addr[0x%s] len[%d] FrameType[%d]", pBufSend + usFramePos, m_ptkBufMain.Size() ,ucFrameType);
					}
					m_ptkBufMain.Reset();
				} else {
					tracepoint();
					_printd("streamtype[%d] length[%u] total[%u] type[%d]",iCodeType, usCFrameLength, usFrameLength, ucFrameType);
					m_ptkBufMain.Reset();
				}
				continue;
			}
			else if (PACK_CONTAIN_FRAME_NONHT == ucFrameFlag)
			{
				if (m_ptkBufMain.Size() > 0) {
					m_ptkBufMain.Append(pBufSend + usFramePos, usCFrameLength);
				} else {
					tracepoint();
					//_printd("NONHT Rtsp streamtype[%d] length[%lu] total[%lu] type[%d]",iCodeType, usCFrameLength, usFrameLength, ucFrameType);
					m_ptkBufMain.Reset();
					
				}
				continue;
			}
		} 
		else if (CHL_2END_T == iCodeType)
		{
			continue;
		}
 }
	
 return 0;
}


int CRtmpClientThread::SendVideoData(uchar *pData, unsigned int iLen, unsigned char iChannel, unsigned char iStreamType, unsigned char FrameType)
{

	if(!m_status)
	{
		printf("error m_status:%d \n", m_status);
		return -1;
	}

	int frameType = 0;
	unsigned int frameLen = 0;
	int FrameHeadLen = 0;
	int pos = 0;
	
	pos = GetFrameHeadInfo(pData,iLen,&frameType,&frameLen,&FrameHeadLen);
	
	if(frameType == PACK_TYPE_FRAME_I && m_waitIFreamFlag)
	{
		m_waitIFreamFlag = false;
	}

	if(m_waitIFreamFlag)
	{
		return -1;
	}
#if 0
	if (PACK_TYPE_FRAME_I == FrameType)
	{
		SYSTEM_TIME sysTime = {0};
		unsigned long dt = 0;
		if (FrameHeadLen == 20)//H265
		{
			dt = pData[12] | pData[13] << 8 | pData[14] << 16 | pData[15] << 24;
		}
		else
		{
			dt = pData[8] | pData[9] << 8 | pData[10] << 16 | pData[11] << 24;
		}
		sysTime.second = dt & 0x3f;
		sysTime.minute = (dt >> 6) & 0x3f;
		sysTime.hour = (dt >> 12) & 0x1f;
		sysTime.day = (dt >> 17) & 0x1f;
		sysTime.month = (dt >> 22) & 0xf;
		sysTime.year = 2000 + (dt >> 26);

		struct tm	tm;
		tm.tm_sec	= sysTime.second;
		tm.tm_min	= sysTime.minute;
		tm.tm_hour	= sysTime.hour;
		tm.tm_mday	= sysTime.day;
		tm.tm_mon	= sysTime.month - 1;
		tm.tm_year	= sysTime.year - 1900;
		tm.tm_isdst = -1;

		if (CHL_MAIN_T == iStreamType){
			m_MainPts = mktime(&tm);// - m_time_zone;//UTC
		}
	}
	else
	{
		if (CHL_MAIN_T == iStreamType)
			m_MainPts += 1000/m_MainFps;
	}
#endif

	int rvalue = 0;
	if(frameType == PACK_TYPE_FRAME_P || frameType == PACK_TYPE_FRAME_I)
 {	
		if(g_RtmpSendHandle)
		{
			rvalue = rtmp_sender_write_video_frame(g_RtmpSendHandle, (uchar*)pData+pos+FrameHeadLen, iLen-pos-FrameHeadLen, m_pts, 0, m_pts);
			//printf("rtmp_sender_write_video_frame rvalue = %d, m_MainPts = %u\n", rvalue, m_pts);
		}

 m_dts += 1000 / m_MainFps;
 m_pts = m_dts;
 }

	#if 0
	static FILE *fp = NULL;
	if(fp == NULL)
	{
		fp = fopen("/mnt/mtd/Log/video.h264", "w+");
	}

	if(frameType == PACK_TYPE_FRAME_P || frameType == PACK_TYPE_FRAME_I)
	{
		if(fp)
		{
			fwrite((char*)pData+pos+FrameHeadLen, 1, iLen-pos-FrameHeadLen, fp);
		}
	}
	#endif	

	return 0;
}

void CRtmpClientThread::onConfigEncode(CConfigEncode& cConfigEncode, int& iRet)
{
	CONFIG_ENCODE &oldEncode = m_cCfgEncode.getConfig(0);
 CONFIG_ENCODE &newEncode = cConfigEncode.getConfig(0);
 oldEncode = newEncode;

	m_MainFps = newEncode.dstMainFmt[0].vfFormat.nFPS;
	if (m_MainFps <= 0 /*|| m_SubFps <= 0*/)
	{
		printf("CRtmpClientThread:m_MainFps=%d, Please Check! \n", m_MainFps);
		m_MainFps = 25;
		//m_SubFps = 25;
	}
}
#endif
