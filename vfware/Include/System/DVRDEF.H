/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: DVRDEF.H
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __DVRDEF_H__
#define __DVRDEF_H__

#include <stdio.h>
#include "Types.h"
#include <stdarg.h>
#include "safec.h"

//typedef void *                VD_HANDLE;
//typedef int                   VD_BOOL;

typedef uint                VD_COLORREF;//0x00bbggrr
typedef uint                VD_COLORDEV;//0x????????

#define FOR(i, max)                for (i = 0; i < (max); i++)
#define BITMSK(bit)                (int)(1 << (bit))

#define INTEGER_MIN (int)(0x80000000)
#define INTEGER_MAX (int)(0x7FFFFFFF)
#define UINTEGER_MAX (unsigned int)0xFFFFFFFF

#define VD_MAKEWORD(a, b)      ((ushort)(((uchar)(a)) | ((ushort)((uchar)(b))) << 8))
#define VD_MAKELONG(a, b)      ((int)(((ushort)(a)) | ((uint)((ushort)(b))) << 16))
#define VD_MAKEDWORD(a, b, c, d) ((uint)(((uchar)(a)) | ((uchar)(b) << 8) | ((uchar)(c) << 16) | ((uchar)(d) << 24)))
#define VD_LOWORD(l)           ((ushort)(l))
#define VD_HIWORD(l)           ((ushort)(((uint)(l) >> 16) & 0xFFFF))
#define VD_LOBYTE(w)           ((uchar)(w))
#define VD_HIBYTE(w)           ((uchar)(((ushort)(w) >> 8) & 0xFF))

#ifndef TRUE
#define TRUE                    1
#endif
#ifndef FALSE
#define FALSE                   0
#endif

#ifndef NULL
#define NULL                    0
#endif

#define ON                      1
#define OFF                     0

#define MPG1                    1
#define MPG4                    4

#define CIF1                    1    //1 CIF
#define CIF2                    2    //2 CIF
#define CIF4                    4    //4 CIF

#define NC                      0    //

#define NO                      1    //

#ifndef MAX
#define MAX(a,b)                (((a) > (b)) ? (a) : (b))
#endif

#ifndef MIN
#define MIN(a,b)                (((a) < (b)) ? (a) : (b))
#endif

#define ABS(x) ((x)>=0?(x):-(x))

#ifdef FUNC_BUILD_CHANNEL
#define channel_utol(x) (2 * x - x % 2)
#define channel_ltou(x) ((x + 1) / 2)
#else
#define channel_utol(x) (x)
#define channel_ltou(x) (x)
#endif

#ifdef __cplusplus
extern "C" {
#endif
//#########################################################################
// use the unified 'DEBUG' macro
#if (!defined(NDEBUG)) && !defined(DEBUG)
    #define DEBUG
#endif

//////////////////////////////////////////////////////////////////////////
// print message, controlled by messsage level
int logTrace(const char* fmt, ...);
int logDebug(const char* fmt, ...);
int logInfo(const char* fmt, ...);
int logWarn(const char* fmt, ...);
int logError(const char* fmt, ...);
int logFatal(const char* fmt, ...);

#ifdef __linux__ // perform complete xxxxf macro replacement
#ifdef DEBUG
    #define tracef LOG_TRCPR
    #define debugf LOG_DBGPR
    #define infof LOG_INFOPR
    #define warnf LOG_WARNPR
    #define errorf LOG_ERRPR
    #define fatalf LOG_FATALPR
#else
    #define tracef 
    #define debugf 
    #define infof LOG_INFOPR
    #define warnf LOG_WARNPR
    #define errorf LOG_ERRPR
    #define fatalf LOG_FATALPR
#endif
#else
#ifdef DEBUG
    #define tracef LOG_TRCPR
    #define debugf LOG_DBGPR
    #define infof LOG_INFOPR
    #define warnf LOG_WARNPR
    #define errorf LOG_ERRPR
    #define fatalf LOG_FATALPR
#else
    #define tracef if(0)LOG_TRCPR
    #define debugf if(0)LOG_DBGPR
    #define infof LOG_INFOPR
    #define warnf LOG_WARNPR
    #define errorf LOG_ERRPR
    #define fatalf LOG_FATALPR
#endif
#endif

#define tracepoint()  debugf("tracepoint.\n")
#define trace tracef
//#define tracepoint(fmt, ...) printf ("\033[22m\033[32m[%10s][%6d]\033[22m\033[37m" fmt "\n", (char *)(strrchr(__FILE__, '/') + 1), __LINE__ - 2, ##__VA_ARGS__)
//#define trace(fmt, ...) printf ("\033[22m\033[32m[%10s][%6d]\033[22m\033[37m" fmt "\n", (char *)(strrchr(__FILE__, '/') + 1), __LINE__ - 2, ##__VA_ARGS__)
#ifndef WIN32
#define _printd(fmt, ...)	printf ("\033[22m\033[32m[%s][%d]\033[22m\033[37m" fmt "\n", (char *)(strrchr(__FILE__, '/') + 1), __LINE__ - 2, ##__VA_ARGS__)
#else
#define _printd(fmt, ...)	printf ("[%s][%d]" fmt "\n", (char *)(strrchr(__FILE__, '\\') + 1), __LINE__ - 2, ##__VA_ARGS__)
#endif
//#define __trip             do {trace("-W-%d::%s(%d)\n", (int)time(NULL), __FILE__, __LINE__);}while(0)
//#define __fline             tracepoint() 
//#########################################################################

int his_system(const char *cmd);
int bspgetdatetimes(char *date);
void bsp_time_print(void);
int BspLogSave(const char *string);


#ifdef __cplusplus
}
#endif

#define NAME_LEN                 32
#define CHANNEL_NAME_SIZE        64
#define MUTLINT_TITLE_SIZE       320
#define LABEL_LEN                32
#define VD_MAX_PATH              240

#ifdef VN_IPC
#define N_SYS_CH        1
#else
#define N_SYS_CH        32
#endif

#ifndef MAX_ALARMSERVER_TYPE
#define MAX_ALARMSERVER_TYPE 3
#endif
#define N_ALM_IN             16
#define N_ALM_OUT            6
#define N_PLY_CH             16
#define N_AUDIO_IN           16
#define N_METADATA_IN           4
#define N_PTZ_ALARM          16
#define N_WEEKS              7

#define N_TSECT            6

/*,*/
#define N_UI_TSECT         6
#define N_VIDEO_OUT        4
#define N_GUI_CORE         2

#define AUTHORITY_DISP_ITEMS 100
#define RELATIVE_MAX_X       0x7FF
#define RELATIVE_MAX_Y       0x7FF
#define TOUCHSCREEN_MAX_X    0x7FF
#define TOUCHSCREEN_MAX_Y    0x7FF

#define N_MATRIX_OUT    4
#define N_VN_MATRIX_OUT 16	///< 

typedef struct {
   int left;
   int top;
   int right;
   int bottom;
}VD_RECT,*VD_PRECT;

typedef struct {
    int x;
    int y;
}VD_POINT,*VD_PPOINT;

typedef struct {
    int w;
    int h;
}VD_SIZE,*VD_PSIZE;
#ifndef __SMALL_FILE_TIME_DEFINED__
#define __SMALL_FILE_TIME_DEFINED__

//
typedef struct _DHTIME                                
{
    uint second        :6;                    //        1-60        
    uint minute        :6;                    //        1-60        
    uint hour          :5;                    //        1-24        
    uint day           :5;                    //        1-31        
    uint month         :4;                    //        1-12        
    uint year          :6;                    //        2000-2063    

}DHTIME,*pDHTIME;
#endif
typedef union {    //IP addr
    uchar    c[4];
    ushort   s[2];
    uint     l;
} IPADDR;

typedef struct { // Serial number
    int        iNumber[4];
}SERIALNUMBER;

typedef struct {    // 
    uchar    StartHour;
    uchar    StartMin;
    uchar    StartSec;
    uchar    EndHour;
    uchar    EndMin;
    uchar    EndSec;
    uchar    State;            //
    uchar    Reserve;        /*!< Reserve */
} TSECT;

typedef struct tagTIMESECTION
{
    //!
    VD_BOOL enable;
    //!:
    int startHour;
    //!:
    int    startMinute;
    //!:
    int    startSecond;
    //!:
    int    endHour;
    //!:
    int    endMinute;
    //!:
    int    endSecond;
}TIMESECTION;    

/*-----------------------------------------------------------------------
     zhouwei
-----------------------------------------------------------------------*/
typedef struct 
{
    uint dwVersion;
    uchar dbReserve[4];
}VER_CONFIG;

enum {    //user status ...
    S_NO_USR = -100,
    S_PSW_ERR,
    S_FREE = -2,
    S_ACTIVE,
    S_GUEST = 0,
    S_USER,
    S_ADMIN,
    S_SUPER
};

typedef union {
    uint dw;
    char ch[4];
}INPUT_CHAR;

enum xm_msg_t {
    XM_MSG_SYSTEM = 0x000000,
        XM_QUIT,

    XM_MSG_LOC = 0x010000,
    XM_DHFILE_CREATE,   XM_DHFILE_OPEN, XM_DHFILE_CLOSE,    XM_DHFILE_PACK,    
    XM_DHFILE_READ,     XM_DHFILE_WRITE,    XM_DHFILE_DATA, XM_DHFILE_SYNC,
    XM_DHFILE_WAKEUP,
    XM_CAP_START,   XM_CAP_STOP,    XM_CAP_DATA,    XM_CAP_FLUSH, 
    XM_PLY_START,   XM_PLY_STOP,    XM_PLY_DATA,    XM_PLY_SYNC, 
    XM_BKP_DATA,
        
    XM_MSG_GUI = 0x020000,
    XM_KEEPALIVE,
    XM_KEYDOWN, XM_KEYUP,
    XM_MOUSEFOUND,  XM_MOUSELOST,
    XM_MOUSEMOVE,   XM_MOUSEWHEEL,
    XM_LBUTTONDOWN, XM_LBUTTONUP,   XM_LBUTTONDBLCLK,
    XM_RBUTTONDOWN, XM_RBUTTONUP,   XM_RBUTTONDBLCLK,
    XM_MBUTTONDOWN, XM_MBUTTONUP,   XM_MBUTTONDBLCLK,
    XM_DRAW,    XM_SCROLL,  XM_LIST,
    XM_NUMPAD,  XM_CARET,   XM_CHAR,
    XM_TIMER,   XM_INPUTTYPE,   XM_ACTIVATE,
    XM_DEACTIVATE,

    XM_MSG_NET = 0x030000,
    XM_NET_START, XM_NET_STOP, XM_NET_DATA, XM_NET_FLUSH,
    XM_NMN_START, XM_NMN_STOP, XM_NMN_DATA, XM_NMN_FLUSH,
    XM_NPY_START, XM_NPY_STOP, XM_NPY_DATA, XM_NPY_FLUSH,
    XM_NUSR_STOP,
    
    XM_SYSTEM_END
};

//
typedef enum app_event_code
{
    appEventInit = 0,
    appEventAlarmLocal		= 1,
    appEventAlarmNet,
    appEventAlarmDecoder,
    appEventAlarmManual,
    appEventVideoMotion		= 5,
    appEventVideoLoss,
    appEventVideoBlind,
    appEventVideoTitle,
    appEventVideoSplit,
    appEventVideoTour		= 10,
    appEventStorageNotExist,
    appEventStorageFailure,
    appEventStorageLowSpace,
    appEventNetAbort,
    appEventEncoderError	= 15,
    appEventCDNoSpace,
    appEventComm,
    appEventStorageReadErr,
    appEventStorageWriteErr,
    appEventNetArp			= 20,
    appEventAlarmInfrared,
    appEventAlarmEmergency,
    appEventAlarmEncoder,
    appEventDecConnect,
    appEventUpgrade			= 25,

    appEventAlarmDecoder_AV,
    
	appEventVideoCrossline	= 29,
	//
	appEventVideoshake		= 30,
	appEventVideoflost,
	appEventVideolight,
	appEventVideodark,
	appEventVideosimple,

#ifdef FUNCTION_SAVIA_INTELLIGENT  //add langzi 2009-12-17 savia
	appEventVideoIntelligent,
	appEventVideofollow,  		//
	appEventVideoCrossline,		//
	appEventVideoCrossnet,		//
	appEventVideoWanderdetect,	//
	appEventVideoConversedetect,//
	appEventVideoStaticdetect,	//
	appEventVideoLostDetect,	//
	appEventVideoDamagedetect,	//
	appEventAlarmSmokedetect,	//
#endif
#ifdef FUNCTION_INTELLIGENT 
	appEventAlarmReddetect,//
#endif //end langzi
	appEventLocalPlayPage,	//!
//	appEventDecodeState, //!
	appEventSuvaDetect,  //!
	appEventMobileLed,

	//add by longyuanbin
	appEventFaceSnap,
	appEventVideoHumanoid,//
	appEventMobileTraffic,//
	appEventDoorBell,//
	appEventCryDetect,//
	appEventEbikeDetect,//
	appEventFaceDetect,//
	appEventFlameDetect,//
	appEventAbnormalSoundDetect,//

	appEventVideoRegion,//
	appEventVideoTripWire,//
	appEventVideoVehicle,//98560  PVD
    appEventAll
}appEventCode;

//thread priority fifo 0-29
#define TP_COM              1        //1
//#ifndef WIN32
#define TP_TIMER_DVRDEF            2        //1
//#endif
#define TP_ALARM            3        //1
#define TP_PLAY             4        //4

#define TP_REC              6
#define TP_CAPTURE          20        //16
#define TP_DHFILE           24        //1
#define TP_GUI              25        //1
#define TP_PTZ              26
#define TP_UART             27

//thread priority other 30-99
#define TP_SMTP             30
#define WATCH_DOG           31

#define TP_BACKUP           35        //1
#define TP_SVR              37        //2
#define TP_NET              39        //16
#define TP_TEL              55        //1
#define TP_FRONTBOARD       56        //1
#define TP_MOUSE            57        //1
#define TP_FTP              58
#define TP_WEB              58
#define TP_DEFAULT          64
#define TP_RTSP             65
#define TP_PRE              127
#define TP_VSIP             69
#define TP_ZBAR             70
#define TP_HSDCS            68		//



enum dh_msgbox_t {
    MT_OKCANCEL = 0,
    MT_OK
};

enum fmt_time_flag{
    FT_NORMAL = 0,
    FT_HALF_YEAR = 0x0001,
    FT_NO_SECOND = 0x0002,
    FT_NO_SIGNS  = 0x0004,
    FT_ONLY_DATE = 0x0008,
    FT_ONLY_TIME = 0x0010,
    FT_FULL_AMPM = 0x0020
};

#define VD_RGB(r,g,b)       ((VD_COLORREF)(((uchar)(r)|((ushort)((uchar)(g))<<8))|(((uint)(uchar)(b))<<16)))
#define VD_RGBA(r,g,b,a)    ((VD_COLORREF)(((uchar)(r)|((ushort)((uchar)(g))<<8))|(((uint)(uchar)(b))<<16)|(((uint)(uchar)(a))<<24)))
#define VD_GetRValue(c)     ((uchar)(c))
#define VD_GetGValue(c)     ((uchar)(((ushort)(c)) >> 8))
#define VD_GetBValue(c)     ((uchar)((c)>>16))
#define VD_GetAValue(c)     ((uchar)((c)>>24))

#define PRINT_TIME(s,x) \
    do{printf("%s[%d-%d-%d %d:%d:%d]\n", \
    (s), (x).year, (x).month, (x).day, (x).hour, (x).minute, (x).second);}while(0)
//
//1.PRINT_TIME("",dhtime);
//2.PRINT_TIME("systimeX:",systimeX);

typedef const VD_RECT* VD_PCRECT;
typedef const VD_POINT* VD_PCPOINT;
typedef const VD_SIZE* VD_PCSIZE;
typedef const char* VD_PCSTR;

#ifndef WIN32
#define LIBDVR_PRINT(fmt, args ... )   fprintf(stderr, "LIBDVR : " fmt , ## args)
#define ERR_PRINT(fmt, args ... )    do {fprintf(stderr, "LIBDVR : FILE -> %s, LINE -> %d" ": " fmt , __FILE__, __LINE__, ## args);} while(0)
#else

#endif//WIN32

typedef struct tagAlarmPattern
{
    int pulsewid;
}AlarmPattern;

struct _erase_info_user
{
        unsigned int start;
        unsigned int length;
};

#define MEMERASE    _IOW('M', 2, struct _erase_info_user)



typedef enum cmos_offs_t {         //0x08 - 0x3f 56
    CMOS_RTC            = 0x00,            //RTC        [0x00 - 0x07]
    CMOS_LABAL            = 0x08,            //(XC)    [0x08 - 0x09]
    CMOS_IP                = 0x0A,            //IP            [0x0A - 0x0D]
    CMOS_MASK            = 0x0E,            //            [0x0E - 0x11]
    CMOS_GATE            = 0x12,            //            [0x12 - 0x15]
    CMOS_DHCP            = 0x16,            //DHCP            [0x16 - 0x16]
    CMOS_PPPOE_ENABLE    = 0x17,            //PPPOE        [0x17 - 0x17]
    CMOS_PPPOE_NAME        = 0x18,            //PPPOE        [0x18 - 0x27]
    CMOS_PPPOE_PWD        = 0x28,            //PPPOE            [0x28 - 0x2F]
    CMOS_FLAGS            = 0x30,            //                    [0x30 - 0x31]
    //CMOS_RESERVED        = 0x32,            //                [0x32 - 0x32]
    CMOS_UPNP_ENABLE    = 0x32,            //UPNP        [0x32 - 0x32]
    CMOS_EXIT_TIME        = 0x33,            //        [0x33 - 0x36]
    CMOS_EXIT_STATE        = 0x37,            //        [0x37 - 0x37]
    CMOS_MANUAL_REC        = 0x38,            //        [0x38 - 0x3F]
    CMOS_AREA_END        = 0x40,
    CMOS_ALARM_OUTTYPE =0x42,  //
    CMOS_VIDEOOUT_TYPE=0x46,
} CMOS_OFFS;

struct I2C_Data
{
    unsigned char chip;
    unsigned char page;
    unsigned char addr;
    unsigned char value;
};

struct boot_env_data
{
    unsigned char name[24];
    unsigned char value[32];
};


enum date_fmt {
    DF_YYMMDD = 0,        
    DF_MMDDYY,            
    DF_DDMMYY            
};

enum date_spec {
    //DS_DOT    = 0,        
    DS_DASH= 0,            
    DS_SLASH,
    DS_SPACE        
};

enum time_fmt {
    TF_24    = 0,        
    TF_12                
};


enum system_log_level
{
	SYSTEM_LOG_TRC = 0,
	SYSTEM_LOG_DBG = 1,
	SYSTEM_LOG_INFO = 2,
	SYSTEM_LOG_WARN = 3,
	SYSTEM_LOG_ERR = 4,
	SYSTEM_LOG_FATAL = 5
};

/**/
static int g_wja_log_level = SYSTEM_LOG_TRC;
/**/
static int g_wja_log_flag = 0;

/**
*0:log_xxxprintf
*1:LOG_XXX
*2
*3
*4
*g_wja_log_flag 0
*g_wja_log_flag 1/appex/mtd/Log/bsp_log,/appex/mtd/Log/bsp_log_bak
*/

#define COLOR_NONE "\033[0m"
#define COLOR_BLACK "\033[0;30m"
#define COLOR_LIGHT_GRAY "\033[0;37m"
#define COLOR_DARK_GRAY "\033[1;30m"
#define COLOR_BLUE "\033[0;34m"
#define COLOR_LIGHT_BLUE "\033[1;34m"
#define COLOR_GREEN "\033[0;32m"
#define COLOR_LIGHT_GREEN "\033[1;32m"
#define COLOR_RED "\033[0;31m"
#define COLOR_LIGHT_RED "\033[1;31m"
#define COLOR_PURPLE "\033[0;35m"
#define COLOR_LIGHT_PURPLE "\033[1;35m"
#define COLOR_YELLOW "\033[0;33m"
#define COLOR_LIGHT_YELLOW "\033[1;33m"
#define COLOR_WHITE "\033[1;37m"

/*
 *
 */
#define LOG_TRCPR(fmt,...) do{ \
	if(g_wja_log_level<=SYSTEM_LOG_TRC)\
	{\
		bsp_time_print(); \
		printf(COLOR_NONE "[TRACE] %s:%s:%d%s: " fmt "\n",(char *)(strrchr(__FILE__, '/') + 1),  __FUNCTION__,  __LINE__,COLOR_NONE,##__VA_ARGS__);\
		if(g_wja_log_flag)\
		{\
			char log_buf[256]={0};\
			snprintf(log_buf,200,"[TRACE]%s:%d:%s: " fmt "\n",(char *)(strrchr(__FILE__, '/') + 1),__LINE__,__FUNCTION__,##__VA_ARGS__); \
			BspLogSave(log_buf);\
		}\
	}\
}while(0);\

/*
*
 */
#define LOG_DBGPR(fmt,...) do{ \
	if(g_wja_log_level<=SYSTEM_LOG_DBG)\
	{\
		bsp_time_print(); \
		printf(COLOR_LIGHT_GREEN "[DEBUG] %s:%s:%d%s: " fmt "\n",(char *)(strrchr(__FILE__, '/') + 1),  __FUNCTION__,  __LINE__,COLOR_NONE,##__VA_ARGS__);\
		if(g_wja_log_flag)\
		{\
			char log_buf[256]={0};\
			snprintf(log_buf,200,"[DEBUG]%s:%d:%s: " fmt "\n",(char *)(strrchr(__FILE__, '/') + 1),__LINE__,__FUNCTION__,##__VA_ARGS__); \
			BspLogSave(log_buf);\
		}\
	}\
}while(0);\
	
/*
 *
 */
#define LOG_INFOPR(fmt,...) do{ \
	if(g_wja_log_level<=SYSTEM_LOG_INFO)\
	{\
		bsp_time_print(); \
		printf(COLOR_LIGHT_BLUE "[INFO]  %s:%s:%d%s: " fmt "\n",(char *)(strrchr(__FILE__, '/') + 1),  __FUNCTION__,  __LINE__,COLOR_NONE,##__VA_ARGS__);\
		if(g_wja_log_flag)\
		{\
			char log_buf[256]={0};\
			snprintf(log_buf,200,"[INFO] %s:%d:%s: " fmt "\n",(char *)(strrchr(__FILE__, '/') + 1),__LINE__,__FUNCTION__,##__VA_ARGS__); \
			BspLogSave(log_buf);\
		}\
	}\
}while(0);\

/*
 *
 */
#define LOG_WARNPR(fmt,...) do{ \
	if(g_wja_log_level<=SYSTEM_LOG_WARN)\
	{\
		bsp_time_print(); \
		printf(COLOR_LIGHT_YELLOW "[WARN]  %s:%s:%d%s: " fmt "\n",(char *)(strrchr(__FILE__, '/') + 1),  __FUNCTION__,  __LINE__,COLOR_NONE,##__VA_ARGS__);\
		if(g_wja_log_flag)\
		{\
			char log_buf[256]={0};\
			snprintf(log_buf,200,"[WARN] %s:%d:%s: " fmt "\n",(char *)(strrchr(__FILE__, '/') + 1),__LINE__,__FUNCTION__,##__VA_ARGS__); \
			BspLogSave(log_buf);\
		}\
	}\
}while(0);\
/*
 *
 */
#define LOG_ERRPR(fmt,...) do{ \
	if(g_wja_log_level<=SYSTEM_LOG_ERR)\
	{\
		bsp_time_print(); \
		printf(COLOR_LIGHT_RED "[ERROR] %s:%s:%d%s: " fmt "\n",(char *)(strrchr(__FILE__, '/') + 1),  __FUNCTION__,  __LINE__,COLOR_NONE,##__VA_ARGS__);\
		if(g_wja_log_flag)\
		{\
			char log_buf[256]={0};\
			snprintf(log_buf,200,"[ERROR]%s:%d:%s: " fmt "\n",(char *)(strrchr(__FILE__, '/') + 1),__LINE__,__FUNCTION__,##__VA_ARGS__); \
			BspLogSave(log_buf);\
		}\
	}\
}while(0);\

/*
 *
 */
#define LOG_FATALPR(fmt,...) do{ \
	if(g_wja_log_level<=SYSTEM_LOG_FATAL)\
	{\
		bsp_time_print(); \
		printf(COLOR_LIGHT_PURPLE "[FATAL] %s:%s:%d%s: " fmt "\n",(char *)(strrchr(__FILE__, '/') + 1),  __FUNCTION__,  __LINE__,COLOR_NONE,##__VA_ARGS__);\
		if(g_wja_log_flag)\
		{\
			char log_buf[256]={0};\
			snprintf(log_buf,200,"[FATAL]%s:%d:%s: " fmt "\n",(char *)(strrchr(__FILE__, '/') + 1),__LINE__,__FUNCTION__,##__VA_ARGS__); \
			BspLogSave(log_buf);\
		}\
	}\
}while(0);\

#define VFASSERT(x) do{\
					if(!(x)) \
					{\
						LOG_FATALPR("assert\n");\
						assert(0);\
					}\
					}while(0);\

#endif //__DVRDEF_H__

