#include "../../include/plugin/Plugin.h"
#include "../../include/device/Device.h"
#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

class LibWindPredictor: public Plugin {
public:
     LibWindPredictor() : id(2), name("WindSpeedPredictor"), path("./LibWindPredictor.so") {
        srand(time(0)); // 初始化随机数种子
    }

    virtual void Execute() {
        std::cout << "Predicting the wind speed for next hour (using default data)...." << std::endl;
        // 模拟风速预测算法
        predictWindSpeed();
    };

    virtual void ExecuteWithData(vector<Device*> devices) {
        std::cout << "Predicting the wind speed based on sensor data..." << std::endl;
        
        // 从设备池中获取风速数据
        std::vector<double> windData;
        std::vector<double> temperatureData;
        std::vector<double> pressureData;
        
        for(Device* device : devices) {
            if(device->getType() == "WindSpeed") {
                windData.push_back(device->readValue());
            } else if(device->getType() == "Temperature") {
                temperatureData.push_back(device->readValue());
            } else if(device->getType() == "Pressure") {
                pressureData.push_back(device->readValue());
            }
        }
        
        // 使用历史数据和当前数据进行预测
        predictWindSpeedWithData(windData, temperatureData, pressureData);
    }

    void predictWindSpeedWithData(vector<double> windData, vector<double> tempData, vector<double> pressureData) {
        if(windData.empty()) {
            std::cout << "No wind speed data available, using default prediction." << std::endl;
            predictWindSpeed();
            return;
        }
        
        // 计算平均风速
        double avgWind = 0;
        for(double val : windData) {
            avgWind += val;
        }
        avgWind /= windData.size();
        
        // 考虑温度和气压对风速的影响
        double tempEffect = 0;
        if(!tempData.empty()) {
            double avgTemp = 0;
            for(double val : tempData) {
                avgTemp += val;
            }
            avgTemp /= tempData.size();
            
            // 温度梯度可能影响风速
            tempEffect = (avgTemp - 20.0) * 0.02; // 简单模型：温度每高20度，风速增加0.02
        }
        
        double pressureEffect = 0;
        if(!pressureData.empty()) {
            double avgPressure = 0;
            for(double val : pressureData) {
                avgPressure += val;
            }
            avgPressure /= pressureData.size();
            
            // 气压梯度影响风速
            pressureEffect = abs(1013.0 - avgPressure) * 0.01; // 简单模型：气压偏离标准值越多，风速越大
        }
        
        // 添加一些变化因素
        double changeFactor = (rand() % 100 - 50) / 100.0; // -0.5 to 0.5
        double predictedSpeed = avgWind + tempEffect + pressureEffect + changeFactor;
        
        // 确保预测值在合理范围内
        if(predictedSpeed < 0) predictedSpeed = 0;
        if(predictedSpeed > 50) predictedSpeed = 50;
        
        std::cout << "Current average wind speed: " << avgWind << " m/s" << std::endl;
        std::cout << "Temperature effect: " << tempEffect << std::endl;
        std::cout << "Pressure effect: " << pressureEffect << std::endl;
        std::cout << "Predicted wind speed: " << predictedSpeed << " m/s" << std::endl;
    }

    void predictWindSpeed() {
        // 简单的风速预测算法（当没有实时数据时使用）
        std::vector<double> historicalData = {3.2, 3.5, 3.8, 4.1, 3.9, 4.2, 4.5, 4.3};
        double avg = 0;
        for(double val : historicalData) {
            avg += val;
        }
        avg /= historicalData.size();
        
        // 添加一些变化因素
        double changeFactor = (rand() % 100 - 50) / 100.0; // -0.5 to 0.5
        double predictedSpeed = avg + changeFactor;
        
        std::cout << "Predicted wind speed: " << predictedSpeed << " m/s" << std::endl;
    }

    virtual void PrintMessage() {
        std::cout << "Wind Speed Predictor Plugin" << std::endl;
    };

    virtual int GetID() {
        return id;
    };

    virtual void Help() {
        std::cout << "Predict wind speed based on historical data and current conditions" << std::endl;
    };

    virtual string GetName() {
        return name;
    };

    virtual string GetPath() {
        return path;
    };
private:
    int id;
    string name;
    string path;
};

extern "C" Plugin* CreatePlugin()
{
    return new LibWindPredictor();
}