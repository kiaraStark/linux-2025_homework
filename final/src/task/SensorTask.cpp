#include "../../include/task/SensorTask.h"
#include <sstream>
#include <string>
#include <iostream>
#include <regex>

SensorTask::SensorTask(/* args */) {
    // 初始化默认值
    taskID = "";
    stationID = "";
    type = "collect";  // 默认为采集任务
    status = "pending"; // 默认为待处理状态
}

SensorTask::~SensorTask() {
    // 析构函数实现
}

string SensorTask::serialize() const{
    // 将任务对象序列化为JSON格式
    string json = "{";
    json += "\"taskID\":\"" + taskID + "\",";
    json += "\"stationID\":\"" + stationID + "\",";
    json += "\"type\":\"" + type + "\",";
    json += "\"status\":\"" + status + "\"";
    json += "}";
    return json;
}

void SensorTask::deserialize(string data) {
    // 从JSON格式反序列化任务对象
    // 简单解析JSON格式数据
    regex taskID_regex("\"taskID\":\"([^\"]+)\"");
    regex stationID_regex("\"stationID\":\"([^\"]+)\"");
    regex type_regex("\"type\":\"([^\"]+)\"");
    regex status_regex("\"status\":\"([^\"]+)\"");

    smatch match;
    
    if (regex_search(data, match, taskID_regex) && match.size() > 1) {
        taskID = match[1].str();
    }
    
    if (regex_search(data, match, stationID_regex) && match.size() > 1) {
        stationID = match[1].str();
    }
    
    if (regex_search(data, match, type_regex) && match.size() > 1) {
        type = match[1].str();
    }
    
    if (regex_search(data, match, status_regex) && match.size() > 1) {
        status = match[1].str();
    }
}
