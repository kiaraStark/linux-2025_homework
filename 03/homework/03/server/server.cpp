#include "server.h"
#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>  
Server::Server(Myserver* myserver, int nServerPort, int nLengthOfQueueOfListen, const char *strBoundIP){
	m_myserver = myserver;
    m_nServerPort = nServerPort;
    m_nLengthOfQueueOfListen = nLengthOfQueueOfListen;
	m_strBoundIP = strBoundIP;
}

Server::~Server(){
    if(m_strBoundIP != NULL){
	    delete [] m_strBoundIP;
	}
}

int Server::Run(){
    int nListenSocket = ::socket(AF_INET, SOCK_STREAM, 0);
	if(-1 == nListenSocket)
	{
	    std::cout << "socket error" << std::endl;
	    return -1;
	}

	sockaddr_in ServerAddress;
	memset(&ServerAddress, 0, sizeof(sockaddr_in));
	ServerAddress.sin_family = AF_INET;

	if(NULL == m_strBoundIP)
	{
	    ServerAddress.sin_addr.s_addr = htonl(INADDR_ANY);
	}
	else
	{
	    if(::inet_pton(AF_INET, m_strBoundIP, &ServerAddress.sin_addr) != 1)
	    {
		std::cout << "inet_pton error" << std::endl;
		::close(nListenSocket);
		return -1;
	    }
	}

	ServerAddress.sin_port = htons(m_nServerPort);

	if(::bind(nListenSocket, (sockaddr *)&ServerAddress, sizeof(sockaddr_in)) == -1)
	{
	    std::cout << "bind error" << std::endl;
	    ::close(nListenSocket);
	    return -1;
	}

	if(::listen(nListenSocket, m_nLengthOfQueueOfListen) == -1)
	{
	    std::cout << "listen error" << std::endl;
	    ::close(nListenSocket);
	    return -1;
	}

	sockaddr_in ClientAddress;
	socklen_t LengthOfClientAddress = sizeof(sockaddr_in);
	int nConnectedSocket = ::accept(nListenSocket, (sockaddr *)&ClientAddress, &LengthOfClientAddress);
	if(-1 == nConnectedSocket)
	{
	    std::cout << "accept error" << std::endl;
	    ::close(nListenSocket);
	    return -1;
	}

	if(m_myserver != NULL)
	{
	    m_myserver->ServerFunction(nConnectedSocket, nListenSocket);
	}

	::close(nConnectedSocket);
	::close(nListenSocket);

	return 0;
}