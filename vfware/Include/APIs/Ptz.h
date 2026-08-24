/************************************************************\
* Copyright (c)2012-2013, Shenzhen Sworix Technology CO.LTD.
* All Rights Reserved.
* 
* FileName: Ptz.h
* Author: 
* Version: 1.0
* Date: 2012-09-06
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


typedef struct {
	int PresetId;    // 
	int IsSet;       // 1=/0=JSONtrue/false
	int IsGuard;     // 1=/0=
} PresetPoint;


typedef enum {
	PRESET_POINT_CLEAR = 0, // 
	PRESET_POINT_SET = 1,   // 
	PRESET_POINT_GOTO = 2,  // 
	PRESET_SET_GUARD = 3,   // 
	PRESET_CLEAR_GUARD = 4, // 
} PresetOption;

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


int motor_init_AF();
//zoom
//stat > 0 zoom stat == 0 zoom , stat == -1 focus 
//bautoStop  0  150ms 
int motor_set_zoom(int stat,int bautoStop);

//focus
//stat > 0 focus  stat == 0 focus , stat == -1 focus 
//bautoStop  0  130ms 
int motor_set_focus(int stat, int bautoStop);

//af
int motor_stop_AF();

int motor_set_direction(unsigned int direction, unsigned int speed, int autoStop);
int motor_get_zoom_ratio(void);
/// @} end of group

#ifdef __cplusplus
}
#endif

#endif 
