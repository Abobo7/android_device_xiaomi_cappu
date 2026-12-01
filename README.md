# Clean-Room Device Tree for Xiaomi Mi Pad 3 (`cappu`) — LineageOS 17.1

100% clean-room Android 10 (`lineage-17.1`, **SELinux Enforcing**) device configuration for **Xiaomi Mi Pad 3 (`cappu` / `xiaomi8176_tb_c9_n`)**, built strictly from official [`V10.2.1.0.NCICNXM`](https://xiaomifirmware.com/firmware/cappu/v10-2-1-0-ncicnxm/) firmware, official [`cappu-n-oss`](https://github.com/MiCode/Xiaomi_Kernel_OpenSource/blob/README/README.md?plain=1) kernel sources, and [`Abobo7/android_kernel_xiaomi_cappu`](https://github.com/Abobo7/android_kernel_xiaomi_cappu). Zero binary modifications are made to proprietary vendor blobs.

## Verified Hardware & Architecture Highlights

| Subsystem | Verified Implementation |
| :--- | :--- |
| **SoC & ISA** | MediaTek MT8176 (`ro.board.platform=mt8173`, 2x Cortex-A72 @ 2.1 GHz + 4x Cortex-A53 @ 1.7 GHz, `cortex-a53.a72` ART) |
| **Security & SELinux** | Full **SELinux Enforcing** (`androidboot.selinux=enforcing`), zero `u:r:su:s0` services, `ro.adb.secure=1` RSA authorization |
| **Display & GPU** | `1536x2048 @ 60Hz` Dual-DSI QXGA, PowerVR Rogue GX6250 (`rogueddk 1.7@4167538`), clean-room `libEGL_mt8173` (`EGL_RECORDABLE_ANDROID` & `EGL_PBUFFER_BIT` MSAA fallback, `DisableFBCDC=1`) + `libhwc_vsync_keepalive` HW CMDQ VBlank fence (`0` Missed Vsyncs) |
| **Power & Thermal** | Clean-room 4-state `power.mt8173` HAL (`Screen-On Idle`, `Touch/Scroll 931mV`, `App Launch`, `Single-Core CPU0 507 MHz Screen-Off` + `MT8176 SPM PM_SUSPEND_MEM` hardware deep sleep), optional `FT5x46` `DT2W`, silenced `BQ27520` standby wakeups, `6600 mAh` `power_profile.xml`, `0` `D`-state kthreads (`loadavg ~ 0.04`) |
| **Memory & Storage** | `4 GB` LPDDR3 QXGA heap (`256m`/`512m`), `2 GB` `LZ4` ZRAM + pure Android 10 userspace `lmkd` (`vmpressure`), eMMC 5.1 `deadline` scheduler, ARMv8-CE HW Crypto (`AES-CE`, `CCM`, `GHASH`, `SHA1/2`, `CRC32/C`) |
| **IRQ Isolation** | `CPU0` dedicated to `307 Hz` `DISPSYS` VSync/RDMA; `Wi-Fi 5 SDIO` (`IRQ 62`), `eMMC 5.1` (`IRQ 61`), and `I2C` (`IRQs 52-59`) offloaded to always-online `CPU1` via `proc_irq_cappu` |
| **Wi-Fi & Bluetooth** | Broadcom BCM4356 `2x2` 802.11ac (`WoWLAN` zero-disconnect deep sleep, `SDIO` suspend wakelock waive, `Westwood+` + `8 MB` TCP window) + Bluetooth 4.1 (`libbt_cappu_shim` 3 Mbps UART drain fix, per-device `/nvdata` MACs) |
| **Audio, Camera & Sensors** | RT5659 + Dual NXP TFA9891 SmartPA (`cappu_tfa_init`), `OV13855` 13MP rear + `OV5675`/`S5K5E8` 5MP front cameras, MediaTek OMX HW codecs, `sensors@1.0-service.cappu` (`BMI160` + `AKM09912` + `CM3232`, `0 B/day` Bosch log wear, `25 Hz` idle timerfd), `KTD2026` LED (`lights.mt8173`) |

## Build Instructions

```bash
source build/envsetup.sh
lunch lineage_cappu-userdebug
mka bacon
```
