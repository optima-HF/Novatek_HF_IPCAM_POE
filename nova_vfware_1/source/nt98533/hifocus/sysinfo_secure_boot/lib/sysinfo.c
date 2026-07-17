/******************************************************************************
Copyright (C), 2017-2027, tc. Co., Ltd
   gpio.c
  :  tuocang
email :  cheneg@tct-sh.com
  :  1.00
  :  2018-6-28
  :  sysinfo API

    <>          <>      <>    <>
            tuocang      2018-6-28     1.00      
******************************************************************************/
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
#include "sysinfo.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* End of #ifdef __cplusplus */

#define	ARRAY_LEN(x)	((int) (sizeof (x) / sizeof ((x) [0])))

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
TC_S32 soc_read_temp(float *pfTempValue)
{
    int fd;
    int temp = 0;

    fd = open( SYSINFO_K_DEV, O_RDWR );
    if ( fd < 0 )
    {
        printf( "open %s failed!\n", SYSINFO_K_DEV );
        return TC_RET_EIO;
    }

    if ( ioctl( fd, SYSINFO_CMD_TEMP_GET, &temp ) < 0 )
    {
        printf( "SYSINFO_CMD_TEMP_GET fialed errno=%d\n", errno );
        if ( fd != -1 )
        {
            close( fd );
        }
        return TC_RET_ERROR;
    }

    close( fd );

    printf( " == temp:%d\n", temp );
    *pfTempValue = temp;

    return TC_RET_OK;
}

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
TC_S32 soc_unique_id_read(SYSINFO_UID_S *pSocUid)
{
    int fd;
    SYSINFO_UID_S sysinfo_uid;

    if (!pSocUid)
    {
        printf( "pSocUid NULL\n" );
        return TC_RET_EINVAL;
    }

    fd = open( SYSINFO_K_DEV, O_RDWR );
    if ( fd < 0 )
    {
        printf( "open %s failed!\n", SYSINFO_K_DEV );
        return TC_RET_EIO;
    }

    //memset(&sysinfo_uid, 0, sizeof(sysinfo_uid));
    if ( ioctl( fd, SYSINFO_CMD_UID_GET, &sysinfo_uid ) < 0 )
    {
        printf( "SYSINFO_CMD_UID_GET fialed errno=%d\n", errno );
        if ( fd != -1 )
        {
            close( fd );
        }
        return TC_RET_ERROR;
    }

    memcpy(pSocUid->uid, sysinfo_uid.uid, sizeof(pSocUid->uid));

    close( fd );

    return TC_RET_OK;
}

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
TC_S32 soc_otp_read(SOC_OTP_S *pSocOtp)
{
    int fd, i=0;
    OTP_KEY_S otp_key;

    if (!pSocOtp)
    {
        printf( "pSocOtp NULL\n" );
        return TC_RET_EINVAL;
    }

    fd = open( SYSINFO_K_DEV, O_RDWR );
    if ( fd < 0 )
    {
        printf( "open %s failed!\n", SYSINFO_K_DEV );
        return TC_RET_EIO;
    }

    for ( i = 0; i < 3; i++ )
    {
        memset( &otp_key, 0, sizeof( OTP_KEY_S ) );
        otp_key.id = i ; 
		printf("SYSINFO_CMD_OTP_GET i=%d  otp_key.id =%d\n",i,otp_key.id);
        if ( ioctl( fd, SYSINFO_CMD_OTP_GET, &otp_key ) < 0 )
        {
            printf( "SYSINFO_CMD_OTP_GET fialed errno=%d\n", errno );
            if ( fd != -1 )
            {
                close( fd );
            }
            return TC_RET_ERROR;
        }

        memcpy(&pSocOtp->key[i], &otp_key, sizeof(otp_key));
    }

    close( fd );

    return TC_RET_OK;
}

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
TC_S32 soc_otp_write(SOC_OTP_S *pSocOtp)
{
    int fd, i;
    OTP_KEY_S otp_key;

    if (!pSocOtp)
    {
        printf( "pSocOtp NULL\n" );
        return TC_RET_EINVAL;
    }

    fd = open( SYSINFO_K_DEV, O_RDWR );
    if ( fd < 0 )
    {
        printf( "open %s failed!\n", SYSINFO_K_DEV );
        return TC_RET_EIO;
    }

    for ( i = 0; i < 3; i++ )
    {
        memset( &otp_key, 0, sizeof( OTP_KEY_S ) );
        memcpy(&otp_key,&pSocOtp->key[i], sizeof(otp_key));
        otp_key.id = i; // ID=0 

        if ( ioctl( fd, SYSINFO_CMD_OTP_SET, &otp_key ) < 0 )
        {
            printf( "SYSINFO_CMD_OTP_GET fialed errno=%d\n", errno );
            if ( fd != -1 )
            {
                close( fd );
            }
            return TC_RET_ERROR;
        }
    }

    close( fd );

    return TC_RET_OK;
}


#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */
