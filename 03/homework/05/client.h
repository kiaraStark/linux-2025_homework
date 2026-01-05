#ifndef CLIENT_H
#define CLIENT_H
#include <sys/socket.h>
#include <netinet/in.h>
#include <memory.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>

#include <iostream>
template<typename ConnectionPorcessor>
class Client : public ConnectionPorcessor
{
private:
    int serverPort;
    const char *serverIP;
public:
    Client(int nServerPort, const char *strServerIP){
        serverPort = nServerPort;
        serverIP = strServerIP;
    }

    ~Client(){}

    int Run(){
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

        ConnectionPorcessor *pT = static_cast<ConnectionPorcessor*>(this);
        pT->ClientFunction(clientSocket);
        ::close(clientSocket);
        return 0;
    }

    void ClientFunction(int nConnectedSocket);
};

#endif
