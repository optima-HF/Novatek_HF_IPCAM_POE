/*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/
/*
 * InterVideo.cpp - E:\dev\mnt\src\P_2008.04.18_intervideo_2600\Intervideo\
 *
 * Copyright (C) 2008 Shenzhen Sworix Technology Co., Ltd, All Rights Reserved.
 *
 * $Id: InterVideo.cpp 0001 2008-08-25 05:24:37 WuJunjie Exp $
 *
 * explain
 *
 * Update:
 *     2008-08-25 05:24 WuJunjie 10221 Create
 */
/*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/
#ifdef __INTERVIDEO_

#ifdef WIN32
  #pragma warning( disable : 4786)
#endif

#ifdef USE_INTERNAL_HTTPD
#include "Intervideo/webserver/WebServerManager.h"
#endif

#include "InterVideo.h"
#include "System/Console.h"
#include "System/Logger.h"
#include "Configs/ConfigNet.h"
#include "System/AppConfig.h"

#ifdef RTSPNEW
#include "Rtsp/rtspManager.h"
#endif

#ifdef GB28181
#include "Intervideo/GB28181/GBManager.h"

#endif

#ifdef HSDP2P
#include "HsdP2pCamTrans.h"
#endif
#ifdef HSDP2P_CLOUD_STORAGE
#include "Intervideo/Hsdp2p/HsdP2pCloudStorage.h"
#endif


#ifdef TUYAP2P
#include "TUYAManage.h"
#endif

#ifdef QIPCP2P
#include "QIPCManage.h"
#endif

#ifdef CLOSELIP2P
#include "CLOSELIManage.h"
#endif

#ifdef PPCSP2P
#include "PPCSManage.h"
#endif

#ifdef NEWWAYP2P
#include "NewWayManage.h"
#endif

#ifdef LIVEVIEW
#include "LiveCamTrans.h"
#endif

#ifdef _SUPPORT_HTTP_SNAP
#include "Functions/HttpSnap.h"
#endif
#ifdef ZBAR_QR_CODE_WIFI
#include "Functions/ZbarQRcodeScan.h"
#endif

#ifdef WEBSOCKET_SERVER
#include "WebsocketVideoMonitor.h"
#endif

#ifdef JIUANYS
#include "juanManager.h"
#endif

#ifdef EDMPCLOUD
#include "edmpManager.h"
#endif

#ifdef HDMPCLOUD
#include "hdmpManager.h"
#endif

#ifdef TUTK
#include "tutk_manager.h"
#endif

extern "C"
{
#include "APIs/sysConfig.h"
}

PATTERN_SINGLETON_IMPLEMENT(CInterVideo);

/*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/

CInterVideo::CInterVideo()
{
    trace("CInterVideo::CInterVideo()>>>>>>>>>\n");
}

/*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/

CInterVideo::~CInterVideo()
{
}

/*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/

int CInterVideo::Start(const int argc, char *argv[])
{
    //__fline;
    trace("CInterVideo::Start\n");
    g_Console.registerCmd(CConsole::Proc(&CInterVideo::OnConsoleInter, this), "inter", "intervideo operation!");	


#ifdef RTSPNEW
	g_Rtsp.Start();
#endif

#ifdef GB28181
	CConifgGB28181* pGBParam = new CConifgGB28181();
	assert(pGBParam);
	pGBParam->update();
	GB_28181 &config = pGBParam->getConfig();
	//if(config.Enable)
	{
		g_GB28181.Start(config.Enable);
	}
	delete pGBParam;
#endif

#ifdef USE_INTERNAL_HTTPD
	g_WebServer.Start();
	_printd("~~WebServer Start Successfully!!~~");
	#ifdef WEBSOCKET_SERVER
	// g_CWebSocketServerManage.Start();
	g_CWebSocketServerManageWSS.Start();
	#endif
#endif

// p2p
	CConfigNetCloudSet *pNetCloud = new CConfigNetCloudSet();
	pNetCloud->update();
	CLOUD &cloudcfg = pNetCloud->getConfig();
	if(cloudcfg.enable)
	{
		int itype = (int)AppConfig::instance()->getNumber("Global.DefaultP2PAccess", P2P_HSD);
		#ifdef TUYAP2P
		itype = P2P_TUYA;//tuya
		#endif
		#ifdef QIPCP2P
		itype = P2P_QIPC;//qipc
		#endif
		#ifdef CLOSELIP2P
		itype = P2P_CLOSELI;//closeli
		#endif
		#ifdef PPCSP2P
		itype = P2P_PPCS;//closeli
		#endif
		#ifdef NEWWAYP2P
		itype = P2P_NEWWAY;//closeli
		#endif
		#ifdef JIUANYS
		itype = P2P_YSCLOUD;//closeli
		#endif
		#ifdef EDMPCLOUD
		itype = P2P_EDMPCLOUD;//closeli
		#endif
		#ifdef TUTK
		itype = P2P_TUTKCLOUD;//closeli
		#endif
		#ifdef HDMPCLOUD
		itype = P2P_HDMPCLOUD;//closeli
		#endif		

		tracef("p2pAccess type: %d",itype);
		if(P2P_YSCLOUD == itype)
		{
			#ifdef JIUANYS
			g_JiuanYsCloud.Start();
			#endif
		}else if(P2P_EDMPCLOUD == itype)
		{
			#ifdef EDMPCLOUD
			g_EdmpCloud.Start();
			#endif
		}else if(P2P_HDMPCLOUD == itype)
		{
			#ifdef HDMPCLOUD
			g_HdmpCloud.Start();
			#endif
		}
		else if(P2P_HSD == itype)
		{
#ifdef HSDP2P
			g_HsdP2pCamTrans.Start();
#ifdef HSDP2P_CLOUD_STORAGE
			g_HsdCloudStorage.Start();
#endif
#endif
		}
		else if(P2P_WORTHCLOUD == itype)
		{
#ifdef LIVEVIEW
			g_LiveCamTrans.Start();
#endif
		}
		else if(P2P_TUYA == itype)
		{
#ifdef TUYAP2P
			g_TUYAManage.Start();
#endif
		}
		else if(P2P_QIPC == itype)
		{
#ifdef QIPCP2P
			g_QIPCManage.Start();
#endif
		}
		else if(P2P_CLOSELI == itype)
		{
#ifdef CLOSELIP2P
			g_CLOSELIManage.Start();
#endif
		}
		else if(P2P_PPCS == itype)
		{
#ifdef PPCSP2P
			g_PPCSManage.Start();
#endif
		}else if(P2P_NEWWAY == itype)
		{
#ifdef NEWWAYP2P
			g_NewWayManage.Start();
#endif
		}else if(P2P_TUTKCLOUD == itype)
		{
#ifdef TUTK
			g_tutkManage.Start();
#endif
		}
	}
	delete pNetCloud;
// end of p2p

#ifdef _SUPPORT_HTTP_SNAP
	g_HttpSnap.Start();
#endif

    return 0;
}

/*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/

int CInterVideo::Stop(const int argc, char *argv[])
{
#ifdef GB28181
	g_GB28181.Stop();
#endif
#ifdef HSDP2P
	g_HsdP2pCamTrans.Stop();
#endif
#ifdef CLOSELIP2P
	g_CLOSELIManage.Stop();
#endif
#ifdef TUYAP2P
	g_TUYAManage.Stop();
#endif
#ifdef QIPCP2P
	g_QIPCManage.Stop();
#endif

#ifdef _SUPPORT_HTTP_SNAP
	g_HttpSnap.Stop();
#endif

#ifdef TUTK
	g_tutkManage.Stop();
#endif

#ifdef HDMPCLOUD
	g_HdmpCloud.Stop();
#endif

#ifdef ZBAR_QR_CODE_WIFI
	if(get_support_qrcode() > 0)
	{
		g_ZbarScan.Stop();
	}

#endif	

    return 0;
}

/*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/

int CInterVideo::OnConsoleInter(int argc, char **argv)
{
    char *pszCmd0 = NULL;
	//char *pArg = NULL;
	//char *pArg2 = NULL;

    CConsoleArg arg(argc, argv);

    pszCmd0 = arg.getOptions();
    
    if (pszCmd0 == NULL)
    {
        trace("\n<inter -h> for help\n");
        return 0;
    }

    /**/
    if (argc>1)
    {
        //pArg = arg.GetArg(0);
    }

    if (argc>2)
    {
        //pArg2 = arg.GetArg(1);
    }

    trace("iVideo not found.\n");	

    return 0;
}

#endif

