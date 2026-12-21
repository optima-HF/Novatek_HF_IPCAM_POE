/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: System.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __SYSTEM_H__
#define __SYSTEM_H__

///
typedef enum CONFIG_RESUME_E
{
	CONFIG_RESUME_YES,
	CONFIG_RESUME_NO,
	CONFIG_RESUME_INVALID
}CONFIG_RESUME_OPR;


/// 
/// 
/// \param [in] pData 
/// \param [in] dwLength 
/// \param [out] pProgress 
///        
/// \retval 0  
/// \retval <0  
/// \note 
int SystemUpgrade(unsigned char* pData, unsigned int dwLength, unsigned int *pProgress);

/// 
/// 
/// \retval 0  
/// \retval <0  
int SystemLogInit(void);


///  
/// 
/// \retval 0  
/// \retval <0  
int SystemLogWrite(char * format, ...);


/// 
int SystemGetSerialNumber(char *pData, int len);

/// ID
int SystemGetHWID(char *pData, int bufsize);

/// 
int SystemGetManufacturer(char *pData, int bufsize);

//
int SystemGetSystemVersion(char *pData, int bufsize);

//
int SystemGetFirmwareVersion(char *pData, int bufsize);

    
/// 
/* NVR */
unsigned int SystemGetHWVersion(void);


/// 8
///"IPCF4x5""IPCA6""IPCA8""IPCA7""IPVM""IPSD"
//int SystemGetDeviceType(char* type);


/// , : r9508:2.15:12:13:14:16, 128
int SystemGetVersion(char *pData, int bufsize);

/// UBOOTconfig_resume 
CONFIG_RESUME_OPR SystemGetConfigResume(void);

//  FACINFONANDDEVPATH  daemon 
int NandRead(void *buf, int buflen);

//  FACINFONANDDEVPATH  daemon 
int NandWrite(void *buf, int buflen);

// 
enum ui_language_t {
	UI_LANGUAGE_ENGLISH = 0,                //  
	UI_LANGUAGE_CHINESE_SIMPLE =1,          //  
	UI_LANGUAGE_CHINESE_TRADITIONAL = 2 , //   
	UI_LANGUAGE_ITALIAN  = 3 ,             //    
	UI_LANGUAGE_SPANISH  = 4 ,             //    
	UI_LANGUAGE_JAPANESE  = 5 ,             //   
	UI_LANGUAGE_RUSSIAN  = 6 ,             //  
	UI_LANGUAGE_FRENCH = 7 ,             // 
	UI_LANGUAGE_GERMAN = 8 ,             // 
	UI_LANGUAGE_PORTUGUESE = 9 ,         // 
	UI_LANGUAGE_TURKISH  = 10,             //   
	UI_LANGUAGE_POLISH = 11,             // 
	UI_LANGUAGE_ROMANIAN  = 12,             //    
	UI_LANGUAGE_HUNGARIAN  = 13,            // 
	UI_LANGUAGE_FINNISH  = 14,             // 
	UI_LANGUAGE_ESTONIAN  = 15,             //  
	UI_LANGUAGE_KOREAN = 16,             // 
	UI_LANGUAGE_FARSI  = 17,                // 
	UI_LANGUAGE_DANISH = 18,             // 
	UI_LANGUAGE_BULGARIAN  = 19,            // 
	UI_LANGUAGE_ARABIC = 20,             // 
	UI_LANGUAGE_HEBREW  = 21,                //
	UI_LANGUAGE_SLOVAK = 22,             // 
	UI_LANGUAGE_INVALID = 255
};
enum ui_language_t SystemGetUILanguage(void);
int SystemSetUILanguage(enum ui_language_t lang);
		     



#endif
