# Prebuilt Libraries

This release does **not** include proprietary prebuilt binaries by default.

| Library | Purpose | Product integration |
|---------|---------|---------------------|
| `libsslv23.a` | RTSPS TLS session (OpenSSL wrapper) | Linked when `RTSPSSL_ENABLED=ON` |
| `librtmp.a` / `librtmp_openssl.a` | RTMP push client | Linked when `RTMP_ENABLE=ON` |
| `libweb.a` | Appweb HTTP server | Full firmware only |

Obtain `libsslv23.a` from your platform SDK delivery package under the product `COMLIBSDIR` path, or request separately under NDA.

**Not included in this source release:** signing private keys, `enc_file`, firmware pack scripts, Novatek MPP SDK, AI model weights.
