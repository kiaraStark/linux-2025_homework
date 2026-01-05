#include "CPluginEnumerator.h"
#include <dirent.h>
#include <string.h>
#include <string>
#include <vector>
#include <sys/stat.h>
#include <iostream>

using namespace std;

static bool dir_exists(const char* path) {
    struct stat st;
    return (stat(path, &st) == 0) && S_ISDIR(st.st_mode);
}

CPluginEnumerator::CPluginEnumerator() {}
CPluginEnumerator::~CPluginEnumerator() {}

bool CPluginEnumerator::GetPluginNames(vector<string>& vstrPluginNames)
{
    vstrPluginNames.clear();

    // 先尝试 ./plugin，没有则退回当前目录 .
    const char* used_dir = NULL;
    DIR* dir = NULL;

    if (dir_exists("./plugin")) {
        dir = opendir("./plugin");
        if (dir) used_dir = "./plugin";
    }
    if (dir == NULL) {
        dir = opendir(".");
        if (dir) used_dir = ".";
    }
    if (dir == NULL) {
        // 无法打开任何目录
        std::cout << "GetPluginNames: cannot open ./plugin or .\n";
        return false;
    }

    // 枚举并筛选 .so 文件
    for (;;) {
        struct dirent* pentry = readdir(dir);
        if (pentry == NULL) break;

        const char* name = pentry->d_name;
        if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0) continue;

        // 只收集 .so
        const char* dot = strrchr(name, '.');
        if (!dot || strcmp(dot, ".so") != 0) continue;

        string full = string(used_dir) + "/" + name;
        vstrPluginNames.push_back(full);
    }

    closedir(dir);

    if (vstrPluginNames.empty()) {
        std::cout << "GetPluginNames: no .so found in " << used_dir << "\n";
        return false;
    }

    return true;
}
