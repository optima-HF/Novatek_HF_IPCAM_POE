#!/bin/sh
# Builds release/fsck.fat (dosfstools 4.1 from the SDK + fsck_fat_memcheck.patch) for /sbin/fsck.fat.
set -e
HERE=$(cd "$(dirname "$0")" && pwd)
SDK=$HERE/../../../../../sdk/nt98533_ns02501_linux_sdk/ns02501_linux_sdk
export PATH=/opt/arm-ca32-linux-uclibcgnueabihf-10.4.0/bin:$PATH
WORK=$(mktemp -d)
trap 'rm -rf "$WORK"' EXIT

tar xjf "$SDK/tools/dosfstools-4.1.tar.bz2" -C "$WORK"
cd "$WORK/dosfstools-4.1"
patch -p1 < "$HERE/fsck_fat_memcheck.patch"
./configure --host=arm-ca32-linux-uclibcgnueabihf --without-udev CFLAGS=-Os > /dev/null
make -C src fsck.fat > /dev/null
arm-linux-strip -o "$HERE/release/fsck.fat" src/fsck.fat
ls -l "$HERE/release/fsck.fat"
