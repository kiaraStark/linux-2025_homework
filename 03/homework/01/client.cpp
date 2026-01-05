#include <cstddef>  
#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring> 
typedef void (* TCPClient)(int nConnectedSocket);
int RunSocketClient(TCPClient ClientFunction, int nServerPort, const char *strServerIP){
    int clientSocket = socket(AF_INET, SOCK_STREAM, 0);
    if(clientSocket == -1){
        std::cout << "socket create error" << std::endl;
        return -1;
    }
    sockaddr_in clientAddress;
    memset(&clientAddress, 0, sizeof(sockaddr_in));
    clientAddress.sin_family = AF_INET;
    clientAddress.sin_port = htons(nServerPort);

    if(inet_pton(AF_INET, strServerIP, &clientAddress.sin_addr) != 1){
        std::cout<<"inet_pton error"<<std::endl;
        ::close(clientSocket);
        return -1;
    }

    if(::connect(clientSocket,(sockaddr*)&clientAddress,sizeof(clientAddress)) == -1){
        std::cout << "connect error" << std::endl;
        ::close(clientSocket);
        return -1;
    }

    ClientFunction(clientSocket);
    ::close(clientSocket);
    return 0;
}
void ClientFunction(int nConnectedSocket){
    char buf[1024];
    ssize_t readResult = ::read(nConnectedSocket, buf, 1024);
    if(readResult < 0){
        std::cout << "read error" << std::endl;
        return;
    }
    buf[readResult] = '\0';
    std::cout << "Received: " << buf << std::endl;
}
int main(){
    int c = RunSocketClient(ClientFunction, 5000, "127.0.0.1");
    if(c == -1){
        std::cout << "RunSocketClient error" << std::endl;
    }
    return 0;
}