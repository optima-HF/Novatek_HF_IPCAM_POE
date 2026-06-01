/* EXCERPT - see README for original path and build context */
#ifdef RTSPSSL
	g_RtspsSvr = new CRtspSrv();
	if(g_RtspsSvr)
	{
		const char* cert = "/var/web.crt";
		const char* key = "/var/web.key";
		g_RtspsSvr->m_Sslv23Handle = OpensslStart(cert,key);
		if(rtspSet.usRtspsEnable){				
			g_RtspsSvr->Start(g_RtspsSvr->m_Sslv23Handle,rtspSet.usRTSPSPort);
		}
	}
#endif
