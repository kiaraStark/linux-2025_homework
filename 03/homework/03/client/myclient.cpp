#include "Myclient.h"
#include "client.h"
#include <iostream>
#include <unistd.h>

Myclient::Myclient(){

}
Myclient::~Myclient(){

}
void Myclient::ClientFunction(int nConnectedSocket){
    char buf[14];

	::read(nConnectedSocket, buf, 14);

	std::cout << buf << std::endl;
}