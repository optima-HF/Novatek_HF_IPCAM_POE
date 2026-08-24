# POE-DQD SDKboot 

** `u-boot.bin` + `uImage.bin`**Flash  DTB  **`nvt-evb.encrypted.bin`**nvtpack **** `nvt-evb.bin` `d00dfeed` Loader  `bl_load_fdt_from_flash`  `blk_size`  / `PAB00`

`qd-boot.sh sync`  `nvt-evb.encrypted.bin` →  `nvt-evb.bin` →  `pak/u-boot.dtb`

##  QD output 

```bash
cd /home/share/new_nova/pack_fs
#  QD  uboot//dtb
./packagingPack-hf-poe-d.sh sync /path/to/ns02501_linux_sdk/output
#  sdk_output_poe_d  loader/uenv/restore
./packagingPack-hf-poe-d.sh
```

 `loader` md5 `46a00c45...` `sdk_output_poe_d/loader`**** `sync` hifocus loader 

## 

|  | Flash  |  |
|------|------------|------|
| `loader` | 0x00000 | QD `raw/`  hifocus |
| `nvt-evb.encrypted.bin` | →  `nvt-evb.bin` → `u-boot.dtb` @ 0x10000 | **QD sync ** |
| `nvt-evb.bin` |  `nvt-evb.plain.bin` | ** Flash** |
| `u-boot.dtb.restore` | 0x30000 | QD `raw/`  hifocus |
| `u-boot.bin` | 0x50000 | **QD ** |
| `uenv` | 0xF0000 | QD `raw/`  hifocus |
| `uImage.bin` | → `uImage` @ 0x100000 | **QD ** |
| `Config.txt` |  |  |

`rootfs`  `packagingPack-hf.sh`  hifocus `rootfs.tar.bz2` + ipcam **** QD  `rootfs.squash.bin`

## 

```bash
md5sum pak/u-boot.bin source/nt98533/sdk_output_poe_d/u-boot.bin
md5sum pak/u-boot.dtb source/nt98533/sdk_output_poe_d/nvt-evb.bin
md5sum pak/uImage    source/nt98533/sdk_output_poe_d/uImage.bin
```

 `release/.../*_flash.bin`  uboot/
