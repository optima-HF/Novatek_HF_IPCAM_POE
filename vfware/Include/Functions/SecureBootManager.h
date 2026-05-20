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
    //  /dev/hwrng  OTP  id 3
    // OTP_KEY_S  16  key  16 
    bool writeRandomOtpKey(int id = 3);
    //  OTP  id  key16 
    bool readOtpKey(int id, OTP_KEY_S *out);

private:
    int fd;
};

#endif // SECURE_BOOT_MANAGER_HPP