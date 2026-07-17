/*----------------------------------------------------------------------------
 * Copyright(c)  :  NPC CORPORTAION All Rights Reserved                       
 * FileName      :  NPC_TOOL_DevEncModule.h 
 * Version       :  1.1
 * Author        :  Johnny
 * DateTime      :  2021-09-28
 * Description   :  
 *----------------------------------------------------------------------------*/

#ifndef __NPC_TOOL_DEVENCMODULE_H
#define __NPC_TOOL_DEVENCMODULE_H

//--------------------------------------------------------------------------------

#ifdef _WIN32
	#ifdef _NPC_TOOL_EXPORTS
		#define NPC_TOOL_API __declspec(dllexport)
	#else
		#ifdef _NPC_TOOL_IMPORT
			#define NPC_TOOL_API __declspec(dllimport)
		#else
			#define NPC_TOOL_API
		#endif
	#endif
#else
	#define NPC_TOOL_API
#endif


enum	D_TOOL_ENC_TYPE{
	ENC_DEFAULT							= 0,	//
	ENC_PWD1,									//1
};

//---------------------------------------------------------------------
#ifdef __cplusplus
extern "C"
{
#endif

//0=
NPC_TOOL_API int	F_DEM_Enc(
	int									in_iEncType,				//[IN]D_TOOL_ENC_TYPE
	unsigned char *						in_pKey,					//[IN]key
	int									in_iKeyLen,					//[IN]keyin_pKeyNULL
	unsigned char *						in_pInData,					//[IN]
	int									in_iInLen,					//[IN]
	unsigned char *						out_pOutData,				//[OUT]
	int									in_iOutSize,				//[IN]
	int *								out_pOutLen					//[OUT]
	);

//////////////////////////////////////////////////////////////////////
//token 0=
NPC_TOOL_API int	F_Token_Enc(
	unsigned char *						in_pWifiName,				//[IN]Wifi
	int									in_iWIfiNameLen,			//[IN]Wifi
	unsigned char *						in_pWifiPwd,				//[IN]Wifi
	int									in_iWifiPwdLen,				//[IN]Wifi
	unsigned char *						in_pRandom,					//[IN]
	int									in_iRandomLen,				//[IN]
	unsigned char *						out_pToken,					//[OUT]APP Token
	int									in_iTokenSize,				//[IN]APP Token
	int	*								out_pTokenLen				//[OUT]APP Token
	);

#ifdef __cplusplus
}
#endif

#endif
