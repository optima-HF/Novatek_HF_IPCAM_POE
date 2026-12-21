/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: UpnpForPortMapping.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef _UPNPFORPORTMAPPING_H
#define _UPNPFORPORTMAPPING_H
 
#define UPNP_SUCCESS 0
#define UPNP_FAIL    -1

#define MAX_XMLNAME 64
#define MAX_CONTROLURL 64

/********************************************/
typedef struct tagUPNPHANDLE{
    char     ip[16];                        
    int      port;                          
    char*    serverType;
    char     xmlName[MAX_XMLNAME];
    char     controlURL[MAX_CONTROLURL];
}UPNPDEVICEINFO,*UPNPHANDLE;

typedef struct tagPortMapParam
{
	int	    nExternalPort;          //
	int	    nInternalPort;          //
	char	strInternalClient[16];      //IP
	char    strProtocol[16];           // "TCP","UDP"
	char    strDesc[64];               //
}PORTMAPPARAM;

/*************************************************************************************************************************/
UPNPHANDLE SearchUPNPDevice();                         //      
int ReleaseUPNPHANDLE(UPNPHANDLE upnpHandle);          //upnp

int AddPortMapping(UPNPHANDLE upnpHandle,PORTMAPPARAM* portMapParam);      //
int DeletePortMapping(UPNPHANDLE upnpHandle, int nExternalPort,const char* strProtocol);        //

int GetSpecificPortMappingEntry(UPNPHANDLE upnpHandle, int nExternalPort, const char* strProtocol, PORTMAPPARAM* portMapParam); //,
int GetGenericPortMappingEntry(UPNPHANDLE upnpHandle, int nIndex, PORTMAPPARAM* portMapParam);                                  //
  
#endif
