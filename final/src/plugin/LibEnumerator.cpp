#include "../../include/plugin/LibEnumerator.h"
#include <iostream>
#include <string.h>
using namespace std;
LibEnumerator::LibEnumerator(){
    dir = opendir("../plugins");
    if (dir == nullptr) {
        cout << "Failed to open current directory." << endl;
    }
}
LibEnumerator::~LibEnumerator(){
}
bool LibEnumerator::GetLibNames(vector<string> &vstrLibNames){
    vstrLibNames.clear();
    struct dirent *dir_pointer;
    while ((dir_pointer = readdir(dir)) != nullptr)
    {
        // 跳过当前目录和上级目录
        if (strcmp(dir_pointer->d_name, ".") == 0 || strcmp(dir_pointer->d_name, "..") == 0)
            continue;

        // 只收集 .so 结尾的文件
        const char *dot = strrchr(dir_pointer->d_name, '.');
        if (!dot || strcmp(dot, ".so") != 0)
            continue;

        // 拼接完整路径
        string str = "../plugins/";
        str += dir_pointer->d_name;

        vstrLibNames.push_back(str);
    }
    if(vstrLibNames.size() <= 0){
        cout << "No .so files found." << endl;
        return false;
    }
    closedir(dir);
    return true;
}