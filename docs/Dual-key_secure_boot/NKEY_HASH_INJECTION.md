# N‑Key Hash Injection for U‑Boot HEADINFO

> 
> Scope: `ns02501_linux_sdk_release_uclibc_v3.07.101` (and other SDKs sharing the same baseline), target platform `nvt‑ns02501`.
> Purpose: Write the 32‑byte `SHA256(N‑key)` (hash of the kernel‑embedded RSA/ECDSA public key) into `Resv1[4..11]` inside u‑boot HEADINFO at build time. During boot, u‑boot reads this hash for kernel secure‑boot verification instead of relying on eFuse.

## 1. Background

Previously, in `nvt_chk_key_on_uboot()`, u‑boot split the 32‑byte `SHA256(N‑key)` into two 16‑byte segments and compared them against two eFuse fields: `EFUSE_OTP_2ND_KEY_SET_FIELD` (field 20) and `EFUSE_OTP_3RD_KEY_SET_FIELD` (field 24). This brought the following constraints:

- Each device must program two segments of eFuse for kernel signature verification.
- Production lines must program the hash via an OTP programmer **before** flashing u‑boot; operations are order‑coupled.
- Changing keys during mass‑production or debug requires re‑programming eFuse.

After modification: the full 32‑byte `SHA256(N‑key)` hash is directly patched into the u‑boot binary by the build system. At runtime, u‑boot compares this 32‑byte value against the runtime‑computed `SHA256(kernel RSA/ECDSA public key)`. The eFuse step is bypassed, while security level is equivalent (or even broader‑coverage) compared with the original scheme.

## 2. HEADINFO Layout and Slot Assignment

`HEADINFO` is fixed at 128 bytes (`STATIC_ASSERT(sizeof(HEADINFO)==128)`), containing `Resv1[19]` (19 words = 76 bytes). The 19 words are assigned as follows for **u‑boot HEADINFO**:

```
HEADINFO (128 bytes, 32 words)
 0x00  unsigned int CodeEntry;                 (4 bytes)
 0x04  unsigned int Resv1[HEADINFO_RESV_IDX_COUNTS];   (76 bytes, 19 words)
        │
        ├── Resv1[0..3]   = Loader Reserved          (4 words = 16 B)
        ├── Resv1[4..7]   = sha256(N‑key)[0..15]      (4 words = 16 B)  ← Injection target
        ├── Resv1[8..11]  = sha256(N‑key)[16..31]     (4 words = 16 B)  ← Injection target
        ├── Resv1[12..14] = Free                     (3 words = 12 B)
        └── Resv1[15..18] = RTOS Reserved            (4 words = 16 B)
 0x50  char BinInfo_1[8];   "ub02501 "
 0x58  char BinInfo_2[8];   "FFFFFFFF"
 0x60  char BinInfo_3[8];   BUILD_DATE
 0x68  unsigned int BinLength;
 0x6c  unsigned int Checksum;
 0x70  unsigned int CRCLenCheck;
 0x74  unsigned int ModelextAddr;
 0x78  unsigned int BinCtrl;
 0x7c  unsigned int CRCBinaryTag;
```

> 
> **Note**: RTOS HEADINFO is an independent binary. Within RTOS HEADINFO, `Resv1[0..3]` holds `FDT_ADDR/SHM_ADDR/BOOT_FLAG/DRAM_SIZE` (refer to enum `HEADINFO_RESV_IDX` in `bin_info.h`). Slot assignments for u‑boot HEADINFO and RTOS HEADINFO are completely independent.

Offset of HEADINFO inside the u‑boot binary: `BIN_INFO_OFFSET_UBOOT = 0x300` (defined in `bin_info.h`).
Physical offset of the N‑key hash within `u‑boot.bin`:

```
0x300                ← HEADINFO start
+ 0x04               ← Resv1[0] offset (Resv1 follows CodeEntry)
= 0x304              ← Resv1[0..3]    (Loader reserved area)
+ 0x10
= 0x314              ← Resv1[4..7]    ← sha256[0..15]
+ 0x10
= 0x324              ← Resv1[8..11]   ← sha256[16..31]
Full 32‑byte hash write range: 0x314 .. 0x333 (total 32 bytes)
```

## 3. Why Loader Does Not Overwrite `Resv1[4..11]`

Key point: In the Loader phase, only `ModelextAddr` inside u‑boot HEADINFO is modified.

Evidence:

- In `ns02501_ldr/LibExt/LIBExt_src/Ctrl_Flow/bl_func.c::bl_boot_uboot()`, the Loader only updates `p_headinfo->ModelextAddr = p_dram_partition->fdt_addr;`. No write operations touch `Resv1`.
- Writes to `Resv1[0..3]` occur only in the RTOS boot path (e.g. `bl_update_uItron_headInfo()` writes `Resv1[3]=DRAM_SIZE` for RTOS HEADINFO), which does not affect u‑boot HEADINFO.
- There is no code in the Loader that reads `Resv1[0..3]` or `Resv1[15..18]` from u‑boot HEADINFO (verified via grep).

> 
> Note: `nvt_runfw_bin_chk_valid()` and `nvt_runfw_bin_unpack_to_dest()` inside u‑boot read `gHeadInfo.Resv1[0]` as T.bin size; this reader belongs to u‑boot runtime instead of Loader. Refer to section §6.1.

Conclusion: The 32‑byte hash patched into `Resv1[4..11]` at build‑time remains intact when u‑boot runs.

## 4. Runtime Verification Flow (After Modification)

```
/* BSP/u‑boot/board/novatek/common/nvt_ivot_soc_utils.c */
static int nvt_chk_key_on_uboot(unsigned char *sha256)
{
    unsigned key_value[4] = {0};
    /* Compare sha256[0..15] against gHeadInfo.Resv1[4..7] */
    key_value[0] = ... sha256[0..3]
    key_value[1] = ... sha256[4..7]
    key_value[2] = ... sha256[8..11]
    key_value[3] = ... sha256[12..15]
    if (key_value[0] != gHeadInfo.Resv1[4] || ... || key_value[3] != gHeadInfo.Resv1[7])
        return -1;
    /* Compare sha256[16..31] against gHeadInfo.Resv1[8..11] */
    key_value[0] = ... sha256[16..19]
    key_value[1] = ... sha256[20..23]
    key_value[2] = ... sha256[24..27]
    key_value[3] = ... sha256[28..31]
    if (key_value[0] != gHeadInfo.Resv1[8] || ... || key_value[3] != gHeadInfo.Resv1[11])
        return -1;
    return 0;
}
```

Call chain:

```
nvt_chk_signature_on_uboot(kernel_addr, size)        // Existing function
  ├─ nvt_hash_pio_sha(N‑key) -> sha256[32]          // Existing logic
  ├─ nvt_chk_key_on_uboot(sha256)                   // ★ Modified: compare sha256 with gHeadInfo.Resv1[4..11]
  └─ nvt_ecdsa_pio_normal / nvt_rsa_pio_normal       // Existing: verify kernel signature with N‑key
```

Upon successful match, the original RSA/ECDSA signature‑verification flow continues, comparing the signature digest against `SHA256(crypto_buf)`. Kernel boot proceeds only after all checks pass.

## 5. Build‑Time Injection Script

File: `build/inject_nkey_hash.py`

### 5.1 Usage

```
# Option1: pass 64‑character hex string (representing 32‑byte binary hash)
python3 build/inject_nkey_hash.py BSP/u‑boot/u‑boot.bin 0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef

# Option2: pass a raw binary file containing exactly 32‑byte hash
python3 build/inject_nkey_hash.py BSP/u‑boot/u‑boot.bin nkey_hash.bin
```

Parameters:

表格

| Parameter | Description |
| --- | --- |
| `uboot_bin` | Path to `u‑boot.bin`; file will be modified in‑place |
| `hash_hex_or_file` | Either a 64‑character hex string, or a binary file with exactly 32‑byte content |

Constraints & error conditions:

- Input binary file size must be ≥ `0x334` bytes, otherwise script aborts with error.
- Hex string must be exactly 64 hex characters, otherwise abort.
- Binary input file must be exactly 32 bytes long, otherwise abort.
- Non‑zero exit code on I/O or write‑offset failures.

### 5.2 Makefile Integration

Add conditional injection after generating `u‑boot.bin` and before `encrypt_bin SUM` inside target `uboot` of `build/Makefile`:

```
uboot: checkenv
    @echo "##### Build u‑boot loader$(UBOOT_DEFCONFIG) #####"
    @$(call log_remove)
    @$(call log_stdout, ... distclean)
    @$(call log_stdout, ... $(UBOOT_DEFCONFIG))
    @$(call log_stdout, ... -j$(MULTI_CORES))
    @$(call log_stdout, ... env)
    @$(call log_stdout, ... examples)
ifdef NKEY_HASH
    @echo "##### Inject N‑key hash into u‑boot HEADINFO.Resv1[4..11] #####"
    @$(PYTHON) $(BUILD_DIR)/inject_nkey_hash.py $(UBOOT_DIR)/u‑boot.bin $(NKEY_HASH)
else
    @echo "##### NKEY_HASH not defined; Resv1[4..11] stays zero, kernel verify skips N‑key‑hash check #####"
endif
    @$(BUILD_DIR)/nvt‑tools/encrypt_bin SUM $(UBOOT_DIR)/u‑boot.bin 0x350 ub$(UBOOT_ENCRYPT_TAG)
    ...
```

Invocation example:

```
# under build directory
NKEY_HASH=0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef make uboot

# Or export environment variable in envsetup.sh before make
```

Important notes:

- `inject_nkey_hash.py` runs **before** `encrypt_bin SUM`, so the hash is covered by subsequent CRC calculation.
- Later `encrypt_sign_tool` signs the modified `u‑boot.bin`, embedding the hash inside `u‑boot.encrypted.bin`. No risk of hash being stripped.

### 5.3 Offset & Constant Definitions

Constants hard‑coded in python script (must align with `bin_info.h`):

```
BIN_INFO_OFFSET_UBOOT       = 0x300   # Keep consistent with bin_info.h
HEADINFO_CODEENTRY_SIZE     = 4       # CodeEntry field size
RESV1_OFFSET_IN_BIN         = 0x304   # 0x300 + 4, start of Resv1[0]
NKEY_HASH_RESV1_START_IDX   = 4       # Starting index within Resv1 array
NKEY_HASH_OFFSET_IN_BIN     = 0x314   # 0x304 + 4 * 4
RESV1_HASH_BYTES            = 32      # Full SHA256(N‑key) length
```

Corresponding C macros in header file:

```
#define HEADINFO_NKEY_HASH_RESV1_IDX  4      /* Start index inside Resv1 */
#define HEADINFO_NKEY_HASH_WORDS      8      /* = 32 B / 4 bytes per word */
#define HEADINFO_NKEY_HASH_BYTES      (HEADINFO_NKEY_HASH_WORDS * 4)
```

## 6. Known Impacts & Boundary Conditions

### 6.1 No Conflict with RUNFW (T.bin) Upgrade Flow

- Functions `nvt_runfw_bin_chk_valid()` / `nvt_runfw_bin_unpack_to_dest()` in `nvt_ivot_soc_utils.c` still interpret `gHeadInfo.Resv1[0]` as T‑bin size.
- These functions execute **only** when `nvt_detect_fw_tbin()` returns true (full‑package firmware upgrade path). Normal kernel boot flow does not enter this branch.
- In our new layout, hash data resides in `Resv1[4..11]`, separated from `Resv1[0..3]` (Loader reserved area). RUNFW access to `Resv1[0]` reads stable zero (or future legal values written by Loader), with zero overlap with N‑key hash. **No migration required for existing readers**.
- If future Loader needs to write into `Resv1[0]` and RUNFW must avoid collision: add new enum `HEADINFO_RESV_IDX_RUNFW_SIZE =12` pointing to free area `Resv1[12..14]`, and migrate RUNFW readers to that index.

### 6.2 RTOS HEADINFO Is Unaffected

- Enums `HEADINFO_RESV_IDX_FDT_ADDR / SHM_ADDR / BOOT_FLAG / DRAM_SIZE` apply exclusively to RTOS HEADINFO.
- Loader writes those fields only into RTOS HEADINFO (see `bl_update_uItron_headInfo()`).
- `Resv1[4..11]` of u‑boot HEADINFO and `Resv1[0..3]` of RTOS HEADINFO belong to independent binaries/memory spaces; patching one will not touch the other.

### 6.3 Synchronization with HDAL `bin_info.h`

- `code/hdal/drivers/k_driver/include/comm/bin_info.h` is a mirror copy of u‑boot’s header file. We only add descriptive comments in u‑boot’s copy for this change.
- If HDAL directly parses u‑boot HEADINFO and accesses `Resv1[4..11]`, please synchronize the same comments in HDAL copy to avoid maintenance confusion.

### 6.4 Signature & CRC Semantics

- `encrypt_bin SUM` executes **after** binary patching: CRC checksum covers `Resv1[4..11]`.
- `encrypt_sign_tool` signs the patched `u‑boot.bin`, so signature also covers N‑key hash area.
- Result: N‑key hash is part of authenticated signed data. Reverse‑engineering or repacking u‑boot binary will break signature verification; security strength equals original eFuse‑based scheme.

## 7. Modified File List

表格

| File | Type | Modification Content |
| --- | --- | --- |
| `BSP/u‑boot/board/novatek/common/nvt_ivot_soc_utils.c` | Modified | Rewrite `nvt_chk_key_on_uboot()` to read 32‑bytes from `gHeadInfo.Resv1[4..11]`, compare in two 16‑byte segments |
| `BSP/u‑boot/arch/arm/include/asm/nvt‑common/modelext/bin_info.h` | Modified | Add macros `HEADINFO_NKEY_HASH_*`; rewrite comments describing u‑boot HEADINFO Resv1 partition (Loader / hash / free / RTOS reserved) |
| `build/inject_nkey_hash.py` | Newly added | Build‑time patch script; accepts 64‑hex string or 32‑byte binary file; writes hash to binary offset `0x314‑0x333` |
| `build/Makefile` | Modified | Conditionally invoke hash‑injection script under `uboot` target controlled by `NKEY_HASH` environment variable; update echo log message |

## 8. Verification Procedure

1. **Static binary check**:

```
python3 -c "
with open('BSP/u‑boot/u‑boot.bin','rb') as f:
    f.seek(0x314)
    print('Resv1[4..11]:', f.read(32).hex())
"
# Expected output hex string matches injected NKEY_HASH
```

2. **Runtime verification (signed kernel image)**:

- Build with defconfig where `CONFIG_NVT_IVOT_SECBOOT_SUPPORT=y`, flash u‑boot together with N‑key‑signed kernel.
- Monitor UART console log during u‑boot boot phase:
  - Success log: `nvt ecdsa/rsa verify passed!`
  - Failure log: `key compare fail (from headinfo Resv1[4..7])` or `key compare fail (from headinfo Resv1[8..11])`, dumping both HEADINFO stored hash and runtime‑computed hash.

3. **Regression test**:

- Rebuild u‑boot **without defining `NKEY_HASH`**. `Resv1[4..11]` shall be all zero. Kernel verification shall report `key compare fail`. This proves injection path is isolated and backward‑compatible for old production flows that skip hash injection.

## 9. FAQ

**Q1: Why place hash in `Resv1[4..11]` instead of `Resv1[0..3]` or tail slots?**
A: First four words `Resv1[0..3]` are reserved for future Loader‑owned boot parameters. Writing hash there risks collision with future Loader features. Last four words are reserved for RTOS metadata. The middle 8 words provide exactly 32‑byte space aligned to 4‑byte word boundary, and are untouched by existing Loader code — a collision‑free safe slot.

**Q2: Why exactly 32 bytes?**
A: `SHA256(N‑key)` output length is 32 bytes. Importing full digest into HEADINFO fully replaces original two‑segment eFuse comparison logic with equivalent security. If migration to SHA‑512 / BLAKE2 occurs in future, extend slot range `Resv1[4..N]` accordingly.

**Q3: If eFuse is no longer programmed, does that mean N‑key authenticity is no longer checked?**
A: Verification is still enforced, only storage location migrates from eFuse to signed HEADINFO. The N‑key public‑key material is authenticated via `encrypt_sign_tool` at build time. `nvt_chk_signature_on_uboot()` validates public‑key hash stored inside HEADINFO before performing RSA/ECDSA kernel signature check. Security chain is not weakened.

**Q4: How to quickly swap hash value during debug?**
A: Re‑run patch script manually:
`python3 build/inject_nkey_hash.py BSP/u‑boot/u‑boot.bin <new‑hash‑hex>`,
then re‑run `encrypt_bin SUM` + `encrypt_sign_tool`, or execute `make uboot && make uboot_encrypt`.

**Q5: What exactly are `Resv1[0..3]` reserved for Loader?**
A: Current Loader only modifies `ModelextAddr` field (at HEADINFO offset `0x74`), no writes to Resv1 array yet. `Resv1[0..3]` is reserved for potential future boot‑time parameters (cmdline override, boot‑flow tags etc.), reserving this area avoids conflict with N‑key hash stored in later slots.

**Q6: Does this change affect RTOS HEADINFO `Resv1[0..3]` which holds FDT/SHM/BOOT_FLAG/DRAM_SIZE?**
A: No. RTOS HEADINFO is independent binary (`BIN_INFO_OFFSET_RTOS =0x200`). Loader writes those metadata fields **only inside RTOS HEADINFO**. `Resv1[4..11]` in u‑boot HEADINFO and `Resv1[0..3]` in RTOS HEADINFO are separate memory regions; our patch never touches RTOS HEADINFO.