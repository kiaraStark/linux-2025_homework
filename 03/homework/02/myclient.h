#include "client.h"
class myclient : public Client{
public:
    myclient(int nServerPort, const char *strServerIP);
    ~myclient();

private:
    virtual void ClientFunction(int nConnectedSocket);
};