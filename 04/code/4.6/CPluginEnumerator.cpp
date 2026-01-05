#include "CPluginEnumerator.h"
#include <dirent.h>
#include <string.h>
#include <sys/stat.h>
#include <iostream>
using namespace std;

CPluginEnumerator::CPluginEnumerator() {}
CPluginEnumerator::~CPluginEnumerator() {}

bool CPluginEnumerator::GetPluginNames(vector<string>& vstrPluginNames)
{
    vstrPluginNames.clear();

    const char* path = nullptr;
    struct stat st;

    // 优先 ./plugin，若不存在则使用当前目录 .
    if (stat("./plugin", &st) == 0 && S_ISDIR(st.st_mode))
        path = "./plugin";
    else
        path = ".";

    DIR* dir = opendir(path);
    if (!dir) {
        // 可选：去掉这行则完全无控制台输出
        cerr << "Error: cannot open directory " << path << endl;
        return false;
    }

    struct dirent* pentry;
    while ((pentry = readdir(dir)) != nullptr)
    {
        const char* name = pentry->d_name;
        if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0)
            continue;

        // 只收集以 .so 结尾的文件
        const char* dot = strrchr(name, '.');
        if (!dot || strcmp(dot, ".so") != 0)
            continue;

        string full = string(path) + "/" + name;
        vstrPluginNames.push_back(full);
    }

    closedir(dir);
    return !vstrPluginNames.empty();
}
