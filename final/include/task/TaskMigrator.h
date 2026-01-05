#ifndef TASK_MIGRATOR_H_
#define TASK_MIGRATOR_H_
#include <string>
#include "SensorTask.h"
#include "StationReport.h"
using namespace std;
class TaskMigrator {
public:
    TaskMigrator();
    ~TaskMigrator();
    string serializeTask(const SensorTask& t);      // 任务 → 字符串/字节流
    bool deserializeTask(const std::string& s,SensorTask& out);        // 字符串 → 任务
    bool validate(const std::string& s);          // 基本校验/版本检查
    std::string serializeReport(const StationReport& r); // (可选)报告序列化
    
private:
    string formatVer;      // 序列化协议版本，如 "v1"
    string lastTaskID;     // 最近一次迁移的任务ID（可选）
};
#endif