#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/ioctl.h>
#include <time.h>

#include "k_sysinfo.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* End of #ifdef __cplusplus */
typedef int TC_S32;

#define TC_RET_EINVAL (-1)
#define TC_RET_ERROR (-1)
#define TC_RET_EIO    (0)
#define TC_RET_OK   1


typedef struct _SOC_OTP_S
{
	OTP_KEY_S key[5];
}SOC_OTP_S;



/************************************************************
:  soc_read_temp
    :  cpu 
:
:
:  pfTempValue    
:  
:    0 
       -1

    <>          <>       <>
             tuocang      2018-6-27     
***********************************************************/
TC_S32 soc_read_temp(float *pfTempValue);

/************************************************************
:  soc_unique_id_read
    :  ID
:
:
:  pSocUid
:  
:    0 
       -1

    <>          <>       <>
             tuocang      2018-6-27     
***********************************************************/
TC_S32 soc_unique_id_read(SYSINFO_UID_S *pSocUid);



/************************************************************
:  soc_otp_read
    :  otp
:
:
:  pSocOtp
:  
:    0 
       -1

    <>          <>       <>
             tuocang      2018-6-27     
***********************************************************/
TC_S32 soc_otp_read(SOC_OTP_S *pSocOtp);


/************************************************************
:  soc_otp_write
    :  otp
:
:
:  pSocOtp
:  
:    0 
       -1

    <>          <>       <>
             tuocang      2018-6-27     
***********************************************************/
TC_S32 soc_otp_write(SOC_OTP_S *pSocOtp);


#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

