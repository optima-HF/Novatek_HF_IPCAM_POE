#!/bin/bash
set -e

SCRIPT_DIR=$(cd "$(dirname "$0")" && pwd)
ROOT_DIR=$(cd "$SCRIPT_DIR/.." && pwd)
MIB_DIR="$ROOT_DIR/mib"
MIB_DEP_DIR="$MIB_DIR/deps"
GEN_DIR="$ROOT_DIR/generated"
HAND_DIR="$ROOT_DIR/handlers"
CORE_FILE="$ROOT_DIR/core/snmp_agent.cpp"

usage() {
    echo ": $0 <MIB>"
    echo ": $0 IPCAM-DEMO-MIB"
    echo ": MIB _gen.cpp  _impl.cpp/.h"
    exit 1
}

MIB_NAME="$1"
if [ -z "$MIB_NAME" ]; then
    usage
fi

MIB2C_BIN="$SCRIPT_DIR/mib2c"
if [ ! -x "$MIB2C_BIN" ]; then
    MIB2C_BIN="mib2c"
fi

MIB_FILE="$MIB_DIR/$MIB_NAME"
if [ ! -f "$MIB_FILE" ]; then
    echo "MIB: $MIB_FILE"
    exit 1
fi

check_unsupported_features() {
    local file="$1"
    python3 - "$file" <<'PY'
import re
import sys
from pathlib import Path

text = Path(sys.argv[1]).read_text(encoding="utf-8", errors="ignore")
checks = [
    (r'\bOBJECT-GROUP\b', 'OBJECT-GROUP'),
    (r'\bNOTIFICATION-GROUP\b', 'NOTIFICATION-GROUP'),
    (r'\bMODULE-COMPLIANCE\b', 'MODULE-COMPLIANCE'),
    (r'\bAGENT-CAPABILITIES\b', 'AGENT-CAPABILITIES'),
    (r'\bAUGMENTS\b', 'AUGMENTS'),
    (r'\bRowStatus\b', 'RowStatus'),
    (r'\bStorageType\b', 'StorageType'),
    (r'MAX-ACCESS\s+read-create\b', 'read-create table/column'),
]

found = [name for pattern, name in checks if re.search(pattern, text, re.IGNORECASE)]
if found:
    print(" MIB :")
    for name in found:
        print(f"  - {name}")
    print("")
    raise SystemExit(1)
PY
}

check_unsupported_features "$MIB_FILE"

MIB_NODE=$(awk '
    /MODULE-IDENTITY/ {
        for (i = 1; i <= NF; i++) {
            if ($i ~ /MODULE-IDENTITY/ && i > 1) {
                node = $(i-1)
                gsub(/[^A-Za-z0-9_-]/, "", node)
                print node
                exit
            }
        }
    }
' "$MIB_FILE")

if [ -z "$MIB_NODE" ]; then
    echo "MODULE-IDENTITY"
    exit 1
fi

BASE=$(echo "$MIB_NAME" | tr '[:upper:]' '[:lower:]' | sed 's/[^a-z0-9]/_/g' | sed 's/_\+/_/g' | sed 's/^_//;s/_$//')
BASE=$(echo "$BASE" | sed 's/_mib$//')
if [ -z "$BASE" ]; then
    echo "MIB"
    exit 1
fi

export MIBS="${MIB_NAME}:SNMPv2-SMI:SNMPv2-TC"
export MIBDIRS="$MIB_DIR:$MIB_DEP_DIR"
export CORE_FILE

mkdir -p "$GEN_DIR" "$HAND_DIR"

register_init() {
    local init_name="$1"

    export INIT_NAME="$init_name"
    python3 - <<'PY'
import os

core = os.environ.get("CORE_FILE")
init_name = os.environ.get("INIT_NAME")

if not core or not init_name:
    raise SystemExit("")

with open(core, "r", encoding="utf-8") as f:
    lines = f.readlines()

extern_line = f"extern void {init_name}(void);\n"
call_line = f"    {init_name}();\n"

block_idx = 0
out = []
for line in lines:
    out.append(line)
    if line.strip() == "// ":
        block_idx += 1
        continue

block_idx = 0
out2 = []
for line in out:
    out2.append(line)
    if line.strip() == "// ":
        block_idx += 1
        continue
    if line.strip() == "// ":
        if block_idx == 1 and extern_line not in out:
            out2.insert(-1, extern_line)
        if block_idx == 2 and call_line not in out:
            out2.insert(-1, call_line)

with open(core, "w", encoding="utf-8") as f:
    f.writelines(out2)
PY
}

merge_impl_files() {
    local real_h="$1"
    local real_cpp="$2"
    local gen_h="$3"
    local gen_cpp="$4"

    python3 - "$real_h" "$real_cpp" "$gen_h" "$gen_cpp" <<'PY'
import re
import sys
from pathlib import Path

real_h = Path(sys.argv[1])
real_cpp = Path(sys.argv[2])
gen_h = Path(sys.argv[3])
gen_cpp = Path(sys.argv[4])

proto_re = re.compile(r'^\s*(?:static\s+)?(?:int|void)\s+[A-Za-z_]\w*\s*\([^;]*\)\s*;\s*$')
func_sig_re = re.compile(r'^\s*(?:static\s+)?(?:int|void)\s+([A-Za-z_]\w*)\s*\([^;]*\)\s*$')
typedef_start_re = re.compile(r'^\s*typedef struct .*_entry_s \{\s*$')
typedef_end_re = re.compile(r'^\s*}\s*[A-Za-z_]\w*\s*;\s*$')

def read_text(path: Path) -> str:
    return path.read_text(encoding="utf-8") if path.exists() else ""

def extract_prototypes(text: str):
    protos = []
    lines = text.splitlines(keepends=True)
    i = 0
    while i < len(lines):
        if proto_re.match(lines[i]):
            start = i
            while start > 0 and (lines[start - 1].lstrip().startswith("///") or lines[start - 1].strip() == ""):
                start -= 1
            block = "".join(lines[start:i + 1]).strip("\n")
            protos.append(block)
        i += 1
    return protos

def extract_typedefs(text: str):
    blocks = []
    lines = text.splitlines(keepends=True)
    i = 0
    while i < len(lines):
        if not typedef_start_re.match(lines[i]):
            i += 1
            continue
        start = i
        while start > 0 and (lines[start - 1].lstrip().startswith("///") or lines[start - 1].strip() == ""):
            start -= 1
        j = i + 1
        while j < len(lines):
            if typedef_end_re.match(lines[j]):
                blocks.append("".join(lines[start:j + 1]).strip("\n"))
                i = j + 1
                break
            j += 1
        else:
            break
    return blocks

def merge_header(real_text: str, gen_text: str) -> str:
    gen_lines = gen_text.splitlines()
    gen_endif = next((line for line in reversed(gen_lines) if line.startswith("#endif")), "")
    if len(gen_lines) >= 2 and gen_lines[0].startswith("#ifndef ") and gen_lines[1].startswith("#define "):
        real_lines = real_text.splitlines()
        if len(real_lines) >= 2 and real_lines[0].startswith("#ifndef ") and real_lines[1].startswith("#define "):
            real_lines[0] = gen_lines[0]
            real_lines[1] = gen_lines[1]
            for idx in range(len(real_lines) - 1, -1, -1):
                if real_lines[idx].startswith("#endif"):
                    real_lines[idx] = gen_lines[-1]
                    break
            real_text = "\n".join(real_lines)
            if real_text and not real_text.endswith("\n"):
                real_text += "\n"

    existing_typedefs = set(extract_typedefs(real_text))
    existing = {m.group(0).strip() for m in map(proto_re.match, real_text.splitlines()) if m}
    add_blocks = []
    for block in extract_typedefs(gen_text):
        if block not in existing_typedefs:
            existing_typedefs.add(block)
            add_blocks.append(block + "\n\n")
    for block in extract_prototypes(gen_text):
        proto_line = next((ln.strip() for ln in block.splitlines() if proto_re.match(ln)), None)
        if proto_line and proto_line not in existing:
            existing.add(proto_line)
            add_blocks.append(block + "\n\n")

    if not add_blocks:
        if gen_endif and "#endif" not in real_text:
            base = real_text.rstrip()
            if base:
                base += "\n\n"
            return base + gen_endif + "\n"
        return real_text

    marker = "#endif"
    idx = real_text.rfind(marker)
    if idx < 0:
        base = real_text.rstrip()
        if base:
            base += "\n\n"
        base += "".join(add_blocks)
        if gen_endif:
            base += gen_endif + "\n"
        return base
    return real_text[:idx].rstrip() + "\n\n" + "".join(add_blocks) + real_text[idx:]

def extract_functions(text: str):
    lines = text.splitlines(keepends=True)
    functions = []
    i = 0
    while i < len(lines):
        m = func_sig_re.match(lines[i])
        if not m:
            i += 1
            continue
        j = i + 1
        while j < len(lines) and lines[j].strip() == "":
            j += 1
        if j >= len(lines) or lines[j].strip() != "{":
            i += 1
            continue
        start = i
        while start > 0 and (lines[start - 1].startswith("//") or lines[start - 1].strip() == ""):
            start -= 1
        brace = 0
        k = j
        while k < len(lines):
            brace += lines[k].count("{")
            brace -= lines[k].count("}")
            if brace == 0:
                block = "".join(lines[start:k + 1]).strip("\n")
                functions.append((m.group(1), start, k + 1, block))
                i = k + 1
                break
            k += 1
        else:
            break
    return functions

def dedupe_cpp(text: str) -> str:
    funcs = extract_functions(text)
    if not funcs:
        return text

    lines = text.splitlines(keepends=True)
    seen = set()
    remove_ranges = []
    for name, start, end, _block in funcs:
        if name in seen:
            remove_ranges.append((start, end))
        else:
            seen.add(name)

    if not remove_ranges:
        return text

    kept = []
    cursor = 0
    for start, end in remove_ranges:
        kept.extend(lines[cursor:start])
        cursor = end
    kept.extend(lines[cursor:])
    return "".join(kept)

def extract_table_blocks(text: str):
    lines = text.splitlines(keepends=True)
    funcs = extract_functions(text)
    func_map = {name: (start, end, block) for name, start, end, block in funcs}
    blocks = []

    for name, start, end, _block in funcs:
        if "_init_" not in name:
            continue
        suffix = name.split("_init_", 1)[1]
        load_name = name.replace("_init_", "_load_", 1)
        free_name = name.replace("_init_", "_free_", 1)
        handler_name = name.replace("_init_", "_", 1) + "_handler"
        if free_name not in func_map:
            continue

        block_start = start
        if handler_name in func_map:
            block_start = func_map[handler_name][0]

        typedef_start = None
        for idx in range(block_start - 1, -1, -1):
            if re.match(r'^\s*typedef struct .*_entry_s \{\s*$', lines[idx]):
                typedef_start = idx
                break
            if lines[idx].strip() == "":
                continue
        if typedef_start is not None:
            block_start = typedef_start

        for idx in range(block_start - 1, -1, -1):
            if lines[idx].startswith("#ifndef COLUMN_"):
                block_start = idx
            elif block_start != start and lines[idx].strip() == "":
                continue
            elif lines[idx].strip():
                break

        block_end = func_map[free_name][1]
        blocks.append((name, "".join(lines[block_start:block_end]).strip("\n")))

    return blocks

def merge_cpp(real_text: str, gen_text: str) -> str:
    real_text = dedupe_cpp(real_text)
    existing = {name for name, _start, _end, _block in extract_functions(real_text)}
    add_blocks = []
    for init_name, block in extract_table_blocks(gen_text):
        if init_name not in existing:
            existing.add(init_name)
            existing.add(init_name.replace("_init_", "_load_", 1))
            existing.add(init_name.replace("_init_", "_free_", 1))
            add_blocks.append(block + "\n\n")
    for name, _start, _end, block in extract_functions(gen_text):
        if name not in existing:
            existing.add(name)
            add_blocks.append(block + "\n\n")
    if not add_blocks:
        return real_text
    base = real_text.rstrip()
    if base:
        base += "\n\n"
    return base + "".join(add_blocks)

real_h_text = read_text(real_h)
real_cpp_text = read_text(real_cpp)
gen_h_text = read_text(gen_h)
gen_cpp_text = read_text(gen_cpp)

new_h = merge_header(real_h_text, gen_h_text)
new_cpp = merge_cpp(real_cpp_text, gen_cpp_text)

if new_h != real_h_text:
    real_h.write_text(new_h, encoding="utf-8")
    print(f"merged impl header: {real_h}")
if new_cpp != real_cpp_text:
    real_cpp.write_text(new_cpp, encoding="utf-8")
    print(f"merged impl cpp: {real_cpp}")
PY
}

cd "$GEN_DIR"
"$MIB2C_BIN" -c "$SCRIPT_DIR/mib2c.ipcam.conf" -S name="$BASE" "$MIB_NODE"

OUT_CPP="${BASE}_gen.cpp"
IMPL_H="$HAND_DIR/${BASE}_impl.h"
IMPL_CPP="$HAND_DIR/${BASE}_impl.cpp"

if [ ! -f "$OUT_CPP" ]; then
    echo ".cpp: $GEN_DIR/$OUT_CPP"
    exit 1
fi

TMP_WORK=$(mktemp -d /tmp/snmp_impl_merge.XXXXXX)
trap 'rm -rf "$TMP_WORK"' EXIT
mkdir -p "$TMP_WORK/generated" "$TMP_WORK/handlers"

(
    cd "$TMP_WORK/generated"
    "$MIB2C_BIN" -c "$SCRIPT_DIR/mib2c.ipcam_impl_h.conf" -S name="$BASE" "$MIB_NODE"
    "$MIB2C_BIN" -c "$SCRIPT_DIR/mib2c.ipcam_impl_cpp.conf" -S name="$BASE" "$MIB_NODE"
)

TMP_IMPL_H="$TMP_WORK/handlers/${BASE}_impl.h"
TMP_IMPL_CPP="$TMP_WORK/handlers/${BASE}_impl.cpp"

if [ ! -f "$IMPL_H" ]; then
    cp "$TMP_IMPL_H" "$IMPL_H"
    echo ": $IMPL_H"
else
    merge_impl_files "$IMPL_H" "$IMPL_CPP" "$TMP_IMPL_H" "$TMP_IMPL_CPP"
fi

if [ ! -f "$IMPL_CPP" ]; then
    cp "$TMP_IMPL_CPP" "$IMPL_CPP"
    echo ": $IMPL_CPP"
fi

register_init "init_${BASE}_gen"

echo ": $GEN_DIR/$OUT_CPP"
echo ": $IMPL_H"
echo ": $IMPL_CPP"
echo ": $CORE_FILE"
