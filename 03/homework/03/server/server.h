#ifndef SERVER_H
#define SERVER_H
#include <cstddef> 
#include "Myserver.h"
class Server{
public:
    Server(Myserver* myserver,int nServerPort, int nLengthOfQueueOfListen = 100, const char *strBoundIP = NULL);
    ~Server();
    int Run();

private:
    int m_nServerPort;
    const char* m_strBoundIP;
    int m_nLengthOfQueueOfListen;
    Myserver* m_myserver;
};
#endif