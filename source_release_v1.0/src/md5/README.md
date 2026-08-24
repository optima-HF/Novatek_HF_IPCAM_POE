# MD5 module

| File | Description |
|------|-------------|
| `md5.c` / `md5.h` | RSA MD5 reference implementation (daemon copy) |
| `../include/md5.h` | vfware ezutil API (`MD5Init`, `md5_calc`, etc.) |
| `webutil_md5_excerpt.cpp` | Usage in `WebUtil.cpp` password/checksum |

APIs:

```c
void MD5Init(MD5_CTX *ctx);
void MD5Update(MD5_CTX *ctx, unsigned char *data, unsigned int len);
void MD5Final(unsigned char digest[16], MD5_CTX *ctx);
void md5_calc(unsigned char *output, unsigned char *input, unsigned int inlen);
```

Used for: user password hashing, HTTP digest, firmware upgrade streaming checksum.
