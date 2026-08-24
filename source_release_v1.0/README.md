# Source Release v1.0

Excerpt release for IPC firmware (NT98533 HiFocus).  
This package contains **documentation, headers, and selected source modules** - not the full product tree.

## Scope (10 deliverables)

| # | Topic | Location in this package |
|---|--------|---------------------------|
| 1 | RTSPS | `docs/01_RTSPS_integration.md`, `src/rtsps/`, `include/sslv23api.h` |
| 2 | Unique SSL / HTTPS cert | `docs/02_SSL_certificate.md`, `src/ssl_cert/` |
| 3 | Secure firmware upgrade | `docs/03_secure_upgrade.md`, `src/upgrade/`, `src/rsa/` |
| 4 | Mutex | `src/mutex/`, `include/CMutex.h`, `include/Mutex_api.h`, `include/PAL/` |
| 5 | CGI & Web UI | `docs/04_CGI_API_catalog.md`, `src/cgi_samples/` |
| 6 | MD5 | `src/md5/`, `include/md5.h` |
| 7 | AES | `src/aes/` |
| 8 | RSA verify (no private sign) | `src/rsa/verify_sign.c`, `keys/upgrade_verify_pubkey.pem` |
| 9 | JSON / WebSocket | `docs/09_websocket_json_protocol.md`, `src/json/` |
| 10 | RTMP | `docs/10_RTMP_config.md`, `src/rtmp/` |

## Explicitly NOT included

- Full `trunk/vfware/` or `exe/daemon/` trees
- `pack_fs/` packaging scripts, `rsa_priv.txt`, `enc_file`
- AI model files (`nvt_model*.bin`), Novatek MPP SDK
- Prebuilt `libsslv23.a` (see `lib/README.md`)
- Complete `CGIHandler.cpp` / `WebsocketVideoMonitor.cpp` (excerpts only)

## Directory layout

```
source_release_v1.0/
??? README.md
??? LICENSE_NDA.txt
??? MANIFEST.txt
??? docs/
??? include/
??? src/
??? keys/
??? lib/
```

## Standalone build (verified)

Host (x86) compile and run demos:

```bash
cd source_release_v1.0
./build.sh
# or: make clean && make HOST=1 && make test
```

Artifacts: `build/out/libsource_release.a`, `md5_demo`, `aes_demo`, `mutex_demo`.

Cross-compile for IPC (ARM), using OpenSSL from the delivery `vfware/` tree:

```bash
cd source_release_v1.0
make clean
make CROSS=arm-ca32-linux-uclibcgnueabihf- \
  VFWARE_PLATFORM=../vfware/Build/Platform/IPC_NT98533 \
  OPENSSL_INC=../vfware/Include
```

Produces `build/out/libsource_release.a` for linking into firmware with `-lcrypto`.

### Suggested manual builds (legacy)

**MD5**
```bash
gcc -c src/md5/md5.c -I src/md5 -o md5.o
```

**RSA verify (OpenSSL)**
```bash
gcc -DUSE_OPENSSL src/rsa/verify_sign.c -lssl -lcrypto -o verify_sign_demo
```

**AES (vfware Rijndael)** - requires `safec` stubs or replace `memcpy_s` calls.

**Mutex** - requires `PAL/Mutex.h` types and `ts_malloc` from full BSP; use as reference implementation.

## Excerpt files

Files under `src/*/*_excerpt.*` are line-range copies from the product repository.  
Each file starts with `/* EXCERPT */`. Line numbers refer to the firmware version at release time.

## Original path mapping

| Release path | Original repository path |
|--------------|---------------------------|
| `src/rtsps/netapp_rtsps_start_excerpt.cpp` | `trunk/vfware/Net/NetApp.cpp` |
| `src/rtsps/rtspsession_ssl_write_excerpt.cpp` | `trunk/vfware/Net/RtspApp/RtspSession.cpp` |
| `src/ssl_cert/generate_self_signed_cert_excerpt.cpp` | `trunk/vfware/Functions/RtsOpensslTool.cpp` |
| `src/ssl_cert/webserver_https_excerpt.cpp` | `trunk/vfware/Intervideo/webserver/WebServerManager.cpp` |
| `src/upgrade/httpupgrade_*.cpp` | `trunk/vfware/Intervideo/webserver/CGIHandler.cpp` |
| `src/upgrade/ws_upgrade_cjson_excerpt.c` | `exe/daemon/Daemon_UpgradeByWs.c` |
| `src/json/websocket_receive_json_excerpt.cpp` | `trunk/vfware/Intervideo/websocket/WebsocketVideoMonitor.cpp` |

## Support boundary

Support is limited to the APIs and modules listed in this package.  
Changes to chip SDK or manufacturing flow are out of scope.

## Version

- Package: `source_release_v1.0`
- Firmware reference: IPC_NT98533 HiFocus (config.make lineage)
- Date: 2026-05-29
