#include "myclient.h"
#include "client.h"
#include <iostream>
#include <unistd.h>

myclient::myclient(int nServerPort, const char *strServerIP):Client<myclient>(nServerPort, strServerIP){
}

myclient::~myclient(){
}

void myclient::ClientFunction(int nConnectedSocket){
    char buf[25];

	::read(nConnectedSocket, buf, 25);

	std::cout << buf << std::endl;
}