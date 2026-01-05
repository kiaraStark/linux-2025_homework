#include "server.h"
#include "myserver.h"
int main(){
    Server<myserver> Server(4000);
    Server.Run();
    return 0;
}