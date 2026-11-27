# Clean-Room Device Tree for Xiaomi Mi Pad 3 (`cappu`) — LineageOS 17.1

100% clean-room Android 10 (`lineage-17.1`) device configuration for **Xiaomi Mi Pad 3 (`cappu` / `xiaomi8176_tb_c9_n`)**, derived strictly from Xiaomi's official [`V10.2.1.0.NCICNXM`](https://xiaomifirmware.com/firmware/cappu/v10-2-1-0-ncicnxm/) firmware package, Xiaomi's official [`cappu-n-oss`](https://github.com/MiCode/Xiaomi_Kernel_OpenSource/blob/README/README.md?plain=1) kernel source, and our Android 10 kernel repository [`Abobo7/android_kernel_xiaomi_cappu`](https://github.com/Abobo7/android_kernel_xiaomi_cappu).

## Verified Hardware & Boot Parameters

| Parameter | Verified Value |
| :--- | :--- |
| SoC | MediaTek MT8176 (`ro.board.platform=mt8173`, 2x Cortex-A72 @ 2.1 GHz + 4x Cortex-A53 @ 1.7 GHz) |
| GPU | Imagination PowerVR GX6250 (`rogueddk 1.7@4167538`, `ro.hardware.gralloc=mt8173.img`, `libdrm`) |
| `boot.img` Geometry | Standard v0 (`ANDROID!`), `base=0x40000000`, `pagesize=2048`, `kernel_offset=0x00080000`, `ramdisk_offset=0x09000000`, `tags_offset=0x0e000000` |
| Kernel Cmdline | `bootopt=64S3,32N2,64N2 androidboot.boot_devices=soc/11230000.mmc` |
| `system` Partition | `2,684,354,560` bytes (`655,360` x 4 KiB blocks), [System-as-Root](https://source.android.com/docs/core/architecture/partitions/system-as-root) (`TARGET_COPY_OUT_VENDOR := system/vendor`) |
| Wi-Fi / Bluetooth | Broadcom BCM4356 (`bcmdhd` `/system/etc/firmware/fw_bcmdhd*.bin`, BT UART `/dev/ttyMT1`) |
| Audio / Sensors | `audio.primary.mt8173.so` + NXP TFA98xx SmartPA (`/dev/i2c-9`), BMI160 + AKM09912 + CM3232 + FT5x46 |
| ABI Shims (`libshim_cappu`) | 5x `android::CallStack` symbols for `libsrv_um.so` + `TQMCleanUpBufferQueue` for `libGLESv*_mtk.so` |
