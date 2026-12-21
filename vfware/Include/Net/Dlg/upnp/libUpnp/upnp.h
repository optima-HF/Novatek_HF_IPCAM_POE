/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: upnp.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

/********************************************************************
	created:	2007/12/29
	created:	29:12:2007   8:59
	filename: 	e:\My Documents\Visual Studio Projects\HelloWorld\upnp\upnp.h
	file path:	e:\My Documents\Visual Studio Projects\HelloWorld\upnp
	file base:	upnp
	file ext:	h
	author:		
	
	purpose:	upnp

	bug: 1. Cupnp---StartService()/StopService() 
		 2.   : CDescriptionReponse, CM_SearchReponse
		 3 (200 ok)  
		 4. <URLBase></URLBase> ,
*********************************************************************/

#ifndef  _UPNP_H
#define _UPNP_H

#ifndef WIN32
#include "ez_libs/ez_socket/ez_socket.h"
#else
#include "ez_libs/ez_socket/ez_socket.h"
#endif//WIN32
#include <vector>
#include <string>


/**
*@description: dbg_.... 
*/
#if defined(DEBUG_NET) || defined(DEBUG_UPNP)
#define dbg_upnp_trace	printf
#else
#define dbg_upnp_trace
#endif

#define dbg_unp_assert(x)		\
	if( !(x) )					\
{							\
	tracepoint();			\
	exit(-1);				\
}

#define dbg_unp_return_assert(x)		\
	if( !(x) )					\
{							\
	tracepoint();			\
	return (-1);				\
}


/************************************************************************/
/* http                                         */
/************************************************************************/
class CHttpHeadType
{
public:
	CHttpHeadType()
	{
		m_version = "HTTP/1.1";
	}
	virtual ~CHttpHeadType(){};

	virtual std::string ToString() = 0;
protected:
	std::string m_version;	//http 
	std::string m_head_type;
private:
};

class CHttpRequestHead : public CHttpHeadType
{
public:
	CHttpRequestHead(const char * action_tmp, const char * action_body_tmp );
	virtual ~CHttpRequestHead();

	virtual std::string ToString();
protected:
private:
	std::string action;
	std::string action_body;
};

class CHttpReponseHead : public CHttpHeadType
{
public:
	CHttpReponseHead( int ret_code_tmp, const char * ret_str_tmp );
	virtual ~CHttpReponseHead();

	virtual std::string ToString();
protected:
private:
	int ret_code;			//--
	std::string ret_str;	//
};

/************************************************************************/
/*  http                                                    */
/************************************************************************/

class CHttpOption
{
public:
	CHttpOption(const char * name, const char * value )
	{
		m_name = name;
		m_value = value;
	}
	~CHttpOption(){}

	std::string& GetName(){return m_name;}
	std::string& GetValue(){return m_value;}
protected:
private:
	std::string m_name;
	std::string m_value;
};

class CHttpObject
{
public:
	CHttpObject( CHttpHeadType * tmp_Header );
	virtual ~CHttpObject();

	//virtual std::string GetHttpOprationHead()=0;	//

	int SetOption( const char * option, const char * value );
	int DelOption( const char * option);
	int GetOption( const char * option, char * value);

	int SetHttpVersion( const char * version );

	std::string GetHttpHeader();
	std::string GetHttpBody();

	virtual std::string& ToString();
protected:
private:

typedef std::vector<CHttpOption*> CHttpOption_Vector;
	CHttpOption_Vector m_option;	//http
	std::string m_body;				//http
	int m_type;		//http   0-- 1
	CHttpHeadType * m_head_type;

	std::string m_http_message;	//std::string
};

/************************************************************************/
/* upnp                                                   */
/************************************************************************/
class CDisCoverNotify : public CHttpObject
{
public:
	CDisCoverNotify();
	virtual ~CDisCoverNotify(){};

	int SetMaxAge( const int max_age_in );
	int GetMaxAge( int &max_age_out );
	//int SetServerInfo( char * server_info );
	//virtual int SetUUID( const char * uuid );
	//virtual int SetDevice( const char * device_type, const char * device_version );
	//virtual int SetService( const char * service_type, const char * service_version );
protected:
private:
	//std::string m_uuid;
};

/************************************************************************/
/* discovery -- 
 239.255.255.250:1900*/
/************************************************************************/
class CDisCoverNotifyRootDevice : public CDisCoverNotify
{
public:
	CDisCoverNotifyRootDevice( const char * location, const char * uuid );
	virtual ~CDisCoverNotifyRootDevice(){};
protected:
private:
};

class CDisCoverNotifyDevice : public CDisCoverNotify
{
public:
	CDisCoverNotifyDevice( const char * location, const char * uuid );
	virtual ~CDisCoverNotifyDevice(){};
protected:
private:
};

class CDisCoverNotifySchemasDevice : public CDisCoverNotify
{
public:
	CDisCoverNotifySchemasDevice( const char * location, const char * uuid, const char * device_type);
	virtual ~CDisCoverNotifySchemasDevice( ){};
protected:
private:
	std::string		m_device_type;
	int				m_device_verson;
};

class CDisCoverNotifySchemasService : public CDisCoverNotify
{
public:
	CDisCoverNotifySchemasService( const char * location, const char * uuid );
	virtual ~CDisCoverNotifySchemasService(){};
protected:
private:
	std::string		m_service_type;
	int				m_service_version;
};

/************************************************************************/
/*        upnp                                                  */
/************************************************************************/
class CDescriptionReponse : public CHttpObject
{
public:
	CDescriptionReponse();
	virtual ~CDescriptionReponse();

	int SetContentLen( const int length_in );
	int SetGmtDate( const char * GmtDate_in );
	int SetLastModifyDate( const char * GmtDate_in ); 
protected:
private:
};

/************************************************************************/
/* upnp                                                         */
/************************************************************************/
class CM_SearchReponse : public CHttpObject
{
public:
	CM_SearchReponse( const char * location, const char * uuid );
	virtual ~CM_SearchReponse();

	int SetMaxAge( const int max_age_in );
protected:
private:
};

/************************************************************************/
/*                                                                */
/************************************************************************/
class CMultiOperation
{
public:
	CMultiOperation( const char * multi_addr, const int multi_port );
	~CMultiOperation();

	//!
	//!@return 
	//!@retval 0 
	//!@retval -1 
	int Create();
	
	//
	int Send( const char * buf, const int len );

	//
	int Send( const char * buf_in, const int len_in, const struct sockaddr_in * to_in );
	//************************************
	// Method:    Recv
	// FullName:  CMultiOperation::Recv
	// Access:    public 
	// Returns:   int--buf_out
	// Qualifier: 
	// Parameter: char * buf_out
	// Parameter: const int len_in
	// Parameter: const time_out --
	//************************************
	int Recv( char * buf_out, const int len_in, const int time_out, struct sockaddr_in * from);
protected:
private:
	ez_socket_t m_sock;
	struct sockaddr_in stBindAddr;
	char m_addr[16];
	int m_port;
};

/************************************************************************/
/* xml                                              */
/************************************************************************/
class CSimpleXml
{
public:
	CSimpleXml( );
	~CSimpleXml();

	int AttachData( const char * pData , const int len );
	int SetOption(const char * option, const char * value );
	int GetOption( const char * option, char * value );
	const char * GetString();
protected:
private:
	char m_data[2048];
	char m_data_bak[2048];
};

/************************************************************************/
/*                                                          */
/************************************************************************/
#define UPNP_MODEL_NAME	"modelName"
#define UPNP_MODEL_NUMBER	"modelNumber"
class CUpnpDescrip
{
public:
	CUpnpDescrip();
	~CUpnpDescrip();
	int StartService(const int port_in );
	int StopService();
	int SetFriendName( const char * friend_name_in );
	int SetUuid( const char * uuid_in );
	int SetDeviceType( const char * device_type_in );
	int	SetModelName( const char * model_name_in );	//
	int SetModelNumber( const char * model_number_in );	//
	int SetPresentationURL( const char * ip_in, const int port_in);
	
	//typedef void ( *GET_GMT_TIME )( char * gmt_time_out );
	//int AttachGmtFunc( GET_GMT_TIME pTimeFun );
protected:
private:
	//GET_GMT_TIME pGetGmtTime;

	std::string		m_device_type;
	int				m_device_verson;

	std::string m_friend_name;
	std::string m_PresentationURL;
	std::string m_uuid;

	ez_socket_t m_sock;
	//char	m_device_info[4096];
	CSimpleXml  m_xml;

	CDescriptionReponse m_descri_reponse;//http

	int m_run_flag;
};
//************************************************************************/
//* upnp      
//************************************************************************/
class CUpnp
{
#define HTTPMU_HOST_ADDRESS "239.255.255.250"
#define HTTPMU_HOST_PORT 1900

#define DEFAULT_UUID	"sdfsdfs--dfs-df-s-df-sf-ssdf-fds-dfs-sdf-s"
#define DEFAULT_DEVICE_TYPE		""
public:
	CUpnp(const char * location_ip_in, const int location_port_in );	//ip
	~CUpnp();
	
	//!upnp
	//!return 
	//!retval 0  
	//!
	//!
	//!retval -1 
	int StartService();	//upnp
	int StopService();
	int StopSearchService();
	int StopDescriptionService();
	int DisCoverNotify();//
	//int DisCoverSearch();

	int StartDescripService();

	int SetUuid( char * uuid );
	int SetLocation( char * location );
	int SetLocation( const char * location_ip_in, const int location_port_in );
	int SetDeviceType( char * device_type );

	int SetFriendName( const char * friend_name_in );

	//************************************
	// Method:    SetPresentationURL
	// FullName:  CUpnp::SetPresentationURL
	// Access:    public 
	// Returns:   int
	// Qualifier:UPnPPresentation URL
	//Presentation URL 
	// Parameter: const char * ip_in
	// Parameter: const int port_in
	//************************************
	int SetPresentationURL( const char * ip_in, const int port_in);

	int SetMaxAge( const int max_age_in );
	int GetMaxAge( int & max_age_out );
protected:
private:
	CMultiOperation * m_multi_p;

	CDisCoverNotifyRootDevice		* m_message_root_device_p;
	CDisCoverNotifyDevice			*	m_message_device_p;
	CDisCoverNotifySchemasDevice	*	m_message_schemas_device;
	CDisCoverNotifySchemasService	*	m_message_schemas_service;

	CM_SearchReponse				*	m_pSearchReponse;

	CUpnpDescrip m_upnp_descri;
	int m_descri_port;
	std::string m_descri_ip;

	std::string m_uuid;
	std::string m_location;

	std::string		m_device_type;
	int				m_device_verson;

	std::string		m_service_type;
	int				m_service_version;

	int m_max_age;//
	int m_run_state; //, 0-- 1

	int DetectSearch( const int time_in );
};

void upnp_test();

#endif


