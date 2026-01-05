#ifndef HUMIDITYDEVICE_H
#define HUMIDITYDEVICE_H
#include "Device.h"
#include <iostream>
// 湿度传感器类
class HumidityDevice : public Device {
public:
    HumidityDevice();
    virtual ~HumidityDevice() {}
    virtual double readValue() override;   // 读取湿度值
    virtual void updateStatus() override;
    virtual string getType() const override;
    
private:
    double baseHumidity;  // 基础湿度值
};
#endif