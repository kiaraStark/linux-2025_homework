#include "client.h"
#include <cstddef>  
#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring> 

Client::Client(IClientFunction* client, int nServerPort, const char *strServerIP){
    m_client = client;
    serverPort = nServerPort;
    serverIP = strServerIP;
}

Client::~Client(){
}

int Client::Run(){
    int clientSocket = socket(AF_INET, SOCK_STREAM, 0);
    if(clientSocket == -1){
        std::cout << "socket create error" << std::endl;
        return -1;
    }
    sockaddr_in clientAddress;
    memset(&clientAddress, 0, sizeof(sockaddr_in));
    clientAddress.sin_family = AF_INET;
    clientAddress.sin_port = htons(serverPort);

    if(inet_pton(AF_INET, serverIP, &clientAddress.sin_addr) != 1){
        std::cout<<"inet_pton error"<<std::endl;
        ::close(clientSocket);
        return -1;
    }

    if(::connect(clientSocket,(sockaddr*)&clientAddress,sizeof(clientAddress)) == -1){
        std::cout << "connect error" << std::endl;
        ::close(clientSocket);
        return -1;
    }

    if(m_client != NULL){
        m_client->ClientFunction(clientSocket);
    }
    ::close(clientSocket);
    return 0;
}