/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Ptz.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __PAL_PTZ_H__
#define __PAL_PTZ_H__

#ifdef __cplusplus
extern "C" {
#endif

/// \defgroup PTZAPI API PTZ
/// 
/// \n :
/// \code
///    =========================================
///                   |                         
///              PtzCreate                  
///       +-----------|	          
///       |     PtzSetAttribute  	
///       |           |           	 
///       |      PtzOpen    
///       | +---------|      
///       | |    PtzRead    
///       | |    PtzWrite   
///       | +---------|      	
///       |      PtzClose   
///       +-----------|
///             PtzDestory                  
///                   |                         
///    =========================================
/// \endcode
/// @{

/// 
typedef struct PTZ_ATTR
 {
	unsigned int	baudrate;		
	unsigned char	databits;
	unsigned char	parity;
	unsigned char	stopbits;	
	unsigned char	reserved;
} PTZ_ATTR;

// 
typedef struct {
	int PresetId;    // 
	int IsSet;       // 1=/0=JSONtrue/false
	int IsGuard;     // 1=/0=
} PresetPoint;

/* ptz  */
typedef enum {
	PTZ_NONE = 0,			/*  */

	PTZ_DIR_RIGHT = 1,		/*  */
	PTZ_DIR_LEFT = 2,		/*  */
	PTZ_DIR_UP = 3,			/*  */
	PTZ_DIR_DOWN = 4,		/*  */
	PTZ_DIR_STOP = 5,		/*  */
	PTZ_DIR_UL = 6,			/*  */
	PTZ_DIR_UR = 7,			/*  */
	PTZ_DIR_DL = 8,			/*  */
	PTZ_DIR_DR = 9,			/*  */

	PTZ_ZOOME_VALUE = 11,	/*  */
	PTZ_FOCUS_NEAR = 12,	/*  */
	PTZ_FOCUS_FAR = 13,		/*  */

	PTZ_PRESET_SET = 21,	/*  */
	PTZ_PRESET_CLEAR = 22,	/*  */
    PTZ_PRESET_GOTO = 23,	/*  */
    PTZ_GUARD_SET = 24,		/*  */
    PTZ_GUARD_CLEAR = 25,	/*  */

	PTZ_TOUR_START = 31,	/*  */
	PTZ_TOUR_STOP = 32,		/*  */
	PTZ_TOUR_SET_TIME = 33,	/*  */

	PTZ_104_LENS_LEARN = 101, 		/*  104 / */
	PTZ_104_LENS_RESET = 102, 		/*  104 / */
	PTZ_104_TRIGGER_FOCUS = 103, 	/*  104  */
} ptz_cmd_t;

typedef enum {
	PTZ_LENS_TYPE_5X,
	PTZ_LENS_TYPE_8X,
	PTZ_LENS_TYPE_10X
} ptz_lens_type_t;

/* ptz.c  */
/// 
/// 
/// \param	
/// \retval <0 
/// \retval 0 
int PtzCreate(void);


/// 
/// 
/// \param 
/// \retval <0 
/// \retval 0 
int PtzDestory(void);

	
/// 
/// 
/// \param 
/// \retval 0  
/// \retval <0  
int PtzOpen(void);


/// 
/// 
/// \param [in] pattr PTZ_ATTR
/// \retval 0  
/// \retval <0  
int PtzSetAttribute(PTZ_ATTR *pattr);


/// 
/// 
/// \param 
/// \retval 0  
/// \retval <0  
int PtzClose(void);


/// 
/// 
/// \param [in] pData 
/// \param [in] len 
/// \retval >0  
/// \retval <=0 
int PtzWrite(void* pData, unsigned int len);


/// 
/// 
/// \param [in] pData 
/// \param [in] len 
/// \return >0  
/// \retval <=0 
int PtzRead(void* pData, unsigned int len);

int CoaxialGetChannel(void);
int CoaxialSetChannel(int Channel, int protocol);
int PtzGetZoomValueMin(void);
int PtzGetZoomValueMax(void);
ptz_lens_type_t PtzGetLensType(void);

/*

:
	0-
	1-
	-1-
*/
int motor_cmd_get_pwm_init_status();
int motor_cmd_set(unsigned int direction, unsigned int speed);
int motor_cmd_start(unsigned int direction);
int motor_cmd_stop(unsigned int direction);
int motor_set_preset(unsigned int num);
int motor_goto_preset(unsigned int num);
//,0-
int motor_goto_init(unsigned int num);

int motor_goto_position(unsigned int h, unsigned int v);

int motor_init_ptz();
int motor_init_AF();
//zoom
//stat > 0 zoom stat == 0 zoom , stat == -1 focus 
//bautoStop  0  150ms 
int motor_set_zoom(int stat,int bautoStop);
int motor_set_zoom_value(double zoomValue);

//focus
//stat > 0 focus  stat == 0 focus , stat == -1 focus 
//bautoStop  0  130ms 
int motor_set_focus(int stat, int bautoStop);

//af
int motor_stop_AF();

int motor_set_direction(unsigned int direction, unsigned int speed, int autoStop);
double motor_get_zoom_ratio(void);
int motor_preset_option(unsigned int presetIdx/* >= 0*/, unsigned int option, unsigned int tourTime);
int motor_get_preset_info(PresetPoint *list, int count, unsigned int *tourTime, unsigned int *presetMax);
int motor_tour_option(unsigned int option);
int motor_set_speed(unsigned int speed);
int motor_set_tour_dwelltime(unsigned int time);
int motor_get_tour_dwelltime(void);
int motor_cmd_dispatch(ptz_cmd_t cmd);
/// @} end of group

#ifdef __cplusplus
}
#endif

#endif 
