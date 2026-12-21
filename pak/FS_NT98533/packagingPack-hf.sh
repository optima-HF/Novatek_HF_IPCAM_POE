#!/bin/bash
# NT98533 HiFocus
# :
#   SC635HAI_6MP   — 6MP, default
#   SC835HAI_8MP   — 8MP;
#   SC485SL_4MP    — 4MP
# eg: HF_PRODUCT=SC835HAI_8MP ./packagingPack-hf.sh

BASE_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
PROJ_ROOT=$(cd "${BASE_DIR}/.." && pwd)
REPO_ROOT=$(cd "${BASE_DIR}/../.." && pwd)
IPCAM_DIR="${REPO_ROOT}/vfware/demo/IPC_NT98533HIFOCUS"
HF_SRC="${BASE_DIR}/source/nt98533/hifocus"
HF_IMG="${HF_SRC}/images"
PakPath="${BASE_DIR}/pak"
KO_VER="5.10.168"

: "${HF_PRODUCT:=SC635HAI_6MP}"

# version
Major_V="01"
Sub_V="36"
SoCDetail="0"
Vendor="03"

FirmwareType="1"  # 1: release  2: Testing  3: Debug
SSH_ENABLE=1	# 1= dropbear/dropbearkey；0= no SSH
ONLINE_SIGN=1 
IMG_TYPE=1

# Vault IPL_CUST: https://hfbaoserver.com:8200/v1/Novatek_Nt98533/sign/IPL_CUST/sha2-256
VAULT_TOKEN="${VAULT_TOKEN:-s.k5GrHi44CGkzYbMlPvgnh1VD}"
SIGNED_FILE_SH="${BASE_DIR}/build_rootfs_hf/signed_file.sh"

VERIFY_PUBKEY="${HF_SRC}/verity_key0.pem"
VERSION_COUNTER_FILE="${BASE_DIR}/.pack_sub_version"

# ---------------------------------------------------------------------------
# helpers
# ---------------------------------------------------------------------------

fix_proj_perms() {
	local root="${1:-${PROJ_ROOT}}"
	if [ ! -d "${root}" ]; then
		echo -e "\e[31m[PACK] project root not found: ${root}\e[0m"
		return 1
	fi
	echo "[PACK] chmod 777 -R ${root}"
	chmod 777 -R "${root}" || echo -e "\e[33m[PACK] chmod 777 warning (some files not owned by $(id -un))\e[0m"
}

safe_rm() {
	[ -e "$1" ] && rm -rf "$1" || true
}

# usage: safe_cp <src> <dst> [cp args...]
safe_cp() {
	local src="$1"
	local dst="$2"
	shift 2
	if [ -e "${src}" ]; then
		cp "$@" "${src}" "${dst}"
	else
		echo "skip cp (not exist): ${src}" 
		exit 0
	fi
}

safe_cd() {
	if [ -d "$1" ]; then
		cd "$1" || exit 1
		return 0
	fi
	echo "skip cd (not exist): $1" >/dev/null
	return 1
}

get_line() {
	sed -n -e "/$1/=" "$2"
}

die() {
	echo -e "\e[31m[PACK] $*\e[0m" >&2
	exit 1
}

# ---------------------------------------------------------------------------
# product / version
# ---------------------------------------------------------------------------

SEN_RUNTIME_LOAD=0
SEN_KO_LIST=""
SEN_CFG_LIST=""
PCB_BOARD_4MP="SW_-52X55_I4X_N11S17_V2"
PCB_BOARD_6_8MP="XR_50X56_I6X_N11S18_V1"

case "${HF_PRODUCT}" in
	SC485SL_4MP)
		SENSORTYPE="SC485SL"
		PRODUCT_NAME="WJA_HOME_NOVATEK98533_SC485SL_4MP"
		ISP_CFG_KEEP="isp_sc485sl_0.cfg"
		ISP_CFG_SRC="${HF_SRC}/resources/sensor_cfg/isp_sc485sl_0.cfg"
		PCB_BOARD="${PCB_BOARD_4MP}"
		PACK_FAMILY="4MP"
		;;
	SC635HAI_6MP)
		SENSORTYPE="SC635HAI"
		PRODUCT_NAME="WJA_HOME_NOVATEK98533_SC635HAI_6MP"
		ISP_CFG_KEEP="isp_os02k10_0.cfg"
		ISP_CFG_SRC=""
		SEN_RUNTIME_LOAD=1
		SEN_KO_LIST="sen_sc635hai:nvt_sen_sc635hai.ko"
		SEN_CFG_LIST="sen_sc635hai_533.cfg"
		PCB_BOARD="${PCB_BOARD_6_8MP}"
		PACK_FAMILY="6MP"
		;;
	SC835HAI_8MP)
		SENSORTYPE="SC835HAI"
		PRODUCT_NAME="WJA_HOME_NOVATEK98533_SC835HAI_8MP"
		ISP_CFG_KEEP="isp_os02k10_0.cfg"
		ISP_CFG_SRC=""
		SEN_RUNTIME_LOAD=1
		SEN_KO_LIST="sen_sc835hai:nvt_sen_sc835hai.ko"
		SEN_CFG_LIST="sen_sc835hai_533.cfg"
		PCB_BOARD="${PCB_BOARD_6_8MP}"
		PACK_FAMILY="8MP"
		;;
	*)
		die "unknown HF_PRODUCT=${HF_PRODUCT} (use SC635HAI_6MP|SC835HAI_8MP|SC485SL_4MP)"
		;;
esac

if [ -f "${VERSION_COUNTER_FILE}" ]; then
	last_sub_v=$(cat "${VERSION_COUNTER_FILE}" 2>/dev/null)
	[ -n "${last_sub_v}" ] && Sub_V="${last_sub_v}"
fi
next_sub_v=$((10#${Sub_V} + 1))
printf -v Sub_V "%02d" "${next_sub_v}"
echo "${Sub_V}" > "${VERSION_COUNTER_FILE}"

VERINFO=P04V500R153C000B${Major_V:1:1}${Sub_V}
VERSIONCP=${Major_V}.${SoCDetail}${Vendor}.${Sub_V}${FirmwareType}

echo "[PACK] HF_PRODUCT=${HF_PRODUCT} SENSORTYPE=${SENSORTYPE} PRODUCT_NAME=${PRODUCT_NAME} SEN_RUNTIME_LOAD=${SEN_RUNTIME_LOAD}"
echo "${VERINFO}"
echo "${VERSIONCP}"

# ---------------------------------------------------------------------------
# pack helpers
# ---------------------------------------------------------------------------

verify_pack_signvery_matches_signature() {
	local pack_file="$1"
	local sig_file="$2"
	python3 - "$pack_file" "$sig_file" <<'PY'
import sys
from pathlib import Path

pack = Path(sys.argv[1])
sig = Path(sys.argv[2])

if not pack.exists():
    raise SystemExit("pack file not found")
if not sig.exists():
    raise SystemExit("signature file not found")

pack_bytes = pack.read_bytes()
sig_bytes = sig.read_bytes()

if len(sig_bytes) != 256:
    raise SystemExit(f"signature size invalid: {len(sig_bytes)} (expected 256)")

sign_offset = 222
sign_len = 512
need_len = sign_offset + sign_len
if len(pack_bytes) < need_len:
    raise SystemExit(f"pack too small: {len(pack_bytes)} < {need_len}")

field = pack_bytes[sign_offset:sign_offset + sign_len]
field_first_256 = field[:256]

if field_first_256 != sig_bytes:
    def hx(b):
        return b[:16].hex()
    raise SystemExit(
        "signVery mismatch: "
        f"field_first16={hx(field_first_256)} "
        f"sig_first16={hx(sig_bytes)}"
    )

print("ok")
PY
}

vault_sign_and_verify() {
	local infile="$1"
	local outfile="$2"

	if [ "${ONLINE_SIGN}" != "1" ]; then
		echo -e "\e[33m[PACK][SIGN] ONLINE_SIGN=0, skip Vault, dummy signature -> ${outfile}\e[0m"
		dd if=/dev/zero of="${outfile}" bs=256 count=1 status=none
		return 0
	fi

	[ -f "${SIGNED_FILE_SH}" ] || { echo -e "\e[31m[PACK][SIGN] missing ${SIGNED_FILE_SH}\e[0m"; return 1; }
	[ -f "${VERIFY_PUBKEY}" ] || { echo -e "\e[31m[PACK][SIGN] pubkey not found: ${VERIFY_PUBKEY}\e[0m"; return 1; }
	[ -f "${infile}" ] || { echo -e "\e[31m[PACK][SIGN] input not found: ${infile}\e[0m"; return 1; }

	cp -f "${SIGNED_FILE_SH}" "${PakPath}/signed_file.sh"
	chmod +x "${PakPath}/signed_file.sh"

	echo "[PACK][SIGN] online Vault sign via Novatek_Nt98533/IPL_CUST"
	"${PakPath}/signed_file.sh" pkcs1v15 "${VAULT_TOKEN}" "${infile}" "${outfile}" || {
		echo -e "\e[31m[PACK][SIGN] online Vault sign failed\e[0m"
		return 1
	}

	openssl dgst -sha256 -verify "${VERIFY_PUBKEY}" -signature "${outfile}" "${infile}" >/dev/null || {
		echo -e "\e[31m[PACK][SIGN] local verify failed with ${VERIFY_PUBKEY}\e[0m"
		return 1
	}
	echo "[PACK][SIGN] local verify ok (${VERIFY_PUBKEY})"
	return 0
}

install_boot() {
	local boot_dir
	case "${IMG_TYPE}" in
		1) boot_dir="${HF_IMG}/secure" ;;
		2) boot_dir="${HF_IMG}/normal" ;;
		*) die "unknown IMG_TYPE=${IMG_TYPE} (1=secure 2=normal)" ;;
	esac
	[ -d "${boot_dir}" ] || die "boot image dir not found: ${boot_dir} (IMG_TYPE=${IMG_TYPE})"

	safe_cp "${HF_IMG}/uenv"               "${PakPath}" -rf
	safe_cp "${HF_IMG}/Config.txt"         "${PakPath}" -rf

	echo "[PACK] boot images <- ${boot_dir}"
	safe_cp "${boot_dir}/loader"             "${PakPath}" -rf
	safe_cp "${boot_dir}/u-boot.bin"         "${PakPath}" -rf
	safe_cp "${boot_dir}/uImage"             "${PakPath}" -rf
	safe_cp "${boot_dir}/u-boot.dtb.restore" "${PakPath}" -rf
	safe_cp "${boot_dir}/u-boot.dtb"         "${PakPath}" -rf
}

install_sensor_ko() {
	local sen_dir="$1"
	local sen_ko="$2"
	local dst_dir="${PakPath}/rootfs/lib/modules/${KO_VER}/hdal/${sen_dir}"
	local src="${HF_SRC}/${sen_ko}"
	mkdir -p "${dst_dir}"
	[ -f "${src}" ] || die "sensor ko not found: ${src}"
	cp -f "${src}" "${dst_dir}/${sen_ko}"
	echo -e "\e[32m[PACK] sensor ko <- ${src} -> ${dst_dir}/${sen_ko}\e[0m"
}

patch_s10_sysinit() {
	local S10_PTZ_SRC="${HF_IMG}/rootfs/etc_Model/etc_COMMON/init.d/S10_SysInit2"
	local S10_PTZ_MARK='extra/rts_ptz.ko'
	local S10_DST

	for S10_DST in \
		"${PakPath}/rootfs/etc/init.d/S10_SysInit2" \
		"${PakPath}/rootfs/etc_Model/etc_COMMON/init.d/S10_SysInit2"
	do
		[ -f "${S10_DST}" ] || continue

		if grep -q "${S10_PTZ_MARK}" "${S10_DST}"; then
			echo -e "\e[32m[PACK] S10_SysInit2 already has rts_ptz: ${S10_DST}\e[0m"
		elif [ -f "${S10_PTZ_SRC}" ] && grep -q "${S10_PTZ_MARK}" "${S10_PTZ_SRC}"; then
			cp -f "${S10_PTZ_SRC}" "${S10_DST}"
			echo -e "\e[32m[PACK] S10_SysInit2 (rts_ptz) <- ${S10_PTZ_SRC} -> ${S10_DST}\e[0m"
		else
			sed -i '/kflow_videoprocess\/kflow_videoprocess\.ko$/a\
# PTZ stepper motor (SC485SL)\
insmod /lib/modules/$KERVER/extra/rts_ptz.ko 2>/dev/null || true' "${S10_DST}"
			echo -e "\e[32m[PACK] S10_SysInit2 patched rts_ptz insmod: ${S10_DST}\e[0m"
		fi

		[ "${SEN_RUNTIME_LOAD}" = "1" ] || continue
		sed -i 's/^modprobe nvt_sen_/#modprobe nvt_sen_/' "${S10_DST}"
		if grep -q 'load_sensor.sh' "${S10_DST}"; then
			echo -e "\e[32m[PACK] S10_SysInit2 already has load_sensor.sh: ${S10_DST}\e[0m"
		else
			if grep -q 'modprobe nvt_sen_sc485sl' "${S10_DST}"; then
				sed -i '/modprobe nvt_sen_sc485sl/a\/mnt/custom/load_sensor.sh' "${S10_DST}"
			else
				sed -i '/kflow_videoprocess\/kflow_videoprocess\.ko$/a\/mnt/custom/load_sensor.sh' "${S10_DST}"
			fi
			echo -e "\e[32m[PACK] S10_SysInit2 patched load_sensor.sh: ${S10_DST}\e[0m"
		fi
	done
}

patch_s07_sysinit() {
	local S07_DST
	for S07_DST in \
		"${PakPath}/rootfs/etc/init.d/S07_SysInit" \
		"${PakPath}/rootfs/etc_Model/etc_COMMON/init.d/S07_SysInit"
	do
		[ -f "${S07_DST}" ] || continue
		if grep -q 'fs/exfat/exfat.ko' "${S07_DST}"; then
			echo -e "\e[32m[PACK] S07_SysInit already loads exfat: ${S07_DST}\e[0m"
			continue
		fi
		grep -q '^modprobe vfat' "${S07_DST}" || die "S07_SysInit has no 'modprobe vfat': ${S07_DST}"
		sed -i '/^modprobe vfat/a\
insmod /lib/modules/$(uname -r)/kernel/fs/nls/nls_utf8.ko 2>/dev/null || true\
insmod /lib/modules/$(uname -r)/kernel/fs/exfat/exfat.ko 2>/dev/null || true' "${S07_DST}"
		echo -e "\e[32m[PACK] S07_SysInit patched exfat insmod: ${S07_DST}\e[0m"
	done
}

patch_s25_disable_telnetd() {
	local S25_DST
	for S25_DST in \
		"${PakPath}/rootfs/etc/init.d/S25_Net" \
		"${PakPath}/rootfs/etc_Model/etc_COMMON/init.d/S25_Net"
	do
		[ -f "${S25_DST}" ] || continue
		if grep -qE '^[[:space:]]*telnetd([[:space:]]|$)' "${S25_DST}"; then
			sed -i -E 's/^[[:space:]]*telnetd([[:space:]].*)?$/#telnetd/' "${S25_DST}"
			echo -e "\e[32m[PACK] S25_Net disabled telnetd: ${S25_DST}\e[0m"
		else
			echo -e "\e[32m[PACK] S25_Net already without telnetd: ${S25_DST}\e[0m"
		fi
	done
}

make_rootfs_fs() {
	# B214: 16K blocks instead of the default 128K. Under memory pressure every code-page refault decompresses a whole
	# xz block (128K = ~30ms CPU + 32 pages of page cache); at 20-50 refaults/s that was the 60-70% sys CPU seen in the B213 log.
	# rootfs partition is 0xC00000 bytes; 16K blocks cost ~1.1MB more, 8K would not fit.
	"${BASE_DIR}/mksquashfs" "${PakPath}/rootfs" "${PakPath}/rootfs.fs" -noappend -processors 6 -comp xz -b 16384
	local fs_sz
	fs_sz=$(stat -c %s "${PakPath}/rootfs.fs")
	echo "[PACK] rootfs.fs size=${fs_sz} (limit 12582912)"
	if [ "${fs_sz}" -gt 12582912 ]; then echo "[PACK] ERROR: rootfs.fs too big for partition"; exit 1; fi
}

# ---------------------------------------------------------------------------
# main
# ---------------------------------------------------------------------------

fix_proj_perms "${PROJ_ROOT}"
mkdir -p "${PakPath}"

# boot: hifocus/images
install_boot

# rootfs
mkdir -p "${PakPath}/rootfs"
tar xvf "${HF_IMG}/rootfs.tar.bz2" -C "${PakPath}/rootfs" >/dev/null

ETC_MODEL_DIR="${PakPath}/rootfs/etc_Model"
KEEP_ETC_PROFILE="etc_COMMON"
if [ -d "${ETC_MODEL_DIR}" ]; then
	for prof in "${ETC_MODEL_DIR}"/etc_*; do
		[ -d "${prof}" ] || continue
		[ "$(basename "${prof}")" = "${KEEP_ETC_PROFILE}" ] || safe_rm "${prof}"
	done
fi

safe_rm "${PakPath}/rootfs/etc/resolv.conf"
safe_rm "${ETC_MODEL_DIR}/${KEEP_ETC_PROFILE}/resolv.conf"
safe_rm "${PakPath}/rootfs/etc/hostname"
safe_rm "${PakPath}/rootfs/mnt/custom/dbgproxy"
safe_rm "${PakPath}/rootfs/mnt/custom/ProductInfo"
safe_rm ${PakPath}/rootfs/usr/lib/libjson-c.*
safe_rm "${PakPath}/rootfs/mnt/custom/Config/hostapd.conf"

ln -sf /tmp/resolv.conf "${PakPath}/rootfs/etc/resolv.conf"
ln -sf /tmp/resolv.conf "${ETC_MODEL_DIR}/${KEEP_ETC_PROFILE}/resolv.conf"

if [ "${SSH_ENABLE}" = "1" ]; then
	DROPBEAR_SRC="${HF_SRC}/lib/dropbear"
	safe_cp "${DROPBEAR_SRC}/dropbear" "${PakPath}/rootfs/bin/dropbear" -f
	safe_cp "${DROPBEAR_SRC}/dropbearkey" "${PakPath}/rootfs/bin/dropbearkey" -f
	chmod 755 "${PakPath}/rootfs/bin/dropbear" "${PakPath}/rootfs/bin/dropbearkey"
fi

safe_cp "${IPCAM_DIR}/ipcam" "${PakPath}/rootfs/bin"
DAEMON_SRC="${BASE_DIR}/source/nt98533/daemon/daemon_mbedtls"
DAEMON_DST="${PakPath}/rootfs/bin/daemon"
safe_cp "${DAEMON_SRC}" "${DAEMON_DST}" -f

if [ -f "${DAEMON_SRC}" ]; then
	arm-ca32-linux-uclibcgnueabihf-strip --strip-unneeded "${DAEMON_DST}" \
		|| die "strip daemon failed: ${DAEMON_DST}"
fi
safe_cp "${HF_SRC}/voice" "${PakPath}/rootfs/mnt/custom/voice" -rf

cp "${HF_SRC}/shadow" "${PakPath}/rootfs/mnt/custom/shadow" -f
cp "${HF_SRC}/Certificate/enc_web.key" "${PakPath}/rootfs/mnt/custom/web.key"
cp "${HF_SRC}/Certificate/web.crt" "${PakPath}/rootfs/mnt/custom/"
cp "${HF_SRC}/verity_key0.pem" "${PakPath}/rootfs/mnt/custom/"

WEB_TGZ="${BASE_DIR}/source/web.tar.gz"
WEB_SRC="${BASE_DIR}/source/web"
[ -f "${WEB_TGZ}" ] || die "web archive not found: ${WEB_TGZ}"
safe_rm "${WEB_SRC}"
tar -xzf "${WEB_TGZ}" -C "${BASE_DIR}/source" || die "unpack web failed: ${WEB_TGZ}"
[ -d "${WEB_SRC}" ] || die "web source not found after unpack: ${WEB_SRC}"
mkdir -p "${PakPath}/rootfs/mnt/web"
cp -a "${WEB_SRC}/." "${PakPath}/rootfs/mnt/web/"
safe_rm "${WEB_SRC}"
cp "${HF_SRC}/appweb.conf" "${PakPath}/rootfs/mnt/custom" -rf
cp "${HF_SRC}/isp_demon" "${PakPath}/rootfs/bin"


KO_SRC="${HF_SRC}/release"
echo "[PACK] kernel modules <- ${KO_SRC}"
mkdir -p "${PakPath}/rootfs/lib/modules/${KO_VER}/kernel/fs/nls"
mkdir -p "${PakPath}/rootfs/lib/modules/${KO_VER}/kernel/drivers/net/ethernet/novatek"
safe_cp "${KO_SRC}/nls_iso8859-1.ko" "${PakPath}/rootfs/lib/modules/${KO_VER}/kernel/fs/nls/nls_iso8859-1.ko" -f
safe_cp "${KO_SRC}/ntkimethmac.ko" "${PakPath}/rootfs/lib/modules/${KO_VER}/kernel/drivers/net/ethernet/novatek/ntkimethmac.ko" -f
# exFAT (64G+ cards ship as exFAT): kernel fs/exfat built as a module against the SDK kernel tree; utf8 is its default iocharset
mkdir -p "${PakPath}/rootfs/lib/modules/${KO_VER}/kernel/fs/exfat"
safe_cp "${KO_SRC}/nls_utf8.ko" "${PakPath}/rootfs/lib/modules/${KO_VER}/kernel/fs/nls/nls_utf8.ko" -f
safe_cp "${KO_SRC}/exfat.ko" "${PakPath}/rootfs/lib/modules/${KO_VER}/kernel/fs/exfat/exfat.ko" -f
# dosfstools 4.1 fsck.fat with a free-RAM check (fsck_fat_mk.sh); run once at boot by /mnt/custom/sd_fsck.sh
safe_cp "${KO_SRC}/fsck.fat" "${PakPath}/rootfs/sbin/fsck.fat" -f
chmod 755 "${PakPath}/rootfs/sbin/fsck.fat"

mkdir -p "${PakPath}/rootfs/lib/modules/${KO_VER}/extra"
cp "${HF_SRC}/rts_ptz.ko" "${PakPath}/rootfs/lib/modules/${KO_VER}/extra/rts_ptz.ko" -f

if [ -n "${SEN_KO_LIST}" ]; then
	for sen_item in ${SEN_KO_LIST}; do
		install_sensor_ko "${sen_item%%:*}" "${sen_item##*:}"
	done
fi

mkdir -p "${PakPath}/rootfs/mnt/app/sensor"
if [ -n "${SEN_CFG_LIST}" ]; then
	for sen_cfg in ${SEN_CFG_LIST}; do
		if [ -f "${HF_SRC}/resources/sensor_cfg/${sen_cfg}" ]; then
			cp -f "${HF_SRC}/resources/sensor_cfg/${sen_cfg}" "${PakPath}/rootfs/mnt/app/sensor/${sen_cfg}"
			echo -e "\e[32m[PACK] sen cfg <- ${HF_SRC}/resources/sensor_cfg/${sen_cfg}\e[0m"
		else
			die "sen cfg not found: ${sen_cfg}"
		fi
	done
fi
if [ "${SEN_RUNTIME_LOAD}" = "1" ] && [ -f "${HF_SRC}/load_sensor.sh" ]; then
	cp -f "${HF_SRC}/load_sensor.sh" "${PakPath}/rootfs/mnt/custom/load_sensor.sh"
	chmod +x "${PakPath}/rootfs/mnt/custom/load_sensor.sh"
	echo -e "\e[32m[PACK] load_sensor.sh -> /mnt/custom/load_sensor.sh\e[0m"
fi

cp "${HF_SRC}/ksysinfo.ko" "${PakPath}/rootfs/mnt/custom/ksysinfo.ko" -f
cp "${HF_SRC}/macpwd" "${PakPath}/rootfs/mnt/custom" -rf
cp "${HF_SRC}/customFacInfo" "${PakPath}/rootfs/mnt/custom/customFacInfo" -rf
cp "${HF_SRC}/version_etc" "${PakPath}/rootfs/etc/version" -rf
cp "${HF_SRC}/custom_certinfo.txt" "${PakPath}/rootfs/mnt/custom/" -rf
cp "${HF_SRC}/resources/hifocus_ca.crt" "${PakPath}/rootfs/mnt/custom/ca.crt" -rf

rm -rf ${PakPath}/rootfs/usr/lib/libstdc++.so.6*
cp "${HF_SRC}/lib/libstdc++.so.6" "${PakPath}/rootfs/usr/lib/" -fL

mkdir -p "${PakPath}/rootfs/mnt/app/isp"
find "${PakPath}/rootfs/mnt/app/isp" -maxdepth 1 -name 'isp_*.cfg' ! -name "${ISP_CFG_KEEP}" -delete
if [ -n "${ISP_CFG_SRC}" ] && [ -f "${ISP_CFG_SRC}" ]; then
	cp "${ISP_CFG_SRC}" "${PakPath}/rootfs/mnt/app/isp/" -rf
fi
# HiSystem.c SENSOR_CFG_PATH=/mnt/custom/sensor.cfg
if [ -f "${PakPath}/rootfs/mnt/app/isp/${ISP_CFG_KEEP}" ]; then
	cp "${PakPath}/rootfs/mnt/app/isp/${ISP_CFG_KEEP}" "${PakPath}/rootfs/mnt/custom/sensor.cfg" -f
elif [ -n "${ISP_CFG_SRC}" ] && [ -f "${ISP_CFG_SRC}" ]; then
	cp "${ISP_CFG_SRC}" "${PakPath}/rootfs/mnt/custom/sensor.cfg" -f
else
	die "sensor.cfg missing: ${ISP_CFG_KEEP}"
fi

patch_s10_sysinit
patch_s07_sysinit

if [ -f "${HF_SRC}/resources/asc16" ]; then
	cp "${HF_SRC}/resources/asc16" "${PakPath}/rootfs/mnt/custom/asc16" -f
	echo -e "\e[32m[PACK][ASC16] copied: ${HF_SRC}/resources/asc16\e[0m"
else
	echo -e "\e[31m[PACK][ASC16] NOT FOUND: ${HF_SRC}/resources/asc16\e[0m"
fi

safe_rm "${PakPath}/rootfs/etc/shadow"
ln -sf /mnt/mtd/Config/shadow "${PakPath}/rootfs/etc/shadow"
safe_cp "${BASE_DIR}/random_mac.sh" "${PakPath}/rootfs/mnt/custom/random_mac.sh"
safe_cp "${HF_SRC}/sdtest.sh" "${PakPath}/rootfs/mnt/custom/sdtest.sh"
chmod 755 "${PakPath}/rootfs/mnt/custom/sdtest.sh" 2>/dev/null || true
safe_cp "${HF_SRC}/sd_fsck.sh" "${PakPath}/rootfs/mnt/custom/sd_fsck.sh"
chmod 755 "${PakPath}/rootfs/mnt/custom/sd_fsck.sh"
safe_cp "${HF_SRC}/procdump.sh" "${PakPath}/rootfs/mnt/custom/procdump.sh"
chmod 755 "${PakPath}/rootfs/mnt/custom/procdump.sh" 2>/dev/null || true

if [ "${FirmwareType}" = "3" ]; then
	safe_cp "${HF_SRC}/start_hf_debug.sh" "${PakPath}/rootfs/mnt/custom/start.sh"
	safe_cp "${HF_SRC}/inittab_nologin" "${PakPath}/rootfs/etc/inittab" -f
	safe_cp "${HF_SRC}/login_hf" "${PakPath}/rootfs/bin/" -rf
else
	safe_cp "${HF_SRC}/start_hf.sh" "${PakPath}/rootfs/mnt/custom/start.sh"
	safe_cp "${HF_SRC}/inittab" "${PakPath}/rootfs/etc/inittab" -f
	safe_cp "${HF_SRC}/login_hf" "${PakPath}/rootfs/bin/" -rf
	sed -i 's/^root::/root:x:/' "${PakPath}/rootfs/etc/passwd"
	safe_cp "${HF_IMG}/rcS" "${PakPath}/rootfs/etc/init.d/" -rf
	safe_cp "${HF_SRC}/uart_ctl" "${PakPath}/rootfs/bin" -rf

	# FirmwareType=1: close telnetd
	if [ "${FirmwareType}" = "1" ]; then
		patch_s25_disable_telnetd
	fi
fi

# AI
cp "${HF_SRC}/nvt_model_320_prune37.bin" "${PakPath}/rootfs/mnt/custom/nvt_model_prune37.bin" -rf
cp "${HF_SRC}/pvdcnn_para_config.txt" "${PakPath}/rootfs/mnt/custom/pvdcnn_para_config.txt" -rf
cp "${HF_SRC}/nvt_model.bin" "${PakPath}/rootfs/mnt/custom/nvt_model.bin" -rf
cp "${HF_SRC}/limit_fdet_para_config.txt" "${PakPath}/rootfs/mnt/custom/limit_fdet_para_config.txt" -rf
cp "${HF_SRC}/nvt_model_light.bin" "${PakPath}/rootfs/mnt/custom/nvt_model_light.bin" -rf
cp "${HF_SRC}/nvt_model_533_frame_5_5_1_1_21.bin" "${PakPath}/rootfs/mnt/custom/nvt_model_533_frame_5_5_1_1_21.bin" -rf
cp "${HF_SRC}/nvt_model_533_frame_5_5_1_1_21_low.bin" "${PakPath}/rootfs/mnt/custom/nvt_model_533_frame_5_5_1_1_21_low.bin" -rf

if safe_cd "${PakPath}/rootfs/mnt/custom/lua/Script/Config/"; then
	if [ -z "${m_DefaultHostIp}" ] && [ -f custom.lua ]; then
		var=$(get_line DefaultHostIp custom.lua)
		sed -i "$var c \	DefaultHostIp = \"192.168.1.2\"," custom.lua
	fi
fi
cd "${PakPath}"

UPGRADE_FILE_NAME="HF-CNC-PXX_CR7N_P_1_R_00_${Major_V}.${SoCDetail}${Vendor}.${Sub_V}.${FirmwareType}_$(date +%d%m%y)"
BURN_FILE_NAME="${UPGRADE_FILE_NAME}_flash.bin"
VERSIONCP=${VERSIONCP}.$(date +%d%m%y)
echo "[PACK] PCB_BOARD=${PCB_BOARD}"

PRODUCTINFO="${PakPath}/rootfs/mnt/custom/ProductInfo"
{
	cat <<EOF
CPU=NT98533
SENSORTYPE=${SENSORTYPE}
BOARD_ID=SGC
PRODUCT_MODULE=HI-DL31
NET_ITF=WIFI
PRODUCT_NAME=${PRODUCT_NAME}
PCB_BOARD=${PCB_BOARD}
SUPPLY_LIGHT=OFF
CHN_NAME=HIFOCUS IPC
VERINFO=${VERINFO}
RES_TRANSFER=0
MOULD_TYPE=0
IRCUT=0
SUPPORTWIFI=0
SUPPORTMP4=0
SUPPORTQRCODE=0
SUPPORT4G=0
SUPPORTWEB=1
AudioInMode=2
AudioOutMode=2
DefaultLampSourceMode=1
IQFILE=auto
VERSIONCP=${VERSIONCP}
SUPPORTTF=1
SUPPORTWHITELED=1
SUPPORTSPEAKER=1
SUPPORT_PTZ=1
EOF
	if [ "${PACK_FAMILY}" = "6MP" ] || [ "${PACK_FAMILY}" = "8MP" ]; then
		cat <<EOF
SUPPORT_PTZ_TYPE=0
SUPPORT_AF=1
SUPPORT_AF_TYPE=1
SUPPORT_FOCUS=1
SUPPORT_ZOOM=1
SUPPORT_PRESET=0
AF_LENS_TYPE=5
EOF
	fi
} > "${PRODUCTINFO}"

export VERSIONCP VERINFO
run_product_conf() {
	local conf="$1"
	local pcb="$2"
	local conf_path="${BASE_DIR}/custom_config_hf/${conf}"
	[ -x "${conf_path}" ] || chmod +x "${conf_path}"
	"${conf_path}" "${VERSIONCP}" "${VERINFO}" "${pcb}"
}

if [ "${PACK_FAMILY}" = "4MP" ]; then
	echo "[PACK] factory ProductInfo: 4MP only, PCB=${PCB_BOARD_4MP}"
	for conf in \
		HIPC-D3314-LS-N1.conf \
		HIPC-T4514-LS-N1.conf \
		HIPC-S5314-LS-N1.conf \
		HIPC-T4814-LS-N1.conf
	do
		run_product_conf "${conf}" "${PCB_BOARD_4MP}"
	done
elif [ "${PACK_FAMILY}" = "6MP" ]; then
	echo "[PACK] factory ProductInfo: 6MP only, PCB=${PCB_BOARD}"
	for conf in \
		HIPC-D3516-KDLS-N1.conf \
		HIPC-T4616-KDLS-N1.conf \
		HIPC-D3216-KDLSZ-N1.conf \
		HIPC-T4616-KDLSZ-N1.conf
	do
		run_product_conf "${conf}" "${PCB_BOARD}"
	done
elif [ "${PACK_FAMILY}" = "8MP" ]; then
	echo "[PACK] factory ProductInfo: 8MP only, PCB=${PCB_BOARD}"
	for conf in \
		HIPC-D3518-ADLS-N1.conf \
		HIPC-T4618-DLS-N1.conf \
		HIPC-D3218-KDLSZ-N1.conf \
		HIPC-T4618-KDLSZ-N1.conf \
		HIPC-S5318-DLS-N1.conf
	do
		run_product_conf "${conf}" "${PCB_BOARD}"
	done
fi

cp "${PakPath}/rootfs/mnt/custom/ProductInfo" "${PakPath}/rootfs/mnt/custom/sysConfig"
echo -n "${VERINFO}" > "${PakPath}/rootfs/mnt/custom/verinfo"
date "+build=%Y.%m.%d.%H.%M.%S" > "${PakPath}/rootfs/mnt/custom/devinfo"

rm -f "${PakPath}/rootfs/lib/libiperf.so.0.0.0"

make_rootfs_fs

m_ReleasePath="${PakPath}/release/${VERINFO}"
mkdir -p "${m_ReleasePath}"

echo "start pak"
cd "${PakPath}/"

mkdir -p "${PakPath}/mtdfs"
"${BASE_DIR}/mkfs.jffs2" --pad=0x100000 -d "${PakPath}/mtdfs" -e 0x10000 -s 0x100 -l -n -o mtdfs.jffs2
"${BASE_DIR}/partPack" "${UPGRADE_FILE_NAME}" u-boot.dtb u-boot.bin uImage rootfs.fs

openssl md5 "${UPGRADE_FILE_NAME}" | awk '{print $2}' | tr -d '\n' > update.md5
vault_sign_and_verify update.md5 pak.signature || exit 1

"${BASE_DIR}/appPkg" "${UPGRADE_FILE_NAME}" "${VERINFO}" "v9999" 0 1 pak.signature || {
	echo -e "\e[31m[PACK][SIGN] appPkg failed\e[0m"
	exit 1
}

FINAL_UPGRADE_FILE="${UPGRADE_FILE_NAME}"
[ -f "${UPGRADE_FILE_NAME}.bin" ] && FINAL_UPGRADE_FILE="${UPGRADE_FILE_NAME}.bin"

if [ "${ONLINE_SIGN}" = "1" ]; then
	verify_pack_signvery_matches_signature "${FINAL_UPGRADE_FILE}" "pak.signature" || {
		echo -e "\e[31m[PACK][SIGN] signVery in final package does not match pak.signature\e[0m"
		exit 1
	}
	echo "[PACK][SIGN] final package signVery matches pak.signature"
else
	echo -e "\e[33m[PACK][SIGN] ONLINE_SIGN=0, skip signVery verify\e[0m"
fi

rm -f "${UPGRADE_FILE_NAME}"
echo -e "\e[31mMake ${FINAL_UPGRADE_FILE} Ok \e[0m"

"${BASE_DIR}/merge" || {
	echo -e "\e[31mMake firmware error\e[0m"
	exit 1
}

mv flash.bin "${BURN_FILE_NAME}"
mv ./HF-CNC* "${m_ReleasePath}"

cd "${BASE_DIR}"

echo "[PACK] cleanup staging..."
safe_rm "${PakPath}/rootfs"
safe_rm "${PakPath}/rootfs.fs"
safe_rm "${PakPath}/mtdfs.jffs2"
rm -f "${PakPath}/update.md5" \
	"${PakPath}/pak.signature" \
	"${PakPath}/signed_file.sh" \
	"${PakPath}/tmp.txt"

fix_proj_perms "${PROJ_ROOT}"
echo -e "\e[31mMake firmware Ok \e[0m"
