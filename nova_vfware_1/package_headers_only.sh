#!/bin/bash
set -euo pipefail
HERE="$(cd "$(dirname "$0")" && pwd)"
BUILD="$HERE/Build/IPC_NT_98533_HF_C001"
PRODUCT_TYPE="IPC_NT98533"
PREBUILT_DIR="$HERE/lib/$PRODUCT_TYPE"
MODULE_DIR="$PREBUILT_DIR/modules"
OEM_VENDOR="IPC_NT98533HIFOCUS"
DEMO_INT="$HERE/demo/$OEM_VENDOR/intermediate"

if ! find "$HERE" -type f \( -name '*.c' -o -name '*.cpp' \) ! -path '*/demo/*' ! -path '*/source/*' | grep -q .; then
  echo "no vfware application sources; link check only"
  make -C "$BUILD" clean
  make -C "$BUILD" -j"$(nproc)"
  ls -lh "$PREBUILT_DIR/libvfware_hifocus.a" "$HERE/demo/$OEM_VENDOR/ipcam"
  exit 0
fi

make -C "$BUILD" clean
make -C "$BUILD" -j"$(nproc)" VFWARE_PREBUILT=OFF
make -C "$BUILD" rtsp sys dev fun net config onvifnew websocket VFWARE_PREBUILT=OFF
mkdir -p "$MODULE_DIR"
find "$DEMO_INT" -maxdepth 1 -name 'lib*.a' -exec cp -f {} "$MODULE_DIR/" \;
make -C "$BUILD" install-prebuilt VFWARE_PREBUILT=OFF
find "$HERE" -type f \( -name '*.c' -o -name '*.cpp' \) ! -path '*/demo/*' ! -path '*/source/*' -delete
make -C "$BUILD" clean
make -C "$BUILD" -j"$(nproc)"
