LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)
LOCAL_MODULE       := fstab.mt8173
LOCAL_MODULE_TAGS  := optional
LOCAL_MODULE_CLASS := ETC
LOCAL_SRC_FILES    := etc/fstab.mt8173
LOCAL_MODULE_PATH  := $(TARGET_OUT_VENDOR_ETC)
include $(BUILD_PREBUILT)

define add_cappu_init_rc
include $(CLEAR_VARS)
LOCAL_MODULE       := $(1)
LOCAL_MODULE_TAGS  := optional
LOCAL_MODULE_CLASS := ETC
LOCAL_SRC_FILES    := etc/$(1)
LOCAL_MODULE_PATH  := $(TARGET_OUT_VENDOR_ETC)/init/hw
include $(BUILD_PREBUILT)
endef

$(foreach rc,init.mt8173.rc init.mt8173.usb.rc init.connectivity.rc init.project.rc,$(eval $(call add_cappu_init_rc,$(rc))))

include $(CLEAR_VARS)
LOCAL_MODULE       := init.recovery.mt8173.rc
LOCAL_MODULE_TAGS  := optional
LOCAL_MODULE_CLASS := ETC
LOCAL_SRC_FILES    := etc/init.recovery.mt8173.rc
LOCAL_MODULE_PATH  := $(TARGET_ROOT_OUT)
include $(BUILD_PREBUILT)

include $(CLEAR_VARS)
LOCAL_MODULE       := ueventd.mt8173.rc
LOCAL_MODULE_TAGS  := optional
LOCAL_MODULE_CLASS := ETC
LOCAL_MODULE_STEM  := ueventd.rc
LOCAL_SRC_FILES    := etc/ueventd.mt8173.rc
LOCAL_MODULE_PATH  := $(TARGET_OUT_VENDOR)
include $(BUILD_PREBUILT)

define add_cappu_vendor_init_rc
include $(CLEAR_VARS)
LOCAL_MODULE       := $(1)
LOCAL_MODULE_TAGS  := optional
LOCAL_MODULE_CLASS := ETC
LOCAL_SRC_FILES    := etc/$(1)
LOCAL_MODULE_PATH  := $(TARGET_OUT_VENDOR_ETC)/init
include $(BUILD_PREBUILT)
endef

$(foreach rc,cappu_omx.rc cappu_hal_overrides.rc wpa_supplicant.rc,$(eval $(call add_cappu_vendor_init_rc,$(rc))))

include $(CLEAR_VARS)
LOCAL_MODULE       := cappu_perf.rc
LOCAL_MODULE_TAGS  := optional
LOCAL_MODULE_CLASS := ETC
LOCAL_SRC_FILES    := etc/cappu_perf.rc
LOCAL_MODULE_PATH  := $(TARGET_OUT_ETC)/init
include $(BUILD_PREBUILT)

include $(CLEAR_VARS)
LOCAL_MODULE       := cappu_vndk_sp_links
LOCAL_MODULE_TAGS  := optional
LOCAL_MODULE_CLASS := FAKE
LOCAL_MODULE_SUFFIX := -timestamp
LOCAL_REQUIRED_MODULES := libskia_cappu_stub
VNDK_SP_29_LIBS :=     android.hardware.graphics.allocator@2.0.so     android.hardware.graphics.common@1.0.so     android.hardware.graphics.common@1.1.so     android.hardware.graphics.common@1.2.so     android.hardware.graphics.mapper@2.0.so     android.hardware.graphics.mapper@2.1.so     android.hardware.graphics.mapper@3.0.so     android.hardware.renderscript@1.0.so     android.hidl.memory.token@1.0.so     android.hidl.memory@1.0.so     android.hidl.safe_union@1.0.so     libRSCpuRef.so libRSDriver.so libRS_internal.so     libbacktrace.so libbase.so libbcinfo.so libbinderthreadstate.so     libblas.so libc++.so libcompiler_rt.so libcutils.so libdexfile_support.so     libhardware.so libhidlbase.so libhidlmemory.so libhidltransport.so     libhwbinder.so libhwbinder_noltopgo.so libion.so libjsoncpp.so     liblzma.so libprocessgroup.so libunwindstack.so libutils.so     libutilscallstack.so libz.so
LOCAL_POST_INSTALL_CMD :=     mkdir -p $(TARGET_OUT)/lib/vndk-sp-29/hw $(TARGET_OUT)/lib64/vndk-sp-29/hw;     for lib in $(VNDK_SP_29_LIBS); do         [ -f "$(TARGET_OUT)/lib/$$lib" ] && ln -f "$(TARGET_OUT)/lib/$$lib" "$(TARGET_OUT)/lib/vndk-sp-29/$$lib" || true;         [ -f "$(TARGET_OUT)/lib64/$$lib" ] && ln -f "$(TARGET_OUT)/lib64/$$lib" "$(TARGET_OUT)/lib64/vndk-sp-29/$$lib" || true;     done;     [ -f "$(TARGET_OUT)/lib/hw/android.hidl.memory@1.0-impl.so" ] && ln -f "$(TARGET_OUT)/lib/hw/android.hidl.memory@1.0-impl.so" "$(TARGET_OUT)/lib/vndk-sp-29/hw/android.hidl.memory@1.0-impl.so" || true;     [ -f "$(TARGET_OUT)/lib64/hw/android.hidl.memory@1.0-impl.so" ] && ln -f "$(TARGET_OUT)/lib64/hw/android.hidl.memory@1.0-impl.so" "$(TARGET_OUT)/lib64/vndk-sp-29/hw/android.hidl.memory@1.0-impl.so" || true;     [ -f "$(TARGET_OUT_VENDOR)/lib/libskia_cappu_stub.so" ] && ln -f "$(TARGET_OUT_VENDOR)/lib/libskia_cappu_stub.so" "$(TARGET_OUT_VENDOR)/lib/libskia.so" && ln -f "$(TARGET_OUT_VENDOR)/lib/libskia_cappu_stub.so" "$(TARGET_OUT_VENDOR)/lib/libmmprofile.so" || true;     [ -f "$(TARGET_OUT_VENDOR)/lib64/libskia_cappu_stub.so" ] && ln -f "$(TARGET_OUT_VENDOR)/lib64/libskia_cappu_stub.so" "$(TARGET_OUT_VENDOR)/lib64/libskia.so" || true
include $(BUILD_SYSTEM)/base_rules.mk
$(LOCAL_BUILT_MODULE):
	@mkdir -p $(dir $@)
	@touch $@

include $(CLEAR_VARS)
LOCAL_MODULE       := init.cappu.nvram.rc
LOCAL_MODULE_TAGS  := optional
LOCAL_MODULE_CLASS := ETC
LOCAL_SRC_FILES    := etc/init.cappu.nvram.rc
LOCAL_MODULE_PATH  := $(TARGET_OUT_ETC)/init
include $(BUILD_PREBUILT)
