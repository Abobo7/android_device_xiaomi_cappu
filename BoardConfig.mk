# Clean-Room BoardConfig.mk for Xiaomi Mi Pad 3 (cappu) - LineageOS 17.1
# Verified strictly against MIUI V10.2.1.0.NCICNXM boot.img, system.img & cappu-n-oss DTS

DEVICE_PATH := device/xiaomi/cappu
BOARD_VENDOR := xiaomi

TARGET_ARCH := arm64
TARGET_ARCH_VARIANT := armv8-a
TARGET_CPU_ABI := arm64-v8a
TARGET_CPU_ABI2 :=
TARGET_CPU_VARIANT := cortex-a53
TARGET_CPU_VARIANT_RUNTIME := cortex-a53.a72

TARGET_2ND_ARCH := arm
TARGET_2ND_ARCH_VARIANT := armv8-a
TARGET_2ND_CPU_ABI := armeabi-v7a
TARGET_2ND_CPU_ABI2 := armeabi
TARGET_2ND_CPU_VARIANT := cortex-a53

TARGET_BOARD_PLATFORM := mt8173
TARGET_NO_BOOTLOADER := true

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

BOARD_FLASH_BLOCK_SIZE := 131072
BOARD_BOOTIMAGE_PARTITION_SIZE := 16777216
BOARD_RECOVERYIMAGE_PARTITION_SIZE := 16777216
BOARD_SYSTEMIMAGE_PARTITION_SIZE := 2684354560
BOARD_CACHEIMAGE_PARTITION_SIZE := 436207616
BOARD_CACHEIMAGE_FILE_SYSTEM_TYPE := ext4
TARGET_USERIMAGES_USE_EXT4 := true
BOARD_BUILD_SYSTEM_ROOT_IMAGE := false
TARGET_COPY_OUT_VENDOR := system/vendor

TARGET_RECOVERY_FSTAB := $(DEVICE_PATH)/rootdir/etc/fstab.mt8173
TARGET_RECOVERY_PIXEL_FORMAT := "RGBX_8888"
LZMA_RAMDISK_TARGETS := recovery

USE_OPENGL_RENDERER := true
NUM_FRAMEBUFFER_SURFACE_BUFFERS := 3
TARGET_USES_HWC2 := true
TARGET_RUNNING_WITHOUT_SYNC_FRAMEWORK := false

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

BOARD_HAVE_BLUETOOTH := true
BOARD_BLUETOOTH_BDROID_BUILDCFG_INCLUDE_DIR := $(DEVICE_PATH)/bluetooth

DEVICE_MANIFEST_FILE := $(DEVICE_PATH)/manifest.xml
TARGET_LD_SHIM_LIBS :=     /system/vendor/lib/libsrv_um.so|libshim_cappu.so     /system/vendor/lib64/libsrv_um.so|libshim_cappu.so     /system/vendor/lib/libIMGegl.so|libshim_cappu.so     /system/vendor/lib64/libIMGegl.so|libshim_cappu.so     /system/vendor/lib/egl/libGLESv1_CM_mtk.so|libshim_cappu.so     /system/vendor/lib/egl/libGLESv2_mtk.so|libshim_cappu.so     /system/vendor/lib64/egl/libGLESv1_CM_mtk.so|libshim_cappu.so     /system/vendor/lib64/egl/libGLESv2_mtk.so|libshim_cappu.so     /system/vendor/lib/hw/hwcomposer.mt8173.so|libshim_cappu.so     /system/vendor/lib64/hw/hwcomposer.mt8173.so|libshim_cappu.so     /system/vendor/lib/libgui_ext.so|libshim_cappu.so     /system/vendor/lib64/libgui_ext.so|libshim_cappu.so     /system/vendor/lib/libui_ext.so|libshim_cappu.so     /system/vendor/lib64/libui_ext.so|libshim_cappu.so     /system/vendor/lib/libmtk_mmutils.so|libshim_cappu.so     /system/vendor/lib64/libmtk_mmutils.so|libshim_cappu.so     /system/vendor/lib/libMtkOmxVdecEx.so|libshim_cappu.so     /system/vendor/lib/libMtkOmxVenc.so|libshim_cappu.so     /system/vendor/lib/libcam.camnode.so|libshim_cappu.so     /system/vendor/lib64/libcam.camnode.so|libshim_cappu.so     /system/vendor/lib/libcam.client.so|libshim_cappu.so     /system/vendor/lib64/libcam.client.so|libshim_cappu.so     /system/vendor/lib/libcam_utils.so|libshim_cappu.so     /system/vendor/lib64/libcam_utils.so|libshim_cappu.so     /system/vendor/lib/libaudiocomponentengine.so|libshim_cappu.so     /system/vendor/lib64/libaudiocomponentengine.so|libshim_cappu.so

USE_XML_AUDIO_POLICY_CONF := 1
MALLOC_SVELTE := true

# System-as-root: the root filesystem is the read-only system image, so every
# fstab mount point outside the standard Android layout must exist in it.
# Without these folders nvdata/persist/protect_* silently fail to mount,
# nvram_daemon exits, service.nvram_init is never set and the boot hangs.
BOARD_ROOT_EXTRA_FOLDERS := nvdata persist protect_f protect_s cust

BOARD_SEPOLICY_DIRS += $(DEVICE_PATH)/sepolicy/vendor
BOARD_PLAT_PRIVATE_SEPOLICY_DIR += $(DEVICE_PATH)/sepolicy/private

-include vendor/xiaomi/cappu/BoardConfigVendor.mk
