# OTP / Secure Boot / Certificates / Hardware Pins — Customer FAQ (EN)

> Platform: **Novatek NT98533 (NS02501)**  
> **Customer delivery tree:** `/home/share/ljx/nova` (tag/branch e.g. `v1.4.5`)  
> Vendor reference: *NT98533 Secure Boot Flow User Guide* / *NT98533 Secure boot User Guide*

## How to read paths in this document

The product application is delivered mostly as **headers + prebuilt `libpak.a`**.  
All paths below are **relative to the customer package root** (`nova/`), unless marked *(vendor SDK / Novatek doc)*.

| Delivery area | Role |
|---------------|------|
| `vfware/` | Build tree, public headers (`Include/`), `libpak.a` |
| `pak/FS_NT98533/` | Pack script, BSP `source/`, certificates, OTP kernel module source |
| `source_release_v1.0/` | Documented source excerpts (AES, RSA verify, SSL, upgrade) |
| `docs/secure_boot/` | This FAQ + extra OTP/secure-boot snippets for review |

**Closed-source note:** `SecureBootManager.cpp` / `Main.cpp` OTP call sites live inside `libpak.a`. Reviewable copies are under `docs/secure_boot/snippets/`.

**Secure Boot RSA private key:** delivered as `pak/FS_NT98533/rsa_priv.txt` (Novatek encrypt_sign format: `N/D/P/Q/...`).  
**Upgrade verify public key:** `pak/FS_NT98533/source/nt98533/hifocus/verity_key0.pem` (also `source_release_v1.0/keys/upgrade_verify_pubkey.pem`).  
Vault **IPL_CUST private** key stays on the signing server and is not shipped in this tree.

---

## Part A — OTP / Secure Boot / Crypto / Certificates

### 1. What is the storage structure of OTP?

OTP (eFuse) stores **AES Key Sets** and **secure-boot control bits**.

**Software view of one key:**

```c
// vfware/Include/sysinfo/k_sysinfo.h  (also pak/.../sysinfo_secure_boot/ko/k_sysinfo.h)
typedef struct tcOTP_KEY_S {
    int id;
    char key[16];   /* 16-byte AES-128 key */
} OTP_KEY_S;
```

```c
// vfware/Include/Functions/SecureBootManager.h
typedef struct _SOC_OTP_S {
    OTP_KEY_S key[5];
} SOC_OTP_S;
```

**Hardware enum (5 OTP AES key sets):**

```c
// docs/secure_boot/snippets/efuse_protected_ns02501.h
typedef enum {
    EFUSE_OTP_1ST_KEY_SET_FIELD = 0,  /* Secure Boot */
    EFUSE_OTP_2ND_KEY_SET_FIELD,
    EFUSE_OTP_3RD_KEY_SET_FIELD,
    EFUSE_OTP_4TH_KEY_SET_FIELD,
    EFUSE_OTP_5TH_KEY_SET_FIELD,
    EFUSE_OTP_TOTAL_KEY_SET_FIELD,
} EFUSE_OTP_KEY_SET_FIELD;
```

**Vendor efuse layout for Secure Boot (guide §2.5):**

| OTP group | Content | Size |
|-----------|---------|------|
| 1st Key Set | AES-128 key for image encrypt/decrypt | 16 B |
| 2nd Key Set | RSA/ECDSA public-key SHA-256 **high** 16 B | 16 B |
| 3rd Key Set | RSA/ECDSA public-key SHA-256 **low** 16 B | 16 B |

Full RSA/ECDSA keys are **not** stored in OTP (too large). Only the **SHA-256 hash** of the public key is burned, to authenticate the public key carried in each encrypted image header.

Control bits (examples from same header): `OTP_HW_SECURE_EN`, `OTP_DATA_ENCRYPT_EN`, `OTP_SIGNATURE_RSA`, `OTP_SIGNATURE_RSA_CHK_EN`, `OTP_JTAG_DISABLE_EN`, programmed/lock flags per key set.

---

### 2. How many groups do we have in OTP?

| Layer | Count | Evidence |
|-------|-------|----------|
| OTP AES Key Sets (product API) | **5** (IDs 0–4) | `EFUSE_OTP_TOTAL_KEY_SET_FIELD` |
| Wider Key Manager fields | Up to **16** | `EFUSE_TOTAL_KEY_SET_FIELD` |
| Crypto-engine usable | Up to **8** | `EFUSE_CRYPTO_ENGINE_KEY_CNT` |
| Secure Boot required (vendor) | First **3** sets (AES + RSA hash H/L) | Secure Boot Flow UG §2.5 |

---

### 3. What memory is allocated in OTP for RSA, AES, etc.?

| Purpose | OTP allocation |
|---------|----------------|
| **AES** | **16 bytes per Key Set**, up to 5 sets |
| **RSA / ECDSA** | **Not** the full key. Optionally **32 bytes** total = SHA-256 of public key, split into Key Sets 1+2 (16+16) |
| **RSA engine field indexes** | Up to 16 routing indexes (not PEM blobs) |

```c
// efuse_protected_ns02501.h
EFUSE_CRYPTO_ENGINE_KEY_CNT = 8;
EFUSE_RSA_ENGINE_KEY_CNT    = 16;
EFUSE_HASH_ENGINE_KEY_CNT   = 16;
```

Upgrade RSA public key lives on filesystem: `/mnt/custom/verity_key0.pem` (not in OTP).

---

### 4. How are keys written to OTP / e-fused?

**Product burn path (AES random key ? slot 3):**

1. Open `/dev/sysinfo`
2. Power eFuse (`SYSINFO_CMD_EFUSE_PWR_CTRL`)
3. `SYSINFO_CMD_OTP_SET` ? kernel `set_opt_key()` ? `otp_write_key()`
4. Power off eFuse

**Userspace write:**

```c
// docs/secure_boot/snippets/SecureBootManager.cpp
bool SecureBootManager::writeRandomOtpKey(int id) {
    unsigned char aesKey[32] = {0};
    unsigned char aesIv[16] = {0};
    int rndFd = ::open("/dev/hwrng", O_RDONLY);
    read(rndFd, aesKey, sizeof(aesKey));  /* 32 B from HW RNG */
    read(rndFd, aesIv, sizeof(aesIv));    /* 16 B IV (not written to OTP) */
    ...
    otp_key.id = id;
    memcpy(otp_key.key, aesKey, sizeof(otp_key.key)); /* only first 16 B */
    ioctl(..., SYSINFO_CMD_EFUSE_PWR_CTRL, &pwrOn);
    ioctl(..., SYSINFO_CMD_OTP_SET, &otp_key);
    ioctl(..., SYSINFO_CMD_EFUSE_PWR_CTRL, &pwrOff);
}
```

**Kernel write:**

```c
// pak/FS_NT98533/source/nt98533/hifocus/sysinfo_secure_boot/ko/k_sysinfo.c
static int set_opt_key(OTP_KEY_S *psysinfo_key)
{
    sysinfo_set_1v8_power(0);
    sysinfo_efuse_power_mode_ctrl(0);
    memcpy(pKey, psysinfo_key->key, 16);
    result = otp_write_key(key_set, pKey);  /* irreversible eFuse program */
    sysinfo_efuse_power_mode_ctrl(1);
    sysinfo_set_1v8_power(1);
}
```

**Optional Secure Boot fuse commands** (factory test tool `sysinfo_test.c`):

| IOCTL | Underlying API |
|-------|----------------|
| `SYSINFO_CMD_SECURE_EN` | `otp_secure_en()` |
| `SYSINFO_CMD_ENCRYPT_EN` | `otp_data_area_encrypt_en()` |
| `SYSINFO_CMD_RSA_EN` | `otp_signature_rsa_en()` |
| `SYSINFO_CMD_RSA_CHKSUM_EN` | `otp_signature_rsa_chksum_en()` |

OTP writes are **one-time** (`EFUSE_FREEZE_ERR` if already programmed).

---

### 5. How many OTP keys are we using, and what are they?

| Key Set ID | Role | Product usage |
|------------|------|---------------|
| **0** | Vendor: Secure Boot AES | Reserved for SoC secure boot decrypt |
| **1–2** | Vendor: RSA/ECDSA pubkey SHA-256 H/L (when secure boot + RSA chksum enabled) | Factory/tooling; not burned by app `WriteAesKeyToOTP` |
| **3** | Product runtime AES | **Yes** — random key burned once at boot |
| **4** | Available | Not used in current product path |

```c
// docs/secure_boot/snippets/WriteAesKeyToOTP_excerpt.cpp
const int kOtpSlotId = 3;
...
sbm.writeRandomOtpKey(kOtpSlotId);
```

OTP fields are anonymous 16-byte AES slots (plus optional RSA hash halves). There are no software names like “IPL key” / “U-Boot key” inside OTP.

---

### 6. We are using two RSA keys — where, and what are their names?

Yes. In this product there are **two distinct RSA key pairs** used for integrity / crypto (plus TLS — see §13).

| # | Name | Form on device / build | Algorithm | Where used |
|---|------|------------------------|-----------|------------|
| **1** | **Secure Boot RSA** (Novatek encrypt_sign key) | Build-time `rsa_priv.txt` / `rsa_pub.txt` (signing tools). Public key embedded in each encrypted image header. OTP may hold only **SHA-256 of the public key** (Key Sets 1+2). | RSA-2048 (vendor secure-boot model) | Signs/verifies **Loader / U-Boot / Kernel** images in the hardware secure-boot chain |
| **2** | **IPL_CUST** (upgrade signing) | Device public file: **`verity_key0.pem`** at `/mnt/custom/verity_key0.pem`. Signed online via Vault `Novatek_Nt98533/sign/IPL_CUST/sha2-256`. | RSA-2048 | Verifies **firmware upgrade package** (and optional dm-verity table) |

**Evidence — upgrade RSA name & path:**

```sh
# pak/FS_NT98533/packagingPack-hf.sh
# verity_key0.pem = IPL_CUST public key
VERIFY_PUBKEY="${HF_SRC}/verity_key0.pem"
VAULT ... /v1/Novatek_Nt98533/sign/IPL_CUST/sha2-256
cp ${HF_SRC}/verity_key0.pem  ${PakPath}/rootfs/mnt/custom/
```

```c
// source_release_v1.0/src/rsa/verify_sign.c
#define PUBLIC_KEY_FILE "/mnt/custom/verity_key0.pem"
int verify_sign(...) {
    pkey = PEM_read_PUBKEY(fp, ...);
    EVP_PKEY_CTX_set_rsa_padding(pctx, RSA_PKCS1_PADDING);
    EVP_PKEY_CTX_set_signature_md(pctx, EVP_sha256());
    EVP_PKEY_verify(...);
}
```

**Evidence — Secure Boot RSA material:**

- Private key file: **`pak/FS_NT98533/rsa_priv.txt`** (Novatek encrypt_sign / `rsa_priv.txt` format)
- Public key is carried in each encrypted image header; OTP may store SHA-256 of that public key (Key Sets 1+2)
- Upgrade public key (separate key): `pak/FS_NT98533/source/nt98533/hifocus/verity_key0.pem`

**Important:** Secure Boot does **not** use a different RSA key per boot stage. The **same** Secure Boot RSA public key (in image headers; hash optionally in OTP) is used for Loader, U-Boot, and Kernel signature checks. AES decrypt uses the **same** OTP AES Key Set 0 across stages.

---

### 7. Boot-flow verification — which stage verifies which component, with which keys?

Product boot model **without OP-TEE** (vendor guide §2.2):

```
ROM ? Loader (IPL) ? U-Boot ? Linux
```

#### Hardware Secure Boot chain (when Secure + Encrypt + RSA fuses / cypher images are used)

| Stage (verifier) | Component verified / loaded | Crypto used | Key material |
|------------------|-----------------------------|-------------|--------------|
| **Boot ROM** | **Loader** | AES decrypt + RSA (or ECDSA) signature verify | OTP AES Key Set **0**; RSA pubkey from Loader header; OTP SHA-256 of RSA pubkey (sets 1+2) if chksum enabled |
| **Loader** | **U-Boot** | Same AES + same RSA/ECDSA | Same OTP AES Key Set 0; RSA pubkey from U-Boot image header |
| **U-Boot** | **Linux (uImage) / DTB** | Same AES + same RSA/ECDSA | Same OTP AES Key Set 0; RSA pubkey from Kernel image header |
| Linux | Rootfs / apps | Not SoC OTP chain by default | Optional dm-verity + `verity_key0.pem` if packaging enables it |

Vendor wording (guide):

- ROM decrypts/loads **Loader**
- Loader decrypts/loads **U-Boot**
- U-Boot decrypts/loads **Linux**
- Keys: **RSA-2048 or ECDSA-256** for signature of each image; **AES-128** for encrypt/decrypt

Encrypted flash images come from QD `encrypt_sign` / nvtpack (`*.encrypted.bin`).

#### Software upgrade verification (after OS is up — separate from Boot ROM)

| Verifier | What | Key |
|----------|------|-----|
| Daemon / Upgrader (`verify_sign`) | Upgrade package `signVery` (SHA-256 + RSA-PKCS#1 v1.5) | **`verity_key0.pem` / IPL_CUST** |

```c
// source_release_v1.0/src/rsa/verify_sign.c
#define PUBLIC_KEY_FILE "/mnt/custom/verity_key0.pem"
```

#### Clarification vs customer example

Customer example assumed “ROM uses RSA key A, Loader uses another key B”.  
On NT98533 Secure Boot, stages share **one AES key (OTP set 0)** and **one Secure Boot RSA (or ECDSA) key pair**. The second RSA in our product (**IPL_CUST / verity_key0.pem**) is for **upgrade packages**, not for ROM?Loader?U-Boot handoff.

---

### 8. How are the AES key and IV generated?

```c
// docs/secure_boot/snippets/SecureBootManager.cpp
int rndFd = ::open("/dev/hwrng", O_RDONLY);
read(rndFd, aesKey, 32);  /* AES key buffer */
read(rndFd, aesIv, 16);   /* IV */
```

Source: hardware RNG **`/dev/hwrng`**.

---

### 9. How are the AES key and IV stored in OTP?

| Item | Product (NT98533 HIFOCUS) path |
|------|--------------------------------|
| AES key | First **16 bytes** of RNG buffer ? OTP **Key Set ID = 3** via `SYSINFO_CMD_OTP_SET` |
| AES IV | **Not stored in OTP** (generated then discarded) |

Secure Boot AES (Key Set **0**) is a separate factory/vendor programming step when enabling SoC secure boot — not the same as the product’s runtime slot-3 burn in `WriteAesKeyToOTP()`.

---

### 10. How does AES perform verification? What does it encrypt/decrypt?

AES does **encryption/decryption**, not signature verification. Signatures are **RSA/ECDSA**.

#### A) Hardware Secure Boot AES

- Encrypts/decrypts **Loader / U-Boot / Kernel** cypher payloads (when data-encrypt fuse + encrypted images are used)
- Key: OTP AES Key Set 0 (vendor secure boot)

#### B) Application software AES (independent of OTP)

```c
// source_release_v1.0/src/aes/Rijndael.c
static uint8_t s_defualt_key[32] = {"DEFAUT20240322@2"};
static uint8_t s_defualt_iv[17]  = {"1234567812345678"};
```

| Data | Op | Key |
|------|----|-----|
| `Certificate/web.key` ? `/mnt/custom/web.key` at pack (`enc_file`) | AES encrypt | Fixed software K/IV above |
| `/mnt/custom/web.key` ? `/var/web.key` at runtime | AES decrypt (`aes_decrypt_file`) | Same fixed software K/IV |

```c
// Runtime decrypt (inside libpak.a; see SSL docs)
aes_decrypt_file("/mnt/custom/web.key", "/var/web.key", NULL, NULL);
```

See also: `source_release_v1.0/docs/02_SSL_certificate.md`.

Userspace does **not** currently use OTP slot-3 key for file crypto.

---

### 11. Are we using RNG? How and where?

**Yes — hardware RNG `/dev/hwrng`.**

| Location | Use |
|----------|-----|
| `SecureBootManager.cpp` | Generate AES key (+ temp IV) before OTP burn |
| Other modules (e.g. EDMP/HDMP/WebUtil/OpenSSL helpers where present) | Random material for crypto |

OTP burn path does not use a software PRNG.

---

### 12. What certificates are we using, and what does each verify?

| Material | Path | Role / verification |
|----------|------|---------------------|
| **`web.crt` + `web.key`** | Pack: `pak/FS_NT98533/source/nt98533/hifocus/Certificate/`; runtime `/var/web.crt`, `/var/web.key` | **HTTPS / WSS server TLS** (identity + TLS handshake). Not boot-image verify. |
| **`ca.crt`** | `/mnt/custom/ca.crt` -> `/var/ca.crt` | CA for client-cert verification (`SSLCACertificateFile`) |
| **`verity_key0.pem`** | `pak/FS_NT98533/source/nt98533/hifocus/verity_key0.pem` -> device `/mnt/custom/verity_key0.pem` | **RSA-2048 public key = IPL_CUST** — upgrade package signature verify |
| Encrypted boot images | QD encrypt_sign output | Used with SoC Secure Boot (AES+RSA/ECDSA), not PEM cert files |

```conf
# pak/FS_NT98533/source/nt98533/hifocus/appweb.conf
SSLCACertificateFile    "/var/ca.crt"
SSLCertificateFile      "/var/web.crt"
SSLCertificateKeyFile   "/var/web.key"
```

```c
// WSS upgrade uses same TLS material on device
#define WSS_CERT_FILE "/mnt/mtd/web.crt"
#define WSS_KEY_FILE  "/mnt/mtd/web.key"
```

---

### 13. Specifically: `cert.key` and `web.key`

| File | Finding |
|------|---------|
| **`web.key`** | **RSA-4096 private key** for **TLS/HTTPS and WSS**. Paired with `web.crt`. Packaged AES-encrypted; decrypted to `/var/web.key`. Used as `SSLCertificateKeyFile` / WSS key. **Does not** verify IPL/U-Boot/Kernel. |
| **`cert.key`** | **Not present** in this product tree or `Certificate/` folder. Please confirm if the customer means `web.key`, `verity_key0.pem`, or `ca.crt`. |

---

### Summary (crypto)

> OTP: **5 × 16 B AES Key Sets**. Secure Boot (vendor) uses Key Set **0** (AES) and optionally Sets **1–2** (RSA pubkey hash). Product runtime burns RNG AES into Key Set **3**.  
> Boot verify (SoC): **ROM?Loader?U-Boot?Linux** with **shared AES + shared Secure Boot RSA/ECDSA**.  
> Second RSA: **`IPL_CUST` / `verity_key0.pem`** for **upgrade** verify.  
> **`web.key`**: TLS only. **`cert.key`**: not in codebase.

---

## Part B — Hardware pin doubts

### B1. UART 0/1/2/3 vs datasheet UART1/2/3

This is a **naming convention mismatch**, not four extra UARTs beyond the datasheet.

| Layer | Naming | Meaning |
|-------|--------|---------|
| Linux / DTS `uart_id` | **0, 1, 2** | Software controller index (`uart@…` nodes) |
| Pinmux / pad names | **UART_1**, **UART2_x**, **UART3_x** | Datasheet / PinMux Excel style (often 1-based “UART1”) |
| Datasheet customer view | **UART1, UART2, UART3** | Hardware UART blocks |

**Mapping (typical NT98533):**

| Software (`uart_id`) | Pinmux / datasheet-style name | Notes |
|----------------------|-------------------------------|-------|
| UART0 (console) | **UART_1** / UART1 (P_GPIO23/24 TX/RX) | `PIN_UART_CFG_UART_1 = 0x1` |
| UART1 | UART2_* groups | Alternate mux groups UART2_1 … UART2_6 |
| UART2 | UART3_* groups (or next controller) | Product may enable UART3 pads without a separate node |
| — | Datasheet “UART1/2/3” | Same HW blocks; index base differs from `uart_id` |

**Pinmux defines (SDK):**

```c
// docs/secure_boot/snippets/nvt-ns02501-pinctrl_UART_excerpt.h
#define PIN_UART_CFG_UART_1   0x1     /* P_GPIO[23..24] */
#define PIN_UART_CFG_UART2_1  0x10    /* P_GPIO[17..18] ... */
#define PIN_UART_CFG_UART3_2  0x2000  /* C_GPIO[23..24] */
```

**Product enable is by pinmux bits, not Linux `status = "okay"` style.**  
When we previously mentioned “UART 0,1,2,3”, **UART0** = software console = datasheet **UART1** pads (`UART_TX`/`UART_RX`). We are **not** claiming a fourth datasheet UART beyond UART1–3.

Register bases in SDK (`io_address_ns02501.h`): `UART` (primary), `UART2`, `UART3`, `UART4`… — again 0-based / unnumbered primary vs numbered subsequent ports.

---

### B2. JTAG_DI / JTAG_DO used for SPI NOR bootstrap — disabled after boot?

#### Short answer

- Using those pads for **SPI NOR bootstrap** does **not** by itself permanently disable JTAG.
- After boot, pads are **remuxed** to their runtime function (FSPI / GPIO / etc.); debug JTAG is only available if the **EJTAG/CPU_ICE pinmux** is selected.
- **Permanent** JTAG disable is a **separate OTP fuse**: `OTP_JTAG_DISABLE_EN` / `otp_jtag_dis()` — irreversible when programmed.

#### Evidence

**Package pins (QFN128 PinMux Excel):**

- Pins named **`JTAG_TDI` / `JTAG_TDO`** (D_GPIO[5]/[6]) carry BootST straps and alternate functions (e.g. UART2_4).
- SPI NOR bootstrap data pins on the MC group are **`FSPI_DI` / `FSPI_DO`** (MC1/MC0, marked `(BS)`).  
  If the schematic labels “JTAG_DI/DO” for NOR boot, confirm against PinMux whether those nets are actually **FSPI_DI/DO** or **JTAG_TDI/TDO** (naming on schematic vs SoC pin name).

**OTP permanent disable declaration (SDK header):**

```c
// docs/secure_boot/snippets/efuse_protected_ns02501.h
SECUREBOOT_JTAG_DISABLE_EN,   /* Query if JTAG is disable (TRUE = disable) */
#define OTP_JTAG_DISABLE_EN  (1 << 2)
```

**Vendor Secure boot User Guide APIs:**

- `BOOL otp_jtag_dis(void)` — **“Disable JTAG interface persistent”**
- `BOOL is_JTAG_DISABLE_en(void)` — query
- U-Boot command path: `jtag_disable` ? `efuse_jtag_dis()`
- Note in guide: JTAG disable programming available in **u-boot phase**

**This product’s `sysinfo` driver** exposes Secure/Encrypt/RSA fuses but **does not** currently expose a `jtag_disable` ioctl — so permanent JTAG kill is **not** performed by the app OTP path (`WriteAesKeyToOTP` only burns AES slot 3).

#### Declaration text suitable for customer (when OTP jtag_disable **is** programmed)

> JTAG is permanently disabled by programming the SoC eFuse bit **`OTP_JTAG_DISABLE_EN`** via Novatek API **`otp_jtag_dis()` / `efuse_jtag_dis()`**. This is a one-time irreversible fuse. After programming, `is_JTAG_DISABLE_en()` returns true and the JTAG/EJTAG debug interface remains disabled across resets.

#### Declaration text for **current product software default** (no jtag_disable fuse from app)

> SPI NOR bootstrap multiplexes boot-strap capable pads at power-on. After the boot ROM/loader switches pinmux to SPI NOR (FSPI), those pads operate as flash I/O, not as an active debug JTAG session. This is **runtime pinmux**, not permanent OTP disable. Permanent disable requires an explicit **`otp_jtag_dis()`** eFuse program, which is **not** done in the current application OTP write path.

---

## Key file index (customer package paths)

Paths are relative to **`nova/`** (`/home/share/ljx/nova`).

| Topic | Path in customer package |
|-------|--------------------------|
| This FAQ | `docs/secure_boot/OTP_SecureBoot_FAQ_EN.md` |
| OTP ioctl header | `vfware/Include/sysinfo/k_sysinfo.h` |
| OTP manager API (header) | `vfware/Include/Functions/SecureBootManager.h` |
| OTP burn implementation (snippet) | `docs/secure_boot/snippets/SecureBootManager.cpp` |
| OTP burn call site (snippet) | `docs/secure_boot/snippets/WriteAesKeyToOTP_excerpt.cpp` |
| OTP / JTAG eFuse enums (snippet) | `docs/secure_boot/snippets/efuse_protected_ns02501.h` |
| Kernel OTP driver | `pak/FS_NT98533/source/nt98533/hifocus/sysinfo_secure_boot/ko/k_sysinfo.c` |
| Factory fuse test | `pak/FS_NT98533/source/nt98533/hifocus/sysinfo_secure_boot/sysinfo_test.c` |
| Secure Boot RSA private key | `pak/FS_NT98533/rsa_priv.txt` |
| Upgrade RSA public (IPL_CUST) | `pak/FS_NT98533/source/nt98533/hifocus/verity_key0.pem` |
| Upgrade RSA verify (excerpt) | `source_release_v1.0/src/rsa/verify_sign.c` |
| Upgrade RSA sample pubkey | `source_release_v1.0/keys/upgrade_verify_pubkey.pem` |
| Upgrade / SSL docs | `source_release_v1.0/docs/02_SSL_certificate.md`, `03_secure_upgrade.md` |
| Pack + Vault IPL_CUST sign | `pak/FS_NT98533/packagingPack-hf.sh` |
| TLS cert/key | `pak/FS_NT98533/source/nt98533/hifocus/Certificate/web.crt`, `web.key` |
| Appweb TLS config | `pak/FS_NT98533/source/nt98533/hifocus/appweb.conf` |
| Soft AES for `web.key` | `source_release_v1.0/src/aes/Rijndael.c` |
| UART pinmux excerpt | `docs/secure_boot/snippets/nvt-ns02501-pinctrl_UART_excerpt.h` |
| PinMux Excel | *(vendor)* `NT98533_PinMux_QFN128_20250919.xlsx` — Novatek Document_Tool |
| Secure Boot flow | *(vendor)* `NT98533_Secure_Boot_Flow_User_Guide_en.pdf` |
| JTAG disable API | *(vendor)* `NT98533_Secure_boot_User_Guide_en.pdf` (`otp_jtag_dis`) |

### Internal to customer path map (for maintainers)

| Internal full tree (`new2_nova`) | Customer package (`nova`) |
|---------------------------------|---------------------------|
| `trunk/vfware/Functions/SecureBootManager.cpp` | `docs/secure_boot/snippets/SecureBootManager.cpp` (+ logic in `libpak.a`) |
| `trunk/vfware/Main/Main.cpp` (`WriteAesKeyToOTP`) | `docs/secure_boot/snippets/WriteAesKeyToOTP_excerpt.cpp` |
| `trunk/vfware/Include/Functions/SecureBootManager.h` | `vfware/Include/Functions/SecureBootManager.h` |
| `pack_fs/source/nt98533/hifocus/sysinfo_secure_boot/...` | `pak/FS_NT98533/source/nt98533/hifocus/sysinfo_secure_boot/...` |
| `exe/daemon/Daemon_UpgradeByWSS.c` | `source_release_v1.0/src/rsa/verify_sign.c` (+ docs) |
| `trunk/vfware/Functions/Rijndael.c` | `source_release_v1.0/src/aes/Rijndael.c` |
| `pack_fs/.../verity_key0.pem` | `pak/FS_NT98533/source/nt98533/hifocus/verity_key0.pem` |
| `pack_fs/rsa_priv.txt` | `pak/FS_NT98533/rsa_priv.txt` |
| SDK `efuse_protected_ns02501.h` | `docs/secure_boot/snippets/efuse_protected_ns02501.h` |
