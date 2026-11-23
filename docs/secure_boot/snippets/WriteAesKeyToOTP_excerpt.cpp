void CChallenger::WriteAesKeyToOTP()
{
    /// XXX holy 2026-03-18
	// 兼容旧接口：实现下沉到 SecureBootManager，并避免每次启动重复写 OTP
    const char *kOtpMarkFile = "/mnt/mtd/CheckOTP";
    const int kOtpSlotId = 3;
    SecureBootManager sbm;
    if (!sbm.openDevice()) {
        printf("[OTP] open device failed, skip otp init\n");
        return;
    }

    OTP_KEY_S otp_key;
    memset(&otp_key, 0, sizeof(otp_key));
    if (!sbm.readOtpKey(kOtpSlotId, &otp_key)) {
        printf("[OTP] read key(id=%d) failed, skip otp write\n", kOtpSlotId);
        return;
    }

    printf("Read OTP key(before write) id=%d value:", otp_key.id);
    bool all_zero = true;
    for (int j = 0; j < 16; ++j) {
        if (((unsigned char)otp_key.key[j]) != 0x00) {
            all_zero = false;
        }
    }
    for (int j = 0; j < 16; ++j) {
        printf("%02x ", (unsigned char)otp_key.key[j]);
    }
    printf("\n");

    // 标记已存在且 key 非 0，直接跳过写入
    if (!all_zero && access(kOtpMarkFile, F_OK) == 0) {
        printf("[OTP] mark exists and key is not zero, skip writing\n");
        return;
    }

    // key 已非 0，即使缺少标记也不再重复写；补一个标记文件
    if (!all_zero) {
        FILE *mark = fopen(kOtpMarkFile, "w");
        if (mark != NULL) {
            fclose(mark);
            printf("[OTP] key already programmed, created mark file\n");
        } else {
            printf("[OTP] key already programmed, create mark file failed\n");
        }
        return;
    }

    if (!sbm.writeRandomOtpKey(kOtpSlotId)) {
        printf("[OTP] write random key failed, keep running without mark\n");
        return;
    }

    memset(&otp_key, 0, sizeof(otp_key));
    if (sbm.readOtpKey(kOtpSlotId, &otp_key)) {
        printf("Read OTP key(after write) id=%d value:", otp_key.id);
        for (int j = 0; j < 16; ++j) {
            printf("%02x ", (unsigned char)otp_key.key[j]);
        }
        printf("\n");
    }

    FILE *mark = fopen(kOtpMarkFile, "w");
    if (mark != NULL) {
        fclose(mark);
        printf("[OTP] write success, created mark file\n");
    } else {
        printf("[OTP] write success, create mark file failed\n");
    }
}
