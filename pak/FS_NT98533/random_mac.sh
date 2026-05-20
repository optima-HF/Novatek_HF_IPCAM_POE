#!/bin/sh

# MAC
# ./generate_random_mac.sh []


# 
MAC_FILE="/mnt/mtd/mac.txt"

# 
if [ $# -ge 1 ]; then
    MAC_FILE="$1"
fi

# MACMAC
if [ -f "$MAC_FILE" ]; then
    # MAC
    mac=$(cat "$MAC_FILE")
    
    # MAC
    if echo "$mac" | grep -E '^([0-9A-Fa-f]{2}:){5}[0-9A-Fa-f]{2}$' > /dev/null; then
        echo "$mac"
        exit 0
    fi
fi

# (1) + (0)
first_byte=$(printf "%02x" $((($RANDOM % 256 | 0x02) & 0xFE)))

i=1
while [ $i -le 5 ]; do
    random_byte=$(printf "%02x" $(($RANDOM % 256)))
    if [ $i -eq 1 ]; then
        mac="${first_byte}:${random_byte}"
    else
        mac="${mac}:${random_byte}"
    fi
    i=$((i+1))
done

echo "$mac" > "$MAC_FILE"

echo "$mac"