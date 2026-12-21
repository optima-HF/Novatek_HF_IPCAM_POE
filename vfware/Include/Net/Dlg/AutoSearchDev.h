/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: AutoSearchDev.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef _AUTOSEARCHDEV_H 
#define _AUTOSEARCHDEV_H 

#include "SearchDevice/WQDev/SearchDev.h"
#include <assert.h>


class CAutoSearchIPClient : public CObject
{
public:
		CAutoSearchIPClient();
		virtual ~CAutoSearchIPClient();
		
public:
	
	/********
	*SearchNetDev()
	*
	*time_seconds--sencond
	* 
	**********/
	void SearchNetDev(int time_seconds = 5 );
	
	/********
	*GetDevInfo()
	*
	*void
	* 
	**********/
	int GetDevNum();
	
	
	/********
	*GetDevInfo()
	*
	*index --,1
	*				  client --
	* 
	**********/
	int GetDevInfo( ASIClient& client, int index );
	
      int GetDevInfoExt( NET_INFO& client, int index );

	
	/********
	*LoginDev()
	*Ip
	*username--
	*		   		  passwd --
	*		 		  index  --
	* 0-
	**********/
	int LoginDev(const char * username,const char * passwd, int index );

	
	/********
	*ModifyDevIp()
	*Ip
	*hostip--ip
	*		   		  submask --
	*		               gatewayiP--
	*		                index --
	* 0-
	**********/
	void ModifyDevIp( const char * hostip ,const char * submask ,const char *gatewayiP, int index);

       void ModifyDevIpExt( NET_INFO* pClient, int index );
	
protected:
	
	
	bool m_bIsInit;
};

#endif
