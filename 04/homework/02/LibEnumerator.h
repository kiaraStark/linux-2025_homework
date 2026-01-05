#ifndef LIB_ENUMERATOR_H
#define LIB_ENUMERATOR_H
#include <vector>
#include <string>
#include <dirent.h>
class LibEnumerator {
public:
    LibEnumerator();
    ~LibEnumerator();
    bool GetLibNames(std::vector<std::string>& vstrLibNames);
private:
    DIR *dir;
};
#endif