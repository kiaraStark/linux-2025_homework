#include "../../include/plugin/PluginManager.h"
#include <dlfcn.h>
#include <iostream>
#include <functional>
#include <vector>
#include <dirent.h>
#include <string.h>
#include <fstream>
#include <sys/stat.h>
#include "../../include/device/Device.h"
using namespace std;

PluginManager::PluginManager(){
    isLoaded = false;
    // 自动加载默认插件目录下的插件
    loadAllPluginsFromDirectory("../plugins");
}

PluginManager::~PluginManager(){
    for(auto& handlePair : handleMap) {
        if(handlePair.second) {
            dlclose(handlePair.second);
        }
    }
    handleMap.clear();
    pathMap.clear();
    versionMap.clear();
    pluginInfoMap.clear();
}

void PluginManager::loadAllPluginsFromDirectory(const string& directoryPath) {
    DIR *dir = opendir(directoryPath.c_str());
    if (dir == nullptr) {
        cout << "Failed to open plugin directory: " << directoryPath << endl;
        return;
    }

    struct dirent *entry;
    while ((entry = readdir(dir)) != nullptr) {
        // 跳过当前目录和上级目录
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            continue;

        // 检查是否为 .so 文件
        const char *dot = strrchr(entry->d_name, '.');
        if (!dot || strcmp(dot, ".so") != 0)
            continue;

        // 构建完整路径
        string fullPath = directoryPath;
        if (fullPath.back() != '/') {
            fullPath += "/";
        }
        fullPath += entry->d_name;

        // 加载插件
        loadPlugin(fullPath);
    }
    
    closedir(dir);
}

bool PluginManager::loadPlugin(string pluginPath) {
    std::cout << "Loading plugin from: " << pluginPath << std::endl;
    
    // 检查文件是否存在
    struct stat buffer;
    if (stat(pluginPath.c_str(), &buffer) != 0) {
        std::cout << "Plugin file does not exist: " << pluginPath << std::endl;
        return false;
    }
    
    // 检查文件大小
    std::ifstream file(pluginPath, std::ios::binary | std::ios::ate);
    std::streamsize size = file.tellg();
    file.close();
    
    std::cout << "Plugin file size: " << size << " bytes" << std::endl;
    
    if (size == 0) {
        std::cout << "Plugin file is empty: " << pluginPath << std::endl;
        return false;
    }
    
    // 通过动态加载获取插件实例以获取插件信息
    void* handle = dlopen(pluginPath.c_str(), RTLD_LAZY | RTLD_GLOBAL);
    if (!handle) {
        std::cout << "Cannot load library " << pluginPath << ": " << dlerror() << std::endl;
        return false;
    }
    
    // 获取插件的CreatePlugin函数
    typedef Plugin* (*CreatePluginFunc)();
    CreatePluginFunc createFunc = (CreatePluginFunc)dlsym(handle, "CreatePlugin");
    
    if(!createFunc) {
        std::cout << "Could not find CreatePlugin function in plugin " << pluginPath << ": " << dlerror() << std::endl;
        dlclose(handle);
        return false;
    }
    
    // 创建插件实例以获取插件信息
    Plugin* plugin = createFunc();
    if(!plugin) {
        std::cout << "Failed to create plugin instance from: " << pluginPath << std::endl;
        dlclose(handle);
        return false;
    }
    
    string pluginID = to_string(plugin->GetID());
    
    // 检查插件是否已加载
    if(handleMap.find(pluginID) != handleMap.end()) {
        std::cout << "Plugin " << plugin->GetName() << " (ID: " << pluginID << ") is already loaded." << std::endl;
        delete plugin;
        dlclose(handle);
        return false;
    }
    
    // 保存插件信息
    PluginInfo info;
    info.name = plugin->GetName();
    info.path = pluginPath;
    info.id = plugin->GetID();
    info.lastModified = 0;
    
    pluginInfoMap[pluginID] = info;
    handleMap[pluginID] = handle;
    pathMap[pluginID] = pluginPath;
    
    // 删除临时实例
    delete plugin;
    
    isLoaded = true;
    
    std::cout << "Successfully loaded plugin: " << info.name 
              << " (ID: " << pluginID << ") from " << pluginPath << std::endl;
    
    return true;
}

void PluginManager::unloadPlugin(string pluginID){
    auto it = handleMap.find(pluginID);
    if(it != handleMap.end()) {
        dlclose(it->second);
        handleMap.erase(it);
        
        pluginInfoMap.erase(pluginID);
        pathMap.erase(pluginID);
        
        cout << "Successfully unloaded plugin ID: " << pluginID << endl;
    } else {
        cout << "Plugin ID " << pluginID << " not found." << endl;
    }
}

void PluginManager::executePluginFunction(string pluginID, string payload) {
    executePluginWithData(pluginID, vector<Device*>()); // 默认执行不带数据的版本
}

// 执行插件并传入设备数据
void PluginManager::executePluginWithData(string pluginID, vector<Device*> devices) {
    auto it = handleMap.find(pluginID);
    if(it != handleMap.end()) {
        // 获取插件的CreatePlugin函数
        typedef Plugin* (*CreatePluginFunc)();
        CreatePluginFunc createFunc = (CreatePluginFunc)dlsym(it->second, "CreatePlugin");
        
        if(createFunc) {
            Plugin* plugin = createFunc();
            if(plugin) {
                cout << "Executing plugin: " << plugin->GetName() << " (ID: " << pluginID << ")" << endl;
                
                if(!devices.empty()) {
                    plugin->ExecuteWithData(devices);
                } else {
                    plugin->Execute();
                }
                
                delete plugin;      // 释放插件实例
            } else {
                cout << "Failed to create plugin instance for ID: " << pluginID << endl;
            }
        } else {
            cout << "Could not find CreatePlugin function in plugin: " << dlerror() << endl;
        }
    } else {
        cout << "Plugin ID " << pluginID << " not found." << endl;
    }
}

vector<string> PluginManager::listPlugins() {
    vector<string> result;
    for(const auto& pluginInfo : pluginInfoMap) {
        // 返回插件ID，这样可以正确调用executePluginWithData
        result.push_back(pluginInfo.first);
    }
    return result;
}

void PluginManager::updatePlugin(string pluginID) {
    // 卸载旧插件
    unloadPlugin(pluginID);
    
    // 重新加载插件（这里需要从原始路径重新加载）
    auto pathIt = pathMap.find(pluginID);
    if(pathIt != pathMap.end()) {
        loadPlugin(pathIt->second);
    }
    
    cout << "Plugin " << pluginID << " updated." << endl;
}

// 新增方法：执行所有插件
void PluginManager::executeAllPluginsWithData(vector<Device*> devices) {
    cout << "Executing all loaded plugins with device data..." << endl;
    
    for(const auto& pluginInfo : pluginInfoMap) {
        string pluginID = pluginInfo.first;
        executePluginWithData(pluginID, devices);
    }
}

// 新增方法：获取插件数量
int PluginManager::getPluginCount() const {
    return pluginInfoMap.size();
}

// 在 PluginManager 类中添加
void PluginManager::showLoadedPlugins() {
    std::cout << "\n=== Currently Loaded Plugins ===" << std::endl;
    std::cout << "Total plugins: " << pluginInfoMap.size() << std::endl;
    std::cout << "--------------------------------" << std::endl;
    
    for (const auto& pair : pluginInfoMap) {
        const PluginInfo& info = pair.second;
        std::cout << "Plugin ID: " << pair.first << std::endl;
        std::cout << "  Name: " << info.name << std::endl;
        std::cout << "  Path: " << info.path << std::endl;
        std::cout << "--------------------------------" << std::endl;
    }
}