/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: ttyusb.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __PAL_TTYUSB_H__
#define __PAL_TTYUSB_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <sys/types.h>
#include <dirent.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

typedef enum{
    PORTAT = 0,// at 
    PORTDATA, // pppd 
}PORTNUM;
	

/* 4G  */
typedef enum{
	MFG_MIN = 0,
	SIMCOM,  // 
	QUECTEL, // 
	AMOITECH, //
	HUASIN,  //,  
	MOMAGIC,
}MANUFACTURER;

typedef enum{
	TYPE_MIN = 0,
	TYPE_4G_MODULE,  // 4g
	TYPE_USBTTY_MODULE, // USB
	TYPE_ACMTTY_MODULE, // USB
	TYPE_MAX
}SERIALTYPE;

unsigned int  ttyusb_search_port(unsigned int which_port, char* ttyusb_path, unsigned int ttyusb_path_len, MANUFACTURER * mfg, SERIALTYPE type);

#ifdef __cplusplus
}
#endif

#endif
