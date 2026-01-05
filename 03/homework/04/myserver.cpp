#include "myserver.h"
#include "server.h"
#include <iostream>
#include <unistd.h>
myserver::myserver(int nServerPort, int nLengthOfQueueOfListen, const char *strBoundIP) : Server<myserver>(nServerPort, nLengthOfQueueOfListen, strBoundIP){
}

myserver::~myserver(){
}

void myserver::ServerFunction(int nConnectedSocket, int nListenSocket){
	::write(nConnectedSocket, "Hello SocketForTemplete\n", 25);
}