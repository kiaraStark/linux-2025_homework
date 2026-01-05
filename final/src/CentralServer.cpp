#include "CentralServer.h"
#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include <algorithm>
#include <random>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>
#include <sstream>
#include <fstream>
#include <vector>
#include <algorithm>

CentralServer::CentralServer() {
    // 初始化中央服务器
    csServerPort = 8080;
    csLengthofListen = 5;
    csServerBoundIP = "127.0.0.1";
}

CentralServer::~CentralServer() {
    // 析构函数实现
    // 关闭所有连接等清理工作
    for(auto& clientSocket : clientSockets) {
        close(clientSocket);
    }
}

int CentralServer::RunServer() {
    std::cout << "Central Server starting on " << csServerBoundIP << ":" << csServerPort << std::endl;
    
    // 创建服务器套接字
    int server_fd;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }
    
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }
    
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = inet_addr(csServerBoundIP);
    address.sin_port = htons(csServerPort);
    
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }
    
    if (listen(server_fd, csLengthofListen) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }
    
    std::cout << "Central Server listening on port " << csServerPort << std::endl;
    
    // 服务器主循环
    while(true) {
        int new_socket;
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }
        
        std::cout << "New weather station connected: " << inet_ntoa(address.sin_addr) << std::endl;
        clientSockets.push_back(new_socket);
        
        // 为新连接创建处理线程
        std::thread clientThread(&CentralServer::handleClient, this, new_socket);
        clientThread.detach(); // 分离线程，避免阻塞
    }
    
    close(server_fd);
    return 0;
}

void CentralServer::handleClient(int clientSocket) {
    char buffer[1024] = {0};
    int valread;
    
    while(true) {
        valread = read(clientSocket, buffer, 1024);
        if(valread <= 0) {
            std::cout << "Client disconnected: socket " << clientSocket << std::endl;
            break;
        }
        
        std::string message(buffer, valread);
        
        // 如果不是心跳消息，才打印
        // if (message.find("HEARTBEAT:") != 0) {
        //     std::cout << "Received from client (socket " << clientSocket << "): " << message << std::endl;
        // }
        
        // 处理客户端消息
        processClientMessage(clientSocket, message);
        
        // 清空缓冲区
        memset(buffer, 0, sizeof(buffer));
    }
    
    // 从客户端列表中移除
    auto it = std::find(clientSockets.begin(), clientSockets.end(), clientSocket);
    if(it != clientSockets.end()) {
        clientSockets.erase(it);
    }
    
    // 从stationMap中移除（如果已注册）
    std::string stationIdToRemove = "";
    for (auto& pair : stationMap) {
        if (pair.second.socket == clientSocket) {
            pair.second.connected = false;
            stationIdToRemove = pair.first;
            std::cout << "Marking station " << stationIdToRemove << " as disconnected" << std::endl;
            break;
        }
    }
    
    close(clientSocket);
}

void CentralServer::processClientMessage(int clientSocket, const std::string& message) {
    // 处理注册消息
    if(message.find("REGISTER:") == 0) {
        // 格式: REGISTER:<station_id>
        std::string stationId = message.substr(9); // 跳过"REGISTER:"
        
        // 清理可能的换行符
        stationId.erase(std::remove(stationId.begin(), stationId.end(), '\n'), stationId.end());
        stationId.erase(std::remove(stationId.begin(), stationId.end(), '\r'), stationId.end());
        
        StationInfo info;
        info.socket = clientSocket;
        info.stationId = stationId;
        info.connected = true;
        info.lastHeartbeat = time(nullptr);
        
        stationMap[stationId] = info;
        
        std::cout << "Station registered: ID='" << stationId 
                  << "', Socket=" << clientSocket << std::endl;
        
        // 发送确认消息
        std::string response = "REGISTER_ACK:" + stationId;
        send(clientSocket, response.c_str(), response.length(), 0);
    } 
    // 处理心跳消息 - 静默处理，不打印
    else if(message.find("HEARTBEAT:") == 0) {
        // 格式: HEARTBEAT:<station_id>
        std::string stationId = message.substr(10);
        
        // 清理可能的换行符
        stationId.erase(std::remove(stationId.begin(), stationId.end(), '\n'), stationId.end());
        stationId.erase(std::remove(stationId.begin(), stationId.end(), '\r'), stationId.end());
        
        auto it = stationMap.find(stationId);
        if (it != stationMap.end()) {
            it->second.lastHeartbeat = time(nullptr);
            it->second.connected = true;
            
            std::string response = "HEARTBEAT_ACK:" + stationId;
            send(clientSocket, response.c_str(), response.length(), 0);
        }
    }
    // 处理来自分站的报告
    else if(message.find("REPORT:") == 0) {
        std::string stationId = "Unknown";
        // 查找socket对应的stationId
        for (const auto& pair : stationMap) {
            if (pair.second.socket == clientSocket) {
                stationId = pair.first;
                break;
            }
        }
        std::cout << "Processing report from station " << stationId << ": " << message << std::endl;
    } 
    // 处理分站状态更新
    else if(message.find("STATUS:") == 0) {
        std::string stationId = "Unknown";
        for (const auto& pair : stationMap) {
            if (pair.second.socket == clientSocket) {
                stationId = pair.first;
                break;
            }
        }
        std::cout << "Processing status update from station " << stationId << ": " << message << std::endl;
    } 
    // 处理任务完成通知
    else if(message.find("TASK_COMPLETE:") == 0) {
        std::string stationId = "Unknown";
        for (const auto& pair : stationMap) {
            if (pair.second.socket == clientSocket) {
                stationId = pair.first;
                break;
            }
        }
        
        // 提取任务ID
        std::string taskId = message.substr(14); // 移除"TASK_COMPLETE:"前缀
        std::cout << "Task completed notification from station " << stationId << ": Task ID = " << taskId << std::endl;
        
        // 更新任务列表中的任务状态
        bool taskFound = false;
        for (auto& task : taskList) {
            if (task.getTaskID() == taskId) {
                task.setStatus("completed");
                std::cout << "Task " << taskId << " status updated to: completed" << std::endl;
                taskFound = true;
                break;
            }
        }
        
        if (!taskFound) {
            std::cout << "Warning: Task " << taskId << " not found in task list" << std::endl;
        }
    }
    // 处理状态请求响应
    else if(message.find("STATUS_RESPONSE:") == 0) {
        std::string stationId = "Unknown";
        for (const auto& pair : stationMap) {
            if (pair.second.socket == clientSocket) {
                stationId = pair.first;
                break;
            }
        }
        std::cout << "Status response from station " << stationId << ": " << message << std::endl;
    }
    // 静默处理状态请求（从中央服务器发送出去的）
    else if(message.find("STATUS_REQUEST") == 0) {
        // 不做任何处理
    }
}

void CentralServer::assignTask(SensorTask task, std::string stationId) {
    std::cout << "Central Server: Assigning task " << task.getTaskID() 
              << " of type " << task.getType();
    
    if (stationId.empty()) {
        // 如果stationId为空，发送给所有站点
        std::cout << " to all stations" << std::endl;
        
        string jsonData = task.serialize();
        
        for(int clientSocket : clientSockets) {
            std::string message = "TASK:" + jsonData;
            send(clientSocket, message.c_str(), message.length(), 0);
            std::cout << "Task sent to client socket " << clientSocket << std::endl;
        }
    } else {
        // 发送给指定站点
        std::cout << " to station " << stationId << std::endl;
        
        // 查找指定站点的socket
        int targetSocket = -1;
        for (const auto& pair : stationMap) {
            if (pair.first == stationId) {  // 匹配站点ID
                targetSocket = pair.second.socket;
                break;
            }
        }
        
        if (targetSocket != -1) {
            string jsonData = task.serialize();
            std::string message = "TASK:" + jsonData;
            send(targetSocket, message.c_str(), message.length(), 0);
            std::cout << "Task sent to station " << stationId 
                      << " (socket " << targetSocket << ")" << std::endl;
        } else {
            std::cout << "Error: Station " << stationId << " not found or not connected." << std::endl;
        }
    }
}

void CentralServer::monitorStations() {
    // 实时监控分站状态
    std::cout << "\n=== Central Server: Monitoring Weather Stations ===" << std::endl;
    
    if (stationMap.empty()) {
        std::cout << "No weather stations currently registered." << std::endl;
    } else {
        // 显示所有已注册的气象站
        std::cout << "Registered Stations (" << stationMap.size() << "):" << std::endl;
        std::cout << "---------------------------------------------" << std::endl;
        
        int index = 0;
        for (const auto& pair : stationMap) {
            const std::string& stationId = pair.first;
            const StationInfo& info = pair.second;
            
            std::cout << "[" << index++ << "] Station ID: " << stationId << std::endl;
            std::cout << "    Socket: " << info.socket << std::endl;
            std::cout << "    Status: " << (info.connected ? "Connected" : "Disconnected") << std::endl;
            
            // 计算连接时长（如果有lastHeartbeat）
            if (info.lastHeartbeat > 0) {
                time_t now = time(nullptr);
                double duration = difftime(now, info.lastHeartbeat);
                std::cout << "    Uptime: " << static_cast<int>(duration) << " seconds" << std::endl;
            }
            
            // 检查这个站点的socket是否在clientSockets中
            auto it = std::find(clientSockets.begin(), clientSockets.end(), info.socket);
            if (it != clientSockets.end()) {
                std::string message = "STATUS_REQUEST";
                int result = send(info.socket, message.c_str(), message.length(), 0);
                if (result < 0) {
                    std::cout << "    Status: OFFLINE (send failed)" << std::endl;
                } else {
                    std::cout << "    Status: ONLINE (status request sent)" << std::endl;
                }
            } else {
                std::cout << "    Status: OFFLINE (socket not in active connections)" << std::endl;
            }
            
            std::cout << "---------------------------------------------" << std::endl;
        }
    }
    
    // 同时显示当前活动的socket连接
    if (!clientSockets.empty()) {
        std::cout << "\nActive Socket Connections (" << clientSockets.size() << "):" << std::endl;
        for (size_t i = 0; i < clientSockets.size(); i++) {
            // 查找socket对应的stationId
            std::string stationId = "Unknown";
            for (const auto& pair : stationMap) {
                if (pair.second.socket == clientSockets[i]) {
                    stationId = pair.first;
                    break;
                }
            }
            
            std::cout << "Socket[" << i << "]: fd=" << clientSockets[i] 
                      << " -> Station: " << stationId << std::endl;
        }
    }
    
    std::cout << std::endl;
    
    // 检查是否有过载的站点并执行任务迁移
    for(auto& task : taskList) {
        if(task.getStatus() == "migrating") {
            std::cout << "Central Server: Migrating task " << task.getTaskID() << std::endl;
            migrateTask(task);
        }
    }
}

void CentralServer::collectReports() {
    // 汇总数据报告 - 这是被动接收的过程，实际报告由站点主动发送
    std::cout << "Central Server: Ready to collect reports from stations..." << std::endl;
    // 实际的报告收集在handleClient中完成
}

void CentralServer::distributePlugin(std::string path) {
    std::cout << "Central Server: Distributing plugin: " << path << " to all stations" << std::endl;
    
    // 读取插件文件内容
    std::ifstream pluginFile(path, std::ios::binary);
    if (!pluginFile) {
        std::cerr << "Error: Could not open plugin file: " << path << std::endl;
        return;
    }
    
    // 获取文件大小
    pluginFile.seekg(0, std::ios::end);
    size_t fileSize = pluginFile.tellg();
    pluginFile.seekg(0, std::ios::beg);
    
    // 读取文件内容
    std::vector<char> buffer(fileSize);
    pluginFile.read(buffer.data(), fileSize);
    pluginFile.close();
    
    // 提取文件名并进行清理
    std::string filename = path.substr(path.find_last_of("/\\") + 1); // 提取文件名
    
    // 清理文件名，确保只包含合法字符
    std::string cleanedFilename = "";
    for (char c : filename) {
        // 允许字母、数字、点、下划线、连字符
        if (std::isalnum(static_cast<unsigned char>(c)) || c == '.' || c == '_' || c == '-') {
            cleanedFilename += c;
        } else {
            // 替换非法字符为下划线
            cleanedFilename += '_';
        }
    }
    
    // 确保文件名不为空
    if (cleanedFilename.empty()) {
        cleanedFilename = "plugin.so";
    }
    
    std::cout << "Cleaned filename: '" << cleanedFilename << "' (original: '" << filename << "')" << std::endl;
    
    // 为每个连接的站点发送插件信息头
    for(const auto& pair : stationMap) {
        if(pair.second.connected) {
            // 发送插件信息：PLUGIN_INFO:size:filename\n
            // 注意：添加换行符作为消息结束标志
            std::string pluginInfo = "PLUGIN_INFO:" + std::to_string(fileSize) + ":" + cleanedFilename + "\n";
            
            // 发送插件信息头
            ssize_t infoResult = send(pair.second.socket, pluginInfo.c_str(), pluginInfo.length(), 0);
            if (infoResult < 0) {
                std::cerr << "Error sending plugin info to station " << pair.first << std::endl;
                continue; // 跳过这个站点
            }
            
            std::cout << "Sent plugin info to station " << pair.first << ": " << pluginInfo;
            
            // 发送插件数据
            size_t sent = 0;
            while(sent < fileSize) {
                size_t toSend = std::min((size_t)1024, fileSize - sent);
                ssize_t dataResult = send(pair.second.socket, buffer.data() + sent, toSend, 0);
                if(dataResult < 0) {
                    std::cerr << "Error sending plugin data to station " << pair.first << std::endl;
                    break;
                }
                sent += dataResult;
            }
            
            std::cout << "Plugin data (" << sent << "/" << fileSize << " bytes) sent to station " << pair.first << std::endl;
            
            std::string pluginEnd = "PLUGIN_END:" + cleanedFilename + "\n";
            ssize_t endResult = send(pair.second.socket, pluginEnd.c_str(), pluginEnd.length(), 0);
            if (endResult < 0) {
                std::cerr << "Error sending plugin end to station " << pair.first << std::endl;
            } else {
                std::cout << "Plugin end sent to station " << pair.first << std::endl;
            }
        } else {
            std::cout << "Skipping disconnected station: " << pair.first << std::endl;
        }
    }
    
    std::cout << "Plugin distribution completed." << std::endl;
}
void CentralServer::migrateTask(SensorTask task) {
    std::cout << "Central Server: Migrating task " << task.getTaskID() << " to available station" << std::endl;
    
    // 使用TaskMigrator序列化任务
    TaskMigrator migrator;
    string serializedTask = migrator.serializeTask(task);
    
    // 验证序列化数据
    if(!migrator.validate(serializedTask)) {
        std::cerr << "Error: Invalid task data for migration" << std::endl;
        return;
    }
    

    if(!clientSockets.empty()) {
        static size_t nextStationIndex = 0;
        size_t stationIndex = nextStationIndex % clientSockets.size();
        nextStationIndex++;
        
        std::string message = "TASK_MIGRATION:" + serializedTask;
        send(clientSockets[stationIndex], message.c_str(), message.length(), 0);
        std::cout << "Task " << task.getTaskID() << " migrated to station " << stationIndex << std::endl;
    }
}

std::vector<SensorTask>& CentralServer::getTaskList() {
    return taskList;
}