/*----------------------------------------------------------------------------
 * Copyright(c)  :  NPC CORPORTAION All Rights Reserved                       
 * FileName      :  NPC_SYS_FuncShare.h
 * Version       :  1.1
 * Author        :  CCH
 * DateTime      :  2012-01-05
 * Description   :  NPC
 *----------------------------------------------------------------------------*/

#ifndef __NPC_SYS_FUNCSHARE_H
#define __NPC_SYS_FUNCSHARE_H

#include "../Head/NPC_TypeDef.h"
#include"APIs/Types.h"



NPC_DWORD	NPC_F_SYS_GetTickCount();

//N
NPC_VOID	NPC_F_SYS_Sleep(
	IN		NPC_INT							in_iTimeLen				//
	);

//time_tYYYY-MM-DD HH24:MI:SS
NPC_VOID	NPC_F_SYS_Time_To_Str(
	IN		time_t							in_tTimeValue,			//
	OUT		PNPC_CHAR						out_pTimeStr			//
	);

//YYYY-MM-DD HH24:MI:SStime_t
time_t		NPC_F_SYS_Str_To_Time(
	IN		PNPC_CHAR						in_pTimeStr				//
	);

//time_t
time_t		NPC_F_SYS_TimeParam_To_Timet(
	IN		NPC_INT							in_iYear,				//
	IN		NPC_INT							in_iMonth,				//
	IN		NPC_INT							in_iDay,				//
	IN		NPC_INT							in_iHour,				//
	IN		NPC_INT							in_iMinute,				//
	IN		NPC_INT							in_iSecond				//
	);

//time_t
NPC_VOID	NPC_F_SYS_Timet_To_TimeParam(
	IN		time_t							in_tTimeValue,			//
	OUT		PNPC_INT						out_pYear,				//
	OUT		PNPC_INT						out_pMonth,				//
	OUT		PNPC_INT						out_pDay,				//
	OUT		PNPC_INT						out_pHour,				//
	OUT		PNPC_INT						out_pMinute,			//
	OUT		PNPC_INT						out_pSecond				//
	);

//time_tNPC_S_TD_DATE_TIME
NPC_VOID	NPC_F_SYS_Timet_To_TdTime(
	IN		time_t							in_tTimeValue,			//
	OUT		PNPC_S_TD_DATE_TIME				out_pTdTime				//TD
	);

//NPC_S_TD_DATE_TIME
NPC_VOID	NPC_F_SYS_StrTime_To_TdTime(
	IN		PNPC_CHAR						in_pTimeStr,			//YYYY-MM-DD HH24:MI:SS
	OUT		PNPC_S_TD_DATE_TIME				out_pTdTime				//TD
	);

//NPC_S_TD_DATE_TIMEtime_t
time_t		NPC_F_SYS_TdTime_To_Timet(
	IN		PNPC_S_TD_DATE_TIME				in_pTdTime				//TD
	);

//NPC_S_TD_DATE_TIME
NPC_VOID	NPC_F_SYS_TdTime_To_TimeStr(
	IN		PNPC_S_TD_DATE_TIME				in_pTdTime,				//TD
	OUT		PNPC_CHAR						out_pTimeStr			//
	);
NPC_VOID	NPC_F_SYS_TdTime_To_SYSTEM_TIME(PNPC_S_TD_DATE_TIME				in_pTdTime, SYSTEM_TIME* system_time);

NPC_VOID	NPC_F_SYS_SYSTEM_TIME_To_TdTime( SYSTEM_TIME* system_time,PNPC_S_TD_DATE_TIME				in_pTdTime);

//NPC_S_TD_TIME
NPC_VOID	NPC_F_SYS_Str_To_Time(
	IN		PNPC_CHAR						in_pTimeStr,				//HH:MM:SS
	OUT		PNPC_S_TD_TIME					out_pTimeObj				//
	);

//NPC_S_TD_TIME
NPC_VOID	NPC_F_SYS_Time_To_Str(
	IN		PNPC_S_TD_TIME					in_pTimeObj,				//
	OUT		PNPC_CHAR						out_pTimeStr				//HH:MM:SS
	);


NPC_DWORD	NPC_F_SYS_ComputeTdTimeLen(
	IN		PNPC_S_TD_DATE_TIME				in_pBeginTime,			//
	IN		PNPC_S_TD_DATE_TIME				in_pEndTime				//
	);


NPC_USHORT	NPC_F_SYS_CheckSum(
	IN		PNPC_BYTE						in_pDataBuf,			//
	IN		NPC_INT							in_iDataLen				//
	);

//IPIP
NPC_VOID	NPC_F_SYS_GetIpaddrStrByHost(
	IN		NPC_DWORD						in_dwIpaddr,			//IP
	OUT		PNPC_CHAR						out_pIpaddrStr			//IP
	);

//IPIP
NPC_DWORD	NPC_F_SYS_IpaddrStrToHostIpaddr(
	IN		PNPC_CHAR						in_pIpaddrStr			//IP
	);

//MACMAC
NPC_VOID	NPC_F_SYS_GetStringMacAddr(
	IN		PNPC_BYTE						in_pBitMac,				//MAC
	OUT		PNPC_CHAR						out_pStrMac				//MAC
	);

//MACMAC
NPC_VOID	NPC_F_SYS_GetBitMacAddr(
	IN		PNPC_CHAR						in_pStrMac,				//MAC
	OUT		PNPC_BYTE						out_pBitMac				//MAC
	);

//MAC
NPC_BOOL	NPC_F_SYS_CheckMacStrAddr(
	IN		PNPC_CHAR						in_pStrMac				//MACXX-XX-XX-XX-XX-XX
	);


NPC_BOOL	NPC_F_SYS_BitDataToHexStr(
	IN		PNPC_BYTE						in_pBitDataBuf,			//
	IN		NPC_INT							in_iBitDataLen,			//
	OUT		PNPC_CHAR*						out_ppHexStrBuf			//
	);


NPC_DWORD	NPC_F_SYS_HexStrToDWORD(
	IN		PNPC_CHAR						in_pHexStrBuf			//0x1234567812345678
	);


NPC_BOOL	NPC_F_SYS_ReplaceString(
	IN		PNPC_CHAR						in_pStrBuf,				//
	IN		NPC_INT							in_iBeginPos,			//
	IN		NPC_INT							in_iOldLen,				//
	IN		PNPC_CHAR						in_pNewValue			//
	);

//JSON
NPC_BOOL	NPC_F_SYS_ReplaceJsonValue(
	IN		PNPC_CHAR						in_pJsonDocBuf,			//JSON
	IN		PNPC_CHAR						in_pNodeName,			//
	IN		PNPC_CHAR						in_pNodeNewValue		//
	);


NPC_BOOL	NPC_F_SYS_ReplaceStringEx(
	IN		PNPC_CHAR						in_pStrBuf,				//
	IN		PNPC_CHAR						in_pOldStr,				//
	IN		PNPC_CHAR						in_pNewStr				//
	);


NPC_INT		NPC_F_SYS_StrCaseCmp(
	IN		PNPC_CHAR						in_pStr1,				//1
	IN		PNPC_CHAR						in_pStr2				//2
	);

//TAB
NPC_VOID	NPC_F_SYS_StrOp_JumpSpace(
	INOUT	PNPC_CHAR*						inout_ppStr				//
	);

//012
NPC_INT		NPC_F_SYS_StrOp_GetSectString(
	INOUT	PNPC_CHAR*						inout_ppSrcStr,			//
	IN		PNPC_CHAR						in_pFindStr,			//
	IN		NPC_INT							in_iGetStrBufSize,		//
	OUT		PNPC_CHAR						out_pGetStrBuf			//
	);

//TAB
NPC_VOID	NPC_F_SYS_RemoveLeftSpace(
	IN		PNPC_CHAR						in_pStr					//
	);

//TAB
NPC_VOID	NPC_F_SYS_RemoveRightSpace(
	IN		PNPC_CHAR						in_pStr					//
	);

//TAB
NPC_VOID	NPC_F_SYS_RemoveTwoWaySpace(
	IN		PNPC_CHAR						in_pStr					//
	);


//--------------------------------------------------------------------------------------------------
//BIT
NPC_BYTE	NPC_F_SYS_MG_get_one_bit(NPC_BYTE* &ppBytePos, NPC_INT &iBitPos, NPC_INT &iSyByteNum);

//BIT
NPC_UINT	NPC_F_SYS_MG_read_bits(NPC_BYTE* &ppBytePos, NPC_INT &iBitPos, NPC_INT &iSyByteNum, NPC_INT iReadBitNum);

//UE
NPC_UINT	NPC_F_SYS_MG_get_ue(NPC_BYTE* &ppBytePos, NPC_INT &iBitPos, NPC_INT &iSyByteNum);


//--------------------------------------------------------------------------------------------------

NPC_UINT	NPC_F_SYS_GetRandomNumber();


NPC_BOOL	NPC_F_SYS_BIT_Encode(
	IN		PNPC_BYTE						in_pBitDataBuf,			//
	IN		NPC_INT							in_iBitDataLen,			//
	IN		PNPC_CHAR						in_pMapTable,			//
	OUT		PNPC_CHAR						out_pCodecStrBuf		//in_iBitDataLen*2
	);


NPC_BOOL	NPC_F_SYS_BIT_Decode(
	IN		PNPC_CHAR						in_pCodecStr,			//
	IN		PNPC_CHAR						in_pMapTable,			//
	OUT		PNPC_BYTE						out_pBitDataBuf,		//
	OUT		PNPC_INT						out_pBitDataLen			//
	);


//--------------------------------------------------------------------------------

NPC_BOOL	NPC_F_SYS_QueryStr(
	IN		PNPC_BYTE						in_pFindDataBuf,		//
	IN		NPC_INT							in_iFindDataLen,		//
	IN		PNPC_CHAR						in_pFindStr,			//
	OUT		PNPC_BYTE*						out_ppFindPos,			//
	OUT		PNPC_INT						out_pSyDataLen			//
	);


NPC_BOOL	NPC_F_SYS_GetLineData(
	IN		PNPC_BYTE						in_pFindDataBuf,		//
	IN		NPC_INT							in_iFindDataLen,		//
	OUT		PNPC_INT						out_pLineDataLen,		//
	OUT		PNPC_BYTE*						out_ppNextFindPos,		//
	OUT		PNPC_INT						out_pSyDataLen			//
	);


#endif

