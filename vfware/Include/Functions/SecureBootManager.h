/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: SecureBootManager.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef SECURE_BOOT_MANAGER_HPP
#define SECURE_BOOT_MANAGER_HPP

#include <cstdio>
#include <cstring>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <cerrno>

//  vfware  sysinfo 
#include "sysinfo/k_sysinfo.h"

typedef struct _SOC_OTP_S
{
	OTP_KEY_S key[5];
}SOC_OTP_S;

class SecureBootManager {
public:
    SecureBootManager();
    ~SecureBootManager();

    bool openDevice();
    //  /dev/hwrng  32  AES-256 16  OTP
    // id  3 4  id+1 5 
    //  0 
    // VPPC_GPIO(22) ksysinfo OTP_SET 
    bool writeRandomOtpKey(int id = 3);
    //  OTP  id  key16 
    bool readOtpKey(int id, OTP_KEY_S *out);

private:
    int fd;
};

#endif // SECURE_BOOT_MANAGER_HPP