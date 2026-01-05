#include "myclient.h"
#include "client.h"
int main(){
    Client<myclient> client(4000,"127.0.0.1");
    client.Run();
    return 0;
}