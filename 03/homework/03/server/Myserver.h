#include "IServerFunction.h"
class Myserver : public IServerFunction{
public:
    Myserver();
    ~Myserver();
    virtual void ServerFunction(int nConnectedSocket, int nListenSocket);
};


