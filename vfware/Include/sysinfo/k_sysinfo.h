/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: k_sysinfo.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __K_SYSINFO_H__
#define __K_SYSINFO_H__


#define SYSINFO_K_NAME    "sysinfo"
#define SYSINFO_K_DEV     "/dev/sysinfo"

typedef struct tcSYSINFO_UID_S
{
    unsigned char uid[32]; 
} SYSINFO_UID_S;

typedef struct tcOTP_KEY_S{
	int id;
	char key[16];
} OTP_KEY_S;

#define SYSINFO_IOC_MAGIC    'S'


#define SYSINFO_CMD_RTC_SET           _IO(SYSINFO_IOC_MAGIC, 1)  
#define SYSINFO_CMD_RTC_GET           _IOR(SYSINFO_IOC_MAGIC, 2, struct tm)
#define SYSINFO_CMD_TEMP_GET          _IOR(SYSINFO_IOC_MAGIC, 3, int)
#define SYSINFO_CMD_UID_GET           _IOR(SYSINFO_IOC_MAGIC, 4, struct tcSYSINFO_UID_S)
#define SYSINFO_CMD_OTP_SET           _IOW(SYSINFO_IOC_MAGIC, 5, struct tcOTP_KEY_S)
#define SYSINFO_CMD_OTP_GET           _IOR(SYSINFO_IOC_MAGIC, 6, struct tcOTP_KEY_S)
#define SYSINFO_CMD_HARD_VER          _IOR(SYSINFO_IOC_MAGIC, 7, int)   //eg: 202 == 2.02
#define SYSINFO_CMD_SECURE_EN         _IO(SYSINFO_IOC_MAGIC, 8)
#define SYSINFO_CMD_ENCRYPT_EN        _IO(SYSINFO_IOC_MAGIC, 9)
#define SYSINFO_CMD_RSA_EN            _IO(SYSINFO_IOC_MAGIC, 10)
#define SYSINFO_CMD_RSA_CHKSUM_EN     _IO(SYSINFO_IOC_MAGIC, 11)
#define SYSINFO_CMD_QUARY_SECURE      _IOR(SYSINFO_IOC_MAGIC, 12, int)
#define SYSINFO_CMD_QUARY_ENCRYPT     _IOR(SYSINFO_IOC_MAGIC, 13, int)
#define SYSINFO_CMD_QUARY_RSA         _IOR(SYSINFO_IOC_MAGIC, 14, int)
#define SYSINFO_CMD_QUARY_RSA_CHKSUM  _IOR(SYSINFO_IOC_MAGIC, 15, int)
/* arg: int onoff (0=power off, 1=power on) */
#define SYSINFO_CMD_EFUSE_PWR_CTRL    _IOW(SYSINFO_IOC_MAGIC, 16, int)

#endif  /* __K_SYSINFO_H__ */
