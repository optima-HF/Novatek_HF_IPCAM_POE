# 02 SSL / Unique Device Certificate

## Overview

The device supports:

1. **HTTPS (Web UI)** Appweb server with per-device or imported certificate
2. **RTSPS** Reuses web cert paths (`/var/web.crt`, `/var/web.key`) in default build
3. **Upgrade verify** Separate RSA public key (`verity_key0.pem`), not the HTTPS cert

## HTTPS certificate generation

Implementation: `CRtsOpensslTool::generateSelfSignedCertificate` 
Excerpt: `src/ssl_cert/generate_self_signed_cert_excerpt.cpp` 
Full module: `trunk/vfware/Functions/RtsOpensslTool.cpp`

Flow:

1. Generate RSA key pair (`generateRSAKey`)
2. Create X509 v3 certificate
3. Set subject/issuer, validity, extensions
4. Sign with SHA-256
5. Write PEM files (`certFile`, `keyFile`)

mbedTLS variant: `CRtsMbedtlsTool::generateSelfSignedCertificate` in the same file (not excerpted).

## HTTPS server enable

Excerpt: `src/ssl_cert/webserver_https_excerpt.cpp` 
Original: `WebServerManager::httpsManagerConfigure`

- Clones SSL config from Appweb route
- Creates HTTPS endpoint on configured port
- Certificate paths come from Appweb config (`/mnt/custom/Certificate/` on device)

## Storage paths (typical on device)

| File | Purpose |
|------|---------|
| `/mnt/custom/Certificate/web.crt` | HTTPS PEM certificate |
| `/mnt/custom/Certificate/web.key` | HTTPS PEM key (may be encrypted in production) |
| `/var/web.crt`, `/var/web.key` | Runtime symlinks/copies for RTSPS |
| `/mnt/custom/verity_key0.pem` | Firmware upgrade RSA **public** key only |

## Web CGI certificate management

| CGI path | Description |
|----------|-------------|
| `/CGI/NetService/https` | HTTPS enable/config |
| `/CGI/NetService/httpsport` | HTTPS port |
| `/CGI/NetService/certmanager/svrcertinfo` | Server cert info |
| `/CGI/NetService/certmanager/importsvrcert` | Import cert |
| `/CGI/NetService/certmanager/exportrootcert` | Export root |
| `/CGI/NetService/certmanager/removesvrcert` | Remove cert |

## Not provided

- `enc_file` tool and encryption keys for `web.key` at factory
- `pack_fs/packagingPack-hf.sh` certificate packaging
- Private CA signing infrastructure

## Security note

Excerpts omit hard-coded credentials. Production key injection is performed during manufacturing, not via this source package.
