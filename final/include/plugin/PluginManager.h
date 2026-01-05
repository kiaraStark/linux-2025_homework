#ifndef PLUGIN_MANAGER_H
#define PLUGIN_MANAGER_H
#include <string>
#include <vector>
#include <map>
#include "Plugin.h"
using namespace std;

struct PluginInfo {
    string name;
    string path;
    int id;
    time_t lastModified;
};

class PluginManager{
public:
    PluginManager(/* args */);
    ~PluginManager();
    bool loadPlugin(string pluginPath);            // 加载新插件，通过路径加载
    void updatePlugin(string pluginID);        // 更新指定插件
    void unloadPlugin(string pluginID);        // 卸载插件
    void executePluginFunction(string pluginID, string payload); // 执行插件功能
    void executePluginWithData(string pluginID, vector<Device*> devices); // 执行插件并传入设备数据
    vector<string> listPlugins();              // 返回当前插件列表
    
    void loadAllPluginsFromDirectory(const string& directoryPath); // 从目录加载所有插件
    void executeAllPluginsWithData(vector<Device*> devices); // 执行所有插件并传入设备数据
    int getPluginCount() const;                // 获取插件数量
    void showLoadedPlugins();

private:
    map<string, PluginInfo> pluginInfoMap;     // 插件ID -> 插件信息
    map<string, void*> handleMap;      // 插件ID → 动态库句柄
    map<string, string> pathMap;       // 插件ID → 插件路径
    map<string, time_t> versionMap;    // 插件版本号或更新时间
    bool isLoaded;                     // 是否存在已加载插件
};
#endif