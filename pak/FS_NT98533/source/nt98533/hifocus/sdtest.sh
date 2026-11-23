#!/bin/sh
# SD card stress / diagnostic helper. Run from telnet or the serial console.
#
#   /mnt/custom/sdtest.sh [write_MB] [dir]       default: 128 MB into /mnt/SDdir
#
# What it does
#   1. prints the card identity (manufacturer, date, CID/CSD) and the mmc interrupt / kernel-log state
#   2. writes a file in 1MB chunks with fsync after each chunk and times every chunk
#   3. reports every slow chunk, the worst stall and the average throughput
#   4. does a 64MB raw read test
#   5. prints interrupt counters, block-device statistics and new kernel log lines again
#
# If the board resets during the test, the last "progress" line on the console tells you
# at which MB position it happened.

MB=${1:-128}
DIR=${2:-/mnt/SDdir}
F=$DIR/.sdtest.bin
DEV=mmcblk0

# centiseconds since boot (busybox date has no %N)
cs() { read u i < /proc/uptime; echo "$u" | tr -d .; }

section() { echo; echo "===== $1 ====="; }

section "SD card info"
for f in type name manfid oemid date hwrev fwrev cid csd scr erase_size preferred_erase_size; do
    [ -r /sys/block/$DEV/device/$f ] && echo "$f=$(cat /sys/block/$DEV/device/$f)"
done
[ -r /sys/block/$DEV/size ] && echo "size_sectors=$(cat /sys/block/$DEV/size)"
if [ -r /sys/kernel/debug/mmc0/ios ]; then
    echo "--- /sys/kernel/debug/mmc0/ios"; cat /sys/kernel/debug/mmc0/ios
else
    echo "(debugfs not mounted: mount -t debugfs none /sys/kernel/debug  to see clock / bus width / timing)"
fi

section "mmc interrupts (before)"
grep -i -E "mmc|sdio" /proc/interrupts

section "kernel log, mmc related (before)"
dmesg | grep -i -E "mmc|sdio|mmcblk" | tail -n 15

section "diskstats / meminfo (before)"
grep -E " $DEV(p1)? " /proc/diskstats
grep -E "MemFree|MemAvailable|^Dirty|Writeback:" /proc/meminfo

# --- free space check -------------------------------------------------------
FREE_KB=$(df -k "$DIR" 2>/dev/null | tail -n 1 | awk '{print $4}')
if [ -z "$FREE_KB" ] || [ "$FREE_KB" -lt $((MB * 1024 + 102400)) ]; then
    echo; echo "not enough free space in $DIR (free ${FREE_KB:-?} kB, need $((MB * 1024 + 102400)) kB), write test skipped"
else
    section "write test: ${MB} MB, 1MB chunks, fsync after every chunk"
    DDOPT="conv=notrunc,fsync"
    dd if=/dev/zero of="$F" bs=1M count=1 $DDOPT 2>/dev/null || DDOPT="conv=notrunc"
    i=0; max=0; maxat=0; slow=0; stall=0
    T0=$(cs); TP=$T0
    while [ $i -lt $MB ]; do
        a=$(cs)
        dd if=/dev/zero of="$F" bs=1M count=1 seek=$i $DDOPT 2>/dev/null
        [ "$DDOPT" = "conv=notrunc" ] && sync
        b=$(cs); d=$((b - a))
        if [ $d -gt $max ]; then max=$d; maxat=$i; fi
        if [ $d -ge 50 ]; then slow=$((slow + 1)); echo "SLOW  chunk $i: $((d * 10)) ms"; fi
        if [ $d -ge 200 ]; then stall=$((stall + 1)); echo "STALL chunk $i: $((d * 10)) ms  (>2s)"; fi
        i=$((i + 1))
        if [ $((i % 16)) -eq 0 ]; then
            now=$(cs); el=$((now - TP)); [ $el -lt 1 ] && el=1
            echo "progress ${i}/${MB} MB, last 16MB at $((16 * 1024 * 100 / el)) KB/s, load $(cut -d' ' -f1 /proc/loadavg)"
            TP=$now
        fi
    done
    T1=$(cs); el=$((T1 - T0)); [ $el -lt 1 ] && el=1
    echo "write total: ${MB} MB in $((el * 10)) ms = $((MB * 1024 * 100 / el)) KB/s average"
    echo "worst chunk: #$maxat took $((max * 10)) ms; chunks >=500ms: $slow; chunks >=2s: $stall"
    rm -f "$F"
fi

section "raw read test: 64 MB from /dev/$DEV"
if [ -r /dev/$DEV ]; then
    a=$(cs)
    dd if=/dev/$DEV of=/dev/null bs=1M count=64 2>/dev/null
    b=$(cs); el=$((b - a)); [ $el -lt 1 ] && el=1
    echo "read 64 MB in $((el * 10)) ms = $((64 * 1024 * 100 / el)) KB/s"
else
    echo "/dev/$DEV not present, read test skipped"
fi

section "mmc interrupts (after)"
grep -i -E "mmc|sdio" /proc/interrupts

section "kernel log, mmc related (after)"
dmesg | grep -i -E "mmc|sdio|mmcblk" | tail -n 15

section "diskstats / meminfo (after)"
grep -E " $DEV(p1)? " /proc/diskstats
grep -E "MemFree|MemAvailable|^Dirty|Writeback:" /proc/meminfo
echo
echo "done. Compare the two interrupt / diskstats blocks; any 'timeout', 'error', 'reset' in the kernel log is significant."
