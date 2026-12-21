/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: ZigBee.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __PAL_ZIGBEE_H__
#define __PAL_ZIGBEE_H__

#ifdef __cplusplus
extern "C" {
#endif


/// ZigBee
typedef struct ZigBee_ATTR
 {
	unsigned int	baudrate;		
	unsigned char	databits;
	unsigned char	parity;
	unsigned char	stopbits;	
	unsigned char	reserved;
}ZigBee_ATTR;


/// ZigBee
/// 
/// \param	
/// \retval <0 
/// \retval 0 
int ZigBeeCreate(void);


/// ZigBee
/// 
/// \param 
/// \retval <0 
/// \retval 0 
int ZigBeeDestory(void);

	
/// ZigBee
/// 
/// \param 
/// \retval 0  
/// \retval <0  
int ZigBeeOpen(void);


/// ZigBee
/// 
/// \param 
/// \retval 0  
/// \retval <0  
int ZigBeeClose(void);

/// ZigBee
/// 
/// \param [in] pAttr ZigBeeZigBee_ATTR
/// \retval 0  
/// \retval <0  
int ZigBeeSetAttribute(ZigBee_ATTR *pAttr);


/// ZigBee
/// 
/// \param [in] pData 
/// \param [in] len 
/// \retval >0  
/// \retval <=0 
int ZigBeeWrite(void* pData, unsigned int len);


/// ZigBee
/// 
/// \param [in] pData 
/// \param [in] len 
/// \return >0  
/// \retval <=0 
int ZigBeeRead(void* pData, unsigned int len);


#ifdef __cplusplus
}
#endif

#endif //__PAL_ZIGBEE_H__


