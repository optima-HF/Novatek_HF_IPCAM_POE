 
 unsigned char inDes[16];
 unsigned char outDes[16];
 char *ptr = inStrBuf;
 int off = 0;
 for(int i=0,j=orglen>>4;i<j;++i){
 off =16*i;
 memset(outDes, 0, sizeof(outDes));
 memset(inDes, 0, sizeof(inDes));
 memcpy_s(inDes,16, ptr+off, 16); 
 
 if (type)
 AES_encrypt(inDes, outDes, &key);
 else
 AES_decrypt(inDes, outDes, &key);
 
 memcpy_s(outStrBuf+off,16, outDes, 16);
 }
 off = off + 16;
 
 if (type){
 off = ez_base64encode(outStr, outStrBuf, off);
 off -= 1; 
 *(outStr+off) = '\0';
 }
 else{
 memcpy_s(outStr,off, outStrBuf, off);
 *(outStr+off) = '\0';
 }
 
 return off;
