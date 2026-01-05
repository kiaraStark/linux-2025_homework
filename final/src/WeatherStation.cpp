#include "../include/WeatherStation.h"
#include <stdio.h>
#include <string>
#include <fstream>
#include <thread>
#include <sys/stat.h> 
#include <chrono>
#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>
#include <vector>
#include <algorithm>
#include <sstream>
#include "../include/device/TemperatureDevice.h"
#include "../include/device/HumidityDevice.h"
#include "../include/device/PressureDevice.h"
#include "../include/task/TaskMigrator.h"

WeatherStation::WeatherStation(const std::string& stationId) {
    this->stationId = stationId;  // 保存气象站ID
    
    // 初始化设备池
    devicePool.push_back(new TemperatureDevice());
    devicePool.push_back(new HumidityDevice());
    devicePool.push_back(new PressureDevice());
    
    // 初始化连接参数
    serverIP = "127.0.0.1";
    serverPort = 8080;
    centralServerSocket = -1;
    
    // 连接到中央服务器
    connectToCentralServer();
}

WeatherStation::~WeatherStation() {
    if(centralServerSocket != -1) {
        close(centralServerSocket);
    }
}

void WeatherStation::connectToCentralServer() {
    if ((centralServerSocket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        printf("\n Socket creation error \n");
        return;
    }

    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(serverPort);

    // 将IP地址从字符串转换为二进制格式
    if(inet_pton(AF_INET, serverIP.c_str(), &serv_addr.sin_addr) <= 0) {
        printf("\nInvalid address/ Address not supported \n");
        return;
    }

    if (connect(centralServerSocket, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("\nConnection Failed \n");
        return;
    }
    
    std::cout << "Weather Station " << stationId << ": Connected to central server at " 
              << serverIP << ":" << serverPort << std::endl;
    
    // 发送注册消息
    std::string registerMsg = "REGISTER:" + stationId;
    send(centralServerSocket, registerMsg.c_str(), registerMsg.length(), 0);
    std::cout << "Sent registration: " << registerMsg << std::endl;
    
    // 启动接收线程
    std::thread receiveThread(&WeatherStation::receiveMessages, this);
    receiveThread.detach();
    
    // 启动心跳线程
    std::thread heartbeatThread(&WeatherStation::sendHeartbeat, this);
    heartbeatThread.detach();
}
// 新增心跳方法
void WeatherStation::sendHeartbeat() {
    while (true) {
        std::this_thread::sleep_for(std::chrono::seconds(5));  // 每5秒发送一次心跳
        if (centralServerSocket != -1) {
            std::string heartbeatMsg = "HEARTBEAT:" + stationId;
            send(centralServerSocket, heartbeatMsg.c_str(), heartbeatMsg.length(), 0);
        }
    }
}
void WeatherStation::receiveMessages() {
    char buffer[1024] = {0};
    int valread;
    int heartbeatCount = 0;
    
    // 插件接收状态
    bool receivingPlugin = false;
    std::string pluginFilename = "";
    size_t pluginSize = 0;
    std::vector<char> pluginData;
    size_t bytesReceived = 0;
    
    while(true) {
        valread = read(centralServerSocket, buffer, 1024);
        if(valread <= 0) {
            std::cout << "Disconnected from central server" << std::endl;
            break;
        }
        std::string message(buffer, valread);
        
        // 如果正在接收插件数据
        if (receivingPlugin) {
            // 将接收到的数据添加到缓冲区
            pluginData.insert(pluginData.end(), buffer, buffer + valread);
            bytesReceived += valread;
            
            std::cout << "Weather Station: Received plugin chunk: " << valread 
                      << " bytes (" << bytesReceived << "/" << pluginSize << " total)" << std::endl;
            
            // 检查是否接收完所有插件数据
            if (bytesReceived >= pluginSize) {
                std::cout << "Weather Station: Plugin data fully received (" 
                          << bytesReceived << " bytes)" << std::endl;
                
                // 保存接收到的插件到插件目录
                std::string pluginDir = "../plugins/";
                
                // 确保插件目录存在
                system("mkdir -p ../plugins");
                
                std::string localPath = pluginDir + pluginFilename;
                
                // 检查插件是否已存在
                struct stat buffer_stat;
                if (stat(localPath.c_str(), &buffer_stat) == 0) {
                    std::cout << "Weather Station: Plugin " << localPath << " already exists, overwriting..." << std::endl;
                } else {
                    std::cout << "Weather Station: Creating new plugin file: " << localPath << std::endl;
                }
                
                // 保存到文件
                std::ofstream pluginFile(localPath, std::ios::binary);
                if (pluginFile) {
                    // 只写入pluginSize大小的数据，避免写入多余数据
                    pluginFile.write(pluginData.data(), pluginSize);
                    pluginFile.close();
                    
                    std::cout << "Weather Station: Plugin saved to: " << localPath 
                              << " (" << pluginSize << " bytes)" << std::endl;
                    
                    // 加载新接收到的插件
                    updatePlugin(localPath);
                    
                    // 重新扫描插件目录
                    pluginManager.loadAllPluginsFromDirectory(pluginDir);
                } else {
                    std::cerr << "Weather Station: Failed to save plugin to " << localPath << std::endl;
                }
                
                // 重置插件接收状态
                receivingPlugin = false;
                pluginData.clear();
                bytesReceived = 0;
                
                // 如果接收的数据超过了pluginSize，剩余的数据需要作为新消息处理
                if (bytesReceived > pluginSize) {
                    // 处理剩余的数据
                    size_t remainingBytes = bytesReceived - pluginSize;
                    std::string remainingData(pluginData.data() + pluginSize, remainingBytes);
                    
                    // 创建一个新的消息处理循环
                    char remainingBuffer[1024] = {0};
                    memcpy(remainingBuffer, remainingData.c_str(), std::min(remainingData.length(), (size_t)1024));
                    int remainingLength = std::min(remainingData.length(), (size_t)1024);
                    
                    // 处理剩余数据
                    std::string remainingMessage(remainingBuffer, remainingLength);
                    processMessageAfterPlugin(remainingMessage);
                }
            }
            
            // 继续下一次循环
            continue;
        }
        
        // 如果不是在接收插件数据，则解析消息
        // 检查是否是插件开始消息
        if (message.find("PLUGIN_INFO:") == 0) {
            // 解析插件信息 "PLUGIN_INFO:size:filename\n"
            size_t colon1 = message.find(':');
            size_t colon2 = message.find(':', colon1 + 1);
            if (colon1 != std::string::npos && colon2 != std::string::npos) {
                // 查找换行符作为消息结束
                size_t newlinePos = message.find('\n', colon2 + 1);
                if (newlinePos == std::string::npos) {
                    newlinePos = message.length();
                }
                
                std::string sizeStr = message.substr(colon1 + 1, colon2 - colon1 - 1);
                pluginFilename = message.substr(colon2 + 1, newlinePos - (colon2 + 1));
                
                // 清理文件名
                pluginFilename.erase(std::remove(pluginFilename.begin(), pluginFilename.end(), '\n'), pluginFilename.end());
                pluginFilename.erase(std::remove(pluginFilename.begin(), pluginFilename.end(), '\r'), pluginFilename.end());
                
                try {
                    pluginSize = std::stoul(sizeStr);
                    pluginData.clear();
                    pluginData.reserve(pluginSize);
                    bytesReceived = 0;
                    receivingPlugin = true;
                    
                    std::cout << "Weather Station: Starting to receive plugin: " << pluginFilename 
                            << " (" << pluginSize << " bytes)" << std::endl;
                    
                    // 检查消息中是否包含了部分插件数据（在换行符之后）
                    if (newlinePos + 1 < message.length()) {
                        size_t dataStart = newlinePos + 1;
                        size_t dataLen = message.length() - dataStart;
                        
                        // 将这部分数据添加到插件缓冲区
                        pluginData.insert(pluginData.end(), 
                                        message.begin() + dataStart, 
                                        message.begin() + dataStart + dataLen);
                        bytesReceived = dataLen;
                        
                        std::cout << "Weather Station: Initial plugin data in message: " 
                                << dataLen << " bytes" << std::endl;
                    }
                } catch (const std::exception& e) {
                    std::cerr << "Error parsing plugin size: " << e.what() << std::endl;
                    receivingPlugin = false;
                }
            }
        }
        // 处理心跳确认消息
        else if (message.find("HEARTBEAT_ACK:") == 0) {
            heartbeatCount++;
            if (heartbeatCount % 10 == 0) {
                std::cout << "Weather Station: Received " << heartbeatCount 
                          << " heartbeat acknowledgments" << std::endl;
            }
        } 
        // 处理其他消息
        else if(message.find("TASK:") == 0) {
            std::string taskData = message.substr(5);
            std::cout << "Weather Station: Received task" << std::endl;
            receiveTask(taskData);
        } else if(message.find("TASK_MIGRATION:") == 0) {
            std::string taskData = message.substr(15);
            SensorTask task;
            TaskMigrator migrator;
            if(migrator.deserializeTask(taskData, task)) {
                std::cout << "Weather Station: Received migrated task " << task.getTaskID() << std::endl;
                taskQueue.push(task);
                executeTask();
            } else {
                std::cerr << "Weather Station: Failed to deserialize migrated task" << std::endl;
            }
        } else if(message.find("STATUS_REQUEST") == 0) {
            std::string statusReport = "STATUS:OK:Tasks=" + std::to_string(taskQueue.size()) + 
                                      ":Devices=" + std::to_string(devicePool.size()) +
                                      ":Plugins=" + std::to_string(pluginManager.getPluginCount());
            send(centralServerSocket, statusReport.c_str(), statusReport.length(), 0);
        } 
        else if(message.find("REGISTER_ACK:") == 0) {
            std::cout << "Weather Station: Registration acknowledged by central server" << std::endl;
        }
        // 其他消息正常打印（但限制长度）
        else if (!message.empty()) {
            // 只显示前100个字符，避免显示大量二进制数据
            std::string displayMsg = message.substr(0, std::min((size_t)100, message.length()));
            if (message.length() > 100) {
                displayMsg += "... [" + std::to_string(message.length() - 100) + " more bytes]";
            }
            std::cout << "Weather Station: Received message: " << displayMsg << std::endl;
        }
    }
}

// 新增函数：处理插件接收完成后剩余的消息
void WeatherStation::processMessageAfterPlugin(const std::string& message) {
    // 处理剩余的消息
    if (message.find("HEARTBEAT_ACK:") == 0) {
        // 处理心跳确认
    } else if(message.find("TASK:") == 0) {
        std::string taskData = message.substr(5);
        std::cout << "Weather Station: Received task" << std::endl;
        receiveTask(taskData);
    } else if(message.find("TASK_MIGRATION:") == 0) {
        std::string taskData = message.substr(15);
        SensorTask task;
        TaskMigrator migrator;
        if(migrator.deserializeTask(taskData, task)) {
            std::cout << "Weather Station: Received migrated task " << task.getTaskID() << std::endl;
            taskQueue.push(task);
            executeTask();
        } else {
            std::cerr << "Weather Station: Failed to deserialize migrated task" << std::endl;
        }
    } else if(message.find("STATUS_REQUEST") == 0) {
        std::string statusReport = "STATUS:OK:Tasks=" + std::to_string(taskQueue.size()) + 
                                  ":Devices=" + std::to_string(devicePool.size()) +
                                  ":Plugins=" + std::to_string(pluginManager.getPluginCount());
        send(centralServerSocket, statusReport.c_str(), statusReport.length(), 0);
    } 
    else if(message.find("REGISTER_ACK:") == 0) {
        std::cout << "Weather Station: Registration acknowledged by central server" << std::endl;
    }
    // 其他消息正常打印
    else if (!message.empty() && message.find("PLUGIN_END:") != 0) {
        // 不处理PLUGIN_END消息，因为它已经在接收数据时被处理了
        std::string displayMsg = message.substr(0, std::min((size_t)100, message.length()));
        if (message.length() > 100) {
            displayMsg += "... [" + std::to_string(message.length() - 100) + " more bytes]";
        }
        std::cout << "Weather Station: Received message after plugin: " << displayMsg << std::endl;
    }
}
void WeatherStation::receiveTask(string jsonData) {
    std::cout << "Weather Station: Received task - " << jsonData << std::endl;
    
    // 1. 接收任务对象（JSON格式）
    // 2. 反序列化为SensorTask
    SensorTask task;
    task.deserialize(jsonData);
    
    // 3. 将反序列化的任务加入任务队列
    taskQueue.push(task);
    
    // 4. 执行任务
    executeTask();
}

void WeatherStation::executeTask() {
    // 从任务队列中取出任务
    if(!taskQueue.empty()) {
        SensorTask currentTask = taskQueue.front();
        taskQueue.pop();
        
        std::cout << "Weather Station: Executing task " << currentTask.getTaskID() 
                  << " of type " << currentTask.getType() << std::endl;
        
        // 更新任务状态
        currentTask.setStatus("running");
        
        // 判断任务类型
        if(currentTask.getType() == "collect") {
            // 5. 分配采集设备执行任务
            collectSensorData();
            
            // 6. 上传报告至总部
            uploadReport();
        } else if(currentTask.getType() == "analyze") {
            // 处理分析任务
            std::cout << "Weather Station: Handling analysis task" << std::endl;
            handleAnalysisTask();
        } else if(currentTask.getType() == "migrate") {
            // 处理迁移任务
            std::cout << "Weather Station: Handling migrated task" << std::endl;
            handleMigrationTask();
        }
        
        // 通知中央服务器任务完成
        std::string completionMsg = "TASK_COMPLETE:" + currentTask.getTaskID();
        send(centralServerSocket, completionMsg.c_str(), completionMsg.length(), 0);
    }
}

void WeatherStation::collectSensorData() {
    std::cout << "Weather Station: Collecting sensor data..." << std::endl;
    
    // 实现传感器数据采集逻辑
    std::vector<Device*> devicesPtrs;
    for(auto& device : devicePool) {
        devicesPtrs.push_back(device);
        
        // 读取设备数据
        double value = device->readValue();
        printf("  Device %s (%s) reading: %f\n", device->getDeviceID().c_str(), 
               device->getType().c_str(), value);
    }
    
    // 模拟数据采集时间
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    
    std::cout << "Weather Station: Sensor data collection completed" << std::endl;
}

void WeatherStation::handleMigrationTask() {
    std::cout << "Weather Station: Handling migration task..." << std::endl;
    // 处理迁移任务的逻辑
    // 在实际应用中，这里会处理从其他站点迁移过来的任务
    
    // 模拟处理迁移任务
    std::this_thread::sleep_for(std::chrono::milliseconds(300));
    std::cout << "Weather Station: Migration task completed" << std::endl;
}

void WeatherStation::handleAnalysisTask() {
    std::cout << "Weather Station: Handling analysis task..." << std::endl;
    
    // 获取所有设备指针
    std::vector<Device*> devicesPtrs;
    for(auto* device : devicePool) {
        devicesPtrs.push_back(device);
    }
    
    // 获取插件数量以确认插件已加载
    int pluginCount = pluginManager.getPluginCount();
    std::cout << "Weather Station: Found " << pluginCount << " plugins loaded" << std::endl;
    
    if(pluginCount > 0) {
        // 创建字符串流来捕获插件输出
        std::ostringstream pluginOutput;
        
        // 重定向标准输出到字符串流
        std::streambuf* originalCout = std::cout.rdbuf();
        std::cout.rdbuf(pluginOutput.rdbuf());
        
        // 执行所有已加载的分析插件
        std::cout << "Weather Station: Running all analysis plugins..." << std::endl;
        pluginManager.executeAllPluginsWithData(devicesPtrs);
        
        // 恢复标准输出
        std::cout.rdbuf(originalCout);
        
        // 获取插件输出
        std::string capturedOutput = pluginOutput.str();
        
        // 在控制台显示插件输出
        std::cout << capturedOutput;
        
        // 生成分析报告并发送给服务器，包含插件输出
        std::cout << "Weather Station: Generating analysis report..." << std::endl;
        
        // 创建分析报告
        StationReport report;
        report.setReportID("analysis_report_" + std::to_string(time(nullptr)));
        report.setStationID("station_local_" + std::to_string(centralServerSocket));
        report.setReportType("analysis");
        
        // 设置报告数据为插件的分析结果
        report.setReportData("Plugin Analysis Results:\n" + capturedOutput);
        
        // 序列化报告并发送
        std::string reportJson = report.serialize();
        
        // 发送报告到中央服务器
        std::string reportMessage = "REPORT:" + reportJson;
        send(centralServerSocket, reportMessage.c_str(), reportMessage.length(), 0);
        
        std::cout << "Weather Station: Analysis report sent" << std::endl;
    } else {
        std::cout << "Weather Station: No plugins loaded for analysis task" << std::endl;
        
        // 即使没有插件，也生成一个报告
        StationReport report;
        report.setReportID("analysis_report_" + std::to_string(time(nullptr)));
        report.setStationID("station_local_" + std::to_string(centralServerSocket));
        report.setReportType("analysis");
        report.setReportData("No plugins available for analysis.");
        
        // 序列化报告并发送
        std::string reportJson = report.serialize();
        
        // 发送报告到中央服务器
        std::string reportMessage = "REPORT:" + reportJson;
        send(centralServerSocket, reportMessage.c_str(), reportMessage.length(), 0);
        
        std::cout << "Weather Station: Analysis report sent" << std::endl;
    }
    
    std::cout << "Weather Station: Analysis task completed" << std::endl;
}

void WeatherStation::uploadReport() {
    std::cout << "Weather Station: Uploading report to central server..." << std::endl;
    
    // 创建并上传报告
    StationReport report;
    report.setReportID("report_" + std::to_string(taskQueue.size() + 1));
    report.setStationID("station_local_" + std::to_string(centralServerSocket));
    report.setReportData("Temperature: 25.5, Humidity: 60%, Pressure: 1013.25");
    report.setReportType("collection");
    
    // 添加从设备收集的实际数据
    std::string sensorData = "";
    for(size_t i = 0; i < devicePool.size(); i++) {
        if(i > 0) sensorData += "; ";
        sensorData += devicePool[i]->getType() + ": " + std::to_string(devicePool[i]->readValue());
    }
    report.setReportData(sensorData);
    
    // 序列化报告并发送
    std::string reportJson = report.serialize();
    
    // 发送报告到中央服务器
    std::string reportMessage = "REPORT:" + reportJson;
    send(centralServerSocket, reportMessage.c_str(), reportMessage.length(), 0);
    
    std::cout << "Weather Station: Report sent - " << reportJson << std::endl;
}

void WeatherStation::updatePlugin(string path) {
    std::cout << "Weather Station: Updating plugin from path: " << path << std::endl;
    
    // 保存当前已加载的插件列表
    std::vector<std::string> beforePlugins = pluginManager.listPlugins();
    std::cout << "Before loading: " << beforePlugins.size() << " plugins loaded" << std::endl;
    for (const auto& pluginId : beforePlugins) {
        std::cout << "  - " << pluginId << std::endl;
    }
    
    // 接收插件更新并动态加载
    bool success = pluginManager.loadPlugin(path);
    
    if (success) {
        // 获取加载后的插件列表
        std::vector<std::string> afterPlugins = pluginManager.listPlugins();
        std::cout << "After loading: " << afterPlugins.size() << " plugins loaded" << std::endl;
        
        // 找出新加载的插件
        std::vector<std::string> newPlugins;
        std::set_difference(afterPlugins.begin(), afterPlugins.end(),
                          beforePlugins.begin(), beforePlugins.end(),
                          std::inserter(newPlugins, newPlugins.begin()));
        
        if (!newPlugins.empty()) {
            std::cout << "Successfully loaded new plugins:" << std::endl;
            for (const auto& pluginId : newPlugins) {
                std::cout << "  - Plugin ID: " << pluginId << std::endl;
            }
        } else {
            std::cout << "No new plugins loaded. Plugin may have been already loaded." << std::endl;
        }
    } else {
        std::cout << "Weather Station: Failed to load plugin from: " << path << std::endl;
    }
}


void WeatherStation::showPluginInfo() {
    std::vector<std::string> plugins = pluginManager.listPlugins();
    std::cout << "\n=== Weather Station Plugin Information ===" << std::endl;
    std::cout << "Total loaded plugins: " << plugins.size() << std::endl;
    
    if (!plugins.empty()) {
        std::cout << "\nLoaded plugins:" << std::endl;
        for (size_t i = 0; i < plugins.size(); i++) {
            std::cout << "  [" << i + 1 << "] Plugin ID: " << plugins[i] << std::endl;
        }
    } else {
        std::cout << "No plugins currently loaded." << std::endl;
    }
}
int WeatherStation::getTaskQueueSize() {
    return taskQueue.size();
}

int WeatherStation::getDevicePoolSize() {
    return devicePool.size();
}

void WeatherStation::manualExecuteTask() {
    executeTask();
}

vector<string> WeatherStation::getLoadedPlugins() {
    return pluginManager.listPlugins();
}