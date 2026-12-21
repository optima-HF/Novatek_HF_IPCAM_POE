/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Support.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __DVR_H__
#define __DVR_H__

#ifdef __cplusplus
extern "C" {
#endif

#include"APIs/System.h"
#include "DVRDEF.H"

extern SYSTEM_CAPS g_CapsEx;//
extern int g_ShieldUSBDev;

#if  0 //ndef __USE_GNU
#include <sys/syscall.h>  
#define gettid() syscall(__NR_gettid)
#endif

void FormatTimeString(SYSTEM_TIME *p,char* buf, int bufsize, int flag);
void FormatTimeStringDH(DHTIME *p,char* buf, int bufsize, int flag);
int PasswordBox(const char *auth);
void timedh2sys(SYSTEM_TIME * systime, DHTIME * dhtime);
void timesys2dh(DHTIME * dhtime, SYSTEM_TIME * systime);
void timedh2sysadd(SYSTEM_TIME * systime, DHTIME * dhtime);

int timecompare(SYSTEM_TIME * pSysTime1, SYSTEM_TIME * pSysTime2);
void timeadd(SYSTEM_TIME * pOldTime, SYSTEM_TIME * pNewTime, int second);
int time2second(SYSTEM_TIME * pSysTime1, SYSTEM_TIME * pSysTime2);
int log2i(uint value);	//2
void DumpHex(uchar *pdat);

//
void TestTimerStart(const char* file, int line);
void TestTimerSample(const char* file, int line);
void TestTimerStop(const char* file, int line);

//
void SYS_sleep(int ms);
uint SYS_10msCnt(void);
int SYS_getrtctime(DHTIME* ptime);
int SYS_getsystime(DHTIME* ptime);
int SYS_getsysweek(SYSTEM_TIME * systime, char *buf, int flag);

// k,M,G,Tunitindex1,2,3
void Capa2Str(char *pstr, int bufsize, uint64 capa, int index);
//! 
void printAddr(void *pAddr, int col, int len);

#ifndef SUPPORT_COOLVIEW
// 
typedef int (*dbi_send)(void* obj, unsigned char *buf, int size);
typedef int (*dbi_recv)(void* obj, unsigned char *buf, int size);

typedef struct DI_config
{
	void *		obj;
	dbi_send	send;
	dbi_recv	recv;
}DI_config;

struct Debug_Interface;

int DI_handle(struct Debug_Interface* di);

int DI_destroy(struct Debug_Interface *di);

/* object create */
struct Debug_Interface * DI_create(struct DI_config *cfg);
#endif

//
/*void clear_time(DHTIME *ptime);
uint iszero_time(DHTIME t);
int compare_time(DHTIME t1,DHTIME t2);
uint is_leap_year(int year);
int time_to_day(DHTIME t);
int time_to_second(DHTIME t);
DHTIME second_to_time(int second);
int changeto_second(DHTIME end_time, DHTIME start_time);
int compare_in_time(DHTIME t,DHTIME t1,DHTIME t2);
void display_time(DHTIME t);
DHTIME add_time(DHTIME time, int second);
*/
#ifdef __cplusplus
}
#endif
#endif //__DVR_H__


