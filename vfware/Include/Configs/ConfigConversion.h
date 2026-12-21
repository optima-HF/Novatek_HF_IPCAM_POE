/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: ConfigConversion.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __CONFIG_CONVERSION_H__
#define __CONFIG_CONVERSION_H__

#include "System/DVRDEF.H"
#include "System/Object.h"
#include "System/File.h"
#include "ConfigVideoColor.h"
#include "ConfigEncode.h"
#include "ConfigVideoWidget.h"
#include "ConfigChannelTitle.h"
#include "ConfigAutoMaintain.h"
#include "ConfigPlay.h"
#include "Net/Dlg/DlgDDNSCli.h"
#include "Net/NetConfig.h"

//! 
typedef struct __config_general 
{
	uchar	Version[8];		/*!<  */
	ushort	LocalNo;		/*!<  0-998 */
	uchar	VideoFmt;		/*!<  video_standard_t(DVRAPI.H)  */
	uchar	Language;		/*!<  language(DVRAPI.H) */

	uchar	OverWrite;		/*!< 1,0 */
	uchar	RecLen;			/*!<  1-120 */
	uchar	StandbyTime;	/*!< GUI 0-60 */
	uchar	DateFmt;		/*!<  date_fmt(DVRAPI.H) */
	uchar	DateSprtr;		/*!<  date_spec(DVRAPI.H)*/
	uchar	TimeFmt;		/*!<  time_fmt(DVRAPI.H)*/
	uchar	DST;			/*!<  1- 0-, */

	uchar	ReservedB[3];

} 
#ifdef LINUX
__attribute__((packed))
#endif
CONFIG_GENERAL_OLD;

//! 
typedef struct 
{
	TSECT 	Sector;				/*!< */
	uchar	Brightness;			/*!< 	0-100		*/
	uchar	Contrast;			/*!< 	0-100		*/
	uchar	Saturation;			/*!< 	0-100		*/
	uchar	Hue;				/*!< 	0-100		*/
	uchar	Gain;				/*!< 	0-100		*/
	uchar	n3DNR;				/*!< 3D	0-1		*/
	uchar   nNrTfStrength;		//
	uchar	nNrSfStrength;		//
	uchar	Reserve[3];
}COLOR_PARAM;

//! 
typedef struct  
{
	uchar ColorVersion[8];	
	COLOR_PARAM Color[N_COLOR_SECTION];
}CONFIG_COLOR_OLD;



//! 
typedef struct 
{
	uchar	Com_Version[8];		/*!<  */
	uchar	Function;			/*!<  confunc(DevComm.h) */
	uchar	DataBits;			/*!<  5,6,7,8 */
	uchar	StopBits;			/*!<  comm_stopbits_t(DVRAPI.H) */
	uchar	Parity;				/*!<  comm_parity_t(DVRAPI.H) */
	uint	BaudBase;			/*!<  {300,600,1200,2400,4800,9600,19200,38400,57600,115200}*/
} CONFIG_COMM;

typedef struct {
	VER_CONFIG sVerConfig;		/*!  */
	uchar    Title[NAME_LEN];	/*!  */
} CONFIG_TITLE_OLD;

typedef struct __config_ts_calibrate
{
	uchar	Version[8];		/*!<  */
	VD_POINT	Display[3];		/*!< , (0,0,RESOLUTION_MAX_X,RESOLUTION_MAX_Y) */
	VD_POINT	Screen[3];		/*!<  */
}CONFIG_TS_CALIBRATE_OLD;

typedef struct _CONFIG_AUTO
{   
    VER_CONFIG verConfig;		/*!  */
	int		AutoRebootDay;		/*! 0-, 1-, 2-, 3-,..... */
	int		AutoRebootTime;		/*! 0-0:00 1-1:00,........23-:23:00 */
	int		AutoDeleteFilesTime;	/*! 0-, 1-24H, 2-48H, 3-72H, 4-96H, 5-ONE WEEK, 6-ONE MONTH */
}CONFIG_AUTO_OLD;

typedef struct _CONFIG_AUTO_CLIENT
{
    uchar      Reserved[8];
	uchar		AutoRebootDay;		/*! 0-, 1-, 2-, 3-,..... */
	uchar		AutoRebootTime;		/*! 0-0:00 1-1:00,........23-:23:00 */
	uchar		AutoDeleteFilesTime;	/*! 0-, 1-24H, 2-48H, 3-72H, 4-96H, 5-ONE WEEK, 6-ONE MONTH */
	uchar 	    reserved[13];	        /*!*/
}CONFIG_AUTO_OLD_CLIENT;

enum rec_type
{
	REC_TYP_TIM = 0,		/**/
	REC_TYP_MTD,					
	REC_TYP_ALM,
	REC_TYP_NUM,
};

enum enc_cover_type
{
	ENC_COVER_NONE = 0,
	ENC_COVER_PREVIEW = 0x1,
	ENC_COVER_MONITOR = 0x2,
	ENC_COVER_NUM = 0x3
};

//! 
typedef struct  
{
	uchar	ImageSize;			/*!<  capture_size_t(DVRAPI.H) */
	uchar	BitRateControl;		/*!<  capture_brc_t(DVRAPI.H) */
	uchar	ImgQlty;			/*!<  1-6		*/
	uchar	Frames;				/*!< N1-6,P1-5 */	
	uchar	AVEnable;			/*!<  12ONOFF	*/
	uchar	IFrameInterval;		/*!<I */	
	ushort	usBitRate;			/*!<,0 - 4096K */	
}ENCODE_OPTION;

//! 
typedef struct  
{
	uint	TitlefgRGBA;			/*!< RGB */
	uint	TitlebgRGBA;		/*!< RGB*/
	ushort	TitleLeft;			/*!< *8192 */
	ushort	TitleTop;			/*!< *8192 */
	ushort	TitleRight;			/*!< *8192 */
	ushort	TitleBottom;			/*!< *8192 */
	uchar	TitleEnable;			/*!<  */
	uchar	Reserved[3];
}ENCODE_TITLE;

//! ()
typedef struct {
	uchar				CapVersion[8];				/*!< 			*/		
	ENCODE_OPTION		MainOption[REC_TYP_NUM];	/*!< REC_TYP_NUM*/
	ENCODE_OPTION		AssiOption[EXTRATYPES];	/*!< 3  */
	uchar				Compression;				/*!<  */;	
	uchar    			CoverEnable;				/*!< 0x000x010x100x11	*/
	uchar 				alignres[2];			/*!<  */
	VD_RECT				Cover;						/*!< 	*/	

	ENCODE_TITLE 		TimeTitle;					/*!< */
	ENCODE_TITLE 		ChannelTitle;				/*!< */

	ENCODE_OPTION		PicOption[2];				/// 

	ENCODE_TITLE 		CustomTitle;				/*  */
	uchar	Reserved[48];		/*!<  */

}CONFIG_CAPTURE_OLD;

//! (NVS)
typedef struct {
	uchar	CapVersion[8];		/*!< 			*/		
	uchar	CifMode;			/*!<  capture_size_t(DVRAPI.H) */
	uchar	VideoType;			/*!<  capture_comp_t(DVRAPI.H) */
	uchar	EncodeMode;			/*!<  capture_brc_t(DVRAPI.H) */
	uchar	ImgQlty;			/*!<  1-6		*/
	uchar	Frames;				/*!< N1-6,P1-5 */	
	uchar	Brightness;			/*!< 	0-100		*/
	uchar	Contrast;			/*!< 	0-100		*/
	uchar	Saturation;			/*!< 	0-100		*/
	uchar	Hue;				/*!< 	0-100		*/
	uchar	AudioEn;			/*!<  ONOFF	*/
	uchar	Gain;				/*!< 	0-100		*/
	uchar    CoverEnable;		/*!< ONOFF	*/
	VD_RECT	Cover;				/*!< 	*/	

	uchar	TimeTilteEn;		/*!<   ONOFF */
	uchar	ChTitleEn;			/*!<   ONOFF */

	uchar	ExtFunction;		/*!<  */
	uchar	VideoEn;			/*!< */
	ushort	TimeTitleL;			/*!< *8192 */
	ushort	TimeTitleT;			/*!< *8192 */
	ushort	TimeTitleR;			/*!< *8192 */
	ushort	TimeTitleB;			/*!< *8192 */
	ushort	ChannelTitleL;		/*!< *8192 */
	ushort	ChannelTitleT;		/*!< *8192 */
	ushort	ChannelTitleR;		/*!< *8192 */
	ushort	ChannelTitleB;		/*!< *8192 */

	uchar	CustomTilteEn;		/*!<   ONOFF */
	ushort	CustomTitleL;		/*!< *8192 */
	ushort	CustomTitleT;		/*!< *8192 */
	ushort	CustomTitleR;		/*!< *8192 */
	ushort	CustomTitleB;		/*!< *8192 */

	uchar	Reserved[64];		/*!<  */
}CONFIG_CAPTURE_V2201;

//! ()
typedef struct {
	uchar	CapVersion[8];  /*!< 			*/		
	uchar	CifMode;		/*!< CIF1, CIF2, CIF4 		*/
	uchar	VideoType;		/*!< MPEG1 or MPEG4		*/
	uchar	EncodeMode;		/*!< 		*/
	uchar	ImgQlty;		/*!< 		*/
	uchar	Frames;			/*!< 			*/	
	uchar	Brightness;		/*!< 			*/
	uchar	Contrast;		/*!< 			*/
	uchar	Saturation;		/*!< 			*/
	uchar	Hue;			/*!< 			*/
	uchar	AudioEn;		/*!< 		*/
	uchar	Gain;			/*!< 			*/
	uchar    CoverEnable;	/*!< 	*/
	VD_RECT	Cover;			/*!< 	*/		
} OLD_CONFIG_CAPTURE;


//! 
typedef struct 
{
	uchar	RecVersion[8];					/*!<  */
	TSECT	Sector[N_WEEKS][N_TSECT];		/*!< N_TSECT */
	uchar	PreRecord;						/*!< 0 */
	uchar	Redundancy;						/*!< OFFON */
	uchar	Reserve[2];						/*!<  */
} CONFIG_RECORD_OLD;

//!CAMIPC
typedef struct tagCAMIPCOLD
{
    uchar btRecNetOpt;        //
    VD_BOOL bAutoWhiteBalance;  //
    uchar btRGain;
    uchar btBGain;
    uchar btReserv[32];      //
}CONFIG_CAMIPC_OLD;

typedef struct __video_cover_t
{
	uchar iChannel; 	 // [1~n]
	uchar iCoverNum; 	 // 
	uchar iRev[30];	 // 
}VIDEO_COVER_T;

typedef struct __video_cover_attr_t
{
	VD_RECT tBlock;	// 
	uint Color;		// 
	uchar iBlockType;	// 0-1-
	uchar Encode;	   //! , 1—, 0—
	uchar Priview;    //!, 1—, 0—
	uchar iRev[28];	// 
}VIDEO_COVER_ATTR_T;

//! 
typedef struct __video_cover_caps_t
{
	unsigned char		iEnabled;		// 1 0 
	unsigned char		iBlockNum;		// 
	unsigned char		iRev[62];		// 
}VIDEO_COVER_CAPS_T;


/*!
	\class CConfigConvertion
	\brief 
*/
class CConfigConversion : public CObject
{
public:
	//!	 	
	CConfigConversion();

	//! 	
	~CConfigConversion();

	//! 
	void Convert();
	
	//! 

	
	//! 
	int SaveOldColor(CONFIG_COLOR_OLD* pConfig, int iChannel = -1);
	
	//! Color
	void LoadOldColor(CONFIG_COLOR_OLD* pConfig, int iChannel = -1, VD_BOOL bDefault = FALSE);


	/**/
	int SaveOldChannelTitle(CONFIG_TITLE_OLD*pConfig);

	//! 
	int SaveOldEncode(CONFIG_CAPTURE_OLD* pConfig, int iChannel = -1);
	
	//! 
	void LoadOldEncode(CONFIG_CAPTURE_OLD* pConfig, int iChannel = -1, VD_BOOL bDefault = FALSE);

	//! 
	int SaveOldEncode_V2201(CONFIG_CAPTURE_V2201* pConfig, int iChannel = -1);

	//! 
	void LoadOldEncode_V2201(CONFIG_CAPTURE_V2201* pConfig, int iChannel = -1, VD_BOOL bDefault = FALSE);

	//! 
	int SaveOldRecord(CONFIG_RECORD_OLD* pConfig);

	//! 
	void LoadOldRecord(CONFIG_RECORD_OLD* pConfig, int iChannel = -1, VD_BOOL bDefault = FALSE);

	//!
	int SaveOldAutoMain(CONFIG_AUTO_OLD* pConfig);

	//!
	void LoadOldAutoMain(CONFIG_AUTO_OLD* pConfig, VD_BOOL bDefault = FALSE);

/************************************************************************/
	//!,, 
	CONFIG_NET *m_pCfgNetOld;

	int m_bOldUseDHCP ;
	CParse m_configParse;
	void ParseConfig(); 
	//!
	void LoadNetConfigOld(CONFIG_NET *pNetConfig, VD_BOOL bDefault = FALSE);
	int SaveNetConfigOld(CONFIG_NET *pNetConfig, int bUseDHCP, int bUpdate = 1);  //bUpdate , 1, 2


	void LoadCfgVIDEO_COVER( VIDEO_COVER_T * pConfig,  VIDEO_COVER_ATTR_T * pConfig_attr, const int channel) ;
	int SaveCfgVIDEO_COVER( VIDEO_COVER_T * pConfig,  VIDEO_COVER_ATTR_T * pConfig_attr, const int channel );

/************************************************************************/
	
private:


	//! VideoColor
	void ConvertVideoColor();





	//! Encode
	void ConvertEncode();




	//! Net
	void ConvertNetWork();


};

int convertRealFrame(int iframeIndex);
int convertFrameIndex(int frame);

#endif


