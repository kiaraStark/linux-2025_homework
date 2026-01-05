#ifndef WEATHERSTATION_H
#define WEATHERSTATION_H
#include <string>
#include <vector>
#include <queue>
#include "./plugin/PluginManager.h"
#include "./task/SensorTask.h"
#include "./device/Device.h"
using namespace std;
class WeatherStation{
public:
    WeatherStation(const std::string& stationId);
    ~WeatherStation();
    void receiveTask(string jsonData);    // 接收总部任务
    void collectSensorData();             // 启动设备采集
    void uploadReport();                  // 上传采集结果至总部
    void updatePlugin(string path);       // 接收插件更新并动态加载
    void handleMigrationTask();           // 执行接收到的迁移任务
    void executeTask();                   // 执行具体任务

    // 添加用于交互的方法
    int getTaskQueueSize();               // 获取任务队列大小
    int getDevicePoolSize();              // 获取设备池大小
    void manualExecuteTask();             // 手动执行任务
    vector<string> getLoadedPlugins();    // 获取已加载插件列表
    void showPluginInfo();
    void processMessageAfterPlugin(const std::string& message);

private:
    vector<Device*> devicePool;           // 站点内传感设备集合
    queue<SensorTask> taskQueue;         // 待执行任务队列
    PluginManager pluginManager;         // 本地插件管理器
    
    string serverIP;                     // 中央服务器IP
    int serverPort;                      // 中央服务器端口
    int centralServerSocket;             // 与中央服务器的连接套接字
    
    void connectToCentralServer();       // 连接到中央服务器
    void receiveMessages();              // 接收来自中央服务器的消息
    void handleAnalysisTask();           // 处理分析任务
    std::string stationId;  // 气象站ID
    void sendHeartbeat();  // 发送心跳

};
#endif