BASE_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
VFWWARE_DIR=${VFWWARE_DIR:-$(cd "${BASE_DIR}/../../vfware" && pwd)}

# POE-Chifocus/images
# POE-Dsdk_output_poe_d/  QD boot ./scripts/qd-boot.sh sync/check
: "${POE_VARIANT:=C}"
# : SC485SL_4MP | SC635HAI_6MP | SC835HAI_8MP
#  4MP: HF_PRODUCT=SC485SL_4MP ./packagingPack-hf.sh
: "${HF_PRODUCT:=SC635HAI_6MP}"
SDK_D="${BASE_DIR}/source/nt98533/sdk_output_poe_d"
HF_SRC="${BASE_DIR}/source/nt98533/hifocus"
HF_IMG="${HF_SRC}/images"

case "${HF_PRODUCT}" in
	SC485SL_4MP)
		SENSORTYPE="SC485SL"
		PRODUCT_NAME="WJA_HOME_NOVATEK98533_SC485SL_4MP"
		ISP_CFG_KEEP="isp_sc485sl_0.cfg"
		ISP_CFG_SRC="${HF_SRC}/resources/sensor_cfg/isp_sc485sl_0.cfg"
		SEN_KO_DIR=""
		SEN_KO_NAME=""
		SEN_MODPROBE=""
		SEN_CFG_SRC=""
		SEN_CFG_NAME=""
		PCB_BOARD="SW_-52X55_I4X_N11S17_V2"
		;;
	SC635HAI_6MP)
		SENSORTYPE="SC635HAI"
		PRODUCT_NAME="WJA_HOME_NOVATEK98533_SC635HAI_6MP"
		ISP_CFG_KEEP="isp_os02k10_0.cfg"
		ISP_CFG_SRC=""
		SEN_KO_DIR="sen_sc635hai"
		SEN_KO_NAME="nvt_sen_sc635hai.ko"
		SEN_MODPROBE='modprobe nvt_sen_sc635hai sen_cfg_path=/mnt/app/sensor/sen_sc635hai_533.cfg'
		SEN_CFG_SRC="${HF_SRC}/resources/sensor_cfg/sen_sc635hai_533.cfg"
		SEN_CFG_NAME="sen_sc635hai_533.cfg"
		PCB_BOARD="XR_50X56_I6X_N11S18_V1"
		;;
	SC835HAI_8MP)
		SENSORTYPE="SC835HAI"
		PRODUCT_NAME="WJA_HOME_NOVATEK98533_SC835HAI_8MP"
		ISP_CFG_KEEP="isp_os02k10_0.cfg"
		ISP_CFG_SRC=""
		SEN_KO_DIR="sen_sc835hai"
		SEN_KO_NAME="nvt_sen_sc835hai.ko"
		SEN_MODPROBE='modprobe nvt_sen_sc835hai sen_cfg_path=/mnt/app/sensor/sen_sc835hai_533.cfg'
		SEN_CFG_SRC="${HF_SRC}/resources/sensor_cfg/sen_sc835hai_533.cfg"
		SEN_CFG_NAME="sen_sc835hai_533.cfg"
		PCB_BOARD="SW_-52X55_I4X_N11S17_V2"
		;;
	*)
		echo -e "\e[31m[PACK] unknown HF_PRODUCT=${HF_PRODUCT} (use SC485SL_4MP|SC635HAI_6MP|SC835HAI_8MP)\e[0m"
		exit 1
		;;
esac
echo "[PACK] HF_PRODUCT=${HF_PRODUCT} SENSORTYPE=${SENSORTYPE} PRODUCT_NAME=${PRODUCT_NAME}"

Major_V="01"
Sub_V="36"
SoCDetail="0"
Vendor="03"
FirmwareType="1"  #1 : release 2: Testing 3: Debug
SECURE_BOOT=0
# 1= Vault /
# : SKIP_ONLINE_SIGN=0 ./packagingPack-hf.sh  
: "${SKIP_ONLINE_SIGN:=1}"
# Vault online sign (NT98533 IPL_CUST), same pattern as new_yunshang
# URL: https://hfbaoserver.com:8200/v1/Novatek_Nt98533/sign/IPL_CUST/sha2-256
VAULT_TOKEN="${VAULT_TOKEN:-s.k5GrHi44CGkzYbMlPvgnh1VD}"
# Optional: export VAULT_UNSEAL_KEY='...' before pack if Vault is sealed
SIGNED_FILE_SH="${BASE_DIR}/build_rootfs_hf/signed_file.sh"
# verity_key0.pem = IPL_CUST  daemon  /mnt/custom/verity_key0.pem
VERIFY_PUBKEY="${HF_SRC}/verity_key0.pem"
### holy 2026-04-13
# +1
VERSION_COUNTER_FILE="${BASE_DIR}/.pack_sub_version"
if [ -f "${VERSION_COUNTER_FILE}" ]; then
    last_sub_v=$(cat "${VERSION_COUNTER_FILE}" 2>/dev/null)
    if [ -n "${last_sub_v}" ]; then
        Sub_V="${last_sub_v}"
    fi
fi
next_sub_v=$((10#${Sub_V} + 1))
printf -v Sub_V "%02d" "${next_sub_v}"
echo "${Sub_V}" > "${VERSION_COUNTER_FILE}"

VERINFO=P04V500R153C000B${Major_V:1:1}${Sub_V}
VERSIONCP=${Major_V}.${SoCDetail}${Vendor}.${Sub_V}${FirmwareType}
echo $VERINFO
echo $VERSIONCP

safe_rm() {
    # : safe_rm <path>
    [ -e "$1" ] && rm -rf "$1" || echo "skip rm (not exist): $1" >/dev/null
}

safe_cp() {
    # : safe_cp <src> <dst> [cp args...]
    # : safe_cp a b -rf
    local src="$1"
    local dst="$2"
    shift 2
    if [ -e "${src}" ]; then
        cp "$@" "${src}" "${dst}"
    else
        echo "skip cp (not exist): ${src}" >/dev/null
    fi
}

safe_cd() {
    # : safe_cd <dir>
    if [ -d "$1" ]; then
        cd "$1" || exit 1
        return 0
    fi
    echo "skip cd (not exist): $1" >/dev/null
    return 1
}

verify_pack_signvery_matches_signature() {
    # : verify_pack_signvery_matches_signature <upgrade_pack> <signature_file>
    # T_TarHeader.signVery :
    # chCorp[16] + chDevice[20] + chVersion[24] + uiCurTime[4] + chFilePath[100]
    # + chMd5[33] + chHwVersion[23] + chRestore[1] + upgradeMode[1] = 222
    # signVery  512 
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

# : vault_sign_and_verify <infile> <outfile.sig>
# Vault IPL_CUST  + verity_key0.pem  daemon 
vault_sign_and_verify() {
	local infile="$1"
	local outfile="$2"

	if [ ! -f "${SIGNED_FILE_SH}" ]; then
		echo -e "\e[31m[PACK][SIGN] missing ${SIGNED_FILE_SH}\e[0m"
		return 1
	fi
	if [ ! -f "${VERIFY_PUBKEY}" ]; then
		echo -e "\e[31m[PACK][SIGN] pubkey not found: ${VERIFY_PUBKEY}\e[0m"
		return 1
	fi
	if [ ! -f "${infile}" ]; then
		echo -e "\e[31m[PACK][SIGN] input not found: ${infile}\e[0m"
		return 1
	fi

	cp -f "${SIGNED_FILE_SH}" "${PakPath}/signed_file.sh"
	chmod +x "${PakPath}/signed_file.sh"

	echo "[PACK][SIGN] online Vault sign via Novatek_Nt98533/IPL_CUST"
	"${PakPath}/signed_file.sh" pkcs1v15 "${VAULT_TOKEN}" "${infile}" "${outfile}"
	if [ $? != 0 ]; then
		echo -e "\e[31m[PACK][SIGN] online Vault sign failed\e[0m"
		return 1
	fi

	openssl dgst -sha256 -verify "${VERIFY_PUBKEY}" -signature "${outfile}" "${infile}" > /dev/null
	if [ $? != 0 ]; then
		echo -e "\e[31m[PACK][SIGN] local verify failed with ${VERIFY_PUBKEY}\e[0m"
		return 1
	fi
	echo "[PACK][SIGN] local verify ok (${VERIFY_PUBKEY})"
	return 0
}


install_poe_d_boot() {

	cp "${SDK_D}/Config.txt" "${PakPath}/Config.txt"
	cp "${SDK_D}/loader" "${PakPath}/loader"
	cp "${SDK_D}/uenv" "${PakPath}/uenv"
	cp "${SDK_D}/u-boot.dtb.restore" "${PakPath}/u-boot.dtb.restore"
	cp "${SDK_D}/nvt-evb.bin" "${PakPath}/u-boot.dtb"
	cp "${SDK_D}/u-boot.bin" "${PakPath}/u-boot.bin"
	cp "${SDK_D}/uImage.bin" "${PakPath}/uImage"

}

install_poe_c_boot() {
	safe_cp ${HF_IMG}/loader               $PakPath -rf
	safe_cp ${HF_IMG}/u-boot.dtb.restore   $PakPath -rf
	safe_cp ${HF_IMG}/uenv                 $PakPath -rf
	if [ "${FirmwareType}" = "3" ]; then
		safe_cp ${HF_IMG}/debug/u-boot.dtb $PakPath -rf
		safe_cp ${HF_IMG}/debug/u-boot.bin $PakPath -rf
		safe_cp ${HF_IMG}/debug/uImage     $PakPath -rf
	else
		safe_cp ${HF_IMG}/release/u-boot.dtb $PakPath -rf
		safe_cp ${HF_IMG}/release/u-boot.bin $PakPath -rf
		safe_cp ${HF_IMG}/release/uImage     $PakPath -rf
	fi
	safe_cp ${HF_IMG}/Config.txt           	 $PakPath -rf

}

TOOLS_DIR=${BASE_DIR}/tools
IMAGE_DIR=${BASE_DIR}/images
PakPath=${BASE_DIR}/pak


if [ ! -d ${PakPath} ];then
	mkdir -p $PakPath
fi

if [ "${POE_VARIANT}" = "D" ]; then
	# "${BASE_DIR}/scripts/qd-boot.sh" check
	install_poe_d_boot
else
	install_poe_c_boot
fi


mkdir -p ${PakPath}/rootfs

tar xvf ${HF_SRC}/images/rootfs.tar.bz2  -C ${PakPath}/rootfs  > /dev/null

# etc_Model: SDK ships all EVB profiles; HF IPC uses COMMON only (same as /etc/, NVT_ROOTFS_ETC=COMMON).
ETC_MODEL_DIR="${PakPath}/rootfs/etc_Model"
KEEP_ETC_PROFILE="etc_COMMON"
if [ -d "${ETC_MODEL_DIR}" ]; then
	for prof in "${ETC_MODEL_DIR}"/etc_*; do
		[ -d "${prof}" ] || continue
		if [ "$(basename "${prof}")" != "${KEEP_ETC_PROFILE}" ]; then
			safe_rm "${prof}"
		fi
	done
fi

safe_rm ${PakPath}/rootfs/etc/resolv.conf 				 > /dev/null
safe_rm ${ETC_MODEL_DIR}/${KEEP_ETC_PROFILE}/resolv.conf > /dev/null
safe_rm ${PakPath}/rootfs/etc/hostname 					 > /dev/null
safe_rm ${PakPath}/rootfs/mnt/custom/dbgproxy  			 > /dev/null
safe_rm ${PakPath}/rootfs/mnt/custom/ProductInfo  		 > /dev/null
safe_rm ${PakPath}/rootfs/usr/lib/libjson-c.*   		 > /dev/null
safe_rm ${PakPath}/rootfs/mnt/custom/Config/hostapd.conf > /dev/null

ln -sf /tmp/resolv.conf ${PakPath}/rootfs/etc/resolv.conf
ln -sf /tmp/resolv.conf ${ETC_MODEL_DIR}/${KEEP_ETC_PROFILE}/resolv.conf

if [ ! -f "${VFWWARE_DIR}/demo/IPC_NT98533HIFOCUS/ipcam" ]; then
	echo -e "\e[31m[PACK] ipcam not found. Build vfware first: cd vfware/Build/IPC_NT_98533_HF_C001 && make\e[0m"
	exit 1
fi
safe_cp ${VFWWARE_DIR}/demo/IPC_NT98533HIFOCUS/ipcam ${PakPath}/rootfs/bin

safe_rm ${PakPath}/rootfs/bin/daemon
DAEMON_SRC=""
for candidate in \
	"${VFWWARE_DIR}/daemon_mbedtls" \
	"${BASE_DIR}/source/nt98533/daemon/daemon_eth2_openssl" \
	"${BASE_DIR}/source/nt98533/daemon/daemon_mbedtls"
do
	if [ -f "${candidate}" ]; then
		DAEMON_SRC="${candidate}"
		break
	fi
done
if [ -z "${DAEMON_SRC}" ]; then
	echo -e "\e[31m[PACK] daemon not found. Expected one of:\e[0m"
	echo "  ${VFWWARE_DIR}/daemon_mbedtls"
	echo "  ${BASE_DIR}/source/nt98533/daemon/daemon_eth2_openssl"
	echo "  ${BASE_DIR}/source/nt98533/daemon/daemon_mbedtls"
	exit 1
fi
echo "[PACK] daemon: ${DAEMON_SRC} -> rootfs/bin/daemon"
cp -f "${DAEMON_SRC}" ${PakPath}/rootfs/bin/daemon
chmod 755 ${PakPath}/rootfs/bin/daemon

### XXX holy 2026-04-16
# voice resources
safe_cp ${HF_SRC}/voice ${PakPath}/rootfs/mnt/custom/voice -rf

cp ${HF_SRC}/shadow ${PakPath}/rootfs/mnt/custom/shadow -f
${BASE_DIR}/enc_file ${HF_SRC}/Certificate/web.key  ${PakPath}/rootfs/mnt/custom/web.key 
cp ${HF_SRC}/Certificate/web.crt  ${PakPath}/rootfs/mnt/custom/ 
# verity_key0.pem = IPL_CUST  daemon 
cp ${HF_SRC}/verity_key0.pem  ${PakPath}/rootfs/mnt/custom/

# web (source tree: pack_fs/source/web/)
WEB_SRC="${BASE_DIR}/source/web"
if [ ! -d "${WEB_SRC}" ]; then
	echo "ERROR: web source not found: ${WEB_SRC}" >&2
	exit 1
fi

mkdir -p ${PakPath}/rootfs/mnt/web
cp -a "${WEB_SRC}/." "${PakPath}/rootfs/mnt/web/"
cp ${HF_SRC}/appweb.conf ${PakPath}/rootfs/mnt/custom -rf


cp ${HF_SRC}/isp_demon ${PakPath}/rootfs/bin


# nls for vfat + ntkimethmac uImage debug/release 
# modules.dep  kernel/fs/nls/nls_iso8859-1.ko  kernel/drivers/net/ethernet/novatek/ntkimethmac.ko
KO_VER="5.10.168"
if [ "${FirmwareType}" = "3" ]; then
	KO_SRC="${HF_SRC}/debug"
	echo "[PACK] kernel modules <- debug (${KO_SRC})"
else
	KO_SRC="${HF_SRC}/release"
	echo "[PACK] kernel modules <- release (${KO_SRC})"
fi
mkdir -p ${PakPath}/rootfs/lib/modules/${KO_VER}/kernel/fs/nls
mkdir -p ${PakPath}/rootfs/lib/modules/${KO_VER}/kernel/drivers/net/ethernet/novatek
safe_cp ${KO_SRC}/nls_iso8859-1.ko ${PakPath}/rootfs/lib/modules/${KO_VER}/kernel/fs/nls/nls_iso8859-1.ko -f
safe_cp ${KO_SRC}/ntkimethmac.ko ${PakPath}/rootfs/lib/modules/${KO_VER}/kernel/drivers/net/ethernet/novatek/ntkimethmac.ko -f


# PTZ stepper motor (SC485SL)
mkdir -p ${PakPath}/rootfs/lib/modules/5.10.168/extra
cp ${HF_SRC}/rts_ptz.ko ${PakPath}/rootfs/lib/modules/5.10.168/extra/rts_ptz.ko -f

# sensor korootfs.tar.bz2  sc485sl6MP/8MP 
if [ -n "${SEN_KO_NAME}" ]; then
	SEN_KO_DST_DIR="${PakPath}/rootfs/lib/modules/${KO_VER}/hdal/${SEN_KO_DIR}"
	mkdir -p "${SEN_KO_DST_DIR}"
	SEN_KO_SRC=""
	for cand in \
		"${HF_SRC}/${SEN_KO_NAME}" \
		"/home/share/ljx/98533/ns02501_linux_sdk/BSP/root-fs/rootfs/lib/modules/${KO_VER}/hdal/${SEN_KO_DIR}/${SEN_KO_NAME}"
	do
		if [ -f "${cand}" ]; then
			SEN_KO_SRC="${cand}"
			break
		fi
	done
	if [ -z "${SEN_KO_SRC}" ]; then
		echo -e "\e[31m[PACK] sensor ko not found: ${SEN_KO_NAME}\e[0m"
		exit 1
	fi
	cp -f "${SEN_KO_SRC}" "${SEN_KO_DST_DIR}/${SEN_KO_NAME}"
	echo -e "\e[32m[PACK] sensor ko <- ${SEN_KO_SRC}\e[0m"
fi
#  rootfs.tar.bz2  EVB sen cfgPWDN/
if [ -n "${SEN_CFG_SRC}" ] && [ -f "${SEN_CFG_SRC}" ]; then
	mkdir -p "${PakPath}/rootfs/mnt/app/sensor"
	cp -f "${SEN_CFG_SRC}" "${PakPath}/rootfs/mnt/app/sensor/${SEN_CFG_NAME}"
	echo -e "\e[32m[PACK] sen cfg <- ${SEN_CFG_SRC}\e[0m"
fi
cp ${HF_SRC}/macpwd 			${PakPath}/rootfs/mnt/custom -rf
cp ${HF_SRC}/customFacInfo   	${PakPath}/rootfs/mnt/custom/customFacInfo  -rf
cp ${HF_SRC}/version_etc   		${PakPath}/rootfs/etc/version  -rf

cp ${HF_SRC}/custom_certinfo.txt   ${PakPath}/rootfs/mnt/custom/  -rf
### hifocus ###
cp ${HF_SRC}/resources/hifocus_ca.crt   ${PakPath}/rootfs/mnt/custom/ca.crt  -rf

rm ${PakPath}/rootfs/usr/lib/libstdc++.so.6* -rf
cp ${HF_SRC}/lib/libstdc++.so.6			${PakPath}/rootfs/usr/lib/ -fL

# isp
### XXX holy 2026-04-07
### isp
mkdir -p ${PakPath}/rootfs/mnt/app/isp
# rootfs.tar.bz2  sensor  isp_*.cfg
# SC635HAI/SC835HAI  adpter_input.c  ISP_DEFAULT_CFG=isp_os02k10_0
find ${PakPath}/rootfs/mnt/app/isp -maxdepth 1 -name 'isp_*.cfg' ! -name "${ISP_CFG_KEEP}" -delete
if [ -n "${ISP_CFG_SRC}" ] && [ -f "${ISP_CFG_SRC}" ]; then
	cp "${ISP_CFG_SRC}" ${PakPath}/rootfs/mnt/app/isp/ -rf
fi
### XXX holy 2026-06-23
### aiisp
# HiSystem.c SENSOR_CFG_PATH=/mnt/custom/sensor.cfg (RLD_CONFIG for AE/AWB/IQ/DNE)
if [ -f "${PakPath}/rootfs/mnt/app/isp/${ISP_CFG_KEEP}" ]; then
	cp ${PakPath}/rootfs/mnt/app/isp/${ISP_CFG_KEEP} ${PakPath}/rootfs/mnt/custom/sensor.cfg -f
elif [ -n "${ISP_CFG_SRC}" ] && [ -f "${ISP_CFG_SRC}" ]; then
	cp "${ISP_CFG_SRC}" ${PakPath}/rootfs/mnt/custom/sensor.cfg -f
else
	echo -e "\e[31m[PACK] sensor.cfg missing: ${ISP_CFG_KEEP}\e[0m"
	exit 1
fi

## iq
## sensor so driver


# S10_SysInit2: rootfs.tar.bz2  rts_ptz insmod/
S10_PTZ_SRC="${HF_SRC}/images/rootfs/etc_Model/etc_COMMON/init.d/S10_SysInit2"
S10_PTZ_MARK='extra/rts_ptz.ko'
for S10_DST in \
	"${PakPath}/rootfs/etc/init.d/S10_SysInit2" \
	"${PakPath}/rootfs/etc_Model/etc_COMMON/init.d/S10_SysInit2"
do
	if [ ! -f "${S10_DST}" ]; then
		continue
	fi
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
	if [ -n "${SEN_MODPROBE}" ]; then
		SEN_KO_MOD="${SEN_KO_NAME%.ko}"
		# EVB S10  sc485sl  sensor6MP/8MP 
		sed -i 's/^modprobe nvt_sen_/#modprobe nvt_sen_/' "${S10_DST}"
		if grep -q "^modprobe ${SEN_KO_MOD}" "${S10_DST}"; then
			echo -e "\e[32m[PACK] S10_SysInit2 already has ${SEN_KO_MOD}: ${S10_DST}\e[0m"
		else
			if grep -q 'modprobe nvt_sen_sc485sl' "${S10_DST}"; then
				sed -i "/modprobe nvt_sen_sc485sl/a\\${SEN_MODPROBE}" "${S10_DST}"
			else
				sed -i "/kflow_videoprocess\/kflow_videoprocess\.ko$/a\\${SEN_MODPROBE}" "${S10_DST}"
			fi
			echo -e "\e[32m[PACK] S10_SysInit2 patched ${SEN_KO_MOD}: ${S10_DST}\e[0m"
		fi
	fi
done



#rm rootfs/custom/font.ttf -rf
# cp source/nt98533/font.ttf rootfs/mnt/custom/font.ttf -rf
### XXX holy 2026-04-07
ASC16_CANDIDATES=(
    "${HF_SRC}/resources/asc16"
)
ASC16_FOUND=""
for f in "${ASC16_CANDIDATES[@]}"; do
    if [ -f "${f}" ]; then
        ASC16_FOUND="${f}"
        break
    fi
done
if [ -n "${ASC16_FOUND}" ]; then
    cp "${ASC16_FOUND}" "${PakPath}/rootfs/mnt/custom/asc16" -f
    echo -e "\e[32m[PACK][ASC16] copied: ${ASC16_FOUND} -> ${PakPath}/rootfs/mnt/custom/asc16\e[0m"
else
    echo -e "\e[31m[PACK][ASC16] NOT FOUND. please place file at one of:\e[0m"
    for f in "${ASC16_CANDIDATES[@]}"; do
        echo -e "\e[31m  - ${f}\e[0m"
    done
fi


safe_rm ${PakPath}/rootfs/etc/shadow
ln -sf /mnt/mtd/Config/shadow ${PakPath}/rootfs/etc/shadow

safe_cp ${BASE_DIR}/random_mac.sh ${PakPath}/rootfs/mnt/custom/random_mac.sh


if [ "${FirmwareType}" = "3" ]; then
	safe_cp ${HF_SRC}/start_hf_debug.sh ${PakPath}/rootfs/mnt/custom/start.sh
	safe_cp ${HF_SRC}/inittab_nologin ${PakPath}/rootfs/etc/inittab -f
	safe_cp ${HF_SRC}/login_hf ${PakPath}/rootfs/bin/ -rf
else
	# safe_cp ${HF_SRC}/start_hf.sh ${PakPath}/rootfs/mnt/custom/start.sh
	# safe_cp ${HF_SRC}/inittab ${PakPath}/rootfs/etc/inittab -f
	# safe_cp ${HF_SRC}/login_hf ${PakPath}/rootfs/bin/ -rf
	# sed -i 's/^root::/root:x:/' ${PakPath}/rootfs/etc/passwd
	# safe_cp ${HF_IMG}/rcS  ${PakPath}/rootfs/etc/init.d/ -rf
	# safe_cp ${HF_SRC}/uart_ctl ${PakPath}/rootfs/bin -rf

	safe_cp ${HF_SRC}/start_hf_debug.sh ${PakPath}/rootfs/mnt/custom/start.sh
	safe_cp ${HF_SRC}/inittab_nologin ${PakPath}/rootfs/etc/inittab -f
	safe_cp ${HF_SRC}/login_hf ${PakPath}/rootfs/bin/ -rf
fi


# AI source
 cp ${HF_SRC}/nvt_model_320_prune37.bin   	${PakPath}/rootfs/mnt/custom/nvt_model_prune37.bin  -rf
 cp ${HF_SRC}/pvdcnn_para_config.txt   	    ${PakPath}/rootfs/mnt/custom/pvdcnn_para_config.txt  -rf
 
 cp ${HF_SRC}/nvt_model.bin  				${PakPath}/rootfs/mnt/custom/nvt_model.bin  -rf
 cp ${HF_SRC}/limit_fdet_para_config.txt    ${PakPath}/rootfs/mnt/custom/limit_fdet_para_config.txt -rf

### holy 2026-08-14
###  
 cp ${HF_SRC}/nvt_model_light.bin   		${PakPath}/rootfs/mnt/custom/nvt_model_light.bin  -rf

 
 ### XXX holy 2026-04-07
 ### nvt_model_533_frame_5_5_1_1_21.binnvt_model_533_frame_5_5_1_1_21_low.bin
 cp ${HF_SRC}/nvt_model_533_frame_5_5_1_1_21.bin	   ${PakPath}/rootfs/mnt/custom/nvt_model_533_frame_5_5_1_1_21.bin -rf
 cp ${HF_SRC}/nvt_model_533_frame_5_5_1_1_21_low.bin   ${PakPath}/rootfs/mnt/custom/nvt_model_533_frame_5_5_1_1_21_low.bin -rf


function get_line()
{
    sed -n -e "/$1/=" $2
}
if safe_cd ${PakPath}/rootfs/mnt/custom/lua/Script/Config/; then
if [[ "" == $m_DefaultHostIp ]];then
        if [ -f custom.lua ]; then
	var=`get_line DefaultHostIp custom.lua`
	sed -i "$var c \	DefaultHostIp = \"192.168.1.2\"," custom.lua
        fi
    fi
fi
cd ${PakPath}



UPGRADE_FILE_NAME="HF-CNC-PXX_CR7N_P_1_R_00_"$Major_V".${SoCDetail}${Vendor}."$Sub_V".${FirmwareType}_"$(date +%d%m%y)
BURN_FILE_NAME="HF-CNC-PXX_CR7N_P_1_R_00_"$Major_V".${SoCDetail}${Vendor}."$Sub_V".${FirmwareType}_"$(date +%d%m%y)_flash.bin
VERSIONCP=${VERSIONCP}.$(date +%d%m%y) 

# PCB,BSPGPIO HF_PRODUCT6MP  XR_50X56_I6X_N11S18_V1
echo "[PACK] PCB_BOARD=${PCB_BOARD}"

#default config
PRODUCTINFO="${PakPath}/rootfs/mnt/custom/ProductInfo"
cat > "${PRODUCTINFO}" <<EOF
CPU=NT98533
SENSORTYPE=${SENSORTYPE}
BOARD_ID=SWORIX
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
SUPPORT_PTZ_TYPE=0
SUPPORT_PTZ=1
SUPPORT_AF=0
SUPPORT_AF_TYPE=0
EOF

${BASE_DIR}/custom_config_hf/HIPC-D3314-LS-N1.conf ${VERSIONCP}  ${VERINFO} ${PCB_BOARD}
${BASE_DIR}/custom_config_hf/HIPC-T4514-LS-N1.conf ${VERSIONCP}  ${VERINFO} ${PCB_BOARD}
${BASE_DIR}/custom_config_hf/HIPC-S5314-LS-N1.conf ${VERSIONCP}  ${VERINFO} ${PCB_BOARD}
${BASE_DIR}/custom_config_hf/HIPC-T4814-LS-N1.conf ${VERSIONCP}  ${VERINFO} ${PCB_BOARD}

cp ${PakPath}/rootfs/mnt/custom/ProductInfo ${PakPath}/rootfs/mnt/custom/sysConfig

echo -n "$VERINFO"  > ${PakPath}/rootfs/mnt/custom/verinfo
#ota
date "+build=%Y.%m.%d.%H.%M.%S" > ${PakPath}/rootfs/mnt/custom/devinfo



rm   ${PakPath}/rootfs/lib/libiperf.so.0.0.0


if [ "${SECURE_BOOT}" = "1" ]; then
	# 1)  rootfs  squashfsrootfs_normal.fs
	# 2)  build_rootfs_hf  verity 
	# 3) “” rootfs.fs  partPack 
	echo "secure boot mode"
	# - genimage.sh verity /
	# - signed_file.sh verity table 
	if [ -x "${BASE_DIR}/mksquashfs" ] && [ -x "${BASE_DIR}/build_rootfs_hf/genimage.sh" ] && [ -f "${SIGNED_FILE_SH}" ]; then
		#  staging  rootfs  squashfs
		"${BASE_DIR}/mksquashfs" ${PakPath}/rootfs ${PakPath}/rootfs_normal.fs -noappend -processors 6 -comp xz
		#  squashfs  secure 
		mkdir -p "${BASE_DIR}/build_rootfs_hf/images"
		cp ${PakPath}/rootfs_normal.fs "${BASE_DIR}/build_rootfs_hf/images/rootfs.squashfs"
		
        cd "${BASE_DIR}/build_rootfs_hf" || exit 1
		#  verity table file_to_sign 
		./genimage.sh sha
		#  verity table  signature/rootfs.squashfs.signature
		mkdir -p signature
		./signed_file.sh pkcs1v15 "${VAULT_TOKEN}" ./file_to_sign/rootfs.squashfs.table signature/rootfs.squashfs.signature

		if [ $? != 0 ]; then
			echo -e "\e[31msignverdatakp hash error\e[0m"
			exit 1
		fi
		#  verity  signed rootfs
		./genimage.sh build
		#  secure  pak  partPack 
		cp release/rootfs.squashfs.signed "${BASE_DIR}/pak/rootfs.fs"
		cp signature/rootfs.squashfs.signature "${BASE_DIR}/pak/rootfs.squashfs.signature"
		#  pak
		cp ./signed_file.sh "${BASE_DIR}/pak/signed_file.sh"
		cd "${BASE_DIR}" || exit 1
	else
		echo -e "\e[33m[PACK][SECURE_BOOT] secure tools missing, fallback to non-secure rootfs.fs\e[0m"
		"${BASE_DIR}/mksquashfs" ${PakPath}/rootfs ${PakPath}/rootfs.fs -noappend -processors 6 -comp xz
	fi
else
	${BASE_DIR}/mksquashfs ${PakPath}/rootfs ${PakPath}/rootfs.fs -noappend -processors 6 -comp xz
fi
# echo "SECURE_BOOT: "$SECURE_BOOT 

:<<EOF
#Ubi:
if [ ! -d "${BASE_DIR}/mtd_ubi/Mtd" ]; then
	mkdir ${BASE_DIR}/mtd_ubi/Mtd
fi
echo "Start to make mtd-x.ubifs ..."

cd ${BASE_DIR}/mtd_ubi/
./mkfs.ubifs -d ${BASE_DIR}/mtd_ubi/Mtd -F -m 2048 -e 126976 -c 20 -x lzo -o ${BASE_DIR}/mtd_ubi/mtd-x.ubifs
cp mtd-x.ubifs ${PakPath}/mtd-x.ubifs

sed -i.bak "s/vol_size=.*/vol_size=2560KiB/" ${BASE_DIR}/mtd_ubi/ubinize.cfg
./ubinize -o ${BASE_DIR}/mtd_ubi/mtd-x.ubifs.img -m 2048 -p 128KiB -s 2048 -M 1 ${BASE_DIR}/mtd_ubi/ubinize.cfg -v
cp mtd-x.ubifs.img ${PakPath}/mtd-x.ubifs.img

cd -
#Ubi finish
EOF



m_ReleasePath=${PakPath}/release/$VERINFO
if [ ! -d ${m_ReleasePath} ];then
	mkdir -p $m_ReleasePath
fi
echo "start pak"
cd ${PakPath}/

if [ ! -d "${PakPath}/mtdfs" ]; then
	mkdir ${PakPath}/mtdfs
fi
${BASE_DIR}/mkfs.jffs2 --pad=0x100000 -d ${PakPath}/mtdfs -e 0x10000 -s 0x100 -l -n -o mtdfs.jffs2

${BASE_DIR}/partPack $UPGRADE_FILE_NAME    u-boot.dtb u-boot.bin uImage rootfs.fs 

# Vault IPL_CUST  + verity_key0.pem  daemon /mnt/custom/verity_key0.pem 
openssl md5 "$UPGRADE_FILE_NAME" | awk '{print $2}' | tr -d '\n' > update.md5
if [ "${SKIP_ONLINE_SIGN}" = "1" ]; then
	echo -e "\e[33m[PACK][SIGN] SKIP_ONLINE_SIGN=1: skip Vault, use dummy 256B pak.signature\e[0m"
	dd if=/dev/zero of=pak.signature bs=256 count=1 status=none
else
	vault_sign_and_verify update.md5 pak.signature
	if [ $? != 0 ]; then
		exit 1
	fi
fi

${BASE_DIR}/appPkg $UPGRADE_FILE_NAME $VERINFO "v9999" 0 1  pak.signature
if [ $? != 0 ]; then
	echo -e "\e[31m[PACK][SIGN] appPkg failed\e[0m"
	exit 1
fi

# appPkg  .bin 
FINAL_UPGRADE_FILE="$UPGRADE_FILE_NAME"
if [ -f "${UPGRADE_FILE_NAME}.bin" ]; then
	FINAL_UPGRADE_FILE="${UPGRADE_FILE_NAME}.bin"
fi
# echo "[PACK][SIGN] final upgrade file: ${FINAL_UPGRADE_FILE}"

if [ "${SKIP_ONLINE_SIGN}" = "1" ]; then
	echo -e "\e[33m[PACK][SIGN] SKIP_ONLINE_SIGN=1: skip signVery vs Vault signature check\e[0m"
else
	verify_pack_signvery_matches_signature "${FINAL_UPGRADE_FILE}" "pak.signature"
	if [ $? != 0 ]; then
		echo -e "\e[31m[PACK][SIGN] signVery in final package does not match pak.signature\e[0m"
		exit 1
	fi
	echo "[PACK][SIGN] final package signVery matches pak.signature"
fi

rm -f "$UPGRADE_FILE_NAME"
echo -e "\e[31mMake ${FINAL_UPGRADE_FILE} Ok \e[0m"


${BASE_DIR}/merge
if [ $? != 0 ]; then
	echo -e "\e[31mMake firmware error\e[0m"
	exit
fi

mv flash.bin $BURN_FILE_NAME

mv ./HF-CNC* $m_ReleasePath

cd ${BASE_DIR}

#  pak/release/$VERINFO
echo "[PACK] cleanup staging..."
safe_rm "${PakPath}/rootfs"
safe_rm "${PakPath}/rootfs.fs"
safe_rm "${PakPath}/rootfs_normal.fs"
safe_rm "${PakPath}/rootfs.squashfs.signature"
safe_rm "${PakPath}/mtdfs.jffs2"
rm -f "${PakPath}/update.md5" \
	"${PakPath}/pak.signature" \
	"${PakPath}/signed_file.sh" \
	"${PakPath}/tmp.txt"
echo -e "\e[31mMake firmware Ok \e[0m"
