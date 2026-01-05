#include "server.h"
int main(){
    Myserver myserver;
    Server tcpserver(&myserver,4000);
    tcpserver.Run();
    return 0;
}