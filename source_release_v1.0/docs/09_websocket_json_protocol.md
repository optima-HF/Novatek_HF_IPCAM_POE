# 09 WebSocket & JSON Protocol

## Two JSON stacks in the product

| Channel | Library | Primary file |
|---------|---------|--------------|
| HTTP CGI (some endpoints) | cJSON | `CGIHandler.cpp`, `cJSON.cpp` |
| Web UI preview/control WebSocket | **jsoncpp** (`Json::Reader`) | `WebsocketVideoMonitor.cpp` |
| Daemon firmware upgrade WebSocket | cJSON | `Daemon_UpgradeByWs.c` |

This package includes **cJSON sources** and a **WebSocket receive excerpt** (jsoncpp-based).

## Web UI WebSocket (vfware)

Server class: `CWebSocketServerManage` 
File: `trunk/vfware/Intervideo/websocket/WebsocketVideoMonitor.cpp` 
Library: libwebsockets

### Receive path (excerpt)

File: `src/json/websocket_receive_json_excerpt.cpp`

1. `LWS_CALLBACK_RECEIVE` assemble fragmented text frames into `dataMap[fd]`
2. On final fragment: call `OnMessageProcess(wsi, jsonString)`
3. Inner parser (typical):

```cpp
Json::Reader reader;
Json::Value root;
if (reader.parse(sJson, root) == false) {
 WebSocket_Api_RetMessage(..., WEB_RET_CMD_JSON_ERROR, "Json Error", ...);
 return;
}
int cmd = root["cmd"].asInt();
```

### Request shape (typical)

```json
{
 "cmd": 1001,
 "data": { }
}
```

`cmd` values are defined in `WebsocketVideoMonitor.h` (`WEBSOCKET_CMD_*`).

### Response shape (typical)

```json
{
 "cmd": 1001,
 "ret": 0,
 "message": "OK",
 "data": { }
}
```

Built via `Json::FastWriter` / `WebSocket_Api_RetMessage`.

## Daemon upgrade WebSocket (cJSON)

Excerpt: `src/upgrade/ws_upgrade_cjson_excerpt.c`

Example client ? device messages:

```json
{ "status": "ready", "filename": "update.bin", "file_size": 12345678 }
```

```json
{ "status": "chunk", "index": 0, "data": "<base64>" }
```

Parser: `cJSON_Parse(msg)` ? `cJSON_GetObjectItem(json, "status")`.

Sources in package:

- `src/json/cJSON.c` (daemon copy)
- `src/json/cJSON.cpp` (vfware wrapper)
- `include/cJSON.h`

## CGI WebSocket config

| Path | Purpose |
|------|---------|
| `/CGI/NetService/webSocket` | WebSocket service port/settings |

## Not included

- Full `WebsocketVideoMonitor.cpp` (~5600 lines)
- jsoncpp headers/libs
- libwebsockets source tree (`exe/daemon/websocket/`)

## Security

- WSS variant: `CWebSocketServerManageWSS` (TLS) see product `WEBSOCKET_SERVER` build flags
- Session/auth coupling with HTTP login see Security CGI in catalog
