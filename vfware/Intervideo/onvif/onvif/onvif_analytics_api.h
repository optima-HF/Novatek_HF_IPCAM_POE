#ifndef __ONVIF_ANALYTICS_API_H__
#define __ONVIF_ANALYTICS_API_H__
#ifdef __cplusplus
extern "C" {
#endif

//packbits
unsigned int packbits(unsigned char *src, unsigned char *dst, unsigned int n);

//packbits
unsigned int unpackbits(unsigned char *outp, unsigned char *inp, int outlen, int inlen);

////162
int X_B(char x_bit[][22], char *a, int k);

//
int Index(int x, int n);

int GetActiveCells(const char *coded_in, char * coded_dst);
int SetActiveCells (const char * decode_in, char *decode_out);



#ifdef __cplusplus
}
#endif





#endif

