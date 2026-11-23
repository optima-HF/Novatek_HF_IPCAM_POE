# NT98533 HiFocus

**Scope:** `IPC_NT98533HIFOCUS` only — ONVIF + Web/WebSocket + RTSP.

## Build, then pack

Build the `ipcam` executable first. The pack script copies that binary into the firmware; packing before this build has no application to install.

```bash
cd vfware/Build/IPC_NT_98533_HF_C001
make clean && make
```

The build writes `vfware/demo/IPC_NT98533HIFOCUS/ipcam` (linked against `vfware/Build/Platform/IPC_NT98533/libpak.a`).

Then pack:

```bash
cd pak/FS_NT98533
./packagingPack-hf.sh
```

`packagingPack-hf.sh` reads `vfware/demo/IPC_NT98533HIFOCUS/ipcam` and `pak/FS_NT98533/daemon_mbedtls`, and installs them as `rootfs/bin/ipcam` and `rootfs/bin/daemon`. The default product is `SC635HAI_6MP`. Select another sensor with `HF_PRODUCT`:

```bash
HF_PRODUCT=SC835HAI_8MP ./packagingPack-hf.sh
HF_PRODUCT=SC485SL_4MP ./packagingPack-hf.sh
```

Firmware is written to `pak/FS_NT98533/pak/release/<VERINFO>/`.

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
