/*
 * Copyright (C) 2026 The LineageOS Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#define LOG_TAG "vendor.lineage.livedisplay@2.0-service.cappu"

#include "DisplayColorCalibration.h"

#include <algorithm>
#include <cerrno>
#include <cstring>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <unistd.h>

#include <android-base/logging.h>
#include <android-base/unique_fd.h>

namespace vendor {
namespace lineage {
namespace livedisplay {
namespace V2_0 {
namespace cappu {

namespace {

constexpr const char* kDispMgrPath = "/dev/mtk_disp_mgr";

// MT8173/MT8176 DISP_CCORR0 uses Q10 fixed-point coefficients (1024 = 1.0).
// Floor at 10% (102) so calibration cannot black out the display.
constexpr int32_t kMinVal = 102;
constexpr int32_t kMaxVal = 1024;
constexpr int32_t kDispCcorr0 = 0;

struct DispCcorrCoef {
    int32_t hw_id;
    uint32_t coef[3][3];
};

static_assert(sizeof(DispCcorrCoef) == 40, "DISP_CCORR_COEF_T ABI size mismatch");

#define DISP_IOCTL_MAGIC 'x'
#define DISP_IOCTL_SET_CCORR _IOW(DISP_IOCTL_MAGIC, 24, DispCcorrCoef)

}  // namespace

using ::android::base::unique_fd;
using ::android::hardware::Void;

DisplayColorCalibration::DisplayColorCalibration() : mRgb{kMaxVal, kMaxVal, kMaxVal} {}

bool DisplayColorCalibration::isSupported() {
    return access(kDispMgrPath, R_OK | W_OK) == 0;
}

Return<int32_t> DisplayColorCalibration::getMaxValue() {
    return kMaxVal;
}

Return<int32_t> DisplayColorCalibration::getMinValue() {
    return kMinVal;
}

Return<void> DisplayColorCalibration::getCalibration(getCalibration_cb _hidl_cb) {
    std::lock_guard<std::mutex> lock(mLock);
    _hidl_cb(hidl_vec<int32_t>{mRgb[0], mRgb[1], mRgb[2]});
    return Void();
}

Return<bool> DisplayColorCalibration::setCalibration(const hidl_vec<int32_t>& rgb) {
    if (rgb.size() != 3) {
        LOG(ERROR) << "Invalid RGB vector size: " << rgb.size();
        return false;
    }

    const int32_t r = std::max(kMinVal, std::min(kMaxVal, rgb[0]));
    const int32_t g = std::max(kMinVal, std::min(kMaxVal, rgb[1]));
    const int32_t b = std::max(kMinVal, std::min(kMaxVal, rgb[2]));

    DispCcorrCoef ccorr = {};
    ccorr.hw_id = kDispCcorr0;
    ccorr.coef[0][0] = static_cast<uint32_t>(r);
    ccorr.coef[1][1] = static_cast<uint32_t>(g);
    ccorr.coef[2][2] = static_cast<uint32_t>(b);

    unique_fd fd(open(kDispMgrPath, O_RDWR | O_CLOEXEC));
    if (fd < 0) {
        PLOG(ERROR) << "Failed to open " << kDispMgrPath;
        return false;
    }

    if (ioctl(fd.get(), DISP_IOCTL_SET_CCORR, &ccorr) != 0) {
        PLOG(ERROR) << "DISP_IOCTL_SET_CCORR failed for RGB=(" << r << ", " << g << ", " << b
                    << ")";
        return false;
    }

    std::lock_guard<std::mutex> lock(mLock);
    mRgb = {r, g, b};
    return true;
}

}  // namespace cappu
}  // namespace V2_0
}  // namespace livedisplay
}  // namespace lineage
}  // namespace vendor
