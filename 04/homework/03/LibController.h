#ifndef LIB_CONTROLLER_H
#define LIB_CONTROLLER_H
#include "IPlugin.h"
#include <vector>
using namespace std;
typedef IPlugin* (*CREATE_PLUGIN)();
class LibController {
public:
    LibController();
    ~LibController();

    bool InitializeController();
    bool ProcessHelp();
    bool ProcessRequest(int FunctionID);

private:
    vector<IPlugin*> m_vPlugins;
    vector<void*> m_vLibHandles;
};
#endif