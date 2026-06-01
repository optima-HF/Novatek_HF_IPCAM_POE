#include <stdio.h>
#include <string.h>
#include "md5.h"

int main(void)
{
	unsigned char digest[16];
	MD5_CTX ctx;
	const char *msg = "source_release_test";

	MD5Init(&ctx);
	MD5Update(&ctx, (unsigned char *)msg, (unsigned int)strlen(msg));
	MD5Final(digest, &ctx);

	printf("MD5(\"%s\") = ", msg);
	for (int i = 0; i < 16; i++) {
		printf("%02x", digest[i]);
	}
	printf("\n");
	return 0;
}
