/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: AppByteOrder.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

/*!
   
  */

#ifndef __APPBYTEORDER_H__
#define __APPBYTEORDER_H__

#include "System/Types.h"
//#include "APIs/DVRDEF.H"
#ifdef WIN32
	#ifndef LITTLE_ENDIAN
		#define LITTLE_ENDIAN 1234
		#define BIG_ENDIAN 4321
		#define BYTE_ORDER LITTLE_ENDIAN 
	#endif
#else
	#include <endian.h>
#endif
/*!
   FlipBytesdata,,.
*/

template <typename T>
T FlipBytes(int len,T data)
{
	T mem = data;
	
#if(BYTE_ORDER == BIG_ENDIAN )
	int iii = 0;
	unsigned char ch = 0;
	for(iii=0;iii<len/2;iii++)
	{
		ch = ((unsigned char *)&mem)[iii];
		((unsigned char *)&mem)[iii] = ((unsigned char *)&mem)[len-1-iii];
		((unsigned char *)&mem)[len-1-iii] = ch;
	}
#endif
       return mem;
}

/**
 * @descrip:,
 * @param data -short, int, long
 * @return
 */
template <typename T>
T FlipBytesEx(T data)
{
	T mem = data;

#if(BYTE_ORDER == BIG_ENDIAN )
    int len = sizeof(T);
	int iii = 0;
	unsigned char ch = 0;
    for(iii=0;iii<len/2;iii++)
	{
		ch = ((unsigned char *)&mem)[iii];
		((unsigned char *)&mem)[iii] = ((unsigned char *)&mem)[len-1-iii];
	    ((unsigned char *)&mem)[len-1-iii] = ch;
	}
#endif
       return mem;
}

#endif
