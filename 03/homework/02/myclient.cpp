#include "myclient.h"
#include "client.h"
#include <iostream>
#include <unistd.h>

myclient::myclient(int nServerPort, const char *strServerIP):Client(nServerPort, strServerIP){

}
myclient::~myclient(){

}
void myclient::ClientFunction(int nConnectedSocket){
    char buf[13];

	::read(nConnectedSocket, buf, 13);

	std::cout << buf << std::endl;
}