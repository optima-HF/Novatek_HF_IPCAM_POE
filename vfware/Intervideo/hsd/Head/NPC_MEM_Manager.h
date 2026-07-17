/*----------------------------------------------------------------------------
 * Copyright(c)  :  NPC CORPORTAION All Rights Reserved                       
 * FileName      :  NPC_MEM_Manager.h
 * Version       :  1.1
 * Author        :  CCH
 * DateTime      :  2011-07-20
 * Description   :  NPC
 *----------------------------------------------------------------------------*/

#ifndef __NPC_MEM_MANAGER_H
#define __NPC_MEM_MANAGER_H

#include "../Head/NPC_TypeDef.h"


//--------------------------------------------------------------------------------

NPC_BOOL	NPC_F_MEM_MG_AddDataToBuf(
	IN		PNPC_BYTE*						in_ppDataBuf,				//
	IN		PNPC_INT						in_pDataBufSize,			//
	IN		PNPC_INT						in_pSjDataLen,				//
	IN		PNPC_BYTE						in_pAddDataPos,				//
	IN		NPC_INT							in_iAddDataLen				//
	);


NPC_BOOL	NPC_F_MEM_MG_SetDataToBuf(
	IN		PNPC_BYTE*						in_ppDataBuf,				//
	IN		PNPC_INT						in_pDataBufSize,			//
	IN		PNPC_INT						in_pSjDataLen,				//
	IN		PNPC_BYTE						in_pSetDataPos,				//
	IN		NPC_INT							in_iSetDataLen				//
	);


NPC_BOOL	NPC_F_MEM_MG_AllocDataBuf(
	IN		PNPC_BYTE*						in_ppDataBuf,				//
	IN		PNPC_INT						in_pDataBufSize,			//
	IN		NPC_INT							in_iAllocDataLen			//
	);


NPC_BOOL	NPC_F_MEM_MG_ExpandDataBuf(
	IN		PNPC_BYTE*						in_ppDataBuf,				//
	IN		PNPC_INT						in_pDataBufSize,			//
	IN		NPC_INT							in_iOldDataLen,				//
	IN		NPC_INT							in_iLastBufSize				//
	);


NPC_BOOL	NPC_F_MEM_MG_BufInsideCopy(
	IN		PNPC_BYTE						in_pDataBuf,				//
	IN		PNPC_INT						in_pOldDataLen,				//
	IN		NPC_INT							in_iCutLen					//
	);


#endif

