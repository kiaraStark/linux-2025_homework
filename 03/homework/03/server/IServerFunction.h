#ifndef ISERVERFUNCTION_H
#define ISERVERFUNCTION_H
class IServerFunction
{
public:
   virtual void ServerFunction(int nConnectedSocket, int nListenSocket) = 0;
};

#endif