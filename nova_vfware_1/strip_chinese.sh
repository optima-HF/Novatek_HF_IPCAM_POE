#!/bin/bash
# Remove all CJK characters from text files under nova_vfware_1.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")" && pwd)"
export PYTHONUTF8=1
python3 - "$ROOT" <<'PY'
import re
import sys
from pathlib import Path

root = Path(sys.argv[1])
cjk = re.compile(r"[\u4e00-\u9fff\u3000-\u303f\uff00-\uffef]+")
binary_suffix = {
    ".a", ".bin", ".ko", ".tar", ".bz2", ".gz", ".fs", ".jffs2", ".pem",
    ".crt", ".key", ".dat", ".so", ".o", ".jpg", ".png", ".gif", ".zip",
    ".7z", ".rar", ".squashfs", ".signature", ".md5",
}
skip_dirs = {".git", "demo", "lib"}

def is_binary_path(p: Path) -> bool:
    if set(p.parts) & skip_dirs:
        return True
    if p.suffix.lower() in binary_suffix:
        return True
    if p.name in {"ipcam", "vfware", "daemon_mbedtls", "appPkg", "partPack", "merge",
                  "mksquashfs", "enc_file", "mkfs.jffs2", "mkfs.cramfs"}:
        return True
    return False

def clean_text(text: str) -> str:
    lines = []
    for line in text.splitlines():
        if cjk.search(line):
            line = cjk.sub("", line)
            stripped = line.strip()
            if stripped in ("//", "#", "/*", "*/", "*", "//!"):
                line = ""
        lines.append(line)
    out = "\n".join(lines)
    if text.endswith("\n"):
        out += "\n"
    return out

changed = 0
for path in sorted(root.rglob("*")):
    if not path.is_file() or is_binary_path(path):
        continue
    text = None
    enc_used = None
    for enc in ("utf-8", "gbk", "latin-1"):
        try:
            text = path.read_text(encoding=enc)
            enc_used = enc
            break
        except UnicodeDecodeError:
            continue
    if text is None or not cjk.search(text):
        continue
    new = clean_text(text)
    if new != text:
        path.write_text(new, encoding=enc_used)
        changed += 1

print(f"strip_chinese: updated {changed} files")
PY
