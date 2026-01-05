#include "hello.h"
#include <dlfcn.h>
#include <iostream>
#include "LibEnumerator.h"

using namespace std;
int main(){
    vector<string> vstrLibNames;
    LibEnumerator lib_enumerator;
    // 枚举所有动态库
    if(!lib_enumerator.GetLibNames(vstrLibNames)){
        std::cout<<"get lib names error"<<std::endl;
        return -1;
    }
    // 遍历所有动态库
    for(int i = 0; i < vstrLibNames.size(); i++){
        string lib_name = vstrLibNames[i];
        void *handle = dlopen(lib_name.c_str(),RTLD_LAZY);
        if(!handle){
            std::cout<<"open "<<lib_name<<" error"<<std::endl;
            return -1;
        }
        typedef void (*print_message_t)();
        print_message_t print_message = (print_message_t)dlsym(handle,"print_message");
        if(!print_message){
            std::cout<<"get print_message error"<<std::endl;
            return -1;
        }
        print_message();
        dlclose(handle);
    }
    
    return 0;
}