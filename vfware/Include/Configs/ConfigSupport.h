/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: ConfigSupport.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __CONFIG_SUPPORT__
#define __CONFIG_SUPPORT__

int support_ftp();
int support_email();
int support_rtmp();
int support_rtmps();
int support_rtsp();
int support_ipv6();
int support_cloud();//0: :othes:
int support_SNMP();
int support_WATERMASK();
int support_HumanDetect();
int support_IntrusionDetect();
int support_CrossLineDetect();

#endif //__CONFIG_SUPPORT__