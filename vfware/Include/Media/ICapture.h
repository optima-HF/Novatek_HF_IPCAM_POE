/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: ICapture.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

///////////////////////////////////////////
/// ICapture
/// Create 2008.11.20 YXY
///////////////////////////////////////////

#ifndef _ICAPTURE_H_
#define _ICAPTURE_H_

#include "System/Signals.h"
#include "System/Packet.h"
#include "System/Locales.h"
#include "APIs/Capture.h"
#include "System/Object.h"

enum ENUM_CHANNEL_TYPE
{
    ENUM_CHANNEL_TYPE_DATA = 0,         ///< 
    ENUM_CHANNEL_TYPE_ANALOG = 1        ///<             
};

enum ENUM_CHANNEL_STREAM_TYPE
{
    ENUM_STREAM_TYPE_8K = 0,         ///packet8K     
    ENUM_STREAM_TYPE_Stream,		//!
    ENUM_STREAM_TYPE_NR
};

class ICapture
{
public:
	//! 
	typedef TSignal3<int, uint, CPacket *>::SigProc SIG_DEV_CAP_BUFFER;
public:
	/// 
	/// \param[in] iChannel 
	/// \return 
	static ICapture* instance(int iChannel);

	/// 
	virtual ~ICapture();
	
	/// 
	static int GetChannels ();	
	
	//! 
	static void Synchronize();
	
	//! 
	virtual int SetVstd(uint dwStandard) = 0;

	//! 
	virtual int SetCover(VD_RECT *pRect, uint Color, int Enable, int index = 0) = 0;

	//! 
	virtual int SetTime(SYSTEM_TIME * pSysTime) = 0;

	//! 
	virtual int SetFormat( CAPTURE_FORMAT *pFormat, uint dwType = CHL_MAIN_T) = 0;	
	
	//! 
	virtual int getImageSize(capture_size_t* pSize, uint dwType = CHL_MAIN_T) = 0;
	
	//! 
	virtual const CAPTURE_FORMAT * GetFormat(uint dwType = CHL_MAIN_T)const = 0;

	//! I
	virtual int SetIFrame(uint dwStreamType = CHL_MAIN_T) = 0;

	//! 
	virtual int SetTitle(CAPTURE_TITLE_PARAM_V2 *pTitle, VD_PCRECT pRect,
							VD_PCSTR str = NULL, FONTSIZE fontsize = FONTSIZE_NORMAL) = 0;

	//! 
	virtual int Start(CObject * pObj, SIG_DEV_CAP_BUFFER pProc, 
							uint dwFlags,uint dwStreamType = CHL_MAIN_T) = 0;
	
	//! 
	virtual int Start(uint dwStreamType = CHL_MAIN_T) = 0;

	//! 
	virtual int Stop(CObject * pObj, SIG_DEV_CAP_BUFFER pProc,
							uint dwFlags, uint dwStreamType = CHL_MAIN_T) = 0;

	//! 
	virtual int Stop(uint dwStreamType = CHL_MAIN_T) = 0;
	
	//! 
	virtual int GetState(uint dwStreamType = CHL_MAIN_T) = 0;

	virtual uint GetBufferLength() = 0;
	
	//! I
	virtual void  SetIFrameNum(int number) = 0;
	
	//! 
	virtual int adjustPreBuffer() = 0;

	//! 
	virtual uint GetBitRate(int dwType = CHL_MAIN_T) = 0;
	
	//! 
	virtual void CalculateBitRate() = 0;
	
	//! 1
	virtual void CalculateExBitRate() = 0;
	
	//! 
	/// void ThreadProc();

	//! 
	virtual void OnData(CPacket *pPacket, int chn, uint dwType) = 0;

	//! 
	virtual void OnRecData(CPacket ** pPacket) = 0;

	//! 
	virtual int GetVolume(int *pVolume) = 0;

	//!capture
	virtual ENUM_CHANNEL_TYPE GetCaptureType() { return ENUM_CHANNEL_TYPE_ANALOG;}

	//!packet8kIPC,8k
	//8k,
	virtual ENUM_CHANNEL_STREAM_TYPE GetCaptureSreamType() { return ENUM_STREAM_TYPE_8K;}
};

typedef int LOGIC_CHN;
typedef int ANALOG_CHN;
typedef int DIGITAL_CHN;

typedef struct tagLOGIC_CHN_PAIR
{
	ANALOG_CHN m_analog_chn;   //!-1:
	DIGITAL_CHN m_digital_chn; //!-1:
}LOGIC_CHN_PAIR_T;

typedef std::map<LOGIC_CHN, LOGIC_CHN_PAIR_T> MAP_LOGIC_CHN;	///< 

/// 
class ICaptureManager
{
public:
	PATTERN_SINGLETON_DECLARE(ICaptureManager);
	ICaptureManager();

	std::string& GetLogicChnStr();

	int GetLogicChnNum(); 	//!
	int GetAnalogChnNum();	//!
	int GetDigitalChnNum();	//!

	//!
	ANALOG_CHN GetAnalogChnNo( LOGIC_CHN chn );
	//!
	DIGITAL_CHN GetDigitalChnNo( LOGIC_CHN chn );
	bool IsSupportAnalog( LOGIC_CHN chn );
	bool IsSupportDigital( LOGIC_CHN chn );

	void start();
	virtual ~ICaptureManager() {}

private:
	virtual void CreateProduct();
protected:
	int m_logic_chn_num;
	int m_analog_chn_num;
	int m_digital_chn_num;

	std::string m_logic_chn_str;

	//!
	MAP_LOGIC_CHN m_logic_chn_map;
};

#endif//_ICAPTURE_H_

