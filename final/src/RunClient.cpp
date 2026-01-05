#include "../include/WeatherStation.h"
#include "../include/task/SensorTask.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <string>
#include <sstream>

int main() {
    std::cout << "=== Distributed Weather Monitoring System - Weather Station ===" << std::endl;
    std::cout << "Commands:" << std::endl;
    std::cout << "  connect <station_id> - Connect to central server with station ID" << std::endl;
    std::cout << "  status - Show current status" << std::endl;
    std::cout << "  list - List pending tasks" << std::endl;
    std::cout << "  execute - Execute next task in queue" << std::endl;
    std::cout << "  plugininfo- Check plugin" << std::endl;
    std::cout << "  help - Show this help" << std::endl;
    std::cout << "  quit - Exit the program" << std::endl;
    std::cout << std::endl;
    
    WeatherStation* weatherStation = nullptr;
    bool connected = false;
    std::string stationId = "";
    
    std::string input;
    while (true) {
        std::cout << "\n> ";
        std::getline(std::cin, input);
        
        std::istringstream iss(input);
        std::string command;
        iss >> command;
        
        if (command == "quit" || command == "exit") {
            std::cout << "Shutting down weather station..." << std::endl;
            if (weatherStation) {
                delete weatherStation;
            }
            break;
        } else if (command == "help") {
            std::cout << "Commands:" << std::endl;
            std::cout << "  connect <station_id> - Connect to central server with station ID" << std::endl;
            std::cout << "  status - Show current status" << std::endl;
            std::cout << "  list - List pending tasks" << std::endl;
            std::cout << "  execute - Execute next task in queue" << std::endl;
            std::cout << "  plugininfo- Check plugin" << std::endl;
            std::cout << "  help - Show this help" << std::endl;
            std::cout << "  quit - Exit the program" << std::endl;
        } else if (command == "connect") {
            if (!connected) {
                std::string id;
                iss >> id;
                if (id.empty()) {
                    std::cout << "Usage: connect <station_id>" << std::endl;
                    std::cout << "Example: connect station_1" << std::endl;
                } else {
                    stationId = id;
                    std::cout << "Connecting to central server as station: " << stationId << "..." << std::endl;
                    weatherStation = new WeatherStation(stationId);
                    connected = true;
                    std::cout << "Connected to central server as " << stationId << std::endl;
                }
            } else {
                std::cout << "Already connected to server as " << stationId << std::endl;
            }
        } else if (command == "status") {
            if (connected && weatherStation) {
                std::cout << "Weather Station Status:" << std::endl;
                std::cout << "  Station ID: " << stationId << std::endl;
                std::cout << "  Connected: Yes" << std::endl;
                std::cout << "  Pending tasks: " << weatherStation->getTaskQueueSize() << std::endl;
                std::cout << "  Devices: " << weatherStation->getDevicePoolSize() << std::endl;
            } else {
                std::cout << "Not connected to server." << std::endl;
            }
        } else if (command == "list") {
            if (connected && weatherStation) {
                std::cout << "Pending tasks: " << weatherStation->getTaskQueueSize() << std::endl;
            } else {
                std::cout << "Not connected to server." << std::endl;
            }
        } else if (command == "execute") {
            if (connected && weatherStation) {
                std::cout << "Executing next task in queue..." << std::endl;
                weatherStation->manualExecuteTask();
            } else {
                std::cout << "Not connected to server." << std::endl;
            }
        } else if (command == "plugin") {
            std::string path;
            iss >> path;
            
            if (path.empty()) {
                std::cout << "Usage: plugin <path>" << std::endl;
            } else {
                if (connected && weatherStation) {
                    weatherStation->updatePlugin(path);
                    std::cout << "Plugin loaded: " << path << std::endl;
                } else {
                    std::cout << "Not connected to server." << std::endl;
                }
            }
        } else if (command == "plugininfo") {
            if (connected && weatherStation) {
                weatherStation->showPluginInfo();
            } else {
                std::cout << "Not connected to server." << std::endl;
            }
        } else if (command == "collect") {
            if (connected && weatherStation) {
                std::cout << "Manually triggering data collection..." << std::endl;
                weatherStation->collectSensorData();
                weatherStation->uploadReport();
            } else {
                std::cout << "Not connected to server." << std::endl;
            }
        } else if (command.empty()) {
            // 忽略空行
            continue;
        } else {
            std::cout << "Unknown command: " << command << std::endl;
            std::cout << "Type 'help' for available commands." << std::endl;
        }
    }
    
    std::cout << "Weather station shutdown completed." << std::endl;
    return 0;
}