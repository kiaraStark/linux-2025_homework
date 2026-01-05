#include "client.h"
class Myclient : public IClientFunction{
public:
    Myclient();
    ~Myclient();

private:
    virtual void ClientFunction(int nConnectedSocket);
};