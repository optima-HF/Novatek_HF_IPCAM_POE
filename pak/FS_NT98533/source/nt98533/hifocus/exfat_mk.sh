#!/bin/sh
# Builds release/exfat.ko + release/nls_utf8.ko out of tree against the SDK kernel (5.10, CONFIG_EXFAT_FS is off there).
set -e
HERE=$(cd "$(dirname "$0")" && pwd)
KDIR=$(cd "$HERE/../../../../../sdk/nt98533_ns02501_linux_sdk/ns02501_linux_sdk/BSP/linux-kernel" && pwd)
export PATH=/opt/arm-ca32-linux-uclibcgnueabihf-10.4.0/bin:$PATH
WORK=$(mktemp -d)
trap 'rm -rf "$WORK"' EXIT

cp "$KDIR"/fs/exfat/*.c "$KDIR"/fs/exfat/*.h "$KDIR/fs/nls/nls_utf8.c" "$WORK/"
cat > "$WORK/Makefile" <<'EOF'
obj-m += exfat.o nls_utf8.o
exfat-y := inode.o namei.o dir.o super.o fatent.o cache.o nls.o misc.o file.o balloc.o
ccflags-y += -DCONFIG_EXFAT_DEFAULT_IOCHARSET=\"utf8\"
EOF
make -C "$KDIR" ARCH=arm CROSS_COMPILE=arm-linux- M="$WORK" modules > /dev/null
for m in exfat nls_utf8; do
	arm-linux-strip --strip-debug -o "$HERE/release/$m.ko" "$WORK/$m.ko"
done
ls -l "$HERE/release/exfat.ko" "$HERE/release/nls_utf8.ko"
