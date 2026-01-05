#include "../../include/task/TaskMigrator.h"
#include <sstream>
#include <regex>

TaskMigrator::TaskMigrator() {
    formatVer = "v1";
    lastTaskID = "";
}

TaskMigrator::~TaskMigrator() {
    // 析构函数实现
}

string TaskMigrator::serializeTask(const SensorTask& t) {
    // 使用SensorTask的serialize方法
    return t.serialize();
}

bool TaskMigrator::deserializeTask(const std::string& s, SensorTask& out) {
    // 使用SensorTask的deserialize方法
    out.deserialize(s);
    
    // 提取任务ID用于记录
    regex taskID_regex("\"taskID\":\"([^\"]+)\"");
    smatch match;
    if (regex_search(s, match, taskID_regex) && match.size() > 1) {
        lastTaskID = match[1].str();
        return true;
    }
    
    return false;
}

bool TaskMigrator::validate(const std::string& s) {
    // 检查是否包含必要的JSON字段
    return s.find("\"taskID\"") != string::npos && 
           s.find("\"stationID\"") != string::npos && 
           s.find("\"type\"") != string::npos && 
           s.find("\"status\"") != string::npos;
}

std::string TaskMigrator::serializeReport(const StationReport& r) {
    // 暂时返回空实现，实际实现需要根据StationReport的具体内容
    return r.serialize();
}