#include "server.h"
class myserver : public Server{
public:
    myserver(int nServerPort, int nLengthOfQueueOfListen = 100, const char *strBoundIP = NULL) ;
    ~myserver();
private:
    virtual void ServerFunction(int nConnectedSocket, int nListenSocket);
};


