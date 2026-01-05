#include <iostream>
#include <vector>
#include "../include/plugin/PluginManager.h"
#include "../include/device/Device.h"
#include "../include/device/TemperatureDevice.h"
#include "../include/device/HumidityDevice.h"
#include "../include/device/PressureDevice.h"
#include <dlfcn.h>

using namespace std;

int main() {
    cout << "=== Plugin Test Program ===" << endl;
    
    // 创建插件管理器实例
    PluginManager pm;
    
    // 创建一些传感器设备实例
    TemperatureDevice tempDev;
    HumidityDevice humidityDev;
    PressureDevice pressureDev;
    
    // 将设备指针添加到向量中
    vector<Device*> devices;
    devices.push_back(&tempDev);
    devices.push_back(&humidityDev);
    devices.push_back(&pressureDev);
    
    // 打印设备读取的值
    cout << "Temperature: " << tempDev.readValue() << "°C" << endl;
    cout << "Humidity: " << humidityDev.readValue() << "%" << endl;
    cout << "Pressure: " << pressureDev.readValue() << " hPa" << endl;
    
    // 加载插件
    cout << "\nLoading plugins..." << endl;
    
    // 手动加载插件
    pm.loadPlugin("./windPredictor.so");
    pm.loadPlugin("./anomalyDetector.so");
    
    cout << "\nListing plugins..." << endl;
    vector<string> pluginList = pm.listPlugins();
    for(const string& name : pluginList) {
        cout << "Found plugin: " << name << endl;
    }
    
    cout << "\nExecuting plugins without data..." << endl;
    // 执行插件（无数据）
    pm.executePluginFunction("2", ""); // 风速预测插件ID为2
    pm.executePluginFunction("3", ""); // 异常检测插件ID为3
    
    cout << "\nExecuting plugins with sensor data..." << endl;
    // 执行插件（带数据）
    pm.executePluginWithData("2", devices); // 风速预测插件ID为2
    pm.executePluginWithData("3", devices); // 异常检测插件ID为3
    
    cout << "\nTest completed successfully!" << endl;
    
    return 0;
}