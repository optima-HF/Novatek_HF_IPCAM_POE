/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: BMPHelper.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __BMP_HELPER_H__
#define __BMP_HELPER_H__

#include "System/Types.h"
#include "System/Object.h"

#ifndef my_min
#define my_min(a,b)	(((a) < (b)) ? (a) : (b))
#endif /* min */

#ifndef my_max
#define my_max(a,b)	(((a) > (b)) ? (a) : (b))
#endif /* max */

/* constants for the biCompression field */
#define BI_RGB        0L
#define BI_RLE8       1L
#define BI_RLE4       2L
#define BI_BITFIELDS  3L

#define	WIDTHBYTES(bits) (((bits)+31)/32*4)//4byte  

#define BMP1555_BYTE   2
#define BMP24_BYTE   3

#define CURBMP_BYTE   BMP24_BYTE
#define BMP24_TO_16(B, G, R)   ((B << 0)|(G << 5)|(R << 10))

#if defined(WIN32)
#pragma pack(2)
#endif
struct tagBITMAPFILEHEADER{
	ushort    bfType;
	uint   bfSize;
	ushort    bfReserved1;
	ushort    bfReserved2;
	uint   bfOffBits;
}
#ifdef LINUX
__attribute__((packed))
#endif
;

#if defined(WIN32)
#pragma pack()
#endif
typedef struct tagBITMAPFILEHEADER BITMAPFILEHEADER;

typedef struct tagBITMAPINFOHEADER{
	uint      biSize;
	int       biWidth;
	int       biHeight;
	ushort       biPlanes;
	ushort       biBitCount;
	uint      biCompression;
	uint      biSizeImage;
	int       biXPelsPerMeter;
	int       biYPelsPerMeter;
	uint      biClrUsed;
	uint      biClrImportant;
} 
#ifdef LINUX
__attribute__((packed))
#endif
BITMAPINFOHEADER
;

typedef struct tagRGBQUAD {
	uchar    rgbBlue; 
	uchar    rgbGreen; 
	uchar    rgbRed; 
	uchar    rgbReserved; 
} RGBQUAD;

typedef struct tagBITMAPINFO { 
	BITMAPINFOHEADER bmiHeader; 
	RGBQUAD          bmiColors[1]; 
} 
#ifdef LINUX
__attribute__((packed))
#endif
BITMAPINFO
;

typedef unsigned short WORD;
typedef unsigned char	BYTE;

class CBmpHelper : public CObject
{
public:
	PATTERN_SINGLETON_DECLARE(CBmpHelper);
	int Tmp2BmpData(BYTE *bmpBuf,const float *pBuf,int width,int height);
	bool Tmp2BmpFile(const float *pBuf,int width,int height);
	int BMP24_bilinear(BYTE *DstBuf, const BYTE *SrcBuf, int srcW, int srcH, int dstW, int dstH);
	int BMPdata24To16(unsigned short  *DstBuf, const BYTE *SrcBuf, int Width, int Height);
	// type 0-RGB, 1-Gray
	void WriteBMPFile(const BYTE *pRGBBuf,int nWidth,int nHeight, const char* file, int type=0);
	
private:
	double Hue2RGB(double v1, double v2, double vH);
	uint HSL2RGBf(double H,double S,double L);
	uint HSL2RGB(int H, int S, int L);
	void ImgProc_bilinear(BYTE *DstBuf, const BYTE *SrcBuf, int srcW, int srcH, int dstW, int dstH);
	bool Write24BitImg2BmpFile(BYTE *pImg,int width,int height,const char * filename);
	
	int GetHbyTemp(int iTemp, int iMin, int iMax);
	int GetStatistics(const float *fValue, int size, float *pfTmin, float *pfTmax, float *pfTavg);

private:
	static CBmpHelper *_instance;
};

#define g_BmpHelper (*CBmpHelper::instance())
#endif ///__BMP_HELPER_H__
