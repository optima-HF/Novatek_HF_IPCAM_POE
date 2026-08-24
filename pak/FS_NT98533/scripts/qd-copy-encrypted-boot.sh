#!/bin/bash
#  QD SDK output  encrypted boot  sdk_output_poe_d POE-D 
# :
#   ./scripts/qd-copy-encrypted-boot.sh
#   ./scripts/qd-copy-encrypted-boot.sh /path/to/ns02501_linux_sdk/output
set -euo pipefail

PACK_FS=$(cd "$(dirname "$0")/.." && pwd)
QD_OUTPUT="${1:-${QD_OUTPUT:-/home/share/ljx/98533/ns02501_linux_sdk/output}}"
DST="${PACK_FS}/source/nt98533/sdk_output_poe_d"

die() { echo -e "\e[31m[QD-ENC] $*\e[0m" >&2; exit 1; }
ok()  { echo "[QD-ENC] $*"; }

for f in nvt-evb.encrypted.bin u-boot.encrypted.bin uImage.encrypted.bin; do
	[ -e "${QD_OUTPUT}/${f}" ] || die ": ${QD_OUTPUT}/${f}"
done

mkdir -p "${DST}"

ok "QD output: ${QD_OUTPUT}"
ok ":   ${DST}"

cp -f "${QD_OUTPUT}/nvt-evb.encrypted.bin" "${DST}/nvt-evb.bin"
ok "nvt-evb.bin <= nvt-evb.encrypted.bin ($(wc -c < "${DST}/nvt-evb.bin") bytes)"

cp -f "${QD_OUTPUT}/u-boot.encrypted.bin" "${DST}/u-boot.bin"
ok "u-boot.bin <= u-boot.encrypted.bin ($(wc -c < "${DST}/u-boot.bin") bytes)"

cp -f "${QD_OUTPUT}/uImage.encrypted.bin" "${DST}/uImage.bin"
ok "uImage.bin <= uImage.encrypted.bin ($(wc -c < "${DST}/uImage.bin") bytes)"

echo ""
ok " md5 QD output :"
md5sum \
	"${DST}/nvt-evb.bin" "${QD_OUTPUT}/nvt-evb.encrypted.bin" \
	"${DST}/u-boot.bin" "${QD_OUTPUT}/u-boot.encrypted.bin" \
	"${DST}/uImage.bin" "${QD_OUTPUT}/uImage.encrypted.bin"

echo ""
ok " DTB "
if [ -e "${QD_OUTPUT}/nvt-evb.bin" ]; then
	cp -f "${QD_OUTPUT}/nvt-evb.bin" "${DST}/nvt-evb.plain.bin"
	ok "nvt-evb.plain.bin <= nvt-evb.bin"
fi

echo ""
ok ":"
echo "  cd ${PACK_FS}"
echo "  ./scripts/qd-boot.sh check          #  DTB "
echo "  ./packagingPack-hf-poe-d.sh         #  sync  loader"
