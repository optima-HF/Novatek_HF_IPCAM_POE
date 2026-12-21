/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Analyse.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __VN_ANALYSE_API_H__
#define __VN_ANALYSE_API_H__

#include "Types.h"
#ifdef _SUVA
#include "APIs/va.h"
#endif

#ifdef __cplusplus
extern "C" {
#endif
/******************************************************************/
//---32
/******************************************************************/
typedef enum _IntelligentType
{
	INTELLIGENT_RED,//							
	INTELLIGENT_LINE ,	// 
	INTELLIGENT_DIRECT ,	// 
	INTELLIGENT_ZOOM_RECT ,// 
	INTELLIGENT_ZOOM_CIRCLE 	,// 
	INTELLIGENT_ZOOM_POLYGON ,	// 
	INTELLIGENT_ZOOM_POLY_PT ,// ()
	INTELLIGENT_VECTOR_CROSS_DIRECT ,// 
	INTELLIGENT_LINGER ,// 		
	INTELLIGENT_NR=32
}INTELLIGENTTYPE;

/******************************************************************/
/// 
/******************************************************************/
// 
typedef struct ANALYSE_DETECT_CAPS
{
	//INTELLIGENTTYPE
	unsigned int	intelligent;
	//
	unsigned char chnnum[INTELLIGENT_NR];
	/// 
	unsigned int	reserve;
}ANALYSE_DETECT_CAPS;

/******************************************************************/
/// 
/******************************************************************/
//
//---------------------------------------------------//
//
#define MAX_RED_RIGION_NUM  8		///< 
#define  MAX_RED_ALARM_LEVEL 8	///< 
#define MAX_POINT_NUM 	4			///< 
typedef struct _ANALYSE_REGION
{
	VD_POINT point[MAX_POINT_NUM];
}ANALYSE_REGION;
typedef struct _RED_PARA
{
	//	
	int 		enable;
	//   
	int 		channel;
	///
	int		iLevel;	
	/// 
	int		sensitiveness;
	///
	int		 num;
	/// 
	ANALYSE_REGION region[MAX_RED_RIGION_NUM];
	/// 
	int		reserve[4];
}RED_PARA;
//---------------------------------------------------//
//
typedef struct _LINE_PARA
{
	//	
	int 		enable;
	//   
	int 		channel;
	//
	VD_POINT point[2];
	//  
	int		reserve[4];
}LINE_PARA;
//---------------------------------------------------//
//
typedef struct _DIRECT_PARA
{
}DIRECT_PARA;
//---------------------------------------//
//
typedef struct _RECT_PARA
{
}RECT_PARA;
//----------------------------------------------//
//
typedef struct _CROSS_PARA
{
}CROSS_PARA;
//----------------------------------------------//
//
typedef struct _LINGER_PARA
{
}LINGER_PARA;
//-----------------------------------------------------------//
union ANALYSE_PARA
{
	RED_PARA red_param;
	LINE_PARA line_param;
	DIRECT_PARA direct_param;
	RECT_PARA rect_param;
	CROSS_PARA cross_param;
	LINGER_PARA linger_param;
};
typedef struct _ANALYSE_DETECT_PARAM
{
	union ANALYSE_PARA param;
}ANALYSE_DETECT_PARAM;

/******************************************************************/
/// 
/******************************************************************/
typedef struct _RED_RESULT
{
//
	unsigned int red_state;
	unsigned int warning_level;
}RED_RESULT;
//---------------------------------------------------//
//
typedef struct _LINE_RESULT
{
	unsigned int line_state;
}LINE_RESULT;
//---------------------------------------------------//
//
typedef struct _DIRECT_RESULT
{
	unsigned int direct_state;
}DIRECT_RESULT;
//---------------------------------------//
//
typedef struct _RECT_RESULT
{
	unsigned int rect_state;
}RECT_RESULT;
//----------------------------------------------//
//
typedef struct _CROSS_RESULT
{
	unsigned int cross_state;
}CROSS_RESULT;
//----------------------------------------------//
//
typedef struct _LINGER_RESULT
{
	unsigned int linger_state;
}LINGER_RESULT;
//-----------------------------------------------------------//
union ANALYSE_RESULT
{
	RED_RESULT red_result;
	LINE_RESULT line_result;
	DIRECT_RESULT direct_result;
	RECT_RESULT rect_result;
	CROSS_RESULT cross_result;
	LINGER_RESULT linger_result;
};
typedef struct _ANALYSE_DETECT_RESULT
{
	unsigned int 		intelligent_type;
	union ANALYSE_RESULT result;
}ANALYSE_DETECT_RESULT;


/******************************************************************/
/// 
/******************************************************************/

/// 
/// 
/// \param [out] pCaps ANALYSE_DETECT_CAPS
/// \retval 0  
/// \retval <0  
int AnalyseDetectGetCaps(ANALYSE_DETECT_CAPS * pCaps);

/// 
/// 
/// \param 
/// \retval <0 
/// \retval 0 
int AnalyseDetectCreate(void);


/// 
/// 
/// \param 
/// \retval <0 
/// \retval 0 
int AnalyseDetectDestory(void);

/// 
/// 
/// \param [in] channel 
/// \param [in] pResult ANALYSE_DETECT_RESULT
///	type
/// \retval 0  
/// \retval <0  
int AnalyseDetectGetResult(int channel, INTELLIGENTTYPE type,ANALYSE_DETECT_RESULT *pResult);


/// 
/// 
/// \param [in] channel 
/// \param [in] pParam ANALYSE_DETECT_PARAM
/// \retval 0  
/// \retval <0  
int AnalyseDetectSetParameter(int channel, INTELLIGENTTYPE type,ANALYSE_DETECT_PARAM *pParam);

#ifdef _SUVA
typedef struct 
{
    unsigned char enable[VA_CH_NO];
	VA_RECT_LINE m_param[VA_CH_NO][16];
}SUVA_PARA;

int SuvaDetectCreate(void);
int SuvaDetectDestory(void);
int SUVADetectSetParameter(int channel, SUVA_PARA *pParam);
int SUVADetectGetParameter(int channel, SUVA_PARA *pParam);

int SuvaDetectGetState(int channel,VA_OUTPUT_PARAM* pState);

#endif

#ifdef __cplusplus
}
#endif

#endif //__VN_ANALYSE_API_H__

