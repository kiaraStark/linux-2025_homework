#include "../include/device/Device.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <chrono>

using namespace std;

Device::Device() {
    static int idCounter = 0;
    deviceID = "DEV_" + to_string(++idCounter);
    currentValue = 0.0;
    type = "Generic";  // 设置一个默认类型
    srand(time(0));
}

Device::~Device() {
    // 析构函数实现
}

double Device::readValue() {
    // 基类返回默认值
    return 0.0;
}

void Device::updateStatus() {
    cout << "Device " << deviceID << " status updated. Current value: " << currentValue << endl;
}

string Device::getDeviceID() const {
    return deviceID;
}

string Device::getType() const {
    return type; 
}