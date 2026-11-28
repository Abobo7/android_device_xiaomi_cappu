WITH_ADB_INSECURE := true

$(call inherit-product, $(SRC_TARGET_DIR)/product/core_64_bit.mk)
$(call inherit-product, $(SRC_TARGET_DIR)/product/full_base.mk)
$(call inherit-product, vendor/lineage/config/common_full_tablet_wifionly.mk)
$(call inherit-product, device/xiaomi/cappu/device.mk)

PRODUCT_NAME := lineage_cappu
PRODUCT_DEVICE := cappu
PRODUCT_BRAND := Xiaomi
PRODUCT_MODEL := MI PAD 3
PRODUCT_MANUFACTURER := Xiaomi
PRODUCT_CHARACTERISTICS := tablet

TARGET_SCREEN_WIDTH := 1536
TARGET_SCREEN_HEIGHT := 2048
PRODUCT_GMS_CLIENTID_BASE := android-xiaomi

PRODUCT_BUILD_PROP_OVERRIDES += \
    PRIVATE_BUILD_DESC="cappu-user 7.0 NRD90M V10.2.1.0.NCICNXM release-keys"

BUILD_FINGERPRINT := Xiaomi/cappu/cappu:7.0/NRD90M/V10.2.1.0.NCICNXM:user/release-keys
