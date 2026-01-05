#include "../../include/plugin/Plugin.h"
#include "../../include/device/Device.h"
#include <iostream>
#include <string>
#include <vector>
using namespace std;
class testAddPlugin : public Plugin{
public:
    testAddPlugin() : id(100), name("TestPlugin"), path("./TestPlugin.so") {
    }

    virtual void Execute() {
        std::cout << "Test Plugin: Executing with default data..." << std::endl;
        std::cout << "Test Plugin: This is a dynamically loaded plugin!" << std::endl;
    };

    virtual void ExecuteWithData(vector<Device*> devices) {
        std::cout << "Test Plugin: This is a dynamically loaded plugin!" << std::endl;
        std::cout << "Test Plugin: Processing completed successfully!" << std::endl;
    }

    virtual void PrintMessage() {
        std::cout << "Test Plugin Loaded Successfully!" << std::endl;
    };

    virtual int GetID() {
        return id;
    };

    virtual void Help() {
        std::cout << "Test Plugin for verifying dynamic loading functionality" << std::endl;
    };

    virtual string GetName() {
        return name;
    };

    virtual string GetPath() {
        return path;
    };
private:
    int id;
    string name;
    string path;
};

extern "C" Plugin* CreatePlugin()
{
    return new testAddPlugin();
};