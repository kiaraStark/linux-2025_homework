#include <dlfcn.h>
#include <iostream>
#include <string.h>
#include "LibController.h"
using namespace std;
int main(int arg,const char *argv[] ){
    LibController libController;
    libController.InitializeController();
    if(strcmp(argv[1],"-h")==0 || strcmp(argv[1],"--help")==0){
        libController.ProcessHelp();
    }
    if(strcmp(argv[1],"world") == 0){
        libController.ProcessRequest(1);
    }
    if(strcmp(argv[1],"china") == 0){
        libController.ProcessRequest(2);
    }
    
    return 0;
}