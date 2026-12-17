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

#include <android-base/logging.h>
#include <hidl/HidlTransportSupport.h>

#include "DisplayColorCalibration.h"

using ::android::OK;
using ::android::sp;
using ::android::status_t;
using ::android::hardware::configureRpcThreadpool;
using ::android::hardware::joinRpcThreadpool;
using ::vendor::lineage::livedisplay::V2_0::cappu::DisplayColorCalibration;

int main() {
    LOG(INFO) << "LiveDisplay HAL service for cappu is starting.";

    sp<DisplayColorCalibration> dcc = new DisplayColorCalibration();
    if (dcc == nullptr) {
        LOG(ERROR) << "Cannot create DisplayColorCalibration instance, exiting.";
        return 1;
    }

    configureRpcThreadpool(1, true /*callerWillJoin*/);

    if (dcc->isSupported()) {
        status_t status = dcc->registerAsService();
        if (status != OK) {
            LOG(ERROR) << "Could not register DisplayColorCalibration service (" << status << ")";
            return 1;
        }
    } else {
        LOG(ERROR) << "MTK DISP_CCORR device node not accessible, exiting.";
        return 1;
    }

    LOG(INFO) << "LiveDisplay HAL service for cappu is ready.";
    joinRpcThreadpool();

    LOG(ERROR) << "LiveDisplay HAL service for cappu is shutting down.";
    return 1;
}
