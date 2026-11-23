#ifndef ONVIF_PASSWORD_POLICY_H
#define ONVIF_PASSWORD_POLICY_H

#ifdef __cplusplus
extern "C" {
#endif

/*
 *  Web 
 *  1“” SetUser  Password 
 *  0
 */
int onvif_password_meets_device_policy(const char *pwd);

#ifdef __cplusplus
}
#endif

#endif
