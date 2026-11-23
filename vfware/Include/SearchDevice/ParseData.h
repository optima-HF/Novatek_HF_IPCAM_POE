// ParseData.h: interface for the CParseData class.
//
//////////////////////////////////////////////////////////////////////


/****************************************************************************

*----------*
*   Description:

*-------------------------------------------------------------------------------
*  Created By:                             Date: 2007/08/15
*  Copyright (C) 2007      Corporation
*  All Rights Reserved
*
*-------------------------------------------------------------------------------
*  Revisions:
*
*******************************************************************************/


#ifndef _PARSEDATA_H
#define _PARSEDATA_H

#include <iostream>
#include <map>
#include <time.h>
#include <assert.h>
#include <string.h>

#define  BASEDATALENGTH  32
#define  BROARDSEARCHVER "VISIONDIGI.SEARCH.V1"
#define  BROARDSEARCHVER_2 "VISIONDIGI.SEARCH.V2"



typedef enum
{
	SDO_Wq,
	SDO_ChaoLiu,
	SDO_ZKTeco
}SEARCH_DEV_OEM_E;

typedef struct  _asclient
{
	SEARCH_DEV_OEM_E oem; //!
	char m_ip[20];
	int  m_port;
	char m_mac[19];
	char uuid[64];
	char m_hostname[16];
	char _username[32];  //
 	char _password[28];  //
 	short _device_type; 
	short ver_id ;
	
}ASIClient;

typedef struct _config_net_autosearch
{
	unsigned char Version[8]; // 8
	char HostName[16]; // 
	unsigned long HostIP; // IP 
	unsigned long Submask; // 
	unsigned long GateWayIP; //  IP
	unsigned long DNSIP; // DNS IP

	// 
	unsigned long AlarmServerIP; // IP
	unsigned short  AlarmServerPort; // 
	unsigned long SMTPServerIP; // SMTP server IP
	unsigned short  SMTPServerPort; // SMTP server port
	unsigned long LogServerIP; // Log server IP
	unsigned short  LogServerPort; // Log server port

	// 
	unsigned short  HttpPort; // HTTP
	unsigned short  HttpsPort; // HTTPS
	unsigned short  TCPPort; // TCP 
	unsigned short  TCPMaxConn; // TCP 
	unsigned short  SSLPort; // SSL 
	unsigned short  UDPPort; // UDP 
	unsigned long   McastIP; // IP
	unsigned short  McastPort; // 

	// 
	unsigned char  MonMode; //  0-TCP, 1-UDP, 2-MCAST //1-TCP
	unsigned char  PlayMode; //  0-TCP, 1-UDP, 2-MCAST//1-TCP
	unsigned char  AlmSvrStat; //  0-, 1-
}CONFIG_NET_AUTOSEARCH;

//template <>
//CONFIG_NET_AUTOSEARCH FlipBytesEx(CONFIG_NET_AUTOSEARCH data);
typedef struct tagPRODUCTINFO_V2	 
{ 
  	unsigned short vender_id;           //id 
  	unsigned short device_id;           //id 
 	unsigned char device_name[20];  //
 	unsigned char _username[32];  //
 	unsigned char _password[28];  //
  	unsigned short device_type;         //
  	unsigned short product_id;          //id 
  	unsigned short product_version;     //   
  	unsigned short mac_high;            //the high-order 16 bits of the MAC 
  	unsigned int mac_low; 		//the low-order 32 bits of the MAC  
       	unsigned int random_id;		   //MAC		
    unsigned short chn_num;     //gong   	
  	unsigned char  reserved[42];     //gong    :reserved[44]
}PRODUCTINFO_V2;

typedef struct tagPRODUCTINFO 
{ 
	unsigned short vender_id;           //id 
	unsigned short device_id;           //id 
	unsigned char  device_name[80];     //
	unsigned short device_type;         //
	unsigned short product_id;          //id 
	unsigned short product_version;     //   
	unsigned short mac_high;            //the high-order 16 bits of the MAC 
	unsigned int mac_low;               //the low-order 32 bits of the MAC 
    unsigned int random_id;		   //MAC		
}PRODUCTINFO;

typedef struct tagINETCONFIG 
{ 
	unsigned int netConfigurated;       //,
	unsigned int ip_addr;               //IP 
	unsigned int inet_mask;             // 
	unsigned int gateway;               // 
	unsigned int major_dns;             //DNS 
	unsigned int minor_dns;             //DNS 
	unsigned short  CServer_port;       //,TCP
	unsigned short  AV_port;            //UDP
	unsigned short  HTTP_port;          //WEB
	//unsigned char   Reserved[10];       //
	unsigned char   Reserved[2];       //
	unsigned long long SerialNumber;       //mac
}INETCONFIG;

class UUID_DATA
{
public:
	UUID_DATA( char * data, int len )
	{
		if( len > 0 )
		{
			pData = new char[len];
			memcpy(pData, data, len);
			nLength = len;
		}
		else
		{
			pData = NULL;
			nLength = 0;
		}
	}
	UUID_DATA( const UUID_DATA& rh)
	{
		if( rh.nLength > 0 )
		{
			nLength = rh.nLength;
			pData = new char[rh.nLength];
			memcpy(pData, rh.pData, nLength);
		}
		else
		{
			nLength = 0;
			pData = NULL;
		}
	}
	~UUID_DATA()
	{
		if( pData != NULL )
		{
			delete []pData;
		}
	}
	UUID_DATA& operator=( UUID_DATA& rh)
	{
		if( rh.nLength > 0 )
		{
			nLength = rh.nLength;
			pData = new char[rh.nLength];
			memcpy(pData, rh.pData, nLength);
		}
		else
		{
			nLength = 0;
			pData = NULL;
		}
		return (*this);
	}
	bool operator<(const UUID_DATA& rh) const
	{
		if( nLength == rh.nLength)
		{
			VFASSERT( pData!= NULL );
			VFASSERT( rh.pData != NULL );
			if( memcmp(pData, rh.pData, nLength) < 0)
			{
				return true;
			}
			else
			{
				return false;
			}
		}
		
		return nLength > rh.nLength;
	}
	
	char * GetPtr() const
	{
		return pData;
	}

	int GetLength() const
	{
		return nLength;
	}

	void dump() const
	{
		if(nLength > 0)
		{
			std::cout << "UUID_DATA:uuid: " << pData << std::endl;
		}
		else
		{
			std::cout << "UUID_DATA:uuid: (NULL)"  << std::endl;
		}
	}
private:
	char* pData;
	int   nLength;
};

typedef struct
{
	//	unsigned char Version[8]; // 8
	char HostName[16]; // 
	unsigned long HostIP; // IP 
	unsigned long Submask; // 
	unsigned long GateWayIP; //  IP
	unsigned long DNSIP; // DNS IP
	unsigned long DNSIP2;
	// 
	unsigned short  TCPPort; // TCP 
	unsigned short  UDPPort; // TCP 
	unsigned short  HttpPort; // TCP 	
	unsigned short _device_type; 
	char szIP[64];   //ip
	char szMacAdd[19];
	char _user_name[32];
	char _password[32];
	
}NET_INFO;


typedef struct
{
	char HostName[16]; // 
	char* HostIP; // IP 
	char* Submask; // 
	char* GateWayIP; //  IP
	char* Macaddress; //MAC

}NET_MULNETCARD;

typedef std::map<UUID_DATA, NET_INFO> MAP_NETINFO;

class CParseData  
{
public:
	enum PARSETYPE
	{
		PARSETYPE_NOTHING = 0X0,

		PARSETYPE_BROADCAST,
	};
public:
	CParseData();
	virtual ~CParseData();


	int ParseData( const unsigned char* pData , int nBufLen , char* pOutData ,PARSETYPE nType);

	char* m_pTempData;  //,uuid
	int   m_nTempDataLength;  //

	int m_nFlag; //
   	int m_count;
	int m_nFailedReason; //

	int m_nIPResult;//IP

	
};

#endif // !defined(AFX_PARSEDATA_H__E475C298_05A0_4ACD_9A3E_ABC47BD0EA93__INCLUDED_)
