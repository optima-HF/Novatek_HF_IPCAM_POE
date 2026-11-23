# 10 RTMP Configuration & Push Client

## Overview

RTMP/RTMPS push is optional (`RTMP_ENABLE` in `config.make`). 
Current HiFocus NT98533 build: **RTMP_ENABLE=OFF** code is reference-only unless enabled in your SKU.

## Source in this package

| File | Original | Role |
|------|----------|------|
| `src/rtmp/RtmpsClient.cpp` | `Net/Rtmp/RtmpsClient.cpp` | RTMP/RTMPS push using `rtmpdump_api` |
| `src/rtmp/RtmpClientThread.cpp` | `Net/RtmpClient/RtmpClientThread.cpp` | Push thread wrapper |
| `include/RtmpsClient.h` | header | Client API |
| `include/RtmpClientThread.h` | header | Thread API |
| `src/cgi_samples/librtmp_config_excerpt.cpp` | CGIHandler | `/CGI/NetService/librtmp` |
| `src/cgi_samples/rtmp_config_excerpt.cpp` | CGIHandler | `/CGI/NetPlatform/rtmp` |

## Startup (full product)

`trunk/vfware/Net/NetApp.cpp` (~610624):

```cpp
#ifdef LIBRTMP
if (librtmp.rtmpEnable)
 g_CLibRtmp.Start(librtmp.rtmpServerUrl, librtmp.rtmpMainStream);
#endif
#ifdef LIBRTMPS
if (librtmp.rtmpsEnable)
 g_CLibRtmps.Start(librtmp.rtmpsServerUrl, librtmp.rtmpsMainStream);
#endif
```

## Configuration structure

`CONFIG_LIBRTMP` in `ConfigNet.h`:

| Field | Description |
|-------|-------------|
| `rtmpEnable` | Enable RTMP push |
| `rtmpServerUrl` | Server URL |
| `rtmpMainStream` | Stream index (main/sub) |
| `rtmpsEnable` | Enable RTMPS |
| `rtmpsServerUrl` | RTMPS URL |
| `rtmpsMainStream` | Stream index |

CGI returns Base64-encoded URLs in JSON for web display.

## Linked libraries (when enabled)

From `Build/Platform/IPC_NT98533/cpu`:

| Flag | Library |
|------|---------|
| `RTMP_ENABLE` | `librtmp.a` or `librtmp_openssl.a` / `librtmp_mbedtls.a` |
| RTMPS + OpenSSL | `librtmp_openssl.a` |
| | `libfaac.a` (audio) |

## Not included

- `rtmpdump_api` / third-party RTMP library source
- FFmpeg/libav RTMP components
- Full `NetApp.cpp`

## Enable checklist

1. Set `RTMP_ENABLE=ON` (and `RTMPS_ENABLE` if needed) in `config.make`
2. Link appropriate `librtmp*.a`
3. Configure via Web `/CGI/NetService/librtmp` or `/CGI/NetPlatform/rtmp`
