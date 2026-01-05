#include <netinet/in.h>
#include <arpa/inet.h>
#include <memory.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <cstdio>    // 用于 perror()
#include <iostream>

template<typename ConnectionProcessor>
class CTCPServer : public ConnectionProcessor
{
public:
    CTCPServer(int nServerPort, int nLengthOfQueueOfListen = 100, const char *strBoundIP = NULL)
    {
        m_nServerPort = nServerPort;
        m_nLengthOfQueueOfListen = nLengthOfQueueOfListen;

        if(NULL == strBoundIP)
        {
            m_strBoundIP = NULL;
        }
        else
        {
            int length = strlen(strBoundIP);
            m_strBoundIP = new char[length + 1];
            memcpy(m_strBoundIP, strBoundIP, length + 1);
        }
    }

    virtual ~CTCPServer()
    {
        if(m_strBoundIP != NULL)
        {
            delete [] m_strBoundIP;
        }
    }

public:
    int Run()
    {
        signal(SIGPIPE, SIG_IGN);

        int nListenSocket = ::socket(AF_INET, SOCK_STREAM, 0);
        if(-1 == nListenSocket)
        {
            perror("socket");
            return -1;
        }

        int on = 1;
        setsockopt(nListenSocket, SOL_SOCKET, SO_REUSEADDR, &on, sizeof(on));

        sockaddr_in ServerAddress;
        memset(&ServerAddress, 0, sizeof(sockaddr_in));
        ServerAddress.sin_family = AF_INET;

        if(NULL == m_strBoundIP)
        {
            ServerAddress.sin_addr.s_addr = htonl(INADDR_ANY);
        }
        else
        {
            if(::inet_pton(AF_INET, m_strBoundIP, &ServerAddress.sin_addr) != 1)
            {
                std::cout << "inet_pton error" << std::endl;
                ::close(nListenSocket);
                return -1;
            }
        }

        ServerAddress.sin_port = htons(m_nServerPort);

        if(::bind(nListenSocket, (sockaddr *)&ServerAddress, sizeof(sockaddr_in)) == -1)
        {
            perror("bind");
            ::close(nListenSocket);
            return -1;
        }

        if(::listen(nListenSocket, m_nLengthOfQueueOfListen) == -1)
        {
            perror("listen");
            ::close(nListenSocket);
            return -1;
        }

        std::cout << "Server listening on port " << m_nServerPort << " ..." << std::endl;

        while (true)
        {
            sockaddr_in ClientAddress;
            socklen_t LengthOfClientAddress = sizeof(sockaddr_in);
            int nConnectedSocket = ::accept(nListenSocket, (sockaddr *)&ClientAddress, &LengthOfClientAddress);
            if(-1 == nConnectedSocket)
            {
                perror("accept");
                continue;
            }

            ConnectionProcessor pProcessor = static_cast<ConnectionProcessor *>(this);
            pProcessor->ServerFunction(nConnectedSocket, nListenSocket);

            ::close(nConnectedSocket);
        }

        ::close(nListenSocket);
        return 0;
    }

private:
    int m_nServerPort;
    char* m_strBoundIP;              // 原始指针初始化方式
    int m_nLengthOfQueueOfListen;    // 普通成员变量
};

class CMyTCPServer
{
public:
    void ServerFunction(int nConnectedSocket, int /*nListenSocket*/)
    {
        ::write(nConnectedSocket, "Hello World\n", 12);
    }
};

int main()
{
    CTCPServer<CMyTCPServer> myserver(4000);
    myserver.Run();
    return 0;
}
