#include <iostream>
#include<unistd.h>
#include <sys/wait.h>

void child_process(int pid){
    std::cout<< "子进程" << pid << "启动" << std::endl;
    sleep(5-pid);
    std::cout<< "子进程" << pid << "结束" << std::endl;
    _exit(0);
}
int main(){
    std::cout<<"父进程启动"<<std::endl;
    int process_num = 3;
    for(int i = 1; i <= process_num; i++){
        pid_t pid = fork();
        if(pid == -1){
            std::cout<< "子进程创建失败" << std::endl;
        }else if(pid == 0){
            child_process(i);
        }
    }
    for(int i = 0; i < process_num; i++) {
        wait(nullptr);  
    }
    std::cout<<"父进程结束"<<std::endl;
    return 0;
}