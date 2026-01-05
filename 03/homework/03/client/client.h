#ifndef CLIENT_H
#define CLIENT_H
#include "IClientFunction.h"
class Client
{
private:
    int serverPort;
    const char *serverIP;
    IClientFunction* m_client;
public:
    Client(IClientFunction* client, int nServerPort, const char *strServerIP);
    ~Client();
    int Run();
};

#endif
