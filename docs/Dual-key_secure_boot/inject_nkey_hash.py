#!/usr/bin/env python
# SPDX-License-Identifier: GPL-2.0
"""
inject_nkey_hash.py — Patch the u-boot binary to embed a 32-byte N key hash
into HEADINFO.Resv1[4..11].

Background
----------
HEADINFO (128 bytes, fixed layout) is embedded in every Novatek firmware
image at offset BIN_INFO_OFFSET_UBOOT (0x300) for u-boot. Its Resv1 array
(19 words = 76 bytes) is partitioned as follows in u-boot HEADINFO:

    Resv1[0..3]   reserved for Loader
    Resv1[4..11]  N key hash (32 bytes)  ← injected by this script
    Resv1[12..14] free
    Resv1[15..18] reserved for RTOS

The Loader does NOT overwrite Resv1[4..11] when handing control to u-boot
(only HEADINFO.ModelextAddr is patched in bl_boot_uboot), so the build-time
value injected here survives to u-boot runtime.

The runtime side (u-boot nvt_chk_key_on_uboot) compares SHA256(N key)
(full 32 bytes) against gHeadInfo.Resv1[4..11] instead of the legacy efuse
EFUSE_OTP_2ND_KEY_SET_FIELD / EFUSE_OTP_3RD_KEY_SET_FIELD.

Usage
-----
    inject_nkey_hash.py <uboot_bin> <hash_hex_or_file>

    <uboot_bin>      Path to u-boot.bin (will be modified in-place).
    <hash_hex_or_file> Either a 64-char lowercase hex string, or a path
                       to a 32-byte raw binary file containing the hash.

Offset math
-----------
    HEADINFO starts at   BIN_INFO_OFFSET_UBOOT         (0x300)
    Resv1[0]  at        BIN_INFO_OFFSET_UBOOT + 4     (0x304)
    Resv1[4]  at        BIN_INFO_OFFSET_UBOOT + 4 + 4*4 (0x314)
    Resv1[4..11] occupies bytes 0x314..0x333 (32 bytes total)
"""

import os
import sys

BIN_INFO_OFFSET_UBOOT = 0x300
HEADINFO_CODEENTRY_SIZE = 4
RESV1_OFFSET_IN_BIN = BIN_INFO_OFFSET_UBOOT + HEADINFO_CODEENTRY_SIZE  # 0x304
NKEY_HASH_RESV1_START_IDX = 4
NKEY_HASH_OFFSET_IN_BIN = (
    RESV1_OFFSET_IN_BIN + NKEY_HASH_RESV1_START_IDX * 4
)  # 0x314
RESV1_HASH_BYTES = 32


def parse_hash(arg):
    """Return 32 raw bytes from a 64-char hex string or a binary file path."""
    if os.path.isfile(arg):
        with open(arg, "rb") as f:
            data = f.read()
        if len(data) != RESV1_HASH_BYTES:
            sys.stderr.write(
                "error: hash file '%s' must be exactly %d bytes, got %d\n"
                % (arg, RESV1_HASH_BYTES, len(data)))
            sys.exit(2)
        return data

    cleaned = arg.strip().lower().replace("0x", "").replace(" ", "")
    if len(cleaned) != RESV1_HASH_BYTES * 2:
        sys.stderr.write(
            "error: hash hex string must be %d chars, got %d\n"
            % (RESV1_HASH_BYTES * 2, len(cleaned)))
        sys.exit(2)
    try:
        return bytes.fromhex(cleaned)
    except ValueError as e:
        sys.stderr.write("error: invalid hex in hash: %s\n" % e)
        sys.exit(2)


def main():
    if len(sys.argv) != 3:
        sys.stderr.write(
            "usage: %s <uboot_bin> <hash_hex_or_file>\n" % sys.argv[0])
        sys.exit(1)

    uboot_bin = sys.argv[1]
    hash_bytes = parse_hash(sys.argv[2])

    if not os.path.isfile(uboot_bin):
        sys.stderr.write("error: '%s' not found\n" % uboot_bin)
        sys.exit(1)

    size = os.path.getsize(uboot_bin)
    if size < NKEY_HASH_OFFSET_IN_BIN + RESV1_HASH_BYTES:
        sys.stderr.write(
            "error: '%s' too small (%d bytes), need >= %d bytes\n"
            % (uboot_bin, size,
               NKEY_HASH_OFFSET_IN_BIN + RESV1_HASH_BYTES))
        sys.exit(1)

    with open(uboot_bin, "r+b") as f:
        f.seek(NKEY_HASH_OFFSET_IN_BIN)
        f.write(hash_bytes)

    print("injected N key hash into %s at offset 0x%x (Resv1[4..11], 32 bytes)"
          % (uboot_bin, NKEY_HASH_OFFSET_IN_BIN))


if __name__ == "__main__":
    main()