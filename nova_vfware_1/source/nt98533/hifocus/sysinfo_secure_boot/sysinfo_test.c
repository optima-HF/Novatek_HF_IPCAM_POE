#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/ioctl.h>
#include <time.h>

#include "sysinfo.h"
#include "k_sysinfo.h"



#ifdef __cplusplus
extern "C" {
#endif /* End of #ifdef __cplusplus */

#define DEBUG_FPRINT_ENABLE 1

#if 0

#define DEBUG_FPRINT_LOGO(args...) \
    if (DEBUG_FPRINT_ENABLE) \
    { \
        printf("<DEBUG file %s, line %d>: ", __FILE__, __LINE__);   \
        printf(args);\
    }

#else

#define DEBUG_FPRINT_LOGO(args...) \
    if (DEBUG_FPRINT_ENABLE) \
    { \
        printf("<DEBUG file %s, line %d>: ", __FILE__, __LINE__);   \
        printf(args);\
        fflush(stdout); \
        usleep(100 * 1000); \
    }

#endif


int main( int argc, char **argv )
{
    int fd, i, ret;
    float temp = 0;
    int sec_en, enc_en, rsa_en, rsa_chk_en;
    SYSINFO_UID_S sysinfo_uid;
    SOC_OTP_S stSocOtp;
	#if 0
    ret = soc_read_temp( &temp );
    if ( 0 != ret )
    {
        printf( "chiptemp_read_value failed[%d]\n", ret );
        return ret;
    }
    printf( "temp = %f\n", temp );
	
    ret = soc_unique_id_read( &sysinfo_uid );
    if ( 0 != ret )
    {
        printf( "unique_id_read failed[%d]\n", ret );
        return ret;
    }

    {
        printf( "uid:%s\n", sysinfo_uid.uid );

        printf( "uid[hex]: " );
        for ( i = 0; i < sizeof( sysinfo_uid.uid ); i++ )
        {
            printf( "%#x ", sysinfo_uid.uid[i] );
        }
        printf( "\n\n" );
        fflush( stdout );
        usleep( 10 * 1000 );
    }
	#endif
    /*
        if ( ioctl( fd, SYSINFO_CMD_RTC_SET, NULL ) < 0 )
        {
            printf( "SYSINFO_CMD_RTC_SET fialed errno=%d\n", errno );
            if ( fd != -1 )
            {
                close( fd );
            }
            return -1;
        }
        DEBUG_FPRINT_LOGO("\n");

        struct tm ttm;
        if ( ioctl( fd, SYSINFO_CMD_RTC_GET, &ttm ) < 0 )
        {
            printf( "SYSINFO_CMD_RTC_GET fialed errno=%d\n", errno );
            if ( fd != -1 )
            {
                close( fd );
            }
            return 1;
        }
        else
        {
            printf( "getting rtc clock %d-%02d-%02d %02d:%02d:%02d\n",
                    ttm.tm_year + 1900, ttm.tm_mon + 1, ttm.tm_mday,
                    ttm.tm_hour, ttm.tm_min, ttm.tm_sec );
            time_t t = mktime( &ttm );
            char *cp = ctime( &t );
            printf( "%s\n", cp );
        }
    */

	

#if 1

	printf("==== set opt key now....\n");
	OTP_KEY_S otp_key;
    fd = open( SYSINFO_K_DEV, O_RDWR );
    if ( fd < 0 )
    {
        printf( "open %s failed!\n", SYSINFO_K_DEV );
        return TC_RET_EIO;
    }
	
    char key[][16] = {
                      {0x04, 0x03, 0x02, 0x01, 0x08, 0x07, 0x06, 0x05, 0x12, 0x11, 0x10, 0x09, 0x16, 0x15, 0x14, 0x13},
                      {0x24, 0xaa, 0x0d, 0x9b, 0xf1, 0xae, 0x31, 0xb4, 0x28, 0x51, 0xe4, 0xc4, 0xd1, 0x71, 0x1d, 0x1e},
                      {0x95, 0x4d, 0x81, 0xc5, 0x5a, 0xcc, 0x2b, 0xe5, 0xdd, 0xc8, 0x74, 0xc3, 0x9f, 0xaf, 0xcf, 0x5c}
                  };


    for ( i = 0; i < 3; i++ )
    {
        memset( &otp_key, 0, sizeof( otp_key ) );
        otp_key.id = i;
       

        memcpy( otp_key.key, key[i], sizeof( otp_key.key ) );

		{
			int j;
			printf( " i=%d keyId=%d keyValue:", i, otp_key.id);
			for ( j = 0; j < 16; j++ )
			{
				printf( "%02x ", otp_key.key[j]);
			}
			printf( "\n" );
		}
		fflush( stdout );
        //usleep( 50 * 1000 );
		
        if ( ioctl( fd, SYSINFO_CMD_OTP_SET, &otp_key ) < 0 )
        {
            printf( "SYSINFO_CMD_OTP_SET fialed errno=%d\n", errno );
            if ( fd != -1 )
            {
                close( fd );
            }
            return 1;
        }
        else
        {
            printf( "id=%d SYSINFO_CMD_OTP_SET ok\n", i );
        }
    }
	close( fd );
	
#endif
	printf("==== get opt key now....\n");
    ret = soc_otp_read( &stSocOtp );
    if ( 1 != ret )
    {
        printf( "soc_otp_read failed[%d]\n", ret );
        return ret;
    }

    for ( i = 0; i < 3; i++ )
    {
        int j;

        printf( " i=%d keyId=%d keyValue:", i, stSocOtp.key[i].id);
        for ( j = 0; j < 16; j++ )
        {
            printf( "%02x ", stSocOtp.key[i].key[j]);
        }
        printf( "\n" );
    }
#if 1
    fd = open( SYSINFO_K_DEV, O_RDWR );
    if ( fd < 0 )
    {
        printf( "open %s failed!\n", SYSINFO_K_DEV );
        return TC_RET_EIO;
    }
    printf("==== secure enable now....\n");
    if ( ioctl( fd, SYSINFO_CMD_SECURE_EN, NULL ) < 0 )
    {
        printf( "SYSINFO_CMD_SECURE_EN fialed errno=%d\n", errno );
        if ( fd != -1 )
        {
            close( fd );
        }
        return -1;
    }
    else
    {
        printf( "secure enable ok\n");
    }
    
    printf("==== data area encrypted now....\n");
    if ( ioctl( fd, SYSINFO_CMD_ENCRYPT_EN, NULL ) < 0 )
    {
        printf( "SYSINFO_CMD_ENCRYPT_EN fialed errno=%d\n", errno );
        if ( fd != -1 )
        {
            close( fd );
        }
        return -1;
    }
    else
    {
        printf( "data area encrypted ok\n");
    }
    
    printf("==== signature rsa now....\n");
    if ( ioctl( fd, SYSINFO_CMD_RSA_EN, NULL ) < 0 )
    {
        printf( "SYSINFO_CMD_RSA_EN fialed errno=%d\n", errno );
        if ( fd != -1 )
        {
            close( fd );
        }
        return -1;
    }
    else
    {
        printf( "signature rsa ok\n");
    }
    
    printf("==== signature rsa chksum now....\n");
    if ( ioctl( fd, SYSINFO_CMD_RSA_CHKSUM_EN, NULL ) < 0 )
    {
        printf( "SYSINFO_CMD_RSA_CHKSUM_EN fialed errno=%d\n", errno );
        if ( fd != -1 )
        {
            close( fd );
        }
        return -1;
    }
    else
    {
        printf( "signature rsa chksum ok\n");
    }

    printf("==== quary secure now....\n");
    if ( ioctl( fd, SYSINFO_CMD_QUARY_SECURE, &sec_en ) < 0 )
    {
        printf( "SYSINFO_CMD_QUARY_SECURE fialed errno=%d\n", errno );
        if ( fd != -1 )
        {
            close( fd );
        }
        return -1;
    }
    else
    {
        if(sec_en)
        {
            printf( "secure enable\n");
        }
        else
        {
            printf( "secure not enable\n");
        }
    }
    
    printf("==== quary data area encrypted now....\n");
    if ( ioctl( fd, SYSINFO_CMD_QUARY_ENCRYPT, &enc_en ) < 0 )
    {
        printf( "SYSINFO_CMD_QUARY_ENCRYPT fialed errno=%d\n", errno );
        if ( fd != -1 )
        {
            close( fd );
        }
        return -1;
    }
    else
    {
        if(enc_en)
        {
            printf( "data area encrypted enable\n");
        }
        else
        {
            printf( "data area encrypted not enable\n");
        }
    }
    
    printf("==== quary signature rsa now....\n");
    if ( ioctl( fd, SYSINFO_CMD_QUARY_RSA, &rsa_en ) < 0 )
    {
        printf( "SYSINFO_CMD_QUARY_RSA fialed errno=%d\n", errno );
        if ( fd != -1 )
        {
            close( fd );
        }
        return -1;
    }
    else
    {
        if(rsa_en)
        {
            printf( "signature rsa enable\n");
        }
        else
        {
            printf( "signature rsa not enable\n");
        }
    }
    
    printf("==== quary signature rsa chksum now....\n");
    if ( ioctl( fd, SYSINFO_CMD_QUARY_RSA_CHKSUM, &rsa_chk_en ) < 0 )
    {
        printf( "SYSINFO_CMD_QUARY_RSA_CHKSUM fialed errno=%d\n", errno );
        if ( fd != -1 )
        {
            close( fd );
        }
        return -1;
    }
    else
    {
        if(rsa_chk_en)
        {
            printf( "signature rsa chksum enable\n");
        }
        else
        {
            printf( "signature rsa chksum not enable\n");
        }
    }
#endif
    if ( fd != -1 )
    {
        close( fd );
    }
    return 1;
}


#ifdef __cplusplus
}
#endif /* End of #ifdef __cplusplus */
