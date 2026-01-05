#include "Myserver.h"
#include <iostream>
#include <unistd.h>
Myserver::Myserver(){
}

Myserver::~Myserver(){
}

void Myserver::ServerFunction(int nConnectedSocket, int nListenSocket){
	::write(nConnectedSocket, "Hello socket\n", 14);
}