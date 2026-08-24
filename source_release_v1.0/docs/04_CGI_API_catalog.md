# 04 CGI API Catalog

Web configuration uses **HTTP CGI** under `/CGI/...` served by Appweb (MPR). 
This catalog lists primary routes. Handler implementations are in `CGIHandler.cpp` and `CGISetConfigHandler.cpp` (not fully included).

Full route excerpt: `src/cgi_samples/cgi_route_table_excerpt.cpp`

## Authentication

| Path | Handler group | Notes |
|------|---------------|-------|
| `/CGI/Security/login` | Security | Session login |
| `/CGI/Security/logout` | Security | Logout |
| `/CGI/Security/heartbeat` | Security | Session keepalive |
| `/CGI/Security/usercheck` | Security | User validation |

## Network & streaming (items 1, 2, 10)

| Path | Handler | Notes |
|------|---------|-------|
| `/CGI/NetService/rtsp` | NetConfig | RTSP/RTSPS ports, enable |
| `/CGI/NetService/https` | NetConfig | HTTPS settings |
| `/CGI/NetService/httpsport` | NetConfig | HTTPS port |
| `/CGI/NetService/librtmp` | NetConfig | LibRTMP push settings |
| `/CGI/NetService/onvif` | NetConfig | ONVIF |
| `/CGI/NetService/httpupgrade` | NetConfig | Firmware upload chunks |
| `/CGI/NetService/upgradestate` | NetConfig | Upgrade progress |
| `/CGI/NetService/otaupgrade` | NetConfig | OTA trigger |
| `/CGI/NetService/certmanager/*` | NetConfig | TLS cert management |
| `/CGI/NetService/webSocket` | NetConfig | WebSocket port/info |
| `/CGI/NetPlatform/rtmp` | NetConfig | RTMP platform config |

Sample handlers in package:

- `src/cgi_samples/librtmp_config_excerpt.cpp`
- `src/cgi_samples/rtmp_config_excerpt.cpp`

## Alarm & intelligent analytics

| Path | Handler | Notes |
|------|---------|-------|
| `/CGI/Alarm/motion/channels/*` | AlarmIO | Motion detection |
| `/CGI/Alarm/blind/channels/*` | AlarmIO | Video blind |
| `/CGI/Alarm/human/channels/0` | AlarmIO | Humanoid |
| `/CGI/Alarm/region/channels/*` | AlarmIO | Region intrusion |
| `/CGI/Alarm/tripwire/channels/*` | AlarmIO | Tripwire / cross line |
| `/CGI/Alarm/onekeydisarm` | AlarmIO | One-key disarm |

## Camera & encode

| Path | Handler |
|------|---------|
| `/CGI/Camera/*` | CameraConfig |
| `/CGI/Encode/encode/channels/*` | EncodeConfig |

## General / system

| Path | Handler |
|------|---------|
| `/CGI/General/reboot` | ShutDown |
| `/CGI/General/restore` | DefaultConfig |
| `/CGI/General/basicinfo` | GeneralConfig |

## Response format

Most CGI responses use MPR JSON (`mprWriteJson`, `mprCreateJson`). 
Some endpoints (user/group export) use **cJSON** see `CGIHandler.cpp` cJSON_* calls.

## Web UI static assets

Not included. Production path: `/mnt/web/` on device.

## Related documentation

- WebSocket JSON protocol: `09_websocket_json_protocol.md`
- RTSPS: `01_RTSPS_integration.md`
- Upgrade: `03_secure_upgrade.md`

> **Note:** Export as PDF: `pandoc docs/04_CGI_API_catalog.md -o docs/04_CGI_API_catalog.pdf`
