# 01 RTSPS Integration

## Overview

RTSPS is RTSP over TLS. The product uses a precompiled OpenSSL wrapper library (`libsslv23.a`) plus application code in `NetApp` and `RtspSession`.

## Architecture

```
Client (rtsps://host:322/...)
 CRtspSrv (RtspThread)
 CRtspSession
 OpensslWrite() via m_Sslv23Handle
 TCP socket
```

## Key APIs

See `include/sslv23api.h`:

| Function | Purpose |
|----------|---------|
| `OpensslStart(cert, key)` | Load cert/key, return SSL context handle |
| `OpensslWrite(handle, socket, data, len)` | TLS write on RTSP socket |
| `OpensslRead(...)` | TLS read |

## Startup (excerpt)

File: `src/rtsps/netapp_rtsps_start_excerpt.cpp` 
Original: `trunk/vfware/Net/NetApp.cpp` (~594C605)

- Compile flag: `RTSPSSL`
- Default cert paths in product: `/var/web.crt`, `/var/web.key`
- Default RTSPS port: **322** (`DEFAULT_RTSPS_PORT` in `ConfigNet.h`)

## Session send path (excerpt)

File: `src/rtsps/rtspsession_ssl_write_excerpt.cpp` 
Original: `trunk/vfware/Net/RtspApp/RtspSession.cpp` (~404C412)

When `m_Sslv23Handle` is set, RTSP responses use `OpensslWrite` instead of plain TCP.

## Configuration (Web CGI)

| CGI | Method | Fields |
|-----|--------|--------|
| `/CGI/NetService/rtsp` | GET/SET | `RTSPSPort`, enable flags |
| Ability JSON | GET | `NetRTSPS` |

Current HiFocus build: `RTSPSSL_ENABLED=OFF` in `config.make` RTSPS code is present but may not be linked until enabled at build time.

## What is not in this package

- `libsslv23.a` implementation source (prebuilt only)
- Full `RtspApp/` directory (ONVIF, HK private, RTP stack)
- Certificate generation (see `02_SSL_certificate.md`)

## Integration checklist

1. Enable `RTSPSSL_ENABLED=ON` in product `config.make`
2. Link `libsslv23.a` + OpenSSL
3. Deploy TLS cert/key to paths used by `OpensslStart`
4. Expose RTSPS port (default 322) in firewall/NAT
