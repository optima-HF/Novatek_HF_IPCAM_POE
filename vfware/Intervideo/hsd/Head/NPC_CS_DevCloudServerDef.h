/*----------------------------------------------------------------------------
 * Copyright(c)  :  NPC CORPORTAION All Rights Reserved                       
 * FileName      :  NPC_CS_DevCloudServerDef.h
 * Version       :  1.1
 * Author        :  Johnny
 * DateTime      :  2019-07-15
 * Description   :  
 *----------------------------------------------------------------------------*/

#ifndef __NPC_CS_DEVCLOUDSERVERDEF_H
#define __NPC_CS_DEVCLOUDSERVERDEF_H

#include "NPC_TypeDef.h"


//////////////////////////////////////////////////////////////////////////

typedef enum {
	CSERROR_OK			= 0,		/* 0 =  */
	CSERROR_MALLOC,					/* 1 =  */
	CSERROR_INIT,					/* 2 =  */
	CSERROR_THREAD,					/* 3 =  */
	CSERROR_PARAM,					/* 4 =  */
	CSERROR_CHANNEL,				/* 5 =  */
	CSERROR_NO_IDLE,				/* 6 =  */
	CSERROR_NO_POP,					/* 7 =  */
	CSERROR_PF_TYPE,				/* 8 =  */
	CSERROR_TASK_ILLEGAL,			/* 9 =  */
	CSERROR_CREATE_HTTP,			/* 10 = http */
	CSERROR_HTTP_DATA,				/* 11 = Http */
	CSERROR_PARES_DATA,				/* 12 = JSON */
	CSERROR_ET_NO_SUPORT,			/* 13 =  */
	CSERROR_TASK_BUSY,				/* 14 = */
	CSERROR_DATA_IS_TOOLONG,		/* 15 = 1024 */
	CSERROR_FILE_TYPE_ERROR,		/* 16 =  */
	CSERROR_DEV_MAC,				/* 17 = MAC */
	CSERROR_PUSH_ALARM_MSG,			/* 18 =  */
	CSERROR_FIND_STATE,				/* 19 =  */
	CSERROR_LIVE_ADD,				/* 20 =  */
	CSERROR_ALARM_TIME_INR,			/* 21 =  */
	CSERROR_CONNECT,				/* 22 =  */
	CSERROR_SEND,					/* 23 =	 */
	CSERROR_RECV,					/* 24 =  */
}CSERROR;


//////////////////////////////////////////////////////////////////////////

typedef	enum{
	CSPF_ALLV			= 1,		/* 1 = LinkVisual */
	CSPF_ALFS,						/* 2 = oss */
	CSPF_AWS,						/* 3 = S3(V4) */
	CSPF_E2E						/* 4 = S3E2E */
}CSPF;

//////////////////////////////////////////////////////////////////////////

typedef enum{
	CSFT_MEDIA			= 1,		/* 1 =  */
	CSFT_IMG,						/* 2 =  */
	CSFT_DATA,						/* 3 =  */
	CSFT_LIVE,						/* 4 =  */
}CSFT;


typedef enum{
	CSFC_JPG			= 1,		/* 1 = JPG */
	CSFC_PNG,						/* 2 = PNG */
	CSFC_UMSP,						/* 3 = UMSP */
	CSFC_MP4,						/* 4 = mp4 */
	CSFC_AVI,						/* 5 = AVI */
	CSFC_HLS,						/* 6 = hls,TS */
	CSFC_RAW,						/* 7 =  */
	CSFC_MOV,
	CSFC_CSV,						/* 9 = csv*/
}CSFC;

//////////////////////////////////////////////////////////////////////////

typedef enum{
	CSET_DAFAULT		= 0,		/* 0 =  */
	CSET_GENERAL,					/* 1 = 24 */
	CSET_ALARM,						/* 2 =  */
	CSET_ALARM_IMG,					/* 3 =  */
}CSET;

//////////////////////////////////////////////////////////////////////////

typedef enum{
	CSPP_DEFAULT			= 0,	/* 0 =  */
	CSPP_HIGHT,						/* 1 =  */
	CSPP_ONLY,						/* 2 =  */
}CSPP;

//////////////////////////////////////////////////////////////////////////

typedef enum{
	CSFS_DEFAULT			= 0,	/* 0 = , */
	CSFS_DOING,						/* 1 =  */
	CSFS_FINISH,					/* 2 =  */
	CSFS_FAIL				= 0xFF,	/* 255 =  */
}CSFS;



#endif