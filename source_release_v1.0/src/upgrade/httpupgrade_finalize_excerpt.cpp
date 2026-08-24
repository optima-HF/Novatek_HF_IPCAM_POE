/* EXCERPT - see README for original path and build context */
 g_upgrade.StartUpdate = 1;
 if(g_upgrade.upgradeFile)
 {
 fclose(g_upgrade.upgradeFile);
 }
 g_upgrade.upgradeFile = NULL;

 sync();
	FILE *pfd = fopen(IPC_APP_UPGRADE_FILE, "r");
	if(NULL == pfd)
	{
		CGI_PRINT("download upgrade file failure!!!\n");
 mprWriteJson(jsonResp, "statusString", "The firmware failed to open", MPR_JSON_STRING);
 mprWriteJson(jsonResp, "statusCode", "3001", MPR_JSON_NUMBER);
 CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
 httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
 httpFinalize(conn);
 sleep(2);
		g_Challenger.Reboot();
		return;
	}


 char result[64];
 memset(result, 0, sizeof(result));
 MD5Final((unsigned char*)result, &g_upgrade.Md5Ctx);

 char result_hex[64] = {0};
 for(int i=0;i<=16;i++)
 {
 int val = result[i] >> 4;
 if(val < 0xa )
 {
 result_hex[i*2] = 48+val;
 }
 else 
 {
 result_hex[i*2] = 97 + val -0x0a;
 }
 val = result[i] & 0x0f;
 if(val < 0xa )
 {
 result_hex[i*2+1] = 48+val;
 }
 else 
 {
 result_hex[i*2+1] = 97 + val -0x0a;
 }
 }

 int ret_very = verify_sign((unsigned char*)result_hex,32,(unsigned char*)g_upgrade.pakHead.signVery,256);
 if(ret_very!= 0)
 {
 CGI_PRINT("veriy pak failed.\n");

 mprWriteJson(jsonResp, "statusString", "Firmware verification failed", MPR_JSON_STRING);
 mprWriteJson(jsonResp, "statusCode", "3002", MPR_JSON_NUMBER);
 CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
 httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
 httpFinalize(conn);
 if(access(IPC_APP_UPGRADE_FILE, F_OK) == 0)
