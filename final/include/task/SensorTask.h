#ifndef SENSORTASK_H
#define SENSORTASK_H
#include <string>
using namespace std;
class SensorTask{   
public:
    SensorTask(/* args */);
    ~SensorTask();
    string serialize() const;   // 序列化任务对象
    void deserialize(string data);  // 反序列化任务对象
     string getTaskID() const { return taskID; }
    void setTaskID(const string& id) { taskID = id; }
    
    string getStationID() const { return stationID; }
    void setStationID(const string& id) { stationID = id; }
    
    string getType() const { return type; }
    void setType(const string& t) { type = t; }
    
    string getStatus() const { return status; }
    void setStatus(const string& s) { status = s; }

    
private:
    string taskID;
    string stationID;
    string type;          // 任务类型（采集/分析）
    string status;
};
#endif


