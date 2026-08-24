#!/bin/bash
# QD SDK output → sdk_output_poe_d 
# :
#   ./scripts/qd-boot.sh sync /path/to/ns02501_linux_sdk/output
#   ./scripts/qd-boot.sh check
set -euo pipefail

PACK_FS=$(cd "$(dirname "$0")/.." && pwd)
DST="${PACK_FS}/source/nt98533/sdk_output_poe_d"
HF="${PACK_FS}/source/nt98533/hifocus/images"
MANIFEST="${DST}/.qd_manifest"

die() { echo -e "\e[31m[QD-BOOT] $*\e[0m" >&2; exit 1; }
warn() { echo -e "\e[33m[QD-BOOT] $*\e[0m" >&2; }
ok()   { echo "[QD-BOOT] $*"; }

# nvtpack / encrypt_sign Flash  u-bootuImageDTB 
is_nvtpack_image() {
	python3 - "$1" <<'PY'
import sys
b = open(sys.argv[1], "rb").read(0x60)
if len(b) < 0x60:
    sys.exit(1)
if b[0x50:0x54] == b"\x80\x00\x00\x00":
    sys.exit(0)
sys.exit(1)
PY
}

#  QD 
find_qd_file() {
	local qd="$1"
	shift
	local name dir
	for name in "$@"; do
		for dir in "" "raw" "packed" "images"; do
			if [ -n "${dir}" ] && [ -e "${qd}/${dir}/${name}" ]; then
				echo "${qd}/${dir}/${name}"
				return 0
			fi
			if [ -z "${dir}" ] && [ -e "${qd}/${name}" ]; then
				echo "${qd}/${name}"
				return 0
			fi
		done
	done
	return 1
}

copy_one() {
	local src="$1" dst_name="$2" from_label="$3"
	if [ ! -e "${src}" ]; then
		return 1
	fi
	cp -f "${src}" "${DST}/${dst_name}"
	ok "  ${dst_name} <= ${from_label} ($(wc -c < "${src}") bytes)"
	echo "${dst_name}|${src}|$(md5sum "${src}" | awk '{print $1}')" >> "${MANIFEST}.tmp"
	return 0
}

# Loader  Flash 0x10000  nvtpack  d00dfeed  DTB
is_flash_dtb() {
	if is_nvtpack_image "$1"; then
		return 0
	fi
	python3 - "$1" <<'PY'
import sys
sys.exit(0 if open(sys.argv[1], "rb").read(4) == b"\xd0\x0d\xfe\xed" else 1)
PY
	[ $? -eq 0 ] && return 1
	return 1
}

resolve_encrypted_image() {
	local qd="$1" label="$2" enc_name="$3"
	shift 3
	local plain enc
	plain=$(find_qd_file "${qd}" "$@") || true
	enc=$(find_qd_file "${qd}" "${enc_name}") || true

	if [ -n "${enc}" ] && is_nvtpack_image "${enc}"; then
		echo "${enc}"
		return 0
	fi
	if [ -n "${plain}" ] && is_nvtpack_image "${plain}"; then
		echo "${plain}"
		return 0
	fi
	if [ -n "${plain}" ] && [ -n "${enc}" ]; then
		die "${label}  ${enc_name}nvtpack  ${plain##*/}"
	fi
	if [ -n "${plain}" ]; then
		die "${plain##*/}  QD  pack  ${enc_name}"
	fi
	die "QD  ${label}${enc_name} / ${*}"
}

resolve_flash_dtb() {
	local qd="$1" plain enc
	plain=$(find_qd_file "${qd}" nvt-evb.bin) || true
	enc=$(find_qd_file "${qd}" nvt-evb.encrypted.bin) || true

	if [ -n "${enc}" ] && is_flash_dtb "${enc}"; then
		echo "${enc}"
		return 0
	fi
	if [ -n "${plain}" ] && is_flash_dtb "${plain}"; then
		echo "${plain}"
		return 0
	fi
	if [ -n "${plain}" ] && [ -n "${enc}" ]; then
		die "QD  nvt-evb.bin()  nvt-evb.encrypted.binFlash  encryptednvtpack "
	fi
	if [ -n "${plain}" ]; then
		die "nvt-evb.bin  FDTLoader  QD  pack  nvt-evb.encrypted.bin"
	fi
	die "QD  nvt-evb.encrypted.bin / nvt-evb.bin"
}

cmd_sync() {
	local QD="${1:-}"
	[ -n "${QD}" ] || die ": $0 sync <QD_output>"
	[ -d "${QD}" ] || die ": ${QD}"

	mkdir -p "${DST}"
	: > "${MANIFEST}.tmp"
	echo "# synced $(date -Iseconds) from ${QD}" > "${MANIFEST}.tmp"

	ok " QD boot → ${DST}"

	# ---  QD uboot /  / Flash  DTB *.encrypted.bin → ---
	local ub ui dtb_flash dtb_plain
	ub=$(resolve_encrypted_image "${QD}" u-boot u-boot.encrypted.bin u-boot.bin)
	ui=$(resolve_encrypted_image "${QD}" uImage uImage.encrypted.bin uImage.bin uImage)
	dtb_flash=$(resolve_flash_dtb "${QD}")

	copy_one "${ub}"  u-boot.bin   "${ub}"
	copy_one "${ui}"  uImage.bin   "${ui}"
	copy_one "${dtb_flash}" nvt-evb.bin "${dtb_flash}"
	ok "  (Flash  nvtpack  DTB →  pak/u-boot.dtb nvt-evb.bin)"

	dtb_plain=$(find_qd_file "${QD}" nvt-evb.bin) || true
	if [ -n "${dtb_plain}" ] && [ "${dtb_plain}" != "${dtb_flash}" ]; then
		copy_one "${dtb_plain}" nvt-evb.plain.bin "${dtb_plain}"
	fi

	# --- loader / uenv / restoreQD  sdk_output_poe_d  hifocus ---
	local loader uenv restore
	loader=$(find_qd_file "${QD}" loader) || true
	uenv=$(find_qd_file "${QD}" uenv) || true
	restore=$(find_qd_file "${QD}" u-boot.dtb.restore) || true

	if [ -n "${loader}" ]; then
		copy_one "${loader}" loader "${loader}"
	elif [ -e "${DST}/loader" ]; then
		ok "  loader  sdk_output_poe_d/  ($(md5sum "${DST}/loader" | awk '{print $1}'))"
		echo "loader|${DST}/loader|$(md5sum "${DST}/loader" | awk '{print $1}')" >> "${MANIFEST}.tmp"
	elif [ -e "${HF}/loader" ]; then
		copy_one "${HF}/loader" loader "${HF}/loader (QD  loader)"
	else
		die " loader ${DST}/loader  QD output"
	fi

	if [ -n "${uenv}" ]; then
		copy_one "${uenv}" uenv "${uenv}"
	elif [ -e "${DST}/uenv" ]; then
		ok "  uenv  sdk_output_poe_d/ "
		echo "uenv|${DST}/uenv|$(md5sum "${DST}/uenv" | awk '{print $1}')" >> "${MANIFEST}.tmp"
	elif [ -e "${HF}/uenv" ]; then
		copy_one "${HF}/uenv" uenv "${HF}/uenv ()"
	else
		die " uenv"
	fi

	if [ -n "${restore}" ]; then
		copy_one "${restore}" u-boot.dtb.restore "${restore}"
	elif [ -e "${DST}/u-boot.dtb.restore" ]; then
		ok "  u-boot.dtb.restore  sdk_output_poe_d/ "
		echo "u-boot.dtb.restore|${DST}/u-boot.dtb.restore|$(md5sum "${DST}/u-boot.dtb.restore" | awk '{print $1}')" >> "${MANIFEST}.tmp"
	elif [ -e "${HF}/u-boot.dtb.restore" ]; then
		copy_one "${HF}/u-boot.dtb.restore" u-boot.dtb.restore "${HF}/u-boot.dtb.restore ()"
	else
		die " u-boot.dtb.restore"
	fi

	# Config.txt QD  --use-qd-config
	if [ ! -e "${DST}/Config.txt" ]; then
		cp "${HF}/Config.txt" "${DST}/Config.txt"
		warn " Config.txt hifocus 16MB "
	fi

	mv -f "${MANIFEST}.tmp" "${MANIFEST}"
	ok ": ./scripts/qd-boot.sh check"
}

cmd_check() {
	local missing=0
	local f sz max

	echo "[QD-BOOT]  ${DST}"
	for f in Config.txt loader uenv u-boot.dtb.restore nvt-evb.bin u-boot.bin uImage.bin; do
		if [ ! -e "${DST}/${f}" ]; then
			echo -e "\e[31m  MISSING ${f}\e[0m"
			missing=1
		else
			sz=$(wc -c < "${DST}/${f}")
			echo "  OK ${f} (${sz} bytes) md5=$(md5sum "${DST}/${f}" | awk '{print $1}')"
		fi
	done

	if [ "${missing}" -ne 0 ]; then
		die "boot : ./scripts/qd-boot.sh sync <QD_output>"
	fi

	#  encrypted nvt-evb.bin  → 
	if ! is_flash_dtb "${DST}/nvt-evb.bin"; then
		if [ -e "${DST}/nvt-evb.encrypted.bin" ] && is_flash_dtb "${DST}/nvt-evb.encrypted.bin"; then
			warn "nvt-evb.bin  FDT: cp nvt-evb.encrypted.bin → nvt-evb.bin"
			cp -f "${DST}/nvt-evb.encrypted.bin" "${DST}/nvt-evb.bin"
		else
			local qd_fix="${QD_OUTPUT:-/home/share/ljx/98533/ns02501_linux_sdk/output}"
			if [ -d "${qd_fix}" ]; then
				warn " QD output  DTB: ${qd_fix}"
				local enc
				enc=$(find_qd_file "${qd_fix}" nvt-evb.encrypted.bin) || true
				if [ -n "${enc}" ] && is_flash_dtb "${enc}"; then
					cp -f "${enc}" "${DST}/nvt-evb.bin"
					[ -e "${DST}/nvt-evb.encrypted.bin" ] || cp -f "${enc}" "${DST}/nvt-evb.encrypted.bin"
					ok "  nvt-evb.bin <= ${enc}"
				fi
			fi
		fi
	fi
	if ! is_flash_dtb "${DST}/nvt-evb.bin"; then
		die "nvt-evb.bin  Flash : ./scripts/qd-boot.sh sync <QD_output>  cp nvt-evb.encrypted.bin nvt-evb.bin"
	fi
	ok "nvt-evb.bin  Flash encrypt_sign d00dfeed"

	for f in u-boot.bin uImage.bin; do
		case "${f}" in
			u-boot.bin) enc_name="u-boot.encrypted.bin" ;;
			uImage.bin) enc_name="uImage.encrypted.bin" ;;
		esac
		if ! is_nvtpack_image "${DST}/${f}"; then
			local qd_fix="${QD_OUTPUT:-/home/share/ljx/98533/ns02501_linux_sdk/output}" enc=""
			if [ -d "${qd_fix}" ]; then
				enc=$(find_qd_file "${qd_fix}" "${enc_name}") || true
				if [ -n "${enc}" ] && is_nvtpack_image "${enc}"; then
					warn "${f}  uImage/: cp ${enc_name} → ${f}"
					cp -f "${enc}" "${DST}/${f}"
				fi
			fi
		fi
		if ! is_nvtpack_image "${DST}/${f}"; then
			die "${f}  nvtpack  ${enc_name}: ./scripts/qd-copy-encrypted-boot.sh <QD_output>"
		fi
		python3 - "${DST}/${f}" <<'PY'
import struct, sys
b = open(sys.argv[1], "rb").read(0x6c)
binlen = struct.unpack_from("<I", b, 0x68)[0]
if binlen == 0 or binlen > 0x200000:
    raise SystemExit(f"BinLength@0x68 invalid: {binlen}")
PY
		ok "${f}  Flash BinLength "
	done

	# u-boot 
	max=$((0xA0000))
	sz=$(wc -c < "${DST}/u-boot.bin")
	if [ "${sz}" -gt "${max}" ]; then
		die "u-boot.bin ${sz} > Config Sector3 0xA0000 (${max})"
	fi
	ok "u-boot.bin  0xA0000 "

	# uImage  0x200000
	max=$((0x200000))
	sz=$(wc -c < "${DST}/uImage.bin")
	if [ "${sz}" -gt "${max}" ]; then
		die "uImage.bin ${sz} > Config Sector5 0x200000"
	fi
	ok "uImage.bin  0x200000 "

	# Config  <= 16MB
	local cfg="${DST}/Config.txt"
	local max_end
	max_end=$(awk '
		/StartAddr/ { if (match($0, /0x[0-9A-Fa-f]+/)) start=strtonum(substr($0, RSTART, RLENGTH)) }
		/Length/ && start != "" {
			if (match($0, /0x[0-9A-Fa-f]+/)) {
				len=strtonum(substr($0, RSTART, RLENGTH))
				e=start+len
				if (e>max) max=e
				start=""
			}
		}
		END { printf "%d", max+0 }
	' "${cfg}")
	if [ "${max_end}" -gt $((0x1000000)) ]; then
		die "Config.txt flash end 0x$(printf '%X' "${max_end}") > 16MB"
	fi
	ok "Config flash end: 0x$(printf '%X' "${max_end}") / 0x1000000"

	ok ""
}

usage() {
	cat <<EOF
:
  $0 sync <QD_output>    QD SDK output  boot  sdk_output_poe_d
  $0 check                  DTB

:
  $0 sync /home/share/ljx/.../ns02501_linux_sdk/output
  $0 check
EOF
}

case "${1:-}" in
	sync) shift; cmd_sync "${1:-}" ;;
	check) cmd_check ;;
	-h|--help|help) usage ;;
	*) usage; exit 1 ;;
esac
