/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: ConfigComm.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __CONFIG_COMM__
#define __CONFIG_COMM__

#include "ConfigBase.h"

/*! */
enum confunc
{
	CONSOLE = 0,
	VN_KBD,
	COM_PIC,
	COM_TYPES
};

static ENUM_MAP em_comm_protocol[] = 
{
	{"Console", CONSOLE},
	{"DH_KBD",  VN_KBD},
	{"COM_PIC",	COM_PIC},
	{NULL,    }
};

static enum 
{
    NOPARITY = 0,
    ODDPARITY,
    EVENPARITY,
    MARKPARITY,
    SPACEPARITY,
    PARITYS
}ENUMPARITY;

enum
{
    CA_BOUDBASE = 0,
    CA_PARITY = 1,
    CA_DATABITS = 2,
    CA_STOPBITS = 3,
};

static ENUM_MAP em_comm_parity[] = 
{
    {"None", NOPARITY},
    {"Odd", ODDPARITY},
    {"Even", EVENPARITY},
    {"Mark", MARKPARITY},
    {"Space", SPACEPARITY},
    {NULL, }
};
typedef struct tag_COMMATTRI
{
	/*!<  5,6,7,8 */
	int	nDataBits;
	/*!<  comm_stopbits_t */
	int	iStopBits;
	/*!<  comm_parity_t*/
	int	iParity;
	/*!< */
	int	nBaudBase;			
} COMMATTRI;

//!
typedef struct tagCONFIG_COMM_X
{
	/*!< :
	“Console”  */
	int iProtocolName;
	/*!<  */
	int iPortNo;
	/*!<  */
	COMMATTRI iCommAttri;	
} CONFIG_COMM_X;


enum KBDFunc
{
    KBDFunc_PTZ_RAW_DATA_IN  = 0,/**//**/
    KBDFunc_DHKBD = 1  ,/**/
    KBDFunc_HK = 2 /**/
};


//!
typedef struct tagCONFIG_KB_X
{
	/*!< :*/    
	int iProtocol;

    /*!<  */
	COMMATTRI iCommAttri;
} CONFIG_KB_X;

#ifdef COM_TRANS_PIC
typedef struct
{
	unsigned char ipcID; // 1-255,2551
	unsigned char checkcrc; // CRC 0- 1-0
	unsigned short segmentSize; // 512
	unsigned char imgsize; //  E_Com_Size
	unsigned char compress; //  0-2 0
	char reserved[2]; //
}T_COM_PIC;
#endif

typedef TConfig<CONFIG_COMM_X, 1, 4> CConfigComm;

//#ifdef SUPPORT_KBD
typedef TConfig<CONFIG_KB_X, 1, 4> CConfigKbd;
//#endif

#ifdef COM_TRANS_PIC
typedef TConfig<T_COM_PIC, 1, 4> CConfigComPic;
#endif

void CommExchange(CConfigExchange& configExchange, CConfigTable& table, COMMATTRI& commattri);
template<> void exchangeTable<CONFIG_KB_X>(CConfigExchange& xchg, CConfigTable& table, CONFIG_KB_X& config, int index, int app);

#endif //__CONFIG_COMM__

