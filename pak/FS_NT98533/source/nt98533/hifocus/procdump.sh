#!/bin/sh
# Dump the Novatek driver / memory proc nodes by hand (bounded output).
#   /mnt/custom/procdump.sh            all nodes
#   /mnt/custom/procdump.sh hdal       one node only
# Each file is truncated to 2000 bytes so a huge node cannot flood the console.

NODES="${1:-nvt_wdt nvt_info hdal fmem nvtmem nvt_vos nvt_drv_sys ddr_slow_module heavyload vencrc}"

dump_file() {
    echo "--- $1"
    head -c 2000 "$1" 2>/dev/null
    echo
}

dump_node() {
    p="/proc/$1"
    [ -e "$p" ] || { echo "(no $p)"; return; }
    if [ -d "$p" ]; then
        echo "=== $p/ : $(ls "$p" | tr '\n' ' ')"
        for f in "$p"/*; do
            if [ -f "$f" ]; then
                dump_file "$f"
            elif [ -d "$f" ]; then
                echo "=== $f/ : $(ls "$f" | tr '\n' ' ')"
                for g in "$f"/*; do [ -f "$g" ] && dump_file "$g"; done
            fi
        done
    else
        dump_file "$p"
    fi
}

echo "##### iomem"; cat /proc/iomem
echo "##### zoneinfo (watermarks)"; grep -E "^Node|pages free|^ +(min|low|high|spanned|present|managed) " /proc/zoneinfo
echo "##### interrupts"; cat /proc/interrupts
for n in $NODES; do dump_node "$n"; done
echo "##### done"
