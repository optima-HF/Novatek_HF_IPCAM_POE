/* EXCERPT - see README for original path and build context */
void LibRtmpConfig(HttpConn *conn)
{
 if (!checkSessionIdValid(conn))
 {
 return;
 }

 httpSetStatus(conn, 200);
 MprJson *mJson = httpGetParams(conn);
 if (mJson->length > 0)
 {		
		SetHandler(conn, SetLibRtmpConfig);		
		if (!strcmp(conn->rx->method, "PUT")) return;
	}
	
 httpAddHeaderString(conn, "Content-Type", "application/json");
	#if defined(LIBRTMP) || defined(LIBRTMPS)
 MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
 char encode_data[512] = {0};
 int ret = 0;
 for (int i = 0; i < 1; i++)
 {
		mprWriteJson(jsonResp, "maxSrvSize", sfmt("%d", 1), MPR_JSON_NUMBER);
		MprJson *MediaStream = mprCreateJson(MPR_JSON_ARRAY);
		for (int j = 0; j < 1; j++){
			CConfigLIBRTMP cRtmpConfig;
			cRtmpConfig.update();
			CONFIG_LIBRTMP &stRtmpSet = cRtmpConfig.getConfig(0);
			MprJson *jsonCfg = mprCreateJson(MPR_JSON_OBJ);
			mprWriteJson(jsonCfg, "rtmpEnable", BOOL2cchar(stRtmpSet.rtmpEnable), MPR_JSON_FALSE);	
			mprWriteJson(jsonCfg, "rtmpMainStream", sfmt("%d", stRtmpSet.rtmpMainStream), MPR_JSON_NUMBER);	
 memset(encode_data, 0, sizeof(encode_data));
 ret = base64_encode_64((uchar*)stRtmpSet.rtmpServerUrl,(strnlen(stRtmpSet.rtmpServerUrl,sizeof(stRtmpSet.rtmpServerUrl))),encode_data,512-1);
 if(ret > 0)
 {
 mprWriteJson(jsonCfg, "rtmpServerUrl", (const char*)encode_data, MPR_JSON_STRING);
 }
			mprWriteJson(jsonCfg, "rtmpsEnable", BOOL2cchar(stRtmpSet.rtmpsEnable), MPR_JSON_FALSE);
 memset(encode_data, 0, sizeof(encode_data));
 ret = base64_encode_64((uchar*)stRtmpSet.rtmpsServerUrl,(strnlen(stRtmpSet.rtmpsServerUrl,sizeof(stRtmpSet.rtmpsServerUrl))),encode_data,512-1);
 if(ret > 0)
 {
 mprWriteJson(jsonCfg, "rtmpsServerUrl", (const char*)encode_data, MPR_JSON_STRING);
 }
			mprWriteJson(jsonCfg, "rtmpsMainStream", sfmt("%d", stRtmpSet.rtmpsMainStream), MPR_JSON_NUMBER);	
			mprWriteJsonObj(MediaStream, "$", jsonCfg);
		}
		mprWriteJsonObj(jsonResp, "MediaStream", MediaStream);
		CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
		httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
