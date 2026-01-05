#include "../include/CentralServer.h"
#include "../include/WeatherStation.h"
#include "../include/task/SensorTask.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <string>
#include <sstream>

int main() {
    std::cout << "=== Distributed Weather Monitoring System - Central Server ===" << std::endl;
    std::cout << "Commands:" << std::endl;
    std::cout << "  start - Start the central server" << std::endl;
    std::cout << "  assign <task_id> <type> [station_id] - Assign a task (type: collect/analyze, optional: station_id)" << std::endl;
    std::cout << "  migrate <task_id> - Migrate a task to another station" << std::endl;
    std::cout << "  plugin <path> - Distribute a plugin to all stations" << std::endl;
    std::cout << "  monitor - Monitor all connected stations" << std::endl;
    std::cout << "  list - List all tasks" << std::endl;
    std::cout << "  help - Show this help" << std::endl;
    std::cout << "  quit - Exit the program" << std::endl;
    std::cout << std::endl;
    
    // 创建中央服务器
    CentralServer centralServer;
    bool serverRunning = false;
    std::thread serverThread;
    
    std::string input;
    while (true) {
        std::cout << "\n> ";
        std::getline(std::cin, input);
        
        std::istringstream iss(input);
        std::string command;
        iss >> command;
        
        if (command == "quit" || command == "exit") {
            std::cout << "Shutting down server..." << std::endl;
            if (serverRunning && serverThread.joinable()) {
                // 实际应用中需要更优雅的关闭方式
                serverThread.detach(); // 简单处理
            }
            break;
        } else if (command == "help") {
            std::cout << "Commands:" << std::endl;
            std::cout << "  start - Start the central server" << std::endl;
            std::cout << "  assign <task_id> <type> [station_id] - Assign a task (type: collect/analyze, optional: station_id)" << std::endl;
            std::cout << "  migrate <task_id> - Migrate a task to another station" << std::endl;
            std::cout << "  plugin <path> - Distribute a plugin to all stations" << std::endl;
            std::cout << "  monitor - Monitor all connected stations" << std::endl;
            std::cout << "  list - List all tasks" << std::endl;
            std::cout << "  help - Show this help" << std::endl;
            std::cout << "  quit - Exit the program" << std::endl;
        } else if (command == "start") {
            if (!serverRunning) {
                std::cout << "Starting central server..." << std::endl;
                serverRunning = true;
                serverThread = std::thread([&centralServer]() {
                    centralServer.RunServer();
                });
                std::cout << "Central server started." << std::endl;
            } else {
                std::cout << "Server is already running." << std::endl;
            }
        } else if (command == "assign") {
            std::string taskId, taskType, stationId;
            iss >> taskId >> taskType >> stationId;
            
            if (taskId.empty() || taskType.empty()) {
                std::cout << "Usage: assign <task_id> <type> [station_id] (type: collect/analyze, station_id is optional)" << std::endl;
            } else {
                // 创建任务并分配
                SensorTask task;
                task.setTaskID(taskId);
                task.setStationID(stationId.empty() ? "station_dynamic" : stationId);
                task.setType(taskType);
                task.setStatus("pending");
                
                centralServer.getTaskList().push_back(task);
                
                if (stationId.empty()) {
                    centralServer.assignTask(task);  // 发送给所有站点
                } else {
                    centralServer.assignTask(task, stationId);  // 发送给指定站点
                }
                
                std::cout << "Assigned task " << taskId << " of type " << taskType;
                if (!stationId.empty()) {
                    std::cout << " to station " << stationId;
                }
                std::cout << std::endl;
            }
        } else if (command == "migrate") {
            std::string taskId;
            iss >> taskId;
            
            if (taskId.empty()) {
                std::cout << "Usage: migrate <task_id>" << std::endl;
            } else {
                // 查找任务
                SensorTask* targetTask = nullptr;
                for (auto& task : centralServer.getTaskList()) {
                    if (task.getTaskID() == taskId) {
                        targetTask = &task;
                        break;
                    }
                }
                
                if (targetTask != nullptr) {
                    targetTask->setStatus("migrating");
                    centralServer.migrateTask(*targetTask);
                    std::cout << "Migrating task " << taskId << std::endl;
                } else {
                    std::cout << "Task " << taskId << " not found." << std::endl;
                }
            }
        } else if (command == "plugin") {
            std::string path;
            iss >> path;
            
            if (path.empty()) {
                std::cout << "Usage: plugin <path>" << std::endl;
            } else {
                centralServer.distributePlugin(path);
                std::cout << "Distributing plugin: " << path << std::endl;
            }
        } else if (command == "monitor") {
            centralServer.monitorStations();
        } else if (command == "list") {
            std::cout << "Current tasks (" << centralServer.getTaskList().size() << " total):" << std::endl;
            for (size_t i = 0; i < centralServer.getTaskList().size(); i++) {
                const auto& task = centralServer.getTaskList()[i];
                std::cout << "  " << i+1 << ". " << task.getTaskID() 
                         << " (" << task.getType() << ") - " << task.getStatus() 
                         << " - Target: " << task.getStationID() << std::endl;
            }
        } else if (command.empty()) {
            // 忽略空行
            continue;
        } else {
            std::cout << "Unknown command: " << command << std::endl;
            std::cout << "Type 'help' for available commands." << std::endl;
        }
    }
    
    if (serverRunning && serverThread.joinable()) {
        serverThread.join();
    }
    
    std::cout << "Central server shutdown completed." << std::endl;
    return 0;
}