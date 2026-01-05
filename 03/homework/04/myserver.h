#include "server.h"
class myserver : public Server<myserver>{
public:
    myserver(int nServerPort, int nLengthOfQueueOfListen = 100, const char *strBoundIP = NULL) ;
    ~myserver();
    virtual void ServerFunction(int nConnectedSocket, int nListenSocket);
};


