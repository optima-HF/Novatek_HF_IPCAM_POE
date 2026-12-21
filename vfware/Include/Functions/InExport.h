/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: InExport.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

//////////////////////////////////////////////////////////////////////////
/// GUI
/// 
//////////////////////////////////////////////////////////////////////////

#ifndef _IN_EXPORT_H_
#define _IN_EXPORT_H_

#include "System/Object.h"
#include "System/Packet.h"
#include "MultiTask/Mutex.h"
#include "MultiTask/Guard.h"
#include "config-x.h"

enum configfile_type
{//
	CONFIG_PPPOE_ENABLE = 0,		///< pppoe-enable
	CONFIG_DHCP_CONFIG  = 1,		///< dhcp.cfgmodified by wyf on 091125
	CONFIG_ACCOUNT1 = 2,			///< account1
	CONFIG_ACCOUNT2 = 3,			///< account2
	CONFIG_CONFIG1  = 4,			///< config1
	CONFIG_CONFIG2  = 5,			///< config2
	CONFIG_DIGICHCONFIG1  = 6,	    ///< config1
	CONFIG_DIGICHCONFIG2  = 7,		///< config1
	CONFIG_NETWORK=8,				///network
	CONFIG_RESOLV_CONF=9,		       ///resolv.conf
	CONFIG_MAX
};

//
typedef struct tag_confFileHeader
{
	int type;
	int len;
}CONFFILEHEADER;

class CInExport
{
public:
	///< 
	enum InExportFileType
	{
	    InExportFileAll 		= 0,			//
		InExportFileLocal 		= 1,			//
		InExportFileNetwork 	= 2,			//
		InExportFileUser		= 3,			//
	};

	///< 
	enum
	{
		enum_configbuf_len		= 64*1024,	///< 
		enum_crchead_len		= 4,		///< CRC
		enum_filehead_len		= 8,		///< CRC
		enum_vision_len			= 20,		///< 
		enum_languagevideo_len	= 8,		///< 
		enum_file_path_len		= 200,		///< 
	};
	
public:
	/// 
	PATTERN_SINGLETON_DECLARE(CInExport);

	/// 
	CInExport();

	/// 
	~CInExport();

	/// 
	/// \param[in] type
	/// \param[out] pPacket
	/// \return -1-2
	int ExportConfig(int type, CPacket* pPacket);

	/// 
	/// \param[in] type
	/// \param[in] pPacket
	/// \return 0 -1
	int InportConfig(int type, CPacket* pPacket, int iRecvDataLen);
	
private:
	CMutex		m_Mutex;		///< 

};
#endif //_IN_EXPORT_H_

