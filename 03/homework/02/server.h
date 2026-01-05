#ifndef SERVER_H
#define SERVER_H
#include <cstddef> 
class Server{
public:
    Server(int nServerPort, int nLengthOfQueueOfListen = 100, const char *strBoundIP = NULL);
    ~Server();
    int Run();
    virtual void ServerFunction(int nConnectedSocket, int nListenSocket);

private:
    int m_nServerPort;
    const char* m_strBoundIP;
    int m_nLengthOfQueueOfListen;
};
#endif