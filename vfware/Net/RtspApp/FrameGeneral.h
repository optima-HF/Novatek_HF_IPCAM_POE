/*!********************************************************************************************************
**                  Rtsp Module for General Network
***********************************************************************************************************
**
**		(c)Copyright 2010,Visiondigi Technology Stock Co.Ltd.
**						  All Rights Reserved
**
**File Name:              FrameGeneral.h
**Version:	              Version 0.01
**Author:	              
**Created:                2010-5-13   8:33
**Modified:               
**Modify Reason: 
**Description:           ,,packet32K,
**                       ,,packet,,packet
**                       .
**********************************************************************************************************/

#ifndef FRAME_GENERAL_H_
#define FRAME_GENERAL_H_

#include <stdio.h>
#include <System/Packet.h>
#include <System/MediaStream.h>
#include "BaseFunc/VDDebug.h"

#define FRAME_TYPE_NUM 8
#define KEY_WORD_LEN   4
const unsigned int Frame_Key_Word[FRAME_TYPE_NUM] = {0xFC010000, 0xFD010000, 0xFE010000,0xF0010000,0xAD010000,0xAC010000,0xA0010000,0xAA010000};
const int frameLenOff[FRAME_TYPE_NUM] = {4, 12, 4, 6,4, 16, 4, 6};
const int frameHeaderLen[FRAME_TYPE_NUM] = {8, 16, 8, 8,8, 20, 8, 8};


class CFrameGeneral
{
public:
	enum IRET_CODE
	{
		IRET_ERROR = -1,
		IRET_SUCCESS = 0,
		IRET_NORMAL = 2,
	};

    #define FRAME_PACKET_LEN                  1024*1024
	#define FRAME_HEADER_LEN                  16

	
public:
	CFrameGeneral()
	{
	    m_State = 1;
		m_parsePtk   = g_PacketManager.GetPacket(FRAME_PACKET_LEN);
		if(!m_parsePtk)
		{
		    m_State = -1;
		    VD_TRACE("CFrameGeneral,GetPacket error\n");
		}
		Init();
	}
	~CFrameGeneral()
	{
	    m_parsePtk->Release();
		m_parsePtk = NULL;
	}
	void Init()
	{
		m_PtkLeftLen = 0;
		if(m_parsePtk)
		{
		    memset(m_parsePtk->GetBuffer(), 0, m_parsePtk->GetSize());
		}
	}
	
	int AddPacket(CPacket *sPtk);//
	int Parse(CPacket *& dPtk, int beginPos, int &dstPos);//,
	int GetState()
	{
	     return m_State;
	}
private:
	enum PackTypeFlag FindFrameHeader(char *buf,int len,int &pos);//
	/*,str,little endian*/
	int FrameAtoi(char *ptr, int frameType)
	{
	    unsigned char* str = (unsigned char* )ptr;
	    if(!str/* || strlen(str) < 4*/)
	    {
	        return IRET_SUCCESS;
		}
	    int frameLen = 0;

		frameLen = (int)str[0];
	    frameLen |= (int)str[1]<<8;
		if(PACK_TYPE_FRAME_AUDIO != frameType )
		{
	        frameLen |= (int)str[2]<<16;
	        frameLen |= (int)str[3]<<24;
		}

		return frameLen;
	}
		
private:
	CPacket *m_parsePtk;//
	int m_PtkLeftLen;//
	int m_State;
};
#endif
