#ifndef PRESSUREDEVICE_H
#define PRESSUREDEVICE_H
#include "Device.h"
#include <iostream>
// 气压传感器类
class PressureDevice : public Device {
public:
    PressureDevice();
    virtual ~PressureDevice() {}
    virtual double readValue() override;   // 读取气压值
    virtual void updateStatus() override;
    virtual string getType() const override;
    
private:
    double basePressure;  // 基础气压值
};
#endif
