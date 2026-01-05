#include "Myclient.h"
int main(){
    Myclient myclient;
    Client tcpclient(&myclient,4000,"127.0.0.1");
    tcpclient.Run();
    return 0;
}