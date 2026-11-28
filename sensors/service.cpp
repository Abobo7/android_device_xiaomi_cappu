#define LOG_TAG "android.hardware.sensors@1.0-service.cappu"

#include <android/hardware/sensors/1.0/ISensors.h>
#include <hidl/HidlTransportSupport.h>
#include "Sensors.h"

using android::hardware::configureRpcThreadpool;
using android::hardware::joinRpcThreadpool;
using android::hardware::sensors::V1_0::ISensors;
using android::hardware::sensors::V1_0::implementation::Sensors;

int main() {
    configureRpcThreadpool(2, true);
    android::sp<Sensors> sensors = new Sensors();
    if (sensors->initCheck() != android::OK) {
        return 1;
    }
    if (sensors->registerAsService() != android::OK) {
        return 1;
    }
    joinRpcThreadpool();
    return 1;
}
