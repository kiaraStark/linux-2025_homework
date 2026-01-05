#include <cstddef>  
#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>   
typedef void (* TCPServer)(int nConnectedSocket, int nListenSocket);
int RunSocketServer(TCPServer ServerFunction, int nPort, int nLengthOfQueueOfListen = 100, const char *strBoundIP = NULL){
    //创建Socket节点
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if(serverSocket == -1){
        std::cout << "socketCreate error" << std::endl;
    }

    sockaddr_in serverAddress;
    memset(&serverAddress, 0, sizeof(sockaddr_in));

    //绑定IP到sockaddr_in结构体,下面这是在格式化
    if(strBoundIP == NULL){
        serverAddress.sin_addr.s_addr = htonl(INADDR_ANY);
    }else{
        if(inet_pton(AF_INET, strBoundIP, &serverAddress.sin_addr) != 1){
            std::cout<<"inet_pton error"<<std::endl;
            ::close(serverSocket);
            return -1;
        }
    }
    //绑定端口号到sockaddr_in结构体
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(nPort);

    //绑定sockaddr_in结构体到socket节点
    if(::bind(serverSocket, (sockaddr*)&serverAddress, sizeof(serverAddress)) == -1){
        std::cout << "bind error" << std::endl;
        ::close(serverSocket);
        return -1;
    }

    //监听socket节点
    if(::listen(serverSocket, nLengthOfQueueOfListen) == -1){
        std::cout << "listen error" << std::endl;
        ::close(serverSocket);
        return -1;
    }

    //接受客户端连接请求,建立通信通道
    sockaddr_in clientSocketAddress;//存储客户端地址信息
    socklen_t clientSocketAddressLength = sizeof(sockaddr_in);
    while(true){
        int clientSocket = ::accept(serverSocket, (sockaddr*)&clientSocketAddress, &clientSocketAddressLength);//接收客户端连接
        if(clientSocket == -1){
            std::cout << "accept error" << std::endl;
            continue;
        }

        //调用ServerFunction函数处理客户端请求
        ServerFunction(clientSocket, serverSocket);
        ::close(clientSocket);
    }
    ::close(serverSocket);
    return 0;
}

void ServerFunction(int nConnectedSocket, int nListenSocket){
    ::write(nConnectedSocket, "Hello socket", 13);
}
int main(){
    int s = RunSocketServer(ServerFunction, 5000);
    if(s == -1){
        std::cout << "RunSocketServer error" << std::endl;
    }
    return 0;
}