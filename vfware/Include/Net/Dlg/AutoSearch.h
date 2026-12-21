/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: AutoSearch.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

/*
 * FileName:       AutoSearch.h
 * Author:         Version: v1.0  Date: 2009-8-12
 * Description:    
 * Version:        
 * Function List:  
 *                 1.
 * History:        
 *     <author>   <time>    <version >   <desc>
 */


#ifndef _AUTO_SEARCH_H
#define _AUTO_SEARCH_H

#ifdef __NET_AUTO_SERCH_DEVICEIP
#include "System/File.h"
#include "MultiTask/Thread.h"
#include "ez_libs/ezutil/md5.h"
#include "ez_libs/ezutil/des.h" 
#include "ez_libs/ez_socket/ez_socket.h"

#include "SearchDevice/ParseData.h"
#include "SearchDevice/WQDev/SearchDev.h"
#include "Net/NetConfig.h"

#define  MAX_DISPLAY_IP_NUM 32
#define ENCRYPT_DES_KEY "poiuytrewq"

enum VD_DEVICE_TYPE 
{
    VD_DEVICE_TYPE_IPC = 0,
    VD_DEVICE_TYPE_DVR = 1,
    VD_DEVICE_TYPE_DECODER = 2,
    VD_DEVICE_TYPE_DVS = 3,
    VD_DEVICE_TYPE_IPC_AI = 5,
    VD_DEVICE_TYPE_MAX
};

#define     AUTOSEARCH_HEAD           "VISIONDIGI.SEARCH"
#define     AUTOSEARCH_CFG            "VISIONDIGI.CFG"
#define     AUTOSEARCH_VER            ".V1"
#define     AUTOSEARCH_VER_2          ".V2"

#define     AUTOSEARCH_HEAD_LEN       20
#define     USERNAME_MAX_DES_LEN      64
#define     PASSWORD_MAX_DES_LEN      64
#define     CFGPACK_LEN               (AUTOSEARCH_HEAD_LEN+4+4+64+4+64+sizeof(PRODUCTINFO)+sizeof(INETCONFIG)+16)

class CAutoSearch : public CThread
{
public:
    PATTERN_SINGLETON_DECLARE(CAutoSearch);

	VD_BOOL Start(void);

	void Stop(void);

private:
	CAutoSearch();
	virtual ~CAutoSearch();
	
	//
    void ThreadProc(void);
    
    unsigned char* str2mac(char *strMac, unsigned char *mac);
    char* mac2str(unsigned char *mac);
	void  AutoLogout();
	int AutoNetwork(int channelno);
	int random_number( int min, int max );
    ez_socket_t s;

	int  ListenPort; //UDP
	int  ReplyPort;  //UDP
	int RandomId;
	int m_bFirststart;
	CMutex m_mutex;
	VD_INT32 m_iIpNum;
	ASIClient m_astIpInfo[MAX_DISPLAY_IP_NUM];
	int m_start[N_SYS_CH];
	
	CONFIG_NET m_cfgNet;
};


#define g_AutoSearch (*CAutoSearch::instance())
#endif

#endif //_AUTO_SEARCH_H

