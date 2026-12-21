/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: DevAutoFoucs.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __DEV_AUTO_FOUCS_H__
#define __DEV_AUTO_FOUCS_H__

#ifdef AUTOFOUCS_ENABLE

#include "MultiTask/Thread.h"
#include "Main.h"
#include "System/Object.h"
#include "System/Packet.h"
#include "System/AppEvent.h"			/**/
#include "Functions/Record.h"
#include "Functions/Snap.h"
#include "Functions/DriverManager.h"
#include "MultiTask/Thread.h"
#include "Configs/ConfigManager.h"
#include "Configs/ConfigEvents.h"
#include "APIs/Ptz.h"
#include "APIs/Lte.h"
#include "APIs/ttyusb.h"
#include "Functions/AudioManager.h"
#include "APIs/Net.h"
#include "Net/NetWorkService.h"
#include "System/Log.h"
#include "Configs/ConfigNet.h"
#include "Net/NetConfig.h"
#include "Net/Dlg/DlgDDNSCli.h"
#include "System/Console.h"
#include "Net/INet/INet.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>     // 
#include <errno.h>     // 
#include <termios.h>   // POSIX 
#include <sys/ioctl.h> // ioctl 


class DevAutoFoucsThread: public CThread
{
	// 
	typedef struct {
	    char port_name[64];     // 
	    int baud_rate;          // 
	    int data_bits;          // 
	    int parity;             // 
	    int stop_bits;          // 
	    int flow_control;       // 
	} uart_config_t;

public:
	PATTERN_SINGLETON_DECLARE(DevAutoFoucsThread);
	DevAutoFoucsThread();
	~DevAutoFoucsThread();
	bool Start();
	bool Stop(bool bWaited = false);
	
private:
	void ThreadProc();	
	bool OpenSerialPort();
	bool CloseSerialPort();
	void print_af_ctrl(struct rts_isp_af_ctrl *af);
	int WriteAFData(uint32_t *gr_focus_value, uint32_t *gb_focus_value, uint32_t size);
	char CalculateChecksum(char *data, int start, int len);

private:
	int m_fd;
	uart_config_t m_config;
};

#define g_DevAutoFoucsThread (*DevAutoFoucsThread::instance())

#endif

#endif //__DEV_AUTO_FOUCS_H__

#ifdef AF_FOUCS_ENABLE
#include "APIs/Ptz.h"
#include "Main.h"
#include "System/Object.h"
#include "System/Packet.h"

class AfDevFoucs
{
public:
	PATTERN_SINGLETON_DECLARE(AfDevFoucs);

	AfDevFoucs();
	~AfDevFoucs();
	bool Start();
	bool Stop(bool bWaited = false);

	int MotorSetZoom(int stat);
	int MotorSetFocus(int stat);
	int MotorSetDirection(unsigned int ptzcmd, unsigned int speed);

private:
	enum {
		WEB_PTZ_STOP = 0,
		WEB_PTZ_RIGHT = 1,
		WEB_PTZ_LEFT = 2,
		WEB_PTZ_UP = 3,
		WEB_PTZ_DOWN = 4,
		WEB_PTZ_UP_LEFT = 5,
		WEB_PTZ_DOWN_LEFT = 6,
		WEB_PTZ_UP_RIGHT = 7,
		WEB_PTZ_DOWN_RIGHT = 8,
	};
	enum {
		PTZ_STOP = 0,
		PTZ_RIGHT = 1,
		PTZ_LEFT = 2,
		PTZ_UP = 3,
		PTZ_DOWN = 4,
		PTZ_STOP = 5
	};

};

#define g_AfDevFoucs (*AfDevFoucs::instance())
#endif // AF_FOUCS_ENABLE
