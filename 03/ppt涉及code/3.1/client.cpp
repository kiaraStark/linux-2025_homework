#include <sys/socket.h>
#include <netinet/in.h>
#include <memory.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <iostream>

int main()
{
    while (true)
    {
        int nClientSocket = ::socket(AF_INET, SOCK_STREAM, 0);
        if(-1 == nClientSocket)
        {
            std::cout << "socket error" << std::endl;
            return 0;
        }
    //init 
        sockaddr_in ServerAddress;
        memset(&ServerAddress, 0, sizeof(sockaddr_in));
        ServerAddress.sin_family = AF_INET;
        if(::inet_pton(AF_INET, "127.0.0.1", &ServerAddress.sin_addr) != 1)
        {
            std::cout << "inet_pton error" << std::endl;
            return 0;
        }

        ServerAddress.sin_port = htons(5000);
    //connent
        
        sleep(4);
        //这里只考虑两台服务器
        if(::connect(nClientSocket, (sockaddr*)&ServerAddress, sizeof(ServerAddress)) == -1)
        {
            std::cout << "connect serverA error" << std::endl;
            std::cout << "Server A crushed " <<std::endl;
            //这里connect连接失败则认为A服务器崩溃，连接跳转到服务器B
            ServerAddress.sin_port = htons(6000);
            //服务器B开放6000端口
            sleep(4);
            if(::connect(nClientSocket, (sockaddr*)&ServerAddress, sizeof(ServerAddress)) == -1)
            {
                std::cout << "connect serverB error" << std::endl;
                return 0;
            }
        }

        char buf[20];
        ::read(nClientSocket, buf, 20);

        std::cout << buf << std::endl;

        ::close(nClientSocket);
    }
    

    

    return 0;
}

