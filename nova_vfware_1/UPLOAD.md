# NT98533 HiFocus upload package (aligned with FS_RTS3917N layout)

## Include

- `Build/` — HiFocus NT98533 only (`IPC_NT_98533_HF_C001`, `IPC_NT98533/Libs`, `Platform/IPC_NT98533`)
- `Include/`, `Intervideo/onvif`, `Intervideo/websocket` — headers only (no app `.c`/`.cpp`)
- `lib/IPC_NT98533/libvfware_hifocus.a` — libpak (do not upload sources compiled into this lib)
- `demo/IPC_NT98533HIFOCUS/ipcam`
- `source/nt98533/` BSP assets and **`source/web_websocket_hf.tar.gz` only**
- `pak/` — pack scripts and tools (**not** `pak/rootfs/`, **not** `pak/release/`)
- Root pack tools: `packagingPack-hf.sh`, `appPkg`, `partPack`, `mksquashfs`, `build_rootfs_hf/`, `daemon_mbedtls`, `rsa_priv.txt`

## Exclude

- Application `.c`/`.cpp` under vfware tree (already removed; objects are in `libvfware_hifocus.a`)
- Other customers: RTS3917*, 9853X, CPPLUS, etc. (removed)
- Cloud platforms: edmp, hdmp, tutk, jiuanys, etc. (removed)
- `source/web_websocket_hf/` folder (use tarball only)
- `pak/rootfs/` staging directory (deleted after `./packagingPack-hf.sh`)
- Internal rebuild scripts if not needed by receiver: `build_delivery.sh`, `setup_from_trunk.sh`

## Build

```bash
cd /home/share/ljx/hf-git-vfware/nova_vfware_1
make              # link ipcam from libvfware_hifocus.a
./packagingPack-hf.sh   # pack firmware; removes pak/rootfs and source/web_websocket_hf/ on exit
```

## Regenerate from trunk (maintainer only)

```bash
./build_delivery.sh
```
