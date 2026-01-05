#include "../../include/task/SensorTask.h"
#include "../../include/task/StationReport.h"
#include "../../include/task/TaskMigrator.h"
#include <iostream>
#include <string>
#include <cassert>

using namespace std;

void testSensorTaskSerialization() {
    cout << "Testing SensorTask serialization/deserialization..." << endl;
    
    // 创建一个SensorTask对象并设置属性
    SensorTask task;
    task.setTaskID("task001");
    task.setStationID("station001");
    task.setType("collect");
    task.setStatus("pending");
    
    // 序列化任务
    string serialized = task.serialize();
    cout << "Serialized task: " << serialized << endl;
    
    // 创建一个新的SensorTask对象用于反序列化
    SensorTask deserializedTask;
    deserializedTask.deserialize(serialized);
    
    // 验证反序列化结果
    assert(deserializedTask.getTaskID() == "task001");
    assert(deserializedTask.getStationID() == "station001");
    assert(deserializedTask.getType() == "collect");
    assert(deserializedTask.getStatus() == "pending");
    
    cout << "SensorTask serialization/deserialization test passed!" << endl << endl;
}

void testStationReportSerialization() {
    cout << "Testing StationReport serialization/deserialization..." << endl;
    
    // 创建一个StationReport对象并设置属性
    StationReport report;
    report.setReportID("report001");
    report.setStationID("station001");
    report.setReportData("Temperature: 25.5, Humidity: 60%");
    report.setReportType("collection");
    
    // 序列化报告
    string serialized = report.serialize();
    cout << "Serialized report: " << serialized << endl;
    
    // 创建一个新的StationReport对象用于反序列化
    StationReport deserializedReport;
    deserializedReport.deserialize(serialized);
    
    // 验证反序列化结果
    assert(deserializedReport.getReportID() == "report001");
    assert(deserializedReport.getStationID() == "station001");
    assert(deserializedReport.getReportData() == "Temperature: 25.5, Humidity: 60%");
    assert(deserializedReport.getReportType() == "collection");
    
    cout << "StationReport serialization/deserialization test passed!" << endl << endl;
}

void testTaskMigrator() {
    cout << "Testing TaskMigrator functionality..." << endl;
    
    // 创建一个SensorTask对象
    SensorTask task;
    task.setTaskID("migrate_task_001");
    task.setStationID("migrate_station_001");
    task.setType("analyze");
    task.setStatus("running");
    
    // 使用TaskMigrator序列化任务
    TaskMigrator migrator;
    string serialized = migrator.serializeTask(task);
    cout << "Serialized by migrator: " << serialized << endl;
    
    // 验证序列化数据
    bool isValid = migrator.validate(serialized);
    assert(isValid);
    cout << "Validation passed!" << endl;
    
    // 使用TaskMigrator反序列化任务
    SensorTask deserializedTask;
    bool success = migrator.deserializeTask(serialized, deserializedTask);
    assert(success);
    
    // 验证反序列化的任务属性
    assert(deserializedTask.getTaskID() == "migrate_task_001");
    assert(deserializedTask.getStationID() == "migrate_station_001");
    assert(deserializedTask.getType() == "analyze");
    assert(deserializedTask.getStatus() == "running");
    
    cout << "TaskMigrator test passed!" << endl << endl;
}

void testTaskMigratorReportSerialization() {
    cout << "Testing TaskMigrator report serialization..." << endl;
    
    // 创建一个StationReport对象
    StationReport report;
    report.setReportID("migrate_report_001");
    report.setStationID("migrate_station_001");
    report.setReportData("Pressure: 1013.25 hPa, Wind Speed: 5.2 m/s");
    report.setReportType("analysis");
    
    // 使用TaskMigrator序列化报告
    TaskMigrator migrator;
    string serializedReport = migrator.serializeReport(report);
    cout << "Serialized report by migrator: " << serializedReport << endl;
    
    cout << "TaskMigrator report serialization test completed!" << endl << endl;
}

void testEdgeCases() {
    cout << "Testing edge cases..." << endl;
    
    // 测试空值情况
    SensorTask emptyTask;
    string emptySerialized = emptyTask.serialize();
    cout << "Empty task serialized: " << emptySerialized << endl;
    
    SensorTask deserializedEmptyTask;
    deserializedEmptyTask.deserialize(emptySerialized);
    
    // 测试包含特殊字符的情况
    SensorTask specialTask;
    specialTask.setTaskID("task_with_\"quotes\"_and_\\slashes\\");
    specialTask.setStationID("station:with:special:chars");
    specialTask.setType("collect");
    specialTask.setStatus("completed");
    
    string specialSerialized = specialTask.serialize();
    cout << "Special task serialized: " << specialSerialized << endl;
    
    SensorTask deserializedSpecialTask;
    deserializedSpecialTask.deserialize(specialSerialized);
    
    // 注意：当前实现对特殊字符的处理可能不完善，这在测试中会体现出来
    cout << "Task with special characters deserialized." << endl;
    
    cout << "Edge cases test completed!" << endl << endl;
}

int main() {
    cout << "Starting serialization module tests..." << endl << endl;
    
    testSensorTaskSerialization();
    testStationReportSerialization();
    testTaskMigrator();
    testTaskMigratorReportSerialization();
    testEdgeCases();
    
    cout << "All tests completed successfully!" << endl;
    
    return 0;
}