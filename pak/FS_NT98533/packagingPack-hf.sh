BASE_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
VFWWARE_DIR=${VFWWARE_DIR:-$(cd "${BASE_DIR}/../../vfware" && pwd)}
if [ ! -d "${BASE_DIR}/source/nt98533" ]; then
	echo -e "\e[31m[PACK] BSP source not found: ${BASE_DIR}/source\e[0m"
	echo "Link or copy nt98533 BSP under pak/FS_NT98533/source (see README)."
	exit 1
fi
if [ ! -f "${VFWWARE_DIR}/demo/IPC_NT98533HIFOCUS/ipcam" ]; then
	echo -e "\e[31m[PACK] ipcam not found. Build vfware first: cd vfware/Build/IPC_NT_98533_HF_C001 && make\e[0m"
	exit 1
fi
Major_V="01"
Sub_V="36"
SoCDetail="0"
Vendor="03"
FirmwareType="3"  #1 : release 2: Testing 3: Debug
SECURE_BOOT=0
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

generate_rsa_pem_from_txt() {
    # : generate_rsa_pem_from_txt <rsa_priv.txt> <out.pem>
    local rsa_txt="$1"
    local out_pem="$2"
    python3 - "$rsa_txt" "$out_pem" <<'PY'
import base64
import sys
from textwrap import wrap

in_file = sys.argv[1]
out_file = sys.argv[2]
kv = {}

with open(in_file, "r", encoding="utf-8") as f:
    for raw in f:
        line = raw.strip()
        if not line or "=" not in line:
            continue
        k, v = line.split("=", 1)
        kv[k.strip()] = int(v.strip(), 16)

required = ["N", "D", "P", "Q"]
for key in required:
    if key not in kv:
        raise SystemExit(f"missing key in rsa txt: {key}")

n = kv["N"]
d = kv["D"]
p = kv["P"]
q = kv["Q"]
e = 65537
dp = kv.get("DP", d % (p - 1))
dq = kv.get("DQ", d % (q - 1))
qp = kv.get("QP", pow(q, -1, p))

def to_bytes(i):
    length = (i.bit_length() + 7) // 8
    return i.to_bytes(length, "big")

def der_len(x):
    if x < 0x80:
        return bytes([x])
    b = []
    while x:
        b.append(x & 0xff)
        x >>= 8
    b = bytes(reversed(b))
    return bytes([0x80 | len(b)]) + b

def der_int(i):
    b = to_bytes(i)
    if len(b) == 0:
        b = b"\x00"
    if b[0] & 0x80:
        b = b"\x00" + b
    return b"\x02" + der_len(len(b)) + b

def der_seq(*items):
    body = b"".join(items)
    return b"\x30" + der_len(len(body)) + body

pkcs1 = der_seq(
    der_int(0), der_int(n), der_int(e), der_int(d),
    der_int(p), der_int(q), der_int(dp), der_int(dq), der_int(qp)
)

pem = (
    "-----BEGIN RSA PRIVATE KEY-----\n"
    + "\n".join(wrap(base64.b64encode(pkcs1).decode(), 64))
    + "\n-----END RSA PRIVATE KEY-----\n"
)
with open(out_file, "w", encoding="utf-8") as f:
    f.write(pem)
PY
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

TOOLS_DIR=${BASE_DIR}/tools
IMAGE_DIR=${BASE_DIR}/images
PakPath=${BASE_DIR}/pak

cleanup_staging() {
	safe_rm "${PakPath}/rootfs"
	safe_rm "${BASE_DIR}/source/web_websocket_hf"
	safe_rm "${PakPath}/web_tmp"
}
trap cleanup_staging EXIT

if [ ! -d ${PakPath} ];then
	mkdir -p $PakPath
fi

safe_cp ${BASE_DIR}/source/nt98533/hifocus/images/loader               $PakPath -rf
safe_cp ${BASE_DIR}/source/nt98533/hifocus/images/u-boot.dtb           $PakPath -rf
safe_cp ${BASE_DIR}/source/nt98533/hifocus/images/u-boot.dtb.restore   $PakPath -rf
safe_cp ${BASE_DIR}/source/nt98533/hifocus/images/uenv                 $PakPath -rf
if [ "${FirmwareType}" = "3" ]; then
	# Debug firmware: use debug boot images
	safe_cp ${BASE_DIR}/source/nt98533/hifocus/images/debug/u-boot.bin $PakPath -f
	safe_cp ${BASE_DIR}/source/nt98533/hifocus/images/debug/uImage     $PakPath -f
else
	# Non-debug firmware (release/testing/others)
	safe_cp ${BASE_DIR}/source/nt98533/hifocus/images/release/u-boot.bin $PakPath -rf
	safe_cp ${BASE_DIR}/source/nt98533/hifocus/images/release/uImage     $PakPath -rf
fi
safe_cp ${BASE_DIR}/source/nt98533/hifocus/images/Config.txt           $PakPath -rf


# Always start from a clean rootfs staging directory to avoid
# stale files (especially old web assets with hashed names).
safe_rm ${PakPath}/rootfs
mkdir -p ${PakPath}/rootfs

# Remove previous packed rootfs image to avoid confusion.
safe_rm ${PakPath}/rootfs.fs

mkdir -p ${PakPath}/rootfs

tar --no-same-owner -xjf ${BASE_DIR}/source/nt98533/hifocus/images/rootfs.tar.bz2 -C ${PakPath}/rootfs

safe_rm ${PakPath}/rootfs/mnt/custom/dbgproxy  > /dev/null
safe_rm ${PakPath}/rootfs/mnt/custom/ProductInfo  > /dev/null
safe_rm ${PakPath}/rootfs/usr/lib/libjson-c.*   > /dev/null
safe_rm ${PakPath}/rootfs/mnt/custom/Config/hostapd.conf   > /dev/null

safe_cp ${VFWWARE_DIR}/demo/IPC_NT98533HIFOCUS/ipcam ${PakPath}/rootfs/bin

safe_rm ${PakPath}/rootfs/bin/daemon
DAEMON_SRC=""
for candidate in \
	"${VFWWARE_DIR}/daemon_mbedtls" \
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
	echo "  ${BASE_DIR}/source/nt98533/daemon/daemon_mbedtls"
	exit 1
fi
echo "[PACK] daemon: ${DAEMON_SRC} -> rootfs/bin/daemon"
cp -f "${DAEMON_SRC}" ${PakPath}/rootfs/bin/daemon
chmod 755 ${PakPath}/rootfs/bin/daemon

### XXX holy 2026-04-16
# voice resources
safe_rm ${PakPath}/rootfs/mnt/custom/voice
safe_cp ${BASE_DIR}/source/nt98533/hifocus/voice ${PakPath}/rootfs/mnt/custom/voice -rf

#cp ${BASE_DIR}/source/RTS3917N/dropbear/dropbear rootfs/bin/dropbear
#cp ${BASE_DIR}/source/RTS3917N/dropbear/dropbearkey rootfs/bin/dropbearkey
#cp source/RTS3917N/dropbear/shadow rootfs/mnt/custom/shadow 
${BASE_DIR}/enc_file ${BASE_DIR}/source/nt98533/hifocus/Certificate/web.key  ${PakPath}/rootfs/mnt/custom/web.key 
cp ${BASE_DIR}/source/nt98533/hifocus/Certificate/web.crt  ${PakPath}/rootfs/mnt/custom/ 
cp ${BASE_DIR}/source/nt98533/hifocus/verity_key0.pem  ${PakPath}/rootfs/mnt/custom/

# web
if [ -d ${PakPath}/web_tmp ];then
	rm -rf ${PakPath}/web_tmp
fi

mkdir -p ${PakPath}/rootfs/mnt/web

tar --no-same-owner -xzf ${BASE_DIR}/source/web_websocket_hf.tar.gz -C ${PakPath}/rootfs/mnt/web
cp ${BASE_DIR}/source/nt98533/hifocus/appweb.conf ${PakPath}/rootfs/mnt/custom -rf
if [ -f ${BASE_DIR}/source/nt98533/hifocus/bin/wbsrv ]; then cp ${BASE_DIR}/source/nt98533/hifocus/bin/wbsrv ${PakPath}/rootfs/bin -rf; fi
#
cp ${BASE_DIR}/source/nt98533/hifocus/isp_demon ${PakPath}/rootfs/bin


### hifocus ###
cp ${BASE_DIR}/source/nt98533/hifocus/start_hf.sh ${PakPath}/rootfs/mnt/custom/start.sh
# nls for vfat: same tree as fat.ko/vfat.ko (modules.dep already lists kernel/fs/nls/nls_iso8859-1.ko)
mkdir -p ${PakPath}/rootfs/lib/modules/5.10.168/kernel/fs/nls
cp ${BASE_DIR}/source/nt98533/hifocus/nls_iso8859-1.ko ${PakPath}/rootfs/lib/modules/5.10.168/kernel/fs/nls/nls_iso8859-1.ko -f

cp ${BASE_DIR}/source/nt98533/hifocus/macpwd 			${PakPath}/rootfs/mnt/custom -rf
cp ${BASE_DIR}/source/nt98533/hifocus/customFacInfo   	${PakPath}/rootfs/mnt/custom/customFacInfo  -rf
cp ${BASE_DIR}/source/nt98533/hifocus/version_etc   	${PakPath}/rootfs/etc/version  -rf
# 
#cp source/nt98533/hifocus/custom_certinfo.txt   rootfs/mnt/custom/  -rf
### hifocus ###
# cp source/nt98533/hifocus/resources/dmptest-juancloud-ca.pem   rootfs/mnt/custom  -rf
 cp ${BASE_DIR}/source/nt98533/hifocus/resources/hifocus_ca.crt   ${PakPath}/rootfs/mnt/custom/ca.crt  -rf
# cp source/nt98533/hifocus/resources/cert.cert   rootfs/bin -rf
# cp source/nt98533/hifocus/resources/key.key  rootfs/bin -rf
# cp source/nt98533/hifocus/resources/certfire.crt  rootfs/mnt/custom -rf
# cp source/nt98533/hifocus/resources/onvif_config.xml  rootfs/mnt/custom/Config -rf
# cp source/nt98533/hifocus/resources/jdmpsdk.dat  rootfs/bin/jdmpsdk.dat -rf

#lib
##gdb
# cp source/nt98533/gdb_lib/* rootfs/usr/lib -rf
##comlib
rm ${PakPath}/rootfs/usr/lib/libstdc++.so.6* -rf
cp ${BASE_DIR}/source/nt98533/hifocus/lib/libstdc++.so.6			${PakPath}/rootfs/usr/lib/ -fL

# isp
### XXX holy 2026-04-07
### isp
mkdir -p ${PakPath}/rootfs/mnt/app/isp
cp ${BASE_DIR}/source/nt98533/hifocus/resources/sensor_cfg/isp_sc485sl_0.cfg ${PakPath}/rootfs/mnt/app/isp/ -rf

## iq
## sensor so driver


# 


#  nn


# 
#rm rootfs/custom/font.ttf -rf
# cp source/nt98533/font.ttf rootfs/mnt/custom/font.ttf -rf
### XXX holy 2026-04-07
ASC16_CANDIDATES=(
    "${BASE_DIR}/source/nt98533/hifocus/resources/asc16"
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

# 
safe_rm ${PakPath}/rootfs/etc/shadow
ln -sf /mnt/mtd/Config/shadow ${PakPath}/rootfs/etc/shadow

safe_cp ${BASE_DIR}/random_mac.sh ${PakPath}/rootfs/mnt/custom/random_mac.sh

# 
if [ "${FirmwareType}" = "3" ]; then
	safe_cp ${BASE_DIR}/source/nt98533/hifocus/inittab_nologin ${PakPath}/rootfs/etc/inittab -f
	safe_cp ${BASE_DIR}/source/nt98533/hifocus/login_hf ${PakPath}/rootfs/bin/ -rf
else
	safe_cp ${BASE_DIR}/source/nt98533/hifocus/inittab ${PakPath}/rootfs/etc/inittab -f
fi


# AI source
 cp ${BASE_DIR}/source/nt98533/hifocus/nvt_model_320_prune37.bin   	${PakPath}/rootfs/mnt/custom/nvt_model_prune37.bin  -rf
 cp ${BASE_DIR}/source/nt98533/hifocus/pvdcnn_para_config.txt   	${PakPath}/rootfs/mnt/custom/pvdcnn_para_config.txt  -rf
 
 cp ${BASE_DIR}/source/nt98533/hifocus/nvt_model.bin  				${PakPath}/rootfs/mnt/custom/nvt_model.bin  -rf
 cp ${BASE_DIR}/source/nt98533/hifocus/limit_fdet_para_config.txt   ${PakPath}/rootfs/mnt/custom/limit_fdet_para_config.txt -rf
 
 ### XXX holy 2026-04-07
 ### nvt_model_533_frame_5_5_1_1_5.binnvt_model_533_frame_5_5_1_1_5_low.bin
 cp ${BASE_DIR}/source/nt98533/hifocus/nvt_model_533_frame_5_5_1_1_5.bin	   ${PakPath}/rootfs/mnt/custom/nvt_model_533_frame_5_5_1_1_5.bin -rf
 cp ${BASE_DIR}/source/nt98533/hifocus/nvt_model_533_frame_5_5_1_1_5_low.bin   ${PakPath}/rootfs/mnt/custom/nvt_model_533_frame_5_5_1_1_5_low.bin -rf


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
echo $UPGRADE_FILE_NAME
echo $BURN_FILE_NAME
echo $VERSIONCP

#default config
echo "CPU=NT98533"  > ${PakPath}/rootfs/mnt/custom/ProductInfo   
echo "SENSORTYPE=SC485SL"  >> ${PakPath}/rootfs/mnt/custom/ProductInfo
echo "BOARD_ID=SWORIX"  >> ${PakPath}/rootfs/mnt/custom/ProductInfo
echo "PRODUCT_MODULE=HI-DL31" >> ${PakPath}/rootfs/mnt/custom/ProductInfo
echo "NET_ITF=WIFI"  >> ${PakPath}/rootfs/mnt/custom/ProductInfo
echo "PRODUCT_NAME=WJA_HOME_NOVATEK98533_SC485SL_4MP"  >> ${PakPath}/rootfs/mnt/custom/ProductInfo
echo "SUPPLY_LIGHT=OFF"  >> ${PakPath}/rootfs/mnt/custom/ProductInfo
echo "CHN_NAME=IPC"  >> ${PakPath}/rootfs/mnt/custom/ProductInfo
echo "VERINFO=$VERINFO"  >> ${PakPath}/rootfs/mnt/custom/ProductInfo
echo "RES_TRANSFER=0"  >> ${PakPath}/rootfs/mnt/custom/ProductInfo
echo "MOULD_TYPE=0"  >> ${PakPath}/rootfs/mnt/custom/ProductInfo
echo "IRCUT=0"  >> ${PakPath}/rootfs/mnt/custom/ProductInfo
echo "SUPPORTWIFI=0"  >> ${PakPath}/rootfs/mnt/custom/ProductInfo
echo "SUPPORTMP4=0"  >> ${PakPath}/rootfs/mnt/custom/ProductInfo
echo "SUPPORTQRCODE=0"  >> ${PakPath}/rootfs/mnt/custom/ProductInfo
echo "SUPPORT4G=0"  >> ${PakPath}/rootfs/mnt/custom/ProductInfo
echo "SUPPORTWEB=1"  >> ${PakPath}/rootfs/mnt/custom/ProductInfo
echo "AudioInMode=2"  >> ${PakPath}/rootfs/mnt/custom/ProductInfo
echo "AudioOutMode=2"  >> ${PakPath}/rootfs/mnt/custom/ProductInfo
echo "DefaultLampSourceMode=1"  >> ${PakPath}/rootfs/mnt/custom/ProductInfo
echo "IQFILE=auto"  >> ${PakPath}/rootfs/mnt/custom/ProductInfo
echo "VERSIONCP=$VERSIONCP"  >> ${PakPath}/rootfs/mnt/custom/ProductInfo
echo "SUPPORTTF=1"  >> ${PakPath}/rootfs/mnt/custom/ProductInfo
echo "SUPPORTWHITELED=1"  >> ${PakPath}/rootfs/mnt/custom/ProductInfo
echo "SUPPORTSPEAKER=1"  >> ${PakPath}/rootfs/mnt/custom/ProductInfo


# 
#Q03 
#./custom_config_hf/HIPC-T4503-ADL-R1.conf ${VERSIONCP}  ${VERINFO}


cp ${PakPath}/rootfs/mnt/custom/ProductInfo ${PakPath}/rootfs/mnt/custom/sysConfig

echo -n "$VERINFO"  > ${PakPath}/rootfs/mnt/custom/verinfo
#ota
date "+build=%Y.%m.%d.%H.%M.%S" > ${PakPath}/rootfs/mnt/custom/devinfo


#
rm   ${PakPath}/rootfs/lib/libiperf.so.0.0.0


if ([ 1 == $SECURE_BOOT ]);then
	# 1)  rootfs  squashfsrootfs_normal.fs
	# 2)  build_rootfs_hf  verity 
	# 3) “” rootfs.fs  partPack 
	echo "secure boot mode"
	# - genimage.sh verity /
	# - signed_file.sh verity table 
	if [ -x "${BASE_DIR}/mksquashfs" ] && [ -x "${BASE_DIR}/build_rootfs_hf/genimage.sh" ] && [ -x "${BASE_DIR}/build_rootfs_hf/signed_file.sh" ]; then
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
		./signed_file.sh pkcs1v15 s.YbDexIEUtmBI2FeYetWVgdrE ./file_to_sign/rootfs.squashfs.table signature/rootfs.squashfs.signature
		# 
		if [ $? != 0 ]; then
			echo -e "\e[31msignverdatakp hash error\e[0m"
			exit 1
		fi
		#  verity  signed rootfs
		./genimage.sh build
		#  secure  pak  partPack 
		cp release/rootfs.squashfs.signed "${PakPath}/rootfs.fs"
		cp signature/rootfs.squashfs.signature "${PakPath}/rootfs.squashfs.signature"
		#  pak
		cp ./signed_file.sh "${PakPath}/signed_file.sh"
		cd "${BASE_DIR}" || exit 1
	else
		echo -e "\e[33m[PACK][SECURE_BOOT] secure tools missing, fallback to non-secure rootfs.fs\e[0m"
		"${BASE_DIR}/mksquashfs" ${PakPath}/rootfs ${PakPath}/rootfs.fs -noappend -processors 6 -comp xz
	fi
else
	${BASE_DIR}/mksquashfs ${PakPath}/rootfs ${PakPath}/rootfs.fs -noappend -processors 6 -comp xz
fi
echo "SECURE_BOOT: "$SECURE_BOOT 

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
${BASE_DIR}/mkfs.jffs2 --pad=0x300000 -d ${PakPath}/mtdfs -e 0x10000 -s 0x100 -l -n -o mtdfs.jffs2

${BASE_DIR}/partPack $UPGRADE_FILE_NAME    u-boot.dtb u-boot.bin uImage rootfs.fs 

# local sign (no web):
# 1)  md5 
# 2)  rsa_priv.txt  PEM 
# 3)  OpenSSL (SHA256 + RSA PKCS1 v1.5)  update.md5 
# 4) 
RSA_TXT_FILE=""
for key_candidate in \
	"${BASE_DIR}/rsa_priv.txt" \
	"${BASE_DIR}/../rsa_priv.txt"
do
	if [ -f "${key_candidate}" ]; then
		RSA_TXT_FILE="${key_candidate}"
		break
	fi
done

RSA_TMP_PEM="${PakPath}/rsa_priv_from_txt.pem"
VERIFY_PUBKEY="${PakPath}/rootfs/mnt/custom/verity_key0.pem"
if [ -z "${RSA_TXT_FILE}" ]; then
	echo -e "\e[31m[PACK][SIGN] missing private key, checked: ${BASE_DIR}/rsa_priv.txt and ${BASE_DIR}/../rsa_priv.txt\e[0m"
	exit 1
fi
echo "[PACK][SIGN] using private key source: ${RSA_TXT_FILE}"

openssl md5 "$UPGRADE_FILE_NAME" | awk '{print $2}' | tr -d '\n' > update.md5

generate_rsa_pem_from_txt "${RSA_TXT_FILE}" "${RSA_TMP_PEM}"
if [ $? != 0 ]; then
	echo -e "\e[31m[PACK][SIGN] generate pem from rsa_priv.txt failed\e[0m"
	exit 1
fi

#  modulus
if [ -f "${VERIFY_PUBKEY}" ]; then
	PRIV_MODULUS=$(openssl rsa -in "${RSA_TMP_PEM}" -pubout 2>/dev/null | openssl rsa -pubin -modulus -noout 2>/dev/null | cut -d= -f2)
	PUB_MODULUS=$(openssl rsa -pubin -in "${VERIFY_PUBKEY}" -modulus -noout 2>/dev/null | cut -d= -f2)
	if [ -n "${PRIV_MODULUS}" ] && [ -n "${PUB_MODULUS}" ]; then
		if [ "${PRIV_MODULUS}" = "${PUB_MODULUS}" ]; then
			echo "[PACK][SIGN] modulus match: private key pairs with device pubkey"
		else
			echo -e "\e[31m[PACK][SIGN] modulus mismatch: private key does NOT match device pubkey\e[0m"
			rm -f "${RSA_TMP_PEM}"
			exit 1
		fi
	else
		echo -e "\e[33m[PACK][SIGN] failed to read modulus, continue with signature verify check\e[0m"
	fi
fi

openssl dgst -sha256 -sign "${RSA_TMP_PEM}" -out pak.signature update.md5
if [ $? != 0 ]; then
	echo -e "\e[31m[PACK][SIGN] openssl sign failed\e[0m"
	rm -f "${RSA_TMP_PEM}"
	exit 1
fi

if [ -f "${VERIFY_PUBKEY}" ]; then
	openssl dgst -sha256 -verify "${VERIFY_PUBKEY}" -signature pak.signature update.md5 > /dev/null
	if [ $? != 0 ]; then
		echo -e "\e[31m[PACK][SIGN] local verify failed with ${VERIFY_PUBKEY}\e[0m"
		rm -f "${RSA_TMP_PEM}"
		exit 1
	fi
	echo "[PACK][SIGN] local verify ok"
else
	echo -e "\e[33m[PACK][SIGN] pubkey not found, skip local verify: ${VERIFY_PUBKEY}\e[0m"
fi

rm -f "${RSA_TMP_PEM}"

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
echo "[PACK][SIGN] final upgrade file: ${FINAL_UPGRADE_FILE}"

verify_pack_signvery_matches_signature "${FINAL_UPGRADE_FILE}" "pak.signature"
if [ $? != 0 ]; then
	echo -e "\e[31m[PACK][SIGN] signVery in final package does not match pak.signature\e[0m"
	exit 1
fi
echo "[PACK][SIGN] final package signVery matches pak.signature"

rm -f "$UPGRADE_FILE_NAME"
echo -e "\e[31mMake ${FINAL_UPGRADE_FILE} Ok \e[0m"

# 
${BASE_DIR}/merge
if [ $? != 0 ]; then
	echo -e "\e[31mMake firmware error\e[0m"
	exit
fi

mv flash.bin $BURN_FILE_NAME

mv ./HF-CNC* $m_ReleasePath

cd ${BASE_DIR}

#mv $UPGRADE_FILE_NAME pak
#mv $BURN_FILE_NAME pak

echo -e "\e[31mMake firmware Ok \e[0m"
