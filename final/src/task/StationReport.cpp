#include "../../include/task/StationReport.h"
#include <regex>

StationReport::StationReport(/* args */) {
    reportID = "";
    stationID = "";
    reportData = "";
    reportType = "collection";  // 默认为采集报告
}

StationReport::~StationReport() {
    // 析构函数实现
}

string StationReport::serialize() const{
    // 将报告对象序列化为JSON格式
    string json = "{";
    json += "\"reportID\":\"" + reportID + "\",";
    json += "\"stationID\":\"" + stationID + "\",";
    json += "\"reportData\":\"" + reportData + "\",";
    json += "\"reportType\":\"" + reportType + "\"";
    json += "}";
    return json;
}

void StationReport::deserialize(string data) {
    // 从JSON格式反序列化报告对象
    regex reportID_regex("\"reportID\":\"([^\"]+)\"");
    regex stationID_regex("\"stationID\":\"([^\"]+)\"");
    regex reportData_regex("\"reportData\":\"([^\"]+)\"");
    regex reportType_regex("\"reportType\":\"([^\"]+)\"");

    smatch match;
    
    if (regex_search(data, match, reportID_regex) && match.size() > 1) {
        reportID = match[1].str();
    }
    
    if (regex_search(data, match, stationID_regex) && match.size() > 1) {
        stationID = match[1].str();
    }
    
    if (regex_search(data, match, reportData_regex) && match.size() > 1) {
        reportData = match[1].str();
    }
    
    if (regex_search(data, match, reportType_regex) && match.size() > 1) {
        reportType = match[1].str();
    }
}