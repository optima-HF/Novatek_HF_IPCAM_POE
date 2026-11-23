/* EXCERPT - see README for original path and build context */
	#ifdef RTSPSSL
	if(m_Sslv23Handle){
		std::string& strBody = pReqPdu->packetBody();
		char* pStream = (char *)strBody.c_str();
		int iStreamLen = strBody.length();
		return OpensslWrite(m_Sslv23Handle,m_RtspSocket[HanderRtsp], pStream, iStreamLen);
	}
	#endif
	return g_RtspSvr.TPSendPdu(m_RtspSocket[HanderRtsp], pReqPdu);
