#include "client.h"
class myclient : public Client<myclient>{
public:
    myclient(int nServerPort, const char *strServerIP);
    ~myclient();
    virtual void ClientFunction(int nConnectedSocket);
};