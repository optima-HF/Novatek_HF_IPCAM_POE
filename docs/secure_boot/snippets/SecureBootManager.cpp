#include "Functions/SecureBootManager.h"
#include "safec.h"

// -------------------- SecureBootManager 类实现 --------------------
SecureBootManager::SecureBootManager() : fd(-1) {}

SecureBootManager::~SecureBootManager() {
    if (fd >= 0) close(fd);
}

bool SecureBootManager::openDevice() {
    fd = ::open(SYSINFO_K_DEV, O_RDWR);
    if (fd < 0) {
        perror("open SYSINFO_K_DEV failed");
        return false;
    }
    printf("Opened device fd=%d\n", fd);
    return true;
}
bool SecureBootManager::writeRandomOtpKey(int id) {
    unsigned char aesKey[32] = {0};
    unsigned char aesIv[16] = {0};
    int read_len = 0;

    int rndFd = ::open("/dev/hwrng", O_RDONLY);
    if (rndFd < 0) {
        printf("%s %d Failed to get random numbers, open hwrng err\n", __func__, __LINE__);
        return false;
    }

    read_len = read(rndFd, aesKey, sizeof(aesKey));
    if (read_len != (int)sizeof(aesKey)) {
        printf("%s %d Failed to get random numbers, read aesKey err (len=%d)\n",
               __func__, __LINE__, read_len);
        close(rndFd);
        return false;
    }

    read_len = read(rndFd, aesIv, sizeof(aesIv));
    if (read_len != (int)sizeof(aesIv)) {
        printf("%s %d Failed to get random numbers, read aesIv err (len=%d)\n",
               __func__, __LINE__, read_len);
        close(rndFd);
        return false;
    }
    close(rndFd);

    int localFd = fd;
    if (localFd < 0) {
        localFd = ::open(SYSINFO_K_DEV, O_RDWR);
        if (localFd < 0) {
            perror("open SYSINFO_K_DEV failed in writeRandomOtpKey");
            return false;
        }
    }

    OTP_KEY_S otp_key;
    memset(&otp_key, 0, sizeof(otp_key));
    otp_key.id = id;
    memcpy_s(otp_key.key, sizeof(otp_key.key), aesKey, sizeof(otp_key.key));

    int pwrOn = 1;
    int pwrOff = 0;
    int pwrRet = ioctl(localFd, SYSINFO_CMD_EFUSE_PWR_CTRL, &pwrOn);
    if (pwrRet != 0) {
        printf("writeRandomOtpKey: SYSINFO_CMD_EFUSE_PWR_CTRL(on) failed, ret=%d errno=%d\n",
               pwrRet, errno);
    }
    int ret = ioctl(localFd, SYSINFO_CMD_OTP_SET, &otp_key);
    pwrRet = ioctl(localFd, SYSINFO_CMD_EFUSE_PWR_CTRL, &pwrOff);
    if (pwrRet != 0) {
        printf("writeRandomOtpKey: SYSINFO_CMD_EFUSE_PWR_CTRL(off) failed, ret=%d errno=%d\n",
               pwrRet, errno);
    }
    if (ret != 0) {
        printf("writeRandomOtpKey: SYSINFO_CMD_OTP_SET id=%d failed, ret=%d errno=%d\n",
               otp_key.id, ret, errno);
        if (localFd != fd) close(localFd);
        return false;
    }

    if (localFd != fd) close(localFd);
    printf("Random OTP key written success, id=%d\n", otp_key.id);
    return true;
}

bool SecureBootManager::readOtpKey(int id, OTP_KEY_S *out) {
    if (!out) return false;

    int localFd = fd;
    if (localFd < 0) {
        localFd = ::open(SYSINFO_K_DEV, O_RDWR);
        if (localFd < 0) {
            perror("open SYSINFO_K_DEV failed in readOtpKey");
            return false;
        }
    }

    OTP_KEY_S otp_key;
    memset(&otp_key, 0, sizeof(otp_key));
    otp_key.id = id;

    int ret = ioctl(localFd, SYSINFO_CMD_OTP_GET, &otp_key);
    if (ret != 0) {
        printf("readOtpKey: SYSINFO_CMD_OTP_GET id=%d failed, ret=%d errno=%d\n",
               otp_key.id, ret, errno);
        if (localFd != fd) close(localFd);
        return false;
    }

    memcpy_s(out, sizeof(otp_key), &otp_key, sizeof(otp_key));
    if (localFd != fd) close(localFd);
    return true;
}
