#ifndef CENTRALSERVER_H
#define CENTRALSERVER_H
#include <vector>
#include <string>
#include "./task/SensorTask.h"
// 前向声明，避免循环依赖
class WeatherStation;
#include "./plugin/PluginManager.h"
#include "./task/TaskMigrator.h"

struct StationInfo {
    int socket;
    std::string stationId;
    bool connected;
    time_t lastHeartbeat;
};
class CentralServer {
public:
    CentralServer();
    ~CentralServer();
    int RunServer();
    void assignTask(SensorTask task, std::string stationId = "");     // 下发任务至指定气象站
    void monitorStations();               // 实时监控分站状态
    void collectReports();                // 汇总数据报告
    void distributePlugin(std::string path);   // 下发分析插件 (.so)
    void migrateTask(SensorTask task);    // 执行任务迁移
    std::vector<SensorTask>& getTaskList();  

private:
    std::vector<SensorTask> taskList;        // 当前所有采集与分析任务
    std::map<std::string, StationInfo> stationMap; // 已连接的气象站映射（stationId -> StationInfo）
    std::vector<int> clientSockets;          // 已连接的客户端套接字
    PluginManager pluginManager;             // 插件管理器
    int csServerPort;
    int csLengthofListen;
    const char* csServerBoundIP;
    
    void handleClient(int clientSocket);     // 处理客户端连接
    void processClientMessage(int clientSocket, const std::string& message); // 处理客户端消息

};
#endif