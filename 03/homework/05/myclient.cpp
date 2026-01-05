#include "myclient.h"
#include <unistd.h>
#include <iostream>
myclient::myclient() {
}

myclient::~myclient(){
}

void myclient::ClientFunction(int nConnectedSocket){
    const int BUFFER_SIZE = 1024;  // 安全的缓冲区大小
    char buf[BUFFER_SIZE];
    
    // 读取数据并检查返回值
    ssize_t bytesRead = ::read(nConnectedSocket, buf, BUFFER_SIZE - 1);
    
    if (bytesRead < 0) {
        std::cerr << "Error reading from socket" << std::endl;
        return;
    }
    
    if (bytesRead == 0) {
        std::cout << "Connection closed by server" << std::endl;
        return;
    }
    
    // 确保字符串正确终止
    buf[bytesRead] = '\0';
    std::cout << "Received: " << buf << std::endl;
}