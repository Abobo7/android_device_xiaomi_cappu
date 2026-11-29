# Clean-Room BoardConfig.mk for Xiaomi Mi Pad 3 (cappu) - LineageOS 17.1
# Verified strictly against MIUI V10.2.1.0.NCICNXM boot.img, system.img & cappu-n-oss DTS

DEVICE_PATH := device/xiaomi/cappu
BOARD_VENDOR := xiaomi

# Architecture (MediaTek MT8176: 2x Cortex-A72 @ 2.1GHz + 4x Cortex-A53 @ 1.7GHz)
TARGET_ARCH := arm64
TARGET_ARCH_VARIANT := armv8-a
TARGET_CPU_ABI := arm64-v8a
TARGET_CPU_ABI2 :=
TARGET_CPU_VARIANT := cortex-a53.a72

TARGET_2ND_ARCH := arm
TARGET_2ND_ARCH_VARIANT := armv8-a
TARGET_2ND_CPU_ABI := armeabi-v7a
TARGET_2ND_CPU_ABI2 := armeabi
TARGET_2ND_CPU_VARIANT := cortex-a53

# Platform (lk.bin passes androidboot.hardware=mt8173)
TARGET_BOARD_PLATFORM := mt8173
TARGET_NO_BOOTLOADER := true

# Stock boot.img Header Geometry (verified from V10.2.1.0.NCICNXM)
BOARD_KERNEL_BASE := 0x40000000
BOARD_KERNEL_PAGESIZE := 2048
BOARD_KERNEL_OFFSET := 0x00080000
BOARD_RAMDISK_OFFSET := 0x09000000
BOARD_SECOND_OFFSET := 0x00f00000
BOARD_KERNEL_TAGS_OFFSET := 0x0e000000
BOARD_MKBOOTIMG_ARGS := --kernel_offset 0x00080000 --ramdisk_offset 0x09000000 --second_offset 0x00f00000 --tags_offset 0x0e000000
BOARD_KERNEL_CMDLINE := bootopt=64S3,32N2,64N2 androidboot.boot_devices=soc/11230000.mmc androidboot.selinux=enforcing
BOARD_KERNEL_IMAGE_NAME := Image.gz-dtb
TARGET_KERNEL_ARCH := arm64
TARGET_KERNEL_HEADER_ARCH := arm64
TARGET_KERNEL_SOURCE := kernel/xiaomi/cappu
TARGET_KERNEL_CONFIG := lineageos_cappu_defconfig
TARGET_KERNEL_CLANG_COMPILE := false

# Partition Layout (system verified 655360 * 4096 = 2684354560 bytes)
BOARD_FLASH_BLOCK_SIZE := 131072
BOARD_BOOTIMAGE_PARTITION_SIZE := 16777216
BOARD_RECOVERYIMAGE_PARTITION_SIZE := 16777216
BOARD_SYSTEMIMAGE_PARTITION_SIZE := 2684354560
BOARD_CACHEIMAGE_PARTITION_SIZE := 436207616
BOARD_CACHEIMAGE_FILE_SYSTEM_TYPE := ext4
TARGET_USERIMAGES_USE_EXT4 := true
BOARD_BUILD_SYSTEM_ROOT_IMAGE := false
TARGET_COPY_OUT_VENDOR := system/vendor

# Recovery
TARGET_RECOVERY_FSTAB := $(DEVICE_PATH)/rootdir/etc/fstab.mt8173
TARGET_RECOVERY_PIXEL_FORMAT := "RGBX_8888"
LZMA_RAMDISK_TARGETS := recovery

# Graphics (PowerVR GX6250 rogueddk 1.7@4167538)
USE_OPENGL_RENDERER := true
NUM_FRAMEBUFFER_SURFACE_BUFFERS := 3
TARGET_USES_HWC2 := true
TARGET_RUNNING_WITHOUT_SYNC_FRAMEWORK := false

# Wi-Fi (Broadcom BCM4356 verified from /system/etc/firmware/fw_bcmdhd*.bin)
BOARD_WPA_SUPPLICANT_DRIVER := NL80211
WPA_SUPPLICANT_VERSION := VER_0_8_X
BOARD_WPA_SUPPLICANT_PRIVATE_LIB := lib_driver_cmd_bcmdhd
BOARD_HOSTAPD_DRIVER := NL80211
BOARD_HOSTAPD_PRIVATE_LIB := lib_driver_cmd_bcmdhd
BOARD_WLAN_DEVICE := bcmdhd
WIFI_DRIVER_FW_PATH_PARAM := "/sys/module/bcmdhd/parameters/firmware_path"
WIFI_DRIVER_FW_PATH_STA := "/system/etc/firmware/fw_bcmdhd.bin"
WIFI_DRIVER_FW_PATH_AP := "/system/etc/firmware/fw_bcmdhd_apsta.bin"
WIFI_DRIVER_NVRAM_PATH_PARAM := "/sys/module/bcmdhd/parameters/nvram_path"
WIFI_DRIVER_NVRAM_PATH := "/system/etc/firmware/bcm94356wlsagbl_gpio_hwoob.txt"

# Bluetooth (Broadcom BCM4356 over /dev/ttyMT1, patchram in /system/etc/firmware/bt/)
BOARD_HAVE_BLUETOOTH := true
BOARD_BLUETOOTH_BDROID_BUILDCFG_INCLUDE_DIR := $(DEVICE_PATH)/bluetooth

# VINTF & ABI Shims (libsrv_um.so requires android::CallStack from libshim_cappu)
DEVICE_MANIFEST_FILE := $(DEVICE_PATH)/manifest.xml
TARGET_LD_SHIM_LIBS := \
    /system/vendor/lib/libsrv_um.so|libshim_cappu.so \
    /system/vendor/lib64/libsrv_um.so|libshim_cappu.so \
    /system/vendor/lib/egl/libGLESv1_CM_mtk.so|libshim_cappu.so \
    /system/vendor/lib/egl/libGLESv2_mtk.so|libshim_cappu.so \
    /system/vendor/lib64/egl/libGLESv1_CM_mtk.so|libshim_cappu.so \
    /system/vendor/lib64/egl/libGLESv2_mtk.so|libshim_cappu.so \n    /system/vendor/lib/hw/hwcomposer.mt8173.so|libshim_cappu.so \n    /system/vendor/lib64/hw/hwcomposer.mt8173.so|libshim_cappu.so \n    /system/vendor/lib/libcam_utils.so|libshim_cappu.so \n    /system/vendor/lib64/libcam_utils.so|libshim_cappu.so \n    /system/vendor/lib/libaudiocomponentengine.so|libshim_cappu.so \n    /system/vendor/lib64/libaudiocomponentengine.so|libshim_cappu.so

# Audio (XML Audio Policy verified from stock V10.2.1.0.NCICNXM)
USE_XML_AUDIO_POLICY_CONF := 1

MALLOC_SVELTE := true

# Clean-room SELinux vendor policies
BOARD_SEPOLICY_DIRS += $(DEVICE_PATH)/sepolicy/vendor

-include vendor/xiaomi/cappu/BoardConfigVendor.mk
