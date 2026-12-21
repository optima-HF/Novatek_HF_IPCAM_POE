/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: fg_manage.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef _FOUREG_MANAGE_H
#define _FOUREG_MANAGE_H

#ifdef __cplusplus
extern "C" {
#endif
void HisiBspFoureGTask(void *args);
int HisiSetFGSoftRestart(int mode);

#ifdef __cplusplus
}
#endif

#endif
