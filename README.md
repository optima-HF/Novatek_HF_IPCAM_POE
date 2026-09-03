# NT98533 HiFocus

Layout matches `/home/share/ljx/real/hf-ipcam`: `vfware/` (build), `pak/FS_NT98533/` (firmware), `3lib/` (optional TLS/libs archives).

**Scope:** `IPC_NT98533HIFOCUS` only — ONVIF + Web/WebSocket + RTSP.

## Build

```bash
cd vfware/Build/IPC_NT_98533_HF_C001
make clean && make
```

Output: `vfware/demo/IPC_NT98533HIFOCUS/ipcam` (links `Build/Platform/IPC_NT98533/libpak.a`).

Delivery tree is mostly headers + prebuilt `libpak.a`. To rebuild the library you need full vfware sources and `make pakLib && make`.

## Pack

```bash
cd pak/FS_NT98533
./packagingPack-hf.sh
```

Needs built `ipcam`, BSP under `source/nt98533/`, and daemon binary under `source/nt98533/daemon/` (packed as `rootfs/bin/daemon`).

Firmware: `pak/FS_NT98533/pak/release/<VERINFO>/`.

## Paths

| Path | Role |
|------|------|
| `vfware/Build/IPC_NT_98533_HF_C001/` | Product config |
| `vfware/Build/Platform/IPC_NT98533/` | `libpak.a`, platform libs |
| `pak/FS_NT98533/` | Pack script, BSP `source/`, tools |
| `3lib/` | Optional mbedtls/openssl/safeclib archives |
| `source_release_v1.0/` | Partial source excerpts (RTSPS, SSL, upgrade, CGI docs, etc.) |

Reference: `../nova_vfware_1/` (`build_delivery.sh`, `UPLOAD.md`).

## Secure Boot / OTP FAQ (for review)

See `docs/secure_boot/OTP_SecureBoot_FAQ_EN.md` and `docs/secure_boot/README.md`.
Code snippets for encapsulated OTP sources are under `docs/secure_boot/snippets/`.
