/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: LedCtrl.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __LEDCTRL_H_
#define __LEDCTRL_H_

int InitLedTty(void);
int SetChnLedState(int no, int flag);
int SetNetLedState(int flag);
int SetHddLedState(int flag);

#endif
