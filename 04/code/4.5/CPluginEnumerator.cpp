#include "CPluginEnumerator.h"
#include <dirent.h>
#include <string.h>
#include <sys/stat.h>
#include <iostream>
using namespace std;

CPluginEnumerator::CPluginEnumerator()
{
}

CPluginEnumerator::~CPluginEnumerator()
{
}

// 辅助函数：判断目录是否存在
static bool dirExists(const char* path)
{
    struct stat info;
    return (stat(path, &info) == 0 && S_ISDIR(info.st_mode));
}

bool CPluginEnumerator::GetPluginNames(vector<string>& vstrPluginNames)
{
    vstrPluginNames.clear();

    const char* path = nullptr;
    DIR* dir = nullptr;

    // 优先使用 ./plugin，否则使用当前目录
    if (dirExists("./plugin"))
        path = "./plugin";
    else
        path = ".";

    dir = opendir(path);
    if (dir == nullptr) {
        cout << "Error: cannot open directory " << path << endl;
        return false;
    }

    struct dirent* pentry;
    while ((pentry = readdir(dir)) != nullptr)
    {
        // 跳过当前目录和上级目录
        if (strcmp(pentry->d_name, ".") == 0 || strcmp(pentry->d_name, "..") == 0)
            continue;

        // 只选取以 .so 结尾的文件
        const char* dot = strrchr(pentry->d_name, '.');
        if (!dot || strcmp(dot, ".so") != 0)
            continue;

        string fullpath = string(path) + "/" + pentry->d_name;
        vstrPluginNames.push_back(fullpath);
    }

    closedir(dir);

    if (vstrPluginNames.empty()) {
        cout << "Warning: no plugin (.so) files found in " << path << endl;
        return false;
    }

    return true;
}
