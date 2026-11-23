#!/bin/sh
# Load the sensor KO named by SENSORTYPE.
# Each pack contains only that product's KO (6MP=SC635HAI, 8MP=SC835HAI, 4MP=SC485SL).
# Prefer /mnt/mtd/sysConfig (SETMODULE / SD model.txt); if missing, fall back
# to pack default /mnt/custom/sysConfig (read only, do not copy).

LOG() { echo "[load_sensor] $*" >&2; }

is_loaded() {
	lsmod 2>/dev/null | grep -q "^$1 "
}

read_sensortype() {
	_f=/mnt/mtd/sysConfig
	if [ ! -f "${_f}" ]; then
		_f=/mnt/custom/sysConfig
		if [ ! -f "${_f}" ]; then
			LOG "no /mnt/mtd/sysConfig and no /mnt/custom/sysConfig, skip"
			return 1
		fi
		LOG "no factory sysConfig, use ${_f}"
	fi
	_st=$(sed -n 's/^SENSORTYPE=//p' "${_f}" | sed 's/\r$//' | sed -n '1p')
	if [ -z "${_st}" ]; then
		LOG "${_f} has no SENSORTYPE, skip"
		return 1
	fi
	LOG "SENSORTYPE=${_st} from ${_f}"
	echo "${_st}"
	return 0
}

KERVER=$(cat /proc/version 2>/dev/null | awk -F'version ' '{print $2}' | awk '{print $1}')
[ -n "${KERVER}" ] || KERVER="5.10.168"

ST=$(read_sensortype) || exit 0
MOD=""
SEN_DIR=""
CFG=""
case "${ST}" in
	SC635HAI)
		MOD=nvt_sen_sc635hai
		SEN_DIR=sen_sc635hai
		CFG=/mnt/app/sensor/sen_sc635hai_533.cfg
		;;
	SC835HAI)
		MOD=nvt_sen_sc835hai
		SEN_DIR=sen_sc835hai
		CFG=/mnt/app/sensor/sen_sc835hai_533.cfg
		;;
	SC485SL)
		MOD=nvt_sen_sc485sl
		SEN_DIR=sen_sc485sl
		CFG=/mnt/app/sensor/sen_sc485sl_533.cfg
		;;
	*)
		LOG "unknown SENSORTYPE='${ST}', skip"
		exit 0
		;;
esac

for other in nvt_sen_sc635hai nvt_sen_sc835hai nvt_sen_sc485sl; do
	if [ "${other}" != "${MOD}" ] && is_loaded "${other}"; then
		LOG "rmmod ${other} (want ${MOD})"
		rmmod "${other}" || {
			LOG "rmmod ${other} failed"
			exit 1
		}
	fi
done

if is_loaded "${MOD}"; then
	LOG "${MOD} already loaded"
	exit 0
fi

load_ok=0
if [ -f "${CFG}" ]; then
	LOG "modprobe ${MOD} sen_cfg_path=${CFG}"
	if modprobe "${MOD}" "sen_cfg_path=${CFG}"; then
		load_ok=1
	fi
else
	LOG "cfg missing: ${CFG}"
	if modprobe "${MOD}"; then
		load_ok=1
	fi
fi

if [ "${load_ok}" != "1" ]; then
	KO="/lib/modules/${KERVER}/hdal/${SEN_DIR}/${MOD}.ko"
	if [ -f "${KO}" ]; then
		LOG "insmod ${KO}"
		if [ -f "${CFG}" ]; then
			insmod "${KO}" "sen_cfg_path=${CFG}" && load_ok=1
		else
			insmod "${KO}" && load_ok=1
		fi
	fi
fi

if [ "${load_ok}" != "1" ]; then
	LOG "failed to load ${MOD}"
	exit 1
fi

LOG "${MOD} loaded"
exit 0
