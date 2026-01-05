#include "myserver.h"
#include <iostream>
#include <unistd.h>
myserver::myserver(){
}

myserver::~myserver(){
}

void myserver::ServerFunction(int nConnectedSocket, int nListenSocket){
	::write(nConnectedSocket, "Hello SocketForTemplete2\n", 26);
}