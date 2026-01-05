#ifndef TEMPERATUREDEVICE_H
#define TEMPERATUREDEVICE_H
#include "Device.h"
#include <iostream>
// 温度传感器类
class TemperatureDevice : public Device {
public:
    TemperatureDevice();
    virtual ~TemperatureDevice() {}
    virtual double readValue() override;   // 读取温度值
    virtual void updateStatus() override;
    virtual string getType() const override;
    
private:
    double baseTemp;  // 基础温度值
};
#endif