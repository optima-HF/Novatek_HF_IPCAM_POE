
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

source /etc/profile

print_boot_logo

hostname HF

mount -t jffs2 /dev/mtdblock7 /mnt/mtd

# SD FAT repair requested by ipcam before the auto-maintenance reboot: needs the RAM daemon/ipcam use later
if [ -f /mnt/mtd/SdFsckReq ] && [ -x /mnt/custom/sd_fsck.sh ]; then
	/mnt/custom/sd_fsck.sh
fi
if [ -x /mnt/custom/load_sensor.sh ]; then
	/mnt/custom/load_sensor.sh
fi

random_mac=$(/mnt/custom/random_mac.sh /mnt/mtd/mac.txt)
echo "get random mac:$random_mac"
rm /mnt/mtd/FacInfo
ifconfig eth0 down;ifconfig eth0 hw ether $random_mac;ifconfig eth0 up;ifconfig eth0 192.168.3.199;route add default gw 192.168.3.1

if [ -x /mnt/custom/macpwd ]; then
	/mnt/custom/macpwd
fi

killall -9 daemon

### aes 密钥写入依赖 /dev/sysinfo，由 ksysinfo.ko 创建
if [ -f /mnt/custom/ksysinfo.ko ]; then
	echo "insmod /mnt/custom/ksysinfo.ko"
	insmod /mnt/custom/ksysinfo.ko
	echo "insmod ksysinfo.ko ret=$?"
else
	echo "ksysinfo.ko not found, /dev/sysinfo will be missing"
fi

if [ -x /mnt/mtd/start.sh ]; then
	/mnt/mtd/start.sh
	exit
fi


cd -

if [ ! -d /mnt/mtd/Config ]; then
	mkdir /mnt/mtd/Config
fi

if [ ! -d /mnt/mtd/Config/resolv.conf ]; then
	touch /mnt/mtd/Config/resolv.conf
fi
env

chmod 0777 /var/ -R

if [ ! -e /var/run/wpa_supplicant ]; then
	mkdir -p /var/run/wpa_supplicant
fi

if [ ! -e /mnt/mtd/Config/wpa_supplicant.conf ]; then
	cp -r /mnt/custom/Config/wpa_supplicant.conf /mnt/mtd/Config/wpa_supplicant.conf
	udhcpc -i eth2&
fi

ifconfig eth2 up   #sta port
ifconfig eth2 0.0.0.0

if [ -f /bin/wpa_supplicant ]; then
	wpa_supplicant -Dnl80211 -ieth2 -c /mnt/mtd/Config/wpa_supplicant.conf &
fi

cp /mnt/custom/devinfo /var/

if [ ! -e /mnt/mtd/Config/shadow ] && [ -f /mnt/custom/shadow ]; then
	cp /mnt/custom/shadow /mnt/mtd/Config/shadow
fi

daemon &
sleep 2

if [ ! -e /mnt/mtd/dropbear_rsa_host_key ]; then
	/bin/dropbearkey -t rsa -f /mnt/mtd/dropbear_rsa_host_key
	echo "Create /mnt/mtd/dropbear_rsa_host_key"
	sleep 4
fi

isp_demon &
ipcam &
sleep 3




