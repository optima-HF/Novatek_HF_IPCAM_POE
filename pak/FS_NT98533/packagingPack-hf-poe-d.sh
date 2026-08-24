#!/bin/bash
# POE-DQD boot →  →  HF 
# :
#   ./packagingPack-hf-poe-d.sh
#   ./packagingPack-hf-poe-d.sh /path/to/ns02501_linux_sdk/output
# set -euo pipefail
cd "$(dirname "$0")"

# QD_DEFAULT="${QD_OUTPUT:-/home/share/ljx/98533/ns02501_linux_sdk/output}"

# #  sync sdk_output_poe_d  loader 
# #   ./packagingPack-hf-poe-d.sh sync [QD_output]    QD_BOOT_SYNC=1 ./packagingPack-hf-poe-d.sh
# if [ "${1:-}" = "sync" ]; then
# 	./scripts/qd-boot.sh sync "${2:-${QD_DEFAULT}}"
# 	if [ -n "${2:-}" ]; then shift 2; else shift; fi
# elif [ -n "${QD_BOOT_SYNC:-}" ] && [ -d "${QD_DEFAULT}" ]; then
# 	./scripts/qd-boot.sh sync "${QD_DEFAULT}"
# fi

# ./scripts/qd-boot.sh check
export POE_VARIANT=D
exec ./packagingPack-hf.sh "$@"
