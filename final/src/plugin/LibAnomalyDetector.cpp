#include "../../include/plugin/Plugin.h"
#include "../../include/device/Device.h"
#include <iostream>
#include <string>
#include <vector>
#include <cmath>
using namespace std;

class LibAnomalyDetector: public Plugin {
public:
     LibAnomalyDetector() : id(3), name("AnomalyDetector"), path("./LibAnomalyDetector.so") {
    }

    virtual void Execute() {
        std::cout << "Detecting anomalies in weather data (using default data)..." << std::endl;
        // 执行异常检测算法（使用模拟数据）
        detectAnomalies();
    };

    virtual void ExecuteWithData(vector<Device*> devices) {
        std::cout << "Detecting anomalies based on real sensor data..." << std::endl;
        
        // 从设备池中获取数据
        std::vector<double> temperatureData;
        std::vector<double> humidityData;
        std::vector<double> pressureData;
        std::vector<double> windData;
        
        for(Device* device : devices) {
            if(device->getType() == "Temperature") {
                temperatureData.push_back(device->readValue());
            } else if(device->getType() == "Humidity") {
                humidityData.push_back(device->readValue());
            } else if(device->getType() == "Pressure") {
                pressureData.push_back(device->readValue());
            } else if(device->getType() == "WindSpeed") {
                windData.push_back(device->readValue());
            }
        }
        // 使用实际传感器数据进行异常检测
        detectAnomaliesWithData(temperatureData, humidityData, pressureData, windData);
    }

    void detectAnomaliesWithData(vector<double> tempData, vector<double> humidityData, 
                                vector<double> pressureData, vector<double> windData) {
        if(!tempData.empty()) {
            std::cout << "Checking for anomalies in temperature data..." << std::endl;
            detectTemperatureAnomalies(tempData);
        }
        
        if(!humidityData.empty()) {
            std::cout << "Checking for anomalies in humidity data..." << std::endl;
            detectHumidityAnomalies(humidityData);
        }
        
        if(!pressureData.empty()) {
            std::cout << "Checking for anomalies in pressure data..." << std::endl;
            detectPressureAnomalies(pressureData);
        }
        
        if(!windData.empty()) {
            std::cout << "Checking for anomalies in wind speed data..." << std::endl;
            detectWindAnomalies(windData);
        }
    }

    void detectTemperatureAnomalies(const std::vector<double>& data) {
        // 使用标准差方法检测异常值
        double sum = 0;
        for(double val : data) {
            sum += val;
        }
        double mean = sum / data.size();
        
        double variance = 0;
        for(double val : data) {
            variance += pow(val - mean, 2);
        }
        variance /= data.size();
        double stdDev = sqrt(variance);
        
        bool foundAnomaly = false;
        for(size_t i = 0; i < data.size(); i++) {
            if(abs(data[i] - mean) > 2 * stdDev) {
                std::cout << "Anomaly detected in temperature: value " << data[i] 
                         << " (mean: " << mean << ", std dev: " << stdDev << ")" << std::endl;
                foundAnomaly = true;
            }
            // 检查绝对范围异常
            else if(data[i] < -50 || data[i] > 60) {
                std::cout << "Extreme temperature anomaly detected: value " << data[i] 
                         << " is out of normal range [-50, 60]" << std::endl;
                foundAnomaly = true;
            }
        }
        
        if(!foundAnomaly) {
            std::cout << "No temperature anomalies detected." << std::endl;
        }
    }

    void detectHumidityAnomalies(const std::vector<double>& data) {
        // 湿度值应该在0-100%之间
        bool foundAnomaly = false;
        for(size_t i = 0; i < data.size(); i++) {
            if(data[i] < 0 || data[i] > 100) {
                std::cout << "Anomaly detected in humidity: value " << data[i] 
                         << " is out of range [0, 100]" << std::endl;
                foundAnomaly = true;
            } else if(data[i] > 95) {
                std::cout << "Very high humidity detected: value " << data[i] << "%" << std::endl;
            } else if(data[i] < 5) {
                std::cout << "Very low humidity detected: value " << data[i] << "%" << std::endl;
            }
        }
        
        if(!foundAnomaly) {
            std::cout << "No humidity anomalies detected." << std::endl;
        }
    }

    void detectPressureAnomalies(const std::vector<double>& data) {
        // 检测气压异常
        double sum = 0;
        for(double val : data) {
            sum += val;
        }
        double mean = sum / data.size();
        
        double variance = 0;
        for(double val : data) {
            variance += pow(val - mean, 2);
        }
        variance /= data.size();
        double stdDev = sqrt(variance);
        
        bool foundAnomaly = false;
        for(size_t i = 0; i < data.size(); i++) {
            if(abs(data[i] - mean) > 2 * stdDev) {
                std::cout << "Anomaly detected in pressure: value " << data[i] 
                         << " (mean: " << mean << ", std dev: " << stdDev << ")" << std::endl;
                foundAnomaly = true;
            }
            // 检查绝对范围异常（正常气压范围约950-1050 hPa）
            else if(data[i] < 870 || data[i] > 1080) {
                std::cout << "Extreme pressure anomaly detected: value " << data[i] 
                         << " is out of normal range [870, 1080]" << std::endl;
                foundAnomaly = true;
            }
        }
        
        if(!foundAnomaly) {
            std::cout << "No pressure anomalies detected." << std::endl;
        }
    }

    void detectWindAnomalies(const std::vector<double>& data) {
        // 风速异常检测
        double sum = 0;
        for(double val : data) {
            sum += val;
        }
        double mean = sum / data.size();
        
        double variance = 0;
        for(double val : data) {
            variance += pow(val - mean, 2);
        }
        variance /= data.size();
        double stdDev = sqrt(variance);
        
        bool foundAnomaly = false;
        for(size_t i = 0; i < data.size(); i++) {
            if(abs(data[i] - mean) > 2 * stdDev) {
                std::cout << "Anomaly detected in wind speed: value " << data[i] 
                         << " (mean: " << mean << ", std dev: " << stdDev << ")" << std::endl;
                foundAnomaly = true;
            }
            // 检查绝对范围异常（正常风速范围0-50 m/s）
            else if(data[i] > 35) {  // 风暴级别
                std::cout << "Extreme wind speed detected: value " << data[i] 
                         << " m/s (potentially storm conditions)" << std::endl;
                foundAnomaly = true;
            }
        }
        
        if(!foundAnomaly) {
            std::cout << "No wind speed anomalies detected." << std::endl;
        }
    }

    void detectAnomalies() {
        // 使用模拟数据的旧方法（当没有实时数据时使用）
        std::vector<double> temperatureData = {22.1, 23.5, 21.8, 24.2, 45.6, 22.9, 23.1}; // 45.6 是异常值
        std::vector<double> humidityData = {45.2, 47.8, 46.1, 48.5, 44.9, 46.7, 95.8};    // 95.8 是异常值
        std::vector<double> pressureData = {1013.2, 1012.8, 1014.1, 1013.5, 1012.9, 1013.7, 1013.3};
        std::vector<double> windData = {3.2, 3.5, 3.8, 4.1, 15.2, 3.9, 4.2};              // 15.2 是异常值

        detectTemperatureAnomalies(temperatureData);
        detectHumidityAnomalies(humidityData);
        detectPressureAnomalies(pressureData);
        detectWindAnomalies(windData);
    }

    virtual void PrintMessage() {
        std::cout << "Anomaly Detector Plugin" << std::endl;
    };

    virtual int GetID() {
        return id;
    };

    virtual void Help() {
        std::cout << "Detect anomalies in weather sensor data using statistical methods" << std::endl;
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
    return new LibAnomalyDetector();
}