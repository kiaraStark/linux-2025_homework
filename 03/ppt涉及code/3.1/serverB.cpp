#include <netinet/in.h>
#include <memory.h>
#include <unistd.h>
#include <iostream>
#include <sys/socket.h>
#include <arpa/inet.h>

int main()
{
//init 
   
    while(true){
        int nClientSocket = ::socket(AF_INET, SOCK_STREAM, 0);
        if(-1 == nClientSocket)
        {
            std::cout << "socket error" << std::endl;
            return 0;
        }
        sockaddr_in ServerAddress;
        memset(&ServerAddress, 0, sizeof(sockaddr_in));
        ServerAddress.sin_family = AF_INET;
        if(::inet_pton(AF_INET, "127.0.0.1", &ServerAddress.sin_addr) != 1)
        {
            std::cout << "inet_pton error" << std::endl;
            return 0;
        }

        ServerAddress.sin_port = htons(5000);
        sleep(4);
        if(::connect(nClientSocket, (sockaddr*)&ServerAddress, sizeof(ServerAddress)) == -1){break;}
        char buf[20];
        ::read(nClientSocket, buf, 20);

        std::cout << buf << std::endl;
    }
    
    
    int nListenSocket = ::socket(AF_INET, SOCK_STREAM, 0);
  
    std::cout <<"nListenSocket= " <<nListenSocket << std::endl;
    
    if(-1 == nListenSocket)
    {
	std::cout << "socket error" << std::endl;
	return 0;
    }
    sockaddr_in ServerAddress;
    memset(&ServerAddress, 0, sizeof(sockaddr_in));
    ServerAddress.sin_family = AF_INET;
    ServerAddress.sin_addr.s_addr = htonl(INADDR_ANY);
    ServerAddress.sin_port = htons(6000);

    if(::bind(nListenSocket, (sockaddr *)&ServerAddress, sizeof(sockaddr_in)) == -1)
    {
	std::cout << "bind error" << std::endl;
	::close(nListenSocket);
	return 0;
    }

    if(::listen(nListenSocket, 23) == -1)
    {
	std::cout << "listen error" << std::endl;
	::close(nListenSocket);
	return 0;
    }

    sockaddr_in ClientAddress;
    socklen_t LengthOfClientAddress = sizeof(sockaddr_in);

    std::cout<<"before conjuction"<<std::endl;
    //设置超时时间片6s
    std::cout<<"Process A has been killed"<<std::endl;
    while (true)
    {
        int nConnectedSocket = ::accept(nListenSocket, (sockaddr *)&ClientAddress, &LengthOfClientAddress);
        if(-1 == nConnectedSocket)
        {
            std::cout << "accept error" << std::endl;
            ::close(nListenSocket);
            return 0;
        }
        ::write(nConnectedSocket, "Server B is running\n", 20); 
    }

    // ::close(nConnectedSocket);
    // ::close(nListenSocket);

    return 0;
}

