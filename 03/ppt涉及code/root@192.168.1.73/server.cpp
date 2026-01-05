#include <netinet/in.h>
#include <memory.h>
#include <unistd.h>
#include <iostream>

int main()
{
    int nListenSocket = ::socket(AF_INET, SOCK_STREAM, 0);
  
    std::cout <<"nListenSocket= " <<nListenSocket << std::endl;
    
    if(-1 == nListenSocket)
    {
	std::cout << "socket error" << std::endl;
	return 0;
    }

    sockaddr_in ServerAddress;
    memset(&ServerAddress, 0, sizeof(sockaddr_in));
    ServerAddress.sin_family = AF_INET;
    ServerAddress.sin_addr.s_addr = htonl(INADDR_ANY);
    ServerAddress.sin_port = htons(5000);

    if(::bind(nListenSocket, (sockaddr *)&ServerAddress, sizeof(sockaddr_in)) == -1)
    {
	std::cout << "bind error" << std::endl;
	::close(nListenSocket);
	return 0;
    }

    if(::listen(nListenSocket, 23) == -1)
    {
	std::cout << "listen error" << std::endl;
	::close(nListenSocket);
	return 0;
    }

    sockaddr_in ClientAddress;
    socklen_t LengthOfClientAddress = sizeof(sockaddr_in);

    std::cout<<"before conjuction"<<std::endl;
    //设置超时时间片6s
    struct timeval timeout = {6,0};
    int state = 0;
    int temp = 0;

    while(true)
    {
        //超时设置，对IO 套接字进行超时设置，如果超过时间片
        if (setsockopt(nListenSocket, SOL_SOCKET, SO_RCVTIMEO, (char *)&timeout, sizeof(struct timeval)) != 0)
        {
            printf("set accept timeout failed");
        }
        //如果accept超时，则accept会返回-1
        int nConnectedSocket = ::accept(nListenSocket, (sockaddr *)&ClientAddress, &LengthOfClientAddress);
        if(-1 == nConnectedSocket)
        {
            std::cout << "accept error" << std::endl;
            ::close(nListenSocket);
            break;
        }
        ::write(nConnectedSocket, "Process A is running\n", 20); 
        
    }
    std::cout<<"Process A has been killed"<<std::endl;
    for(int i =0 ;i <1000; i++)
    {
        std::cout<<"Process B is running   "<< std::endl;
        sleep(3);
    }
    

    // ::close(nConnectedSocket);
    // ::close(nListenSocket);

    return 0;
}

// unit32 SocketWait(TSocket* s, bool rd, bool wr, unit32 timems)
//  {
//  fd_set rfds, wfds;
//  #ifdef _WIN32
//  TIMEVAL tv;
//  #else
//  struct timeval tv;
//  #endif /*_WIN32*/
//  FD_ZERO(&rfds);
//  FD_ZERO(&wfds);
//  if(rd) //TRUE
//  FD_SET(*s, &rfds); //添加要测试的描述字
//  if(wr)
//  FD_SET(*s, &wfds);
//  tv.tv_sec = timems/1000; //seconds
//  tv.tv_usec = timems%1000; //ms
//  for(;;) //如果errno＝＝EINTR，反复测试缓冲区的可读性
//  switch(select((*s)+1, &fds, &wfds, NULL, (timems==TIME_INFINITE?NULL:&tv))) //测试在规定的时间内套接字接口接收缓冲区是否有数据可读
//  {
//  // 0——超时, -1——出错
//  case 0: /*time out*/
//  return 0;
//  case (-1): /*socket error*/
//  if( SocketError()==EINTR )
//  break;
//  return 0; //有错但不是EINTR
//  default:
//  if(FD_ISSET(*s, &rfds)) //如果s是fds中的一员返回非0，否则返回0
//  return 1;
//  if(FD_ISSET(*s, &wfds))
//  rerun 2;
//  return 0;
//  };
//  }