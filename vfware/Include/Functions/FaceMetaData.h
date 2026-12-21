/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: FaceMetaData.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __FACE_META_DATA_H__
#define __FACE_META_DATA_H__

#ifdef FACE_CAPTURE

#include "System/Packet.h"
#include "System/list.h"

///< AI,16
typedef struct tagJPEG_AI_EXT_INFO
{
	int id; //< PersonID, ID
	unsigned char update : 1; //< 
	char reserve1 : 7;
	char reserve2;
	unsigned short score; // 
	int angle; // 
	int reserve3;
}JPEG_AI_EXT_INFO, sJpegAiExtInfo;

///< 
typedef struct _FACE_META_DATA
{
	int 				iChannel;		///< 
	uint                iFaceImgType;   ///< 
	int                 iImgLength;     ///< 
	DHTIME              iImgTime;       ///< 
	double              itemperature;   ///< 
	sJpegAiExtInfo		sFaceExtInfo;	///< 
}FACE_META_DATA,*pFaceMetaData,sFaceMetaData;

///< 
typedef enum 
{
	FACE_IMG_TYPE_FACE	 = 0xff, //< 
	FACE_IMG_TYPE_HEAD_SHOULDER = 0xfd, //< 
	FACE_IMG_TYPE_PANORAME = 0xfe, //< 
	FACE_IMG_TYPE_UPPER_BODY = 0xfc,
	FACE_IMG_TYPE_FULL_BODY = 0xfb,
	FACE_IMG_TYPE_PALM = 0xfa,	 //< 
	FACE_IMG_TYPE_PERSON = 0xf9,
	FACE_IMG_TYPE_FIGURE = 0xf8, //< 
	FACE_IMG_TYPE_NR = 0xe1, //< ,!!!
}FACE_IMG_TYPE_E;


typedef struct list_head    list_head;

#define FACE_MAX_NUM        8           ///< 
#define FACE_MAX_LEN        1024*1024   ///< 1MB
#define FACE_HEAD_LEN       32          ///< 3216AI
#define FACE_PANORAME_HEAD_LEN  16      ///< ()16 
#define FACE_EXT_HEAD_LEN	16

#define TEMPDISPLAY_RES_X	256
#define TEMPDISPLAY_RES_Y	256

class CFaceBufManager : public CObject
{
public:

	typedef struct bufferBlock
	{
		CPacket*            pPacket;        ///< the addr of packet
		FACE_META_DATA      sFaceMetaData;  ///< 
		list_head           timeList;       ///< 
	}BUFFER_BLOCK;

	PATTERN_SINGLETON_DECLARE(CFaceBufManager);
	bool Start();

	bool Stop();

	///< 
	int pushBuffer(CPacket *pPacket, int iChannel = 0);

	///< 
	int pushBuffer(CPacket *pPacket, sFaceMetaData *pData);

	///< ID
	uint popBuffer(CPacket **pPacket, sFaceMetaData *pData, char* sessionId);

	///< 
	uint popBuffer(CPacket **pPacket, sFaceMetaData *pData);	

	///< AddRef ONVIF 
	uint peekLatest(CPacket **pPacket, sFaceMetaData *pData);
	
	///< 
	void clear(int iChannel);
	
	void dump();

	int isEmpty(char* sessionId, int iChannel = 0);

	///< OSD
	int showTemperatureOSD(bool show);

	///< 
	int faceResultProc();

	///< 
	FACE_IMG_TYPE_E getFaceImgType(CPacket *pPacket, bool Check = true);

	/** WS / ONVIF  Functions  Intervideo */
	typedef void (*FaceMetaWsNotifyFn)(CPacket *pPacket, const sFaceMetaData *pData);
	static void RegisterWsNotify(FaceMetaWsNotifyFn fn);
	static void RegisterOnvifNotify(FaceMetaWsNotifyFn fn);

	/** BSP  CHL_JPEG_T CapList JPEG  Web  */
	static int DirectJpegSink(int channel, int face_img_type,
		const unsigned char *jpeg, unsigned int jpeg_len, const void *ext, const void *crop);

private:
	CFaceBufManager();
	~CFaceBufManager();
	
	void delList(list_head *pFrom, list_head *pTo);

	//! 
	void OnCapture(int iChannel, uint dwStreamType, CPacket *pPacket);

	///< OSD
	int showIRImageOSD(bool show);

private:
	BUFFER_BLOCK*		m_pBuffer;     						///< 
	
	list_head	        m_faceImgList[N_SYS_CH];		    ///< 
	list_head	        m_emptyList;						///< 
			
	CPacket*            m_ptmpPacket;                       ///< ,
	uint 				m_write_len;                        ///< 
	
	sFaceMetaData       m_faceData;                         ///< 
	char                m_faceDetectStatus;                 ///< 0-1-
	char                m_showTempStatus;                   ///< OSD0-1-
	SYSTEM_TIME         m_lastFaceDetectTime;               ///< 
	SYSTEM_TIME         m_lastPlayTime;                     ///< 

	std::map<std::string, list_head*> m_sessionIdMap;       ///< Id,

	VD_HANDLE           m_faceProcThread;
	int					m_faceCaptureStatus;				///< 0-1-

	unsigned char *		m_bmpData;							///< 24
	unsigned char *		m_pStretchData;						///< 
	unsigned char *		m_bmp16Data;						///< 16

	CMutex				m_bufferMutex;
	static CFaceBufManager *_instance;
	static FaceMetaWsNotifyFn s_wsNotify;
	static FaceMetaWsNotifyFn s_onvifNotify;
};

#define g_FaceMetaData (*CFaceBufManager::instance())

#endif
#endif //__FACE_META_DATA_H__

