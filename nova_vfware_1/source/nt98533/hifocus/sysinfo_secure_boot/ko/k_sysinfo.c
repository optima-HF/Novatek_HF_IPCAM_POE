#include <linux/module.h>
#include <linux/miscdevice.h>
#include <plat/efuse_protected.h>
#include <linux/thermal.h>
#include <linux/rtc.h>
#include <linux/time.h>
#include <linux/spinlock.h>
#include <linux/delay.h>
#include <linux/uaccess.h>
#include <linux/gpio.h>
//#include <plat/adc_reg.h>

#include "k_sysinfo.h"

#define _DBG_PRINTK_LEVEL KERN_DEFAULT // KERN_DEBUG  // KERN_DEFAULT //KERN_DEBUG KERN_ERR
#define MIN_TMPER_VALUE (-40) //
#define MAX_TMPER_VALUE (120) //

#define NVT_AD_REG_BASE 0xfd260000
#define CALI_VDDADC 2700
#define CALI_OFFSET 0

static DEFINE_SEMAPHORE(sysinfo_lock);
//static spinlock_t  sysinfo_lock;

extern void k_efuse_power_mode_ctrl(int onoff);
static int sysinfo_1v8_gpio = 24;
static int sysinfo_1v8_gpio_requested;
module_param_named(efuse_1v8_gpio, sysinfo_1v8_gpio, int, 0644);
MODULE_PARM_DESC(efuse_1v8_gpio, "GPIO number for 1.8V efuse power control");

static inline void sysinfo_set_1v8_power(int on)
{
#if defined(SET_GPIO_BIT) && defined(PIN_1V8_POWER) && defined(High) && defined(Low)
	SET_GPIO_BIT(PIN_1V8_POWER, on ? High : Low);
	pr_info("sysinfo: set 1v8 power %s by SET_GPIO_BIT\n", on ? "HIGH" : "LOW");
#else
	int ret;

	if (!gpio_is_valid(sysinfo_1v8_gpio)) {
		pr_info("sysinfo: efuse_1v8_gpio is invalid, skip set %d\n", on);
		return;
	}

	if (!sysinfo_1v8_gpio_requested) {
		ret = gpio_request(sysinfo_1v8_gpio, "sysinfo_1v8_power");
		if (ret) {
			pr_err("sysinfo: request gpio %d failed (%d)\n", sysinfo_1v8_gpio, ret);
			return;
		}
		sysinfo_1v8_gpio_requested = 1;
	}

	ret = gpio_direction_output(sysinfo_1v8_gpio, on ? 1 : 0);
	if (ret) {
		pr_err("sysinfo: set gpio %d to %d failed (%d)\n", sysinfo_1v8_gpio, on ? 1 : 0, ret);
	} else {
		pr_info("sysinfo: set gpio %d to %s success\n", sysinfo_1v8_gpio, on ? "HIGH" : "LOW");
	}
#endif
}

static inline void sysinfo_efuse_power_mode_ctrl(int on)
{
	typeof(k_efuse_power_mode_ctrl) *power_ctrl;

	power_ctrl = symbol_get(k_efuse_power_mode_ctrl);
	if (power_ctrl) {
		power_ctrl(on ? 1 : 0);
		symbol_put(k_efuse_power_mode_ctrl);
		pr_info("sysinfo: k_efuse_power_mode_ctrl(%d) called\n", on ? 1 : 0);
	} else {
		pr_info("sysinfo: k_efuse_power_mode_ctrl symbol unavailable, skip set %d\n", on);
	}
}
#if 0
static int set_rtc_time( void )
{
    struct rtc_device *rtc;
    struct rtc_time tm;
    struct timespec64 to_set, now;
    int err = -ENODEV;

    rtc = rtc_class_open( CONFIG_RTC_SYSTOHC_DEVICE );
    if ( !rtc )
    {
        goto out_err;
    }

    if ( !rtc->ops || ( !rtc->ops->set_time && !rtc->ops->set_mmss64 &&
                        !rtc->ops->set_mmss ) )
    {
        goto out_close;
    }

    ktime_get_real_ts64( &now );
    set_normalized_timespec64( &to_set, now.tv_sec, now.tv_nsec + NSEC_PER_SEC / 2 );
    to_set.tv_nsec = 0;
    rtc_time64_to_tm( to_set.tv_sec, &tm );

    err = rtc_set_time( rtc, &tm );
    if ( err < 0 )
    {
        printk( KERN_ERR "%d,set rtc err=%d\n", __LINE__, err );
    }

out_close:
    rtc_class_close( rtc );
out_err:
    mdelay(50);

    return err;
}

static int get_rtc_time( struct tm *ptm )
{
    int err = -ENODEV;
    struct rtc_device *rtc;
    struct rtc_time ttm;

    if ( !ptm )
    {
        return -1;
    }

    rtc = rtc_class_open( CONFIG_RTC_HCTOSYS_DEVICE );
    if ( rtc == NULL )
    {
        printk( KERN_ERR "unable to open rtc device (%s)\n",
                CONFIG_RTC_HCTOSYS_DEVICE );
        goto err_open;
    }


    err = rtc_read_time( rtc, &ttm );
    if ( err )
    {
        printk( KERN_ERR "hctosys: unable to read the hardware clock\n" );
        goto err_read;

    }
	ptm->tm_year = ttm.tm_year;
	ptm->tm_mon  = ttm.tm_mon;
	ptm->tm_mday = ttm.tm_mday;
    ptm->tm_hour = ttm.tm_hour;
    ptm->tm_min  = ttm.tm_min;
    ptm->tm_sec  = ttm.tm_sec;
    ptm->tm_wday = ttm.tm_wday;
    ptm->tm_yday = ttm.tm_yday;
  
    printk( _DBG_PRINTK_LEVEL "getting rtc clock %d-%02d-%02d %02d:%02d:%02d\n",
            ttm.tm_year + 1900, ttm.tm_mon + 1, ttm.tm_mday,
            ttm.tm_hour, ttm.tm_min, ttm.tm_sec );

    printk( _DBG_PRINTK_LEVEL "wday %d yday %d isdst %d\n",
            ttm.tm_wday, ttm.tm_yday, ttm.tm_isdst );

err_read:
    rtc_class_close( rtc );

err_open:
    return err;
}
#endif
static int get_temperature( int *temp )
{
    int ret = -ENODEV;
    int tmp = 0;
    struct thermal_zone_device *tzd = NULL;

    if ( !temp )
    {
        return -1;
    }

    tzd = thermal_zone_get_zone_by_name( "nvt_thermal" );//"cpu_thermal" nvt_thermal
    if ( tzd == NULL )
    {
        printk( KERN_ERR "thermal_zone_get_zone_by_name fail\n" );
        return 0;
    }
    ret = thermal_zone_get_temp( tzd, &tmp );
    if ( ret < 0 )
    {
        printk( KERN_ERR "thermal_zone_get_temp fail,ret=%d\n", ret );
    }
    else
    {
        if (tmp <= MIN_TMPER_VALUE || tmp >= MAX_TMPER_VALUE)
        {
            printk( KERN_ERR "tmp=%d invailed\n", tmp);
            ret = -ENODEV;
        }
        else
        {
            *temp = tmp;
        }
    }

    return ret;
}

static int get_unique_id( char *uid )
{
    int ret = 0;
    int h = 0, l = 0;

    if ( !uid )
    {
        return -1;
    }

    ret = efuse_get_unique_id( &l, &h );
    if ( ret < 0 )
    {
        printk( KERN_ERR "unique ID[0x%08x][0x%08x] error\r\n", ( int )h, ( int )l );
    }
    else
    {
        sprintf( uid, "%08x%08x\n", h, l );
    }

    return ret;
}

// ;
#if 0
static int trans_xor_encrypt_data(UINT8 *data, UINT8 length)
{
    int i;
    int ret = 0;
    unsigned char trans_table[20];
    ret = get_unique_id(trans_table);

    if (NULL == data || 0 == length || length > 16 || ret < 0 )
    {
        printk( KERN_ERR "data=%p or length=%d invailed\n", data, length);
        return -1;
    }
    for (i = 0; i < length; i++)
    {
        if(data[i] != 0)
        	break;
    }
	if(i==length)	
	{
		return 0;
	}
    for (i = 0; i < length; i++)
    {
        data[i] ^= trans_table[i];
    }

    return 0;
}
#endif

static int set_opt_key( OTP_KEY_S *psysinfo_key )
{
    UINT8  	pKey[16];
    INT32	result;
    UINT32	key_set;

    if ( !psysinfo_key )
    {
        return -1;
    }
    if (psysinfo_key->id >= EFUSE_OTP_TOTAL_KEY_SET_FIELD || 
    	psysinfo_key->id < EFUSE_OTP_1ST_KEY_SET_FIELD )
    {
        printk( KERN_ERR "keyid=%d invailed\n", psysinfo_key->id);
        return -1;
    }

    sysinfo_set_1v8_power(0);
    sysinfo_efuse_power_mode_ctrl(0);
    mdelay(10);

	key_set = psysinfo_key->id;
    printk( _DBG_PRINTK_LEVEL "nvt_write_key => [%d]", key_set );
    memcpy( ( void * )pKey, psysinfo_key->key, 16 );
    //trans_xor_encrypt_data(pKey, sizeof(pKey));

    result = otp_write_key( key_set, pKey );
    if ( result < 0 )
    {
        printk( KERN_ERR " => fail [%d] \r\n", result );
    }
    else
    {
        printk( _DBG_PRINTK_LEVEL " => success\r\n" );
    }

    sysinfo_efuse_power_mode_ctrl(1);
    mdelay(10);

    sysinfo_set_1v8_power(1);
    return result;
}

static int get_opt_key( OTP_KEY_S *psysinfo_key )
{
    UINT8  	pKey[16];
    INT32	result;
    UINT32	key_set;

    if ( !psysinfo_key )
    {
        return -1;
    }
    if (psysinfo_key->id >= EFUSE_OTP_TOTAL_KEY_SET_FIELD || 
    	psysinfo_key->id < EFUSE_OTP_1ST_KEY_SET_FIELD )
    {
        printk( KERN_ERR "keyid=%d invailed\n", psysinfo_key->id);
        return -1;
    }

	key_set = psysinfo_key->id;
    printk( _DBG_PRINTK_LEVEL "nvt_read_key => [%d]", key_set );
    result = otp_read_key( key_set, pKey );
    if ( result < 0 )
    {
        printk( KERN_ERR " => fail [%d] \r\n", result );
    }
    else
    {
        printk( _DBG_PRINTK_LEVEL " => success\r\n" );
        printk( _DBG_PRINTK_LEVEL " => value:%02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x\r\n",
                 pKey[0], pKey[1], pKey[2], pKey[3],
                 pKey[4], pKey[5], pKey[6], pKey[7],
                 pKey[8], pKey[9], pKey[10], pKey[11],
                 pKey[12], pKey[13], pKey[14], pKey[15] );
        
       // trans_xor_encrypt_data(pKey, sizeof(pKey));
        memcpy( psysinfo_key->key, pKey, 16 );
    }

    return result;
}

static long int _sysinfo_ioctl( struct file *file, unsigned int cmd, unsigned long arg )
{
    int ret = 0;
    int tmp;
    int sec_en, enc_en, rsa_en, rsa_chk_en;
    SYSINFO_UID_S sysinfo_uid;
    //struct tm ttm1;
    OTP_KEY_S sysinfo_key;

    if ( SYSINFO_IOC_MAGIC != _IOC_TYPE( cmd ) )
    {
        printk( KERN_ERR "_sysinfo_ioctl cmd invalid!\n" );
        return -EINVAL;
    }

    down(&sysinfo_lock);

    switch ( _IOC_NR( cmd ) )
    {
        case _IOC_NR( SYSINFO_CMD_TEMP_GET ):
        {
            //printk( _DBG_PRINTK_LEVEL "SYSINFO_CMD_TEMP_GET\n" );mdelay(50);
            ret = get_temperature( &tmp );
            if ( ret == 0 )
            {
                //printk("temp=%d\n",tmp);
                if ( copy_to_user( ( int * )arg, &tmp, sizeof(tmp) ) )
                {
                    printk( KERN_ERR "%d: copy_to_user failed\n", __LINE__ );
                    ret = -1;
                    goto exit;
                }
            }

            break;
        }

        case _IOC_NR( SYSINFO_CMD_UID_GET ):
        {
            //printk( _DBG_PRINTK_LEVEL "SYSINFO_CMD_UID_GET\n" );
            memset(&sysinfo_uid, 0, sizeof(sysinfo_uid));
            ret = get_unique_id( sysinfo_uid.uid );
            if ( ret == 0 )
            {
                //printk("uid=%s,%d\n",sysinfo_uid.uid,sizeof(SYSINFO_UID_S));
                if ( copy_to_user( ( SYSINFO_UID_S __user * )arg, &sysinfo_uid, sizeof( SYSINFO_UID_S ) ) )
                {
                    printk( KERN_ERR "%d: copy_to_user failed\n", __LINE__ );
                    ret = -1;
                    goto exit;
                }
            }

            break;
        }
#if 0
        case _IOC_NR( SYSINFO_CMD_RTC_SET ):
        {
            printk( _DBG_PRINTK_LEVEL "SYSINFO_CMD_RTC_SET\n" );
            ret = set_rtc_time();

            break;
        }

        case _IOC_NR( SYSINFO_CMD_RTC_GET ):
        {
            printk( _DBG_PRINTK_LEVEL "SYSINFO_CMD_RTC_GET\n" );
            ret = get_rtc_time( &ttm1 );
            if ( ret == 0 )
            {
                //printk("uid=%s,%d\n",sysinfo_uid.uid,sizeof(SYSINFO_UID_S));
                if ( copy_to_user( ( struct tm __user * )arg, &ttm1, sizeof( struct tm ) ) )
                {
                    printk( KERN_ERR "%d: copy_to_user failed\n", __LINE__ );
                    ret = -1;
                    goto exit;
                }
            }

            break;
        }
#endif
        case _IOC_NR( SYSINFO_CMD_OTP_GET ):
        {
            printk( _DBG_PRINTK_LEVEL "SYSINFO_CMD_OTP_GET\n" );
            if ( copy_from_user( &sysinfo_key, ( OTP_KEY_S __user * )arg, sizeof( OTP_KEY_S ) ) )
            {
                printk( KERN_ERR "%d: copy_from_user failed\n", __LINE__ );
                ret = -1;
                goto exit;
            }
			printk(_DBG_PRINTK_LEVEL "sysinfo_key.id=%d\n",sysinfo_key.id);
            ret = get_opt_key( &sysinfo_key );
            if ( ret == 0 )
            {
                //printk("uid=%s,%d\n",sysinfo_uid.uid,sizeof(SYSINFO_UID_S));
                if ( copy_to_user( ( OTP_KEY_S __user * )arg, &sysinfo_key, sizeof( OTP_KEY_S ) ) )
                {
                    printk( KERN_ERR "%d: copy_to_user failed\n", __LINE__ );
                    ret = -1;
                    goto exit;
                }
            }

            break;
        }

        case _IOC_NR( SYSINFO_CMD_OTP_SET ):
        {
            printk(_DBG_PRINTK_LEVEL "SYSINFO_CMD_OTP_SET\n" );
            if ( copy_from_user( &sysinfo_key, ( OTP_KEY_S __user * )arg, sizeof( OTP_KEY_S ) ) )
            {
                printk( KERN_ERR "%d: copy_from_user failed\n", __LINE__ );
                ret = -1;
                goto exit;
            }

            ret = set_opt_key( &sysinfo_key );

            break;
        }

        case _IOC_NR( SYSINFO_CMD_HARD_VER):
        {
            printk(_DBG_PRINTK_LEVEL "SYSINFO_CMD_HARD_VER\n" );
            /*
            ret = get_version( &ver );
            if ( ret == 0 )
            {
                printk(_DBG_PRINTK_LEVEL "ver=%d\n",ver);
                if ( copy_to_user( ( int * )arg, &ver, 4 ) )
                {
                    printk( KERN_ERR "%d: copy_to_user failed\n", __LINE__ );
                    ret = -1;
                    goto exit;
                }
            }*/

            ret = 0;
            break;
        }

        case _IOC_NR( SYSINFO_CMD_SECURE_EN ):
        {
            printk( _DBG_PRINTK_LEVEL "SYSINFO_CMD_SEC_EN\n" );
            ret = otp_secure_en();

            break;
        }

        case _IOC_NR( SYSINFO_CMD_ENCRYPT_EN ):
        {
            printk( _DBG_PRINTK_LEVEL "SYSINFO_CMD_ENC_EN\n" );
            ret = otp_data_area_encrypt_en();

            break;
        }

        case _IOC_NR( SYSINFO_CMD_RSA_EN ):
        {
            printk( _DBG_PRINTK_LEVEL "SYSINFO_CMD_RSA_EN\n" );
            ret = otp_signature_rsa_en();

            break;
        }

        case _IOC_NR( SYSINFO_CMD_RSA_CHKSUM_EN ):
        {
            printk( _DBG_PRINTK_LEVEL "SYSINFO_CMD_RSA_CHK_EN\n" );
            ret = otp_signature_rsa_chksum_en();

            break;
        }
        case _IOC_NR( SYSINFO_CMD_EFUSE_PWR_CTRL ):
        {
            int onoff = 0;
            printk(_DBG_PRINTK_LEVEL "SYSINFO_CMD_EFUSE_PWR_CTRL\n");
            if (copy_from_user(&onoff, (int __user *)arg, sizeof(onoff)))
            {
                printk(KERN_ERR "%d: copy_from_user failed\n", __LINE__);
                ret = -1;
                goto exit;
            }
            sysinfo_efuse_power_mode_ctrl(onoff ? 1 : 0);
            ret = 0;
            break;
        }

        case _IOC_NR( SYSINFO_CMD_QUARY_SECURE ):
        {
            printk( _DBG_PRINTK_LEVEL "SYSINFO_CMD_QUARY_SECURE\n" );
            sec_en = is_secure_enable();
            //printk("sec_en=%d\n",sec_en);
            if ( copy_to_user( ( int * )arg, &sec_en, sizeof(sec_en) ) )
            {
                printk( KERN_ERR "%d: copy_to_user failed\n", __LINE__ );
                ret = -1;
                goto exit;
            }
            break;
        }

        case _IOC_NR( SYSINFO_CMD_QUARY_ENCRYPT ):
        {
            printk( _DBG_PRINTK_LEVEL "SYSINFO_CMD_QUARY_ENCRYPT\n" );
            enc_en = is_data_area_encrypted();
            //printk("enc_en=%d\n",enc_en);
            if ( copy_to_user( ( int * )arg, &enc_en, sizeof(enc_en) ) )
            {
                printk( KERN_ERR "%d: copy_to_user failed\n", __LINE__ );
                ret = -1;
                goto exit;
            }
            break;
        }

        case _IOC_NR( SYSINFO_CMD_QUARY_RSA ):
        {
            printk( _DBG_PRINTK_LEVEL "SYSINFO_CMD_QUARY_RSA\n" );
            rsa_en = is_signature_rsa();
            //printk("rsa_en=%d\n",rsa_en);
            if ( copy_to_user( ( int * )arg, &rsa_en, sizeof(rsa_en) ) )
            {
                printk( KERN_ERR "%d: copy_to_user failed\n", __LINE__ );
                ret = -1;
                goto exit;
            }
            break;
        }

        case _IOC_NR( SYSINFO_CMD_QUARY_RSA_CHKSUM ):
        {
            printk( _DBG_PRINTK_LEVEL "SYSINFO_CMD_QUARY_RSA_CHKSUM\n" );
            rsa_chk_en = is_signature_rsa_chsum_enable();
            //printk("rsa_chk_en=%d\n",rsa_chk_en);
            if ( copy_to_user( ( int * )arg, &rsa_chk_en, sizeof(rsa_chk_en) ) )
            {
                printk( KERN_ERR "%d: copy_to_user failed\n", __LINE__ );
                ret = -1;
                goto exit;
            }
            break;
        }

        default:
        {
            printk( KERN_ERR "%d: invalid ioctl command!\n", __LINE__ );
            ret = -EINVAL;
            break;
        }
    }

exit:

    up( &sysinfo_lock );

    return ret;
}

static int _sysinfo_open( struct inode *inode, struct file *filp )
{
    return 0;
}

static int _sysinfo_close( struct inode *inode, struct file *filp )
{
    return 0;
}

static struct file_operations sysinfo_fops =
{
    .owner          = THIS_MODULE,
    .unlocked_ioctl = _sysinfo_ioctl,
    .open           = _sysinfo_open,
    .release        = _sysinfo_close,
};
static struct miscdevice sysinfo_dev =
{
    .minor  = MISC_DYNAMIC_MINOR,
    .name   = SYSINFO_K_NAME,
    .fops   = &sysinfo_fops,
};
static int __init _sysinfo_init( void )
{
    int ret;
    ret = misc_register( &sysinfo_dev );
    if ( 0 != ret )
    {
        printk( KERN_ERR "misc_register err. ret=%d\n", ret );
        return -1;
    }

    printk( _DBG_PRINTK_LEVEL "k_sysinfo init OK.\n" );
    return 0;
}

static void __exit _sysinfo_exit( void )
{
    misc_deregister( &sysinfo_dev );
    printk( _DBG_PRINTK_LEVEL "k_sysinfo device exit!\n" );
}

module_init( _sysinfo_init );
module_exit( _sysinfo_exit );

MODULE_VERSION( "1.0.0" );
MODULE_AUTHOR( "tct <sales@tct-sh.com>" );
MODULE_DESCRIPTION( "sysinfo driver" );
MODULE_LICENSE( "GPL" );
