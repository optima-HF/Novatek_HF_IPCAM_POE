#!/bin/sh
# One-shot FAT repair of the SD card, requested by ipcam (CSdRecord::SdFileSystemCheck) before the
# auto-maintenance reboot. Run from start.sh before daemon/ipcam: on this 52MB board that is the only
# time there is enough free RAM for fsck.fat (about twice the FAT size; fsck.fat itself exits 8 if short).
REQ=/mnt/mtd/SdFsckReq
LOG=/mnt/mtd/sd_fsck.log
OUT=/tmp/sd_fsck.out
TIMEOUT_SEC=300

[ -f "$REQ" ] || exit 0
# removed before the check: a reset in the middle must not turn into a check on every boot
rm -f "$REQ"
sync

DEV=/dev/mmcblk0p1
[ -b "$DEV" ] || DEV=/dev/mmcblk0
[ -b "$DEV" ] || exit 0
[ -x /sbin/fsck.fat ] || exit 0
case "$(blkid "$DEV")" in
*'TYPE="vfat"'*) ;;
*) echo "[SDFSCK] $DEV is not FAT, skip"; exit 0 ;;
esac

MNTS=$(grep '^/dev/mmcblk0' /proc/mounts | cut -d ' ' -f 2)
for m in $MNTS; do
	umount "$m"
done
if grep -q '^/dev/mmcblk0' /proc/mounts; then
	echo "[SDFSCK] $DEV still mounted, skip" | tee "$LOG"
	exit 0
fi

echo 3 > /proc/sys/vm/drop_caches
START=$(date +%s)
/sbin/fsck.fat -a -w "$DEV" > "$OUT" 2>&1 &
PID=$!
n=0
while kill -0 $PID 2>/dev/null; do
	n=$((n + 1))
	if [ $n -ge $TIMEOUT_SEC ]; then
		kill $PID
		echo "killed after ${TIMEOUT_SEC}s" >> "$OUT"
		break
	fi
	sleep 1
done
wait $PID
RC=$?
END=$(date +%s)

# rc: 0 clean, 1 errors fixed, 8 not enough memory (skipped), others failed/killed
{
	echo "[SDFSCK] $DEV rc=$RC took $((END - START))s"
	tail -n 30 "$OUT"
} > "$LOG"
cat "$LOG"
rm -f "$OUT"
sync

if [ -n "$MNTS" ]; then
	mount -t vfat -o dirsync "$DEV" /mnt/sd
fi
exit 0
