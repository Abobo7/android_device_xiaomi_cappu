PRODUCT_SHIPPING_API_LEVEL := 24

DEVICE_PACKAGE_OVERLAYS += $(LOCAL_PATH)/overlay

# Disable ADB AIO burst queue overflow on legacy MTK USB20 QMU & enforce RSA ADB authorization
PRODUCT_DEFAULT_PROPERTY_OVERRIDES +=     ro.adb.nonblocking_ffs=0     persist.adb.nonblocking_ffs=0     ro.adb.secure=1

PRODUCT_AAPT_CONFIG := normal large xlarge hdpi xhdpi xxhdpi
PRODUCT_AAPT_PREF_CONFIG := xxhdpi

# Hardware Feature Permissions
PRODUCT_COPY_FILES +=     frameworks/native/data/etc/tablet_core_hardware.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/tablet_core_hardware.xml     frameworks/native/data/etc/android.hardware.wifi.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.wifi.xml     frameworks/native/data/etc/android.hardware.wifi.direct.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.wifi.direct.xml     frameworks/native/data/etc/android.hardware.bluetooth.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.bluetooth.xml     frameworks/native/data/etc/android.hardware.bluetooth_le.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.bluetooth_le.xml     frameworks/native/data/etc/android.hardware.camera.autofocus.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.camera.autofocus.xml     frameworks/native/data/etc/android.hardware.camera.front.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.camera.front.xml     frameworks/native/data/etc/android.hardware.sensor.accelerometer.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.sensor.accelerometer.xml     frameworks/native/data/etc/android.hardware.sensor.compass.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.sensor.compass.xml     frameworks/native/data/etc/android.hardware.sensor.gyroscope.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.sensor.gyroscope.xml     frameworks/native/data/etc/android.hardware.sensor.light.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.sensor.light.xml     frameworks/native/data/etc/android.hardware.touchscreen.multitouch.jazzhand.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.touchscreen.multitouch.jazzhand.xml     frameworks/native/data/etc/android.hardware.usb.accessory.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.usb.accessory.xml     frameworks/native/data/etc/android.hardware.usb.host.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.usb.host.xml     frameworks/native/data/etc/android.hardware.opengles.aep.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.opengles.aep.xml

# Audio Policy, Media Codecs & PowerVR / Bluetooth Configs
PRODUCT_COPY_FILES +=     $(LOCAL_PATH)/audio/audio_policy_configuration.xml:$(TARGET_COPY_OUT_VENDOR)/etc/audio_policy_configuration.xml     $(LOCAL_PATH)/audio/media_codecs.xml:$(TARGET_COPY_OUT_VENDOR)/etc/media_codecs.xml     $(LOCAL_PATH)/audio/media_codecs_mediatek_video.xml:$(TARGET_COPY_OUT_VENDOR)/etc/media_codecs_mediatek_video.xml     $(LOCAL_PATH)/audio/media_codecs_performance.xml:$(TARGET_COPY_OUT_VENDOR)/etc/media_codecs_performance.xml     $(LOCAL_PATH)/seccomp/mediacodec.policy:$(TARGET_COPY_OUT_VENDOR)/etc/seccomp_policy/mediacodec.policy     $(LOCAL_PATH)/egl/egl.cfg:$(TARGET_COPY_OUT_VENDOR)/lib/egl/egl.cfg     $(LOCAL_PATH)/egl/egl.cfg:$(TARGET_COPY_OUT_VENDOR)/lib64/egl/egl.cfg     $(LOCAL_PATH)/egl/powervr.ini:$(TARGET_COPY_OUT_VENDOR)/etc/powervr.ini     $(LOCAL_PATH)/egl/powervr.ini:system/etc/powervr.ini     $(LOCAL_PATH)/bluetooth/bt_vendor.conf:$(TARGET_COPY_OUT_VENDOR)/etc/bluetooth/bt_vendor.conf     $(LOCAL_PATH)/bluetooth/bt_vendor.conf:system/etc/bluetooth/bt_vendor.conf     frameworks/av/services/audiopolicy/config/audio_policy_volumes.xml:$(TARGET_COPY_OUT_VENDOR)/etc/audio_policy_volumes.xml     frameworks/av/services/audiopolicy/config/a2dp_audio_policy_configuration.xml:$(TARGET_COPY_OUT_VENDOR)/etc/a2dp_audio_policy_configuration.xml     frameworks/av/services/audiopolicy/config/usb_audio_policy_configuration.xml:$(TARGET_COPY_OUT_VENDOR)/etc/usb_audio_policy_configuration.xml     frameworks/av/services/audiopolicy/config/r_submix_audio_policy_configuration.xml:$(TARGET_COPY_OUT_VENDOR)/etc/r_submix_audio_policy_configuration.xml     frameworks/av/services/audiopolicy/config/default_volume_tables.xml:$(TARGET_COPY_OUT_VENDOR)/etc/default_volume_tables.xml

# Capacitive Touch Keylayout & Per-Device Bluetooth MAC Reader
PRODUCT_COPY_FILES +=     $(LOCAL_PATH)/keylayout/ft5x46.kl:$(TARGET_COPY_OUT_VENDOR)/usr/keylayout/ft5x46.kl     $(LOCAL_PATH)/bluetooth/init.cappu.btmac.sh:$(TARGET_COPY_OUT_VENDOR)/bin/init.cappu.btmac.sh

# First-Stage Ramdisk fstab & Rootdir Init
PRODUCT_COPY_FILES +=     $(LOCAL_PATH)/rootdir/etc/fstab.mt8173:$(TARGET_COPY_OUT_RAMDISK)/fstab.mt8173

PRODUCT_PACKAGES +=     fstab.mt8173     init.recovery.mt8173.rc     init.mt8173.rc     init.cappu.nvram.rc     init.mt8173.usb.rc     init.connectivity.rc     init.project.rc     ueventd.mt8173.rc     cappu_omx.rc     cappu_hal_overrides.rc     cappu_perf.rc     wpa_supplicant.rc     cappu_vndk_sp_links

# HIDL Services & Clean-Room Cappu HALs
PRODUCT_PACKAGES +=     android.hardware.graphics.allocator@2.0-impl     android.hardware.graphics.allocator@2.0-service     android.hardware.graphics.mapper@2.0-impl-2.1     android.hardware.graphics.composer@2.1-impl     android.hardware.graphics.composer@2.1-service     android.hardware.memtrack@1.0-impl     android.hardware.memtrack@1.0-service     android.hardware.audio@2.0-impl     android.hardware.audio@2.0-service     android.hardware.audio.effect@2.0-impl     android.hardware.camera.provider@2.4-impl     android.hardware.camera.provider@2.4-service     android.hardware.sensors@1.0-service.cappu     android.hardware.light@2.0-impl     android.hardware.light@2.0-service     android.hardware.power@1.0-impl     android.hardware.power@1.0-service     android.hardware.health@2.0-impl     android.hardware.health@2.0-service     android.hardware.keymaster@3.0-impl     android.hardware.keymaster@3.0-service     android.hardware.gatekeeper@1.0-impl     android.hardware.gatekeeper@1.0-service     android.hardware.configstore@1.1-service     android.hardware.media.omx@1.0-service     vendor.lineage.livedisplay@2.0-service.cappu     libdrm     libaudioroute     libaudiospdif     libtinycompress

# Broadcom BCM4356 Wi-Fi 5 & Bluetooth 4.1
PRODUCT_PACKAGES +=     android.hardware.wifi@1.0-service     hostapd     wificond     wpa_supplicant     wpa_supplicant.conf     android.hardware.bluetooth@1.0-impl     android.hardware.bluetooth@1.0-service

# Clean-Room Power, Lights, SmartPA, PowerVR EGL/HWC2 Wrappers & ABI Shims
PRODUCT_PACKAGES +=     power.mt8173     lights.mt8173     cappu_tfa_init     libEGL_mt8173     libGLESv1_CM_mt8173     libGLESv2_mt8173     libgralloc_keepalive     libhwc_vsync_keepalive     libshim_cappu     libbt_cappu_shim     libskia_cappu_stub

# Inherit proprietary blobs from V10.2.1.0.NCICNXM
-include vendor/xiaomi/cappu/cappu-vendor.mk

# Prefer clean-room HALs, EGL config & Android 10 XML policies over stock blobs
PRODUCT_COPY_FILES := $(filter-out %/lights.mt8173.so,$(PRODUCT_COPY_FILES))
PRODUCT_COPY_FILES := $(filter-out %/power.mt8173.so,$(PRODUCT_COPY_FILES))
PRODUCT_COPY_FILES := $(filter-out vendor/xiaomi/cappu/proprietary/vendor/lib/egl/egl.cfg:%,$(PRODUCT_COPY_FILES))
PRODUCT_COPY_FILES := $(filter-out vendor/xiaomi/cappu/proprietary/etc/media_codecs_mediatek_video.xml:%,$(PRODUCT_COPY_FILES))
PRODUCT_COPY_FILES := $(filter-out vendor/xiaomi/cappu/proprietary/etc/audio_policy_configuration.xml:%,$(PRODUCT_COPY_FILES))
PRODUCT_COPY_FILES := $(filter-out vendor/xiaomi/cappu/proprietary/etc/audio_policy_volumes.xml:%,$(PRODUCT_COPY_FILES))
