#ifndef DEVICE_H
#define DEVICE_H
#include <string>
using namespace std;
class Device{
public:
    Device(/* args */);
    ~Device();
    virtual double readValue() = 0;   // 采集传感器数据
    virtual void updateStatus();  // 更新设备状态（在线/离线）
    virtual string getType() const;   // 获取设备类型
    string getDeviceID() const;    // 获取设备ID
protected:
    string deviceID;
    string type;          // 设备类型（温度、湿度、气压等）
    double currentValue;
};
#endif
