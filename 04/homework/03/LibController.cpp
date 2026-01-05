#include "LibController.h"
#include "LibEnumerator.h"
#include <string>
#include <dlfcn.h>
#include <iostream>
using namespace std;
LibController::LibController()
{
}
LibController::~LibController()
{
    for(int i = 0; i < m_vPlugins.size(); i++){
        delete m_vPlugins[i];
    }
    for(int i = 0; i < m_vLibHandles.size(); i++){
        dlclose(m_vLibHandles[i]);
    }
}
bool LibController::InitializeController(){
    vector<string> vstrLibNames;
    LibEnumerator libEnumerator;
    if(!libEnumerator.GetLibNames(vstrLibNames)){
        cout << "GetLibNames Failed" << endl;
        return false;
    }

    for(int i = 0; i < vstrLibNames.size(); i++){
        void* handle = dlopen(vstrLibNames[i].c_str(), RTLD_LAZY);
        if(handle == nullptr){
            cout << "dlopen Failed" << endl;
            return false;
        }

        CREATE_PLUGIN createPlugin = (CREATE_PLUGIN)dlsym(handle, "CreatePlugin");

        IPlugin *pPlugin = createPlugin();
        m_vPlugins.push_back(pPlugin);
        m_vLibHandles.push_back(handle);
    }
    return true;
}

bool LibController::ProcessHelp(){
    for(int i = 0; i < m_vPlugins.size(); i++){
        m_vPlugins[i]->Help();
    }
    return true;
    
}

bool LibController::ProcessRequest(int FunctionID){
    for(int i = 0; i < m_vPlugins.size(); i++){
        if(m_vPlugins[i]->GetID() == FunctionID){
            m_vPlugins[i]->PrintMessage();
            return true;
        }
    }
    return false;
}