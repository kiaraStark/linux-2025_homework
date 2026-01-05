#ifndef CLIENT_H
#define CLIENT_H

class Client
{
private:
    int serverPort;
    const char *serverIP;
public:
    Client(int nServerPort, const char *strServerIP);
    ~Client();
    int Run();
    virtual void ClientFunction(int nConnectedSocket);
};

#endif
