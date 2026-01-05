#ifndef STATION_REPORT_H
#define STATION_REPORT_H
#include <string>
using namespace std;

class StationReport{
public:
    StationReport(/* args */);
    ~StationReport();
    
    string serialize() const;   // 序列化报告对象
    void deserialize(string data);  // 反序列化报告对象
    string getReportID() const { return reportID; }
    void setReportID(const string& id) { reportID = id; }
    
    string getStationID() const { return stationID; }
    void setStationID(const string& id) { stationID = id; }
    
    string getReportData() const { return reportData; }
    void setReportData(const string& data) { reportData = data; }
    
    string getReportType() const { return reportType; }
    void setReportType(const string& type) { reportType = type; }
private:
    string reportID;
    string stationID;
    string reportData;
    string reportType;  // 报告类型（采集/分析）
};
#endif