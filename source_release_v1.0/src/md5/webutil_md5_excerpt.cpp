}


void hex_md5(const char *inStr, int len, char *outStr)
{

 char result[64];
 memset(result, 0, sizeof(result));

 MD5_CTX context;
	MD5Init(&context);
	MD5Update(&context, (uint8 *)inStr, len);
	MD5Final((uint8 *)result, &context);

	for(int i=0;i<=7;i++){
		outStr[i]=((result[2*i]+result[2*i+1])%62);
