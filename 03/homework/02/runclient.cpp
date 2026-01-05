#include "myclient.h"
int main(){
    myclient client(4000, "127.0.0.1");
    client.Run();
    return 0;
}