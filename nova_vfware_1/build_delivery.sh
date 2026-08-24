#!/bin/bash
set -euo pipefail
DEST="$(cd "$(dirname "$0")" && pwd)"
REF=/home/share/ljx/hf-git-vfware/nova_vfware
PACK=/home/share/new_nova/pack_fs

chmod +x "$DEST/setup_from_trunk.sh" "$DEST/package_headers_only.sh" "$DEST/strip_chinese.sh"
"$DEST/setup_from_trunk.sh"

# HiFocus-only build configs (no cloud / other customers)
cp -f "$REF/Build/Modules.mak" "$REF/Build/Rules.mak" "$REF/Build/SrcFileList" "$DEST/Build/"

mkdir -p "$DEST/Build/IPC_NT98533/Libs" "$DEST/lib/IPC_NT98533/modules" "$DEST/demo/IPC_NT98533HIFOCUS"
cp -a "$REF/Build/IPC_NT98533/Libs/"*.a "$DEST/Build/IPC_NT98533/Libs/" 2>/dev/null || true
rsync -a "$REF/Build/Platform/IPC_NT98533/" "$DEST/Build/Platform/IPC_NT98533/"
cp -f "$REF/lib/IPC_NT98533/libvfware_hifocus.a" "$DEST/lib/IPC_NT98533/"
cp -a "$REF/lib/IPC_NT98533/modules/"*.a "$DEST/lib/IPC_NT98533/modules/" 2>/dev/null || true
rsync -a "$REF/demo/IPC_NT98533HIFOCUS/" "$DEST/demo/IPC_NT98533HIFOCUS/"

# packaging script (flat paths, tarball web, cleanup staging dirs)
cp -f "$PACK/packagingPack-hf.sh" "$DEST/packagingPack-hf.sh"
chmod +x "$DEST/packagingPack-hf.sh"
python3 <<'PY'
from pathlib import Path
p = Path("/home/share/ljx/hf-git-vfware/nova_vfware_1/packagingPack-hf.sh")
text = p.read_text(encoding="utf-8")
text = text.replace(
    "${BASE_DIR}/../trunk/vfware/demo/IPC_NT98533HIFOCUS/ipcam",
    "${BASE_DIR}/demo/IPC_NT98533HIFOCUS/ipcam",
)
text = text.replace(
    "${BASE_DIR}/../exe/daemon/daemon_mbedtls",
    "${BASE_DIR}/daemon_mbedtls",
)
text = text.replace(
    "tar xvf ${BASE_DIR}/source/nt98533/hifocus/images/rootfs.tar.bz2  -C ${PakPath}/rootfs  > /dev/null",
    "mkdir -p ${PakPath}/rootfs\n\ntar --no-same-owner -xjf ${BASE_DIR}/source/nt98533/hifocus/images/rootfs.tar.bz2 -C ${PakPath}/rootfs",
)
text = text.replace(
    "tar xvf ${BASE_DIR}/source/web_websocket_hf.tar.gz -C  ${PakPath}/rootfs/mnt/web  > /dev/null",
    "mkdir -p ${PakPath}/rootfs/mnt/web\n\ntar --no-same-owner -xzf ${BASE_DIR}/source/web_websocket_hf.tar.gz -C ${PakPath}/rootfs/mnt/web",
)
text = text.replace(
    "cp ${BASE_DIR}/source/nt98533/hifocus/bin/wbsrv ${PakPath}/rootfs/bin -rf",
    "if [ -f ${BASE_DIR}/source/nt98533/hifocus/bin/wbsrv ]; then cp ${BASE_DIR}/source/nt98533/hifocus/bin/wbsrv ${PakPath}/rootfs/bin -rf; fi",
)
if "cleanup_staging" not in text:
    text = text.replace(
        "PakPath=${BASE_DIR}/pak\n\n\nif [ ! -d ${PakPath} ];then",
        "PakPath=${BASE_DIR}/pak\n\ncleanup_staging() {\n\tsafe_rm \"${PakPath}/rootfs\"\n\tsafe_rm \"${BASE_DIR}/source/web_websocket_hf\"\n\tsafe_rm \"${PakPath}/web_tmp\"\n}\ntrap cleanup_staging EXIT\n\nif [ ! -d ${PakPath} ];then",
    )
    text = text.replace(
        "#\u6e05\u7406\u8d44\u6e90\n#${PakPath}/rootfs\necho -e",
        "echo -e",
    )
p.write_text(text, encoding="utf-8")
PY

# remove vfware app sources (libpak already in .a); keep source/ BSP .c
find "$DEST" -type f \( -name '*.c' -o -name '*.cpp' \) ! -path '*/demo/*' ! -path '*/source/*' -delete
for d in Main System Devices Functions Configs Net Media MultiTask; do
  [ -d "$DEST/$d" ] && rmdir "$DEST/$d" 2>/dev/null || true
done
find "$DEST/Intervideo" -type d -empty -delete 2>/dev/null || true
rm -rf "$DEST/Include/Intervideo/edmp" "$DEST/Include/Intervideo/hdmp" \
  "$DEST/Include/Intervideo/tutk" "$DEST/Intervideo/tutk" "$DEST/Intervideo/hsd" \
  "$DEST/Common" 2>/dev/null || true

"$DEST/strip_chinese.sh"
python3 <<'PY'
from pathlib import Path
import re
p = Path("/home/share/ljx/hf-git-vfware/nova_vfware_1/packagingPack-hf.sh")
t = p.read_text(encoding="utf-8")
t = re.sub(r"[\u4e00-\u9fff\u3000-\u303f\uff00-\uffef]+", "", t)
p.write_text(t, encoding="utf-8")
PY

cd "$DEST"
make clean
make -j"$(nproc)"

echo "==> done"
test -f source/web_websocket_hf.tar.gz && echo "web: tarball only"
test ! -d pak/rootfs && echo "pak/rootfs: absent"
find . -type f \( -name '*.c' -o -name '*.cpp' \) ! -path './demo/*' ! -path './source/*' | wc -l
