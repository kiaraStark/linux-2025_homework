#include <iostream>
#include "IPlugin.h"
class HelloChina : public IPlugin{
public:
    int GetID() override{
        return 2;
    }
    void Help() override{
        std::cout << "arg:china, Function: Print Hello China in terminal" << std::endl;
    }
    void PrintMessage() override{
        std::cout << "Hello China" << std::endl;
    }
};

extern "C" IPlugin* CreatePlugin()
{
    return new HelloChina();
}