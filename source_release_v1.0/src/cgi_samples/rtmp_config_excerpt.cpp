/* EXCERPT - see README for original path and build context */
void RTMPConfig(HttpConn *conn)
{
#ifdef RTMP_CLIENT
	if (!checkSessionIdValid(conn))
	{
		return;
	}

	httpSetStatus(conn, 200);
	MprJson *mJson = httpGetParams(conn);
	if (mJson->length > 0)
	{
		CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
		SetHandler(conn, SetRTMPConfig);
		if (!strcmp(conn->rx->method, "PUT")) return;
	}
	httpAddHeaderString(conn, "Content-Type", "application/json");

		
 CConfigRTMPClient *pRTMPConfig = new CConfigRTMPClient();
 pRTMPConfig->update();
 CONFIG_RTMP_CLIENT &cfgpRTMP = pRTMPConfig->getConfig();

 MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);

 mprWriteJson(jsonResp, "Enable", sfmt("%d", cfgpRTMP.enable), MPR_JSON_NUMBER);
 mprWriteJson(jsonResp, "RTMPUrl", cfgpRTMP.rtmpServerUrl, MPR_JSON_STRING);
 mprWriteJson(jsonResp, "Status", sfmt("%d", g_CRtmpClientThread.GetConnectStatus()), MPR_JSON_NUMBER);

	delete pRTMPConfig;
	
	CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
 httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

 httpFinalize(conn);
 #if POSSIBLE
 /*
 Useful things to do in actions
 */
 httpRedirect(conn, 302, "/other-uri");
 httpError(conn, 409, "My message : %d", 5);
 #endif
#endif
}

void MobileNetwork(HttpConn *conn)
{
 if(get_support_4G() > 0 )
 {
 if (!checkSessionIdValid(conn))
 {
 return;
 }
