/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Comm.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __COMM_API_H__
#define __COMM_API_H__

#ifdef __cplusplus
extern "C" {
#endif

/// \defgroup CommAPI API Comm
/// 
/// \n :
/// \code
///    =========================================
///                   |                         
///              CommCreate                  
///       +-----------|	          
///       |     CommSetAttribute  	
///       |     CommAsConsole     	
///       |           |           	 
///       |      CommOpen    
///       | +---------|      
///       | |    CommRead    
///       | |    CommWrite   
///       | |    CommPurge   
///       | +---------|      	
///       |      CommClose   
///       +-----------|
///             CommDestory                  
///                   |                         
///    =========================================
/// \endcode
/// @{

#define COMM_PURGE_TXABORT			0x0001	///< 
#define COMM_PURGE_RXABORT			0x0002	///< 
#define COMM_PURGE_TXCLEAR			0x0004	///< 
#define COMM_PURGE_RXCLEAR			0x0008	///< 

/// 
typedef struct COMM_ATTR
 {
	unsigned int	baudrate;	///< 		
	unsigned char	databits;	///< 	
	unsigned char	parity;		///< comm_parity_t	
	unsigned char	stopbits;	///< comm_stopbits_t	
	unsigned char	reserved;	///< 	
} COMM_ATTR;


/// 
enum comm_stopbits_t 
{
	COMM_ONESTOPBIT,	///< 1 stop bit
	COMM_ONE5STOPBITS,	///< 1.5 stop bit
	COMM_TWOSTOPBITS	///< 2 stop bit
};

/// 
enum comm_parity_t 
{
	COMM_NOPARITY,	///< No parity
	COMM_ODDPARITY,	///< Odd parity
	COMM_EVENPARITY,///< Even parity
	COMM_MARK,		///< 
	COMM_SPACE		///< 
};

/// 
/// 
/// \param 
/// \retval <0 
/// \retval 0 
int CommCreate(void);

/// 
/// 
/// \param 
/// \retval <0 
/// \retval 0 
int CommDestory(void);

/// 
/// 
/// \retval >0  
/// \retval <=0  
int CommOpen(void);

/// 
/// 
/// \retval 0  
/// \retval <0  
int CommClose(void);

/// 
/// 
/// \param [in] pAttr COMM_ATTR
/// \retval 0  
/// \retval <0  
int CommSetAttribute(COMM_ATTR * pAttr);

/// 
/// 
/// \param [out] pData 
/// \param [in] nBytes 
/// \retval >0  
/// \retval <=0 
int CommRead(void* pData, unsigned int nBytes);


/// 
/// 
/// \param [in] pData 
/// \param [in] nBytes 
/// \retval >0  
/// \retval <=0 
int CommWrite(void* pData, unsigned int nBytes);


/// 
/// 
/// \param [in] dwFlags ,
/// \retval 0  
/// \retval <0  
int CommPurge(unsigned int dwFlags);

/// 
/// 
/// \param [in] flag 01
/// \retval 0  
/// \retval <0  
int CommAsConsole(int flag);


/// 
void CommGetConsol(int* console);

/// @} end of group

#ifdef __cplusplus
}
#endif

#endif
