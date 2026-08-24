/* EXCERPT - see README for original path and build context */
 static bool bHeader = false;
 static int curSize = 0;
 if (false == bHeader) 
 {
 int headLen = 0;
 if (bytesRead > sizeof(T_TarHeader)) 
 {
 printf("upgradeFile = %p\n", g_upgrade.upgradeFile);
 if (!CUpgrader::instance()->CheckUpgradeHeade((char *)chunkData, headLen) || g_upgrade.upgradeFile == NULL) 
 {
 printf("Header is invalid! or No SD card!\n");
 free(chunkData);
 unlink(chunkFile->filename); 
 // Verification failed; reboot immediately
 g_Challenger.Reboot();
 return;
 } 
 else 
 {
 printf("Header Check success !\n");
 }
 bHeader = true;
 fwrite((char *)chunkData + headLen, 1, bytesRead - headLen, g_upgrade.upgradeFile);
 memcpy_s(&g_upgrade.pakHead,sizeof(g_upgrade.pakHead), chunkData, sizeof(g_upgrade.pakHead));
 MD5Init(&g_upgrade.Md5Ctx);
 MD5Update(&g_upgrade.Md5Ctx, (unsigned char *)chunkData + headLen, bytesRead - headLen);
 }
 } 
 else 
 {
 if (g_upgrade.upgradeFile) 
 { 
 curSize += bytesRead;
 fwrite(chunkData, 1, bytesRead, g_upgrade.upgradeFile);
 MD5Update(&g_upgrade.Md5Ctx, (unsigned char*)chunkData, bytesRead);
 }
 }
 free(chunkData);
 goto Exit;

Exit:
 httpAddHeaderString(conn, "Content-Type", "application/json");
 mprWriteJson(jsonResp, "statusString", statusString.c_str(), MPR_JSON_STRING);
 mprWriteJson(jsonResp, "statusCode", sfmt("%d",statusCode), MPR_JSON_NUMBER);

 if (statusCode == 0) {
 mprWriteJson(jsonResp, "chunkIndex", sfmt("%d", strtol(chunkIndexStr ? chunkIndexStr : "-1",NULL,10)), MPR_JSON_NUMBER);
 mprWriteJson(jsonResp, "receivedSize", sfmt("%d", receivedSize), MPR_JSON_NUMBER);
 }

 CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
 httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
 httpFinalize(conn);
 #endif 

}
