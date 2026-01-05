#include"hello.h"
#include<dlfcn.h>
#include<iostream>
int main(int argc, char* argv[]){
    std::string lib_name = "./lib_world.so";
    if(argc){
        lib_name = "./lib_china.so";
    }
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
    return 0;
}