#include "../../include/device/TemperatureDevice.h"
#include <iostream>
// 温度传感器实现
TemperatureDevice::TemperatureDevice() {
    type = "Temperature";
    baseTemp = 20.0 + static_cast<double>(rand()) / RAND_MAX * 10; // 基础温度20-30度
}

double TemperatureDevice::readValue() {
    // 温度范围：-20 到 50 摄氏度，以基础温度为中心波动
    double variation = (static_cast<double>(rand()) / RAND_MAX - 0.5) * 5; // ±2.5度波动
    currentValue = baseTemp + variation;
    
    // 确保值在合理范围内
    if (currentValue < -20) currentValue = -20;
    if (currentValue > 50) currentValue = 50;
    
    return currentValue;
}

void TemperatureDevice::updateStatus() {
    cout << "Temperature device " << deviceID << " status updated. Current temp: " << currentValue << "°C" << endl;
}

string TemperatureDevice::getType() const {
    return "Temperature";
}