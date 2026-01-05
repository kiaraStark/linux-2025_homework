#include "../../include/device/HumidityDevice.h"
#include <iostream>

// 湿度传感器实现
HumidityDevice::HumidityDevice() {
    type = "Humidity";
    baseHumidity = 40.0 + static_cast<double>(rand()) / RAND_MAX * 20; // 基础湿度40-60%
}

double HumidityDevice::readValue() {
    // 湿度范围：0 到 100%，以基础湿度为中心波动
    double variation = (static_cast<double>(rand()) / RAND_MAX - 0.5) * 10; // ±5%波动
    currentValue = baseHumidity + variation;
    
    // 确保值在合理范围内
    if (currentValue < 0) currentValue = 0;
    if (currentValue > 100) currentValue = 100;
    
    return currentValue;
}

void HumidityDevice::updateStatus() {
    cout << "Humidity device " << deviceID << " status updated. Current humidity: " << currentValue << "%" << endl;
}

string HumidityDevice::getType() const {
    return "Humidity";
}