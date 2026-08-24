#!/bin/bash
# Build nova_vfware_1 from new_nova/trunk/vfware + pack_fs (HiFocus NT98533 only).
set -euo pipefail
SRC_VFWARE="${SRC_VFWARE:-/home/share/new_nova/trunk/vfware}"
SRC_PACK="${SRC_PACK:-/home/share/new_nova/pack_fs}"
HERE="$(cd "$(dirname "$0")" && pwd)"

echo "==> sync vfware from trunk (keep top-level delivery scripts)"
rsync -a \
  --exclude 'demo/' \
  --exclude '.git/' \
  --exclude 'Makefile' \
  --exclude 'package_headers_only.sh' \
  --exclude 'strip_chinese.sh' \
  --exclude 'build_delivery.sh' \
  --exclude 'setup_from_trunk.sh' \
  --exclude 'packagingPack-hf.sh' \
  --exclude 'source/' \
  --exclude 'pak/' \
  --exclude 'lib/' \
  --exclude 'Build/IPC_NT_98533_HF_C001/config.make' \
  --exclude 'Build/IPC_NT_98533_HF_C001/config_custom' \
  "$SRC_VFWARE/" "$HERE/"

echo "==> remove other customers / platforms"
cd "$HERE/Build"
keep_build='IPC_NT_98533_HF_C001 IPC_NT98533'
for d in IPC_*; do
  case " $keep_build " in
    *" $d "*) ;;
    *) rm -rf "$d" ;;
  esac
done
rm -f src_intervideo_edmp src_intervideo_hdmp src_intervideo_tutk \
  src_intervideo_tuyap2p src_intervideo_hsdp2p src_intervideo_jiuanys 2>/dev/null || true

cd "$HERE/Build/Platform"
for d in *; do
  [ "$d" = "IPC_NT98533" ] || rm -rf "$d"
done

cd "$HERE"
rm -rf \
  Include/Intervideo/edmp Include/Intervideo/hdmp Include/Intervideo/tutk \
  Include/Intervideo/jiuanys Include/Intervideo/accumsmart \
  Intervideo/edmp Intervideo/hdmp Intervideo/tutk Intervideo/jiuanys \
  Intervideo/hsd Intervideo/tutk 2>/dev/null || true

echo "==> sync pack_fs tools (no pak/rootfs, no web folder)"
rsync -a "$SRC_PACK/appPkg" "$SRC_PACK/build_rootfs_hf" "$SRC_PACK/enc_file" \
  "$SRC_PACK/merge" "$SRC_PACK/mkfs.cramfs" "$SRC_PACK/mkfs.jffs2" \
  "$SRC_PACK/mksquashfs" "$SRC_PACK/partPack" "$SRC_PACK/random_mac.sh" \
  "$SRC_PACK/rsa_priv.txt" "$SRC_PACK/daemon_mbedtls" "$SRC_PACK/.pack_sub_version" \
  "$HERE/"
rsync -a "$SRC_PACK/source/" "$HERE/source/"
rm -rf "$HERE/source/web_websocket_hf" 2>/dev/null || true
mkdir -p "$HERE/pak"
rsync -a --exclude 'rootfs/' --exclude 'release/' "$SRC_PACK/pak/" "$HERE/pak/"
rm -rf "$HERE/pak/rootfs" "$HERE/pak/release" 2>/dev/null || true

echo "setup sync done: $HERE"
