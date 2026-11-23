# Secure Boot / OTP reference (customer package)

This folder supplements the encapsulated delivery under `nova/` (`vfware/` + `pak/` + `source_release_v1.0/`).

| File | Description |
|------|-------------|
| `OTP_SecureBoot_FAQ_EN.md` | Full English FAQ for OTP / Secure Boot / certs / UART / JTAG |
| `snippets/SecureBootManager.cpp` | OTP RNG + eFuse write (also linked into `libpak.a`) |
| `snippets/WriteAesKeyToOTP_excerpt.cpp` | Startup call site (slot id = 3) |
| `snippets/efuse_protected_ns02501.h` | Novatek OTP key-set / JTAG fuse enums |
| `snippets/nvt-ns02501-pinctrl_UART_excerpt.h` | UART pinmux define excerpt |

Also open in this package (already present):

- `pak/FS_NT98533/rsa_priv.txt` — **Secure Boot RSA private key** (Novatek encrypt_sign format)
- `pak/FS_NT98533/source/nt98533/hifocus/sysinfo_secure_boot/` — kernel OTP driver
- `pak/FS_NT98533/source/nt98533/hifocus/verity_key0.pem` — upgrade RSA public (IPL_CUST)
- `pak/FS_NT98533/source/nt98533/hifocus/Certificate/` — TLS `web.crt` / `web.key`
- `source_release_v1.0/src/rsa/verify_sign.c` — upgrade signature verify
- `source_release_v1.0/src/aes/Rijndael.c` — AES wrap for `web.key`
- `source_release_v1.0/docs/02_SSL_certificate.md`, `03_secure_upgrade.md`

**Vendor docs (not copied here):**

- Full Novatek Secure Boot PDFs / PinMux Excel — request from Novatek Document_Tool / SDK package

**Note:** Vault **IPL_CUST private** key remains on the online signing server; only the public key (`verity_key0.pem`) is on device / in this tree. `rsa_priv.txt` is the separate **Secure Boot image-signing** private key and **is** included for customer review.
