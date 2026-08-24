
#sleep 2

print_boot_logo()
{
	echo "========================================"
	echo "        .--.      .--."
	echo "     .-(    )----(    )-."
	echo "    (___.__)      (___.__)"
	echo ""
	echo "========================================"
}

set_gpio()
{
    if [ ! -d "/sys/class/gpio/gpio$1" ]; then
        echo $1 > /sys/class/gpio/export
        echo out > /sys/class/gpio/gpio$1/direction
    fi

    echo $2 > /sys/class/gpio/gpio$1/value
}

#IR led

#speak
set_gpio 6 0
set_gpio 7 0
set_gpio 68 1


sleep 1
echo 2 > /proc/sys/kernel/randomize_va_space
#telnetd&
source /etc/profile

print_boot_logo

hostname HF

#ubiattach -m 7 -d 1 /dev/ubi_ctrl 
#ubimkvol /dev/ubi1 -N  mtd -m  	
#mount -t ubifs /dev/ubi1_0 /mnt/mtd

mount -t jffs2 /dev/mtdblock7 /mnt/mtd

#/mnt/custom/update_gaia.sh
#IQ_PATH="/mnt/mtd/gaia.json"
#if [ ! -f $IQ_PATH ];then
#	IQ_PATH="/bin/gaia.json"
#fi
#/bin/gaia -c $IQ_PATH&

# random MAC address
random_mac=$(/mnt/custom/random_mac.sh /mnt/mtd/mac.txt)
echo "get random mac:$random_mac"
# remove FacInfo so random MAC applies; encrypted MAC used later if present
rm /mnt/mtd/FacInfo
ifconfig eth0 down;ifconfig eth0 hw ether $random_mac;ifconfig eth0 up;ifconfig eth0 192.168.3.199;route add default gw 192.168.3.1

killall -9 daemon

if [ -x /mnt/mtd/start.sh ]; then
	/mnt/mtd/start.sh
	exit
fi

#cd /lib/modules/5.4.289/extra
#if [ -f "at24.ko" ];then
#	echo "insmod at24.ko"
#	insmod at24.ko
#fi

### XXX holy 2026-03-17
### AES key read requires ksysinfo.ko
# cd /lib/modules/kdrv_sysinfo
# if [ -f "ksysinfo.ko" ];then
# 	echo "insmod ksysinfo.ko"
# 	insmod ksysinfo.ko
# fi


cd -
#STenu=$(awk '/SensorType=/' /mnt/custom/sensortype.ini)
#if [ $STenu == "SensorType=sc2237" ]; then
#	SENSOR=sc2237;
#elif grep -i "sc2237" /dev/mtdblock6 ; then
#	SENSOR=sc2237;
#	echo "SensorType=sc2237" > /mnt/custom/sensortype.ini
#else
#	echo -e "\e[31mno SensorType"STenu", use sc2237\e[0m"
#	SENSOR=sc2237;
#fi

#echo $SENSOR;

if [ ! -d /mnt/mtd/Config ]; then
	mkdir /mnt/mtd/Config
fi

if [ ! -d /mnt/mtd/Config/resolv.conf ]; then
	touch /mnt/mtd/Config/resolv.conf
fi
env


#unlzma /usr/bin/ipcam.lzma /var/
chmod 0777 /var/ -R

if [ ! -e /var/run/wpa_supplicant ]; then
	mkdir -p /var/run/wpa_supplicant
fi

if [ ! -e /mnt/mtd/Config/wpa_supplicant.conf ]; then
	cp -r /mnt/custom/Config/wpa_supplicant.conf /mnt/mtd/Config/wpa_supplicant.conf
	udhcpc -i eth2&
fi
#if [ ! -e /var/run/hostapd/ ]; then
#	mkdir /var/run/hostapd/
#fi
ifconfig eth2 up   #sta port
#ifconfig eth5 up   #ap port 
ifconfig eth2 0.0.0.0
#ifconfig eth5 0.0.0.0
#ulimit -c 25600
#echo "/var/core-%t" >/proc/sys/kernel/core_pattern

if [ -f /bin/wpa_supplicant ]; then
	wpa_supplicant -Dnl80211 -ieth2 -c /mnt/mtd/Config/wpa_supplicant.conf &
fi

#cp /mnt/mtd/Config/appweb.conf /var/
cp /mnt/custom/devinfo /var/

if [ ! -e /mnt/mtd/Config/shadow ] && [ -f /mnt/custom/shadow ]; then
	cp /mnt/custom/shadow /mnt/mtd/Config/shadow
fi


(
exec 1>&3 2>&4
uart_ctl&
sleep 1
daemon &
sleep 2

#if [ ! -e /mnt/mtd/dropbear_rsa_host_key ]; then
#	/bin/dropbearkey -t rsa -f /mnt/mtd/dropbear_rsa_host_key
#	echo "Create /mnt/mtd/dropbear_rsa_host_key"
#	sleep 4
#fi

isp_demon &
ipcam &
sleep 3

/mnt/custom/macpwd  > /dev/null &
)&

count=1
restored=0
while :; do
    ps | grep -E '(^|\s)-sh(\s|$)' | grep -v grep > /tmp/detect.log 
    if [ $? -eq 0 ] && [ $restored -eq 0 ]; then
        if [ -e /dev/console ]; then
            exec 1>&3 2>&4
            echo "Restored output to /dev/console"
			echo 1 > /var/output_mode
            restored=1
			exit 0
        fi
    fi
done






