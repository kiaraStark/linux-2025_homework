#include <iostream>
#include "IPlugin.h"
class HelloWorld : public IPlugin{
public:
    int GetID() override{
        return 1;
    }
    void Help() override{
        std::cout << "arg:world, Function: Print Hello World in terminal" << std::endl;
    }
    void PrintMessage() override{
        std::cout << "Hello World" << std::endl;
    }
};

extern "C" IPlugin* CreatePlugin()
{
    return new HelloWorld();
}