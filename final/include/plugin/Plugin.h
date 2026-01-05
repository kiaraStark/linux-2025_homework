#ifndef PLUGIN_H
#define PLUGIN_H
#include <string>
#include <vector>
using namespace std;

class Device; // 前向声明

class Plugin {
public:
    virtual ~Plugin() = default;
    virtual void PrintMessage() = 0;
    virtual int GetID() = 0;
    virtual void Help() = 0;
    virtual string GetName() = 0;
    virtual string GetPath() = 0;
    virtual void Execute() = 0;  
    virtual void ExecuteWithData(vector<Device*> devices) = 0;  
};
#endif