#include "../../include/device/PressureDevice.h"
#include <iostream>
// 气压传感器实现
PressureDevice::PressureDevice() {
    type = "Pressure";
    basePressure = 1013.0 + static_cast<double>(rand()) / RAND_MAX * 20; // 基础气压1013-1033 hPa
}

double PressureDevice::readValue() {
    // 气压范围：950 到 1050 hPa，以基础气压为中心波动
    double variation = (static_cast<double>(rand()) / RAND_MAX - 0.5) * 10; // ±5 hPa波动
    currentValue = basePressure + variation;
    
    // 确保值在合理范围内
    if (currentValue < 950) currentValue = 950;
    if (currentValue > 1050) currentValue = 1050;
    
    return currentValue;
}

void PressureDevice::updateStatus() {
    cout << "Pressure device " << deviceID << " status updated. Current pressure: " << currentValue << " hPa" << endl;
}

string PressureDevice::getType() const {
    return "Pressure";
}