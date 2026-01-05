#ifndef ICLIENTFUNCTION_H
#define ICLIENTFUNCTION_H
class IClientFunction
{
public:
    virtual void ClientFunction(int nConnectedSocket) = 0;
};

#endif