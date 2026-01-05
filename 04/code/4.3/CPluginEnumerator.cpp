#include "CPluginEnumerator.h"
#include <dirent.h>
#include <string.h>
#include <string>
#include <iostream>
using namespace std;

CPluginEnumerator::CPluginEnumerator()
{
}

CPluginEnumerator::~CPluginEnumerator()
{
}

bool CPluginEnumerator::GetPluginNames(vector<string>& vstrPluginNames)
{
    vstrPluginNames.clear();

    // 打开当前目录（不是 ./plugin）
    DIR *dir = opendir(".");
    if (dir == nullptr) {
        cout << "Failed to open current directory." << endl;
        return false;
    }

    struct dirent *pentry;
    while ((pentry = readdir(dir)) != nullptr)
    {
        // 跳过当前目录和上级目录
        if (strcmp(pentry->d_name, ".") == 0 || strcmp(pentry->d_name, "..") == 0)
            continue;

        // 只收集 .so 结尾的文件
        const char *dot = strrchr(pentry->d_name, '.');
        if (!dot || strcmp(dot, ".so") != 0)
            continue;

        // 拼接完整路径
        string str = "./";
        str += pentry->d_name;

        vstrPluginNames.push_back(str);
    }

    closedir(dir);

    // 确保至少找到一个插件
    if (vstrPluginNames.empty()) {
        cout << "No plugin files (.so) found in current directory." << endl;
        return false;
    }

    return true;
}
