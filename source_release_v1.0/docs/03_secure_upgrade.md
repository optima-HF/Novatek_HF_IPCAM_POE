# 03 - Secure Firmware Upgrade

## Overview

Firmware packages are delivered as a tar-like binary with:

- Header structure `T_TarHeader` / `pakHead`
- Payload streamed in chunks
- **MD5** computed over payload (legacy checksum in header flow)
- **RSA-SHA256** signature in `signVery` field (256 bytes), verified against `verity_key0.pem`

Signing is performed at **build time** (OpenSSL `dgst -sign`). Devices only **verify** - they do not hold the private key.

## Verification flow

```
Upgrade file bytes
  -> MD5Update (streaming) / SHA256 for sign input
  -> compare with header md5 field (product-specific)
  -> verify_sign(md5_or_hash, signVery)
      -> read /mnt/custom/verity_key0.pem
      -> SHA256(data)
      -> RSA PKCS#1 v1.5 verify (SHA256)
  -> on success: flash write via CUpgrader / daemon
```

## Source in this package

| File | Description |
|------|-------------|
| `src/rsa/verify_sign.c` | Standalone RSA verify (OpenSSL) |
| `keys/upgrade_verify_pubkey.pem` | Sample public key (same as device `verity_key0.pem`) |
| `src/upgrade/httpupgrade_chunk_excerpt.cpp` | Web chunk receive + MD5 init |
| `src/upgrade/httpupgrade_finalize_excerpt.cpp` | Finalize + verify_sign call |
| `src/upgrade/ws_upgrade_cjson_excerpt.c` | Daemon WS upgrade JSON (`cJSON_Parse`) |
| `include/Upgrader.h` | `verify_sign` declaration |

## Upgrade entry points (full product)

| Channel | Source file |
|---------|-------------|
| Web HTTP CGI | `CGIHandler.cpp` -> `/CGI/NetService/httpupgrade` |
| WebSocket (daemon) | `Daemon_UpgradeByWs.c` / `Daemon_UpgradeByWSS.c` |
| Network TLS 60001 | `Daemon_UpgradeByNet.c` |
| SD card | `Daemon_UpgradeBySD.c` |

## Public key

Device path: `/mnt/custom/verity_key0.pem`  
Release copy: `keys/upgrade_verify_pubkey.pem`

## Explicitly excluded

- `rsa_priv.txt` / signing private key
- `pack_fs/packagingPack-hf.sh` (`pak.signature`, `appPkg`, `signVery` injection)
- Complete `Upgrader.cpp` (2000+ lines including flash drivers)

## Test verify_sign locally

```bash
gcc -DUSE_OPENSSL -DPUBLIC_KEY_FILE=\"keys/upgrade_verify_pubkey.pem\" \
    src/rsa/verify_sign.c -lssl -lcrypto -o verify_demo
```

Pass the same hash input and 256-byte signature blob used in production packages.
