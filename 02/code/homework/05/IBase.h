#ifndef IBASE_H
#define IBASE_H
#include <stdio.h>
class IBase {
public:
    virtual bool Serialize(FILE* fp) = 0;
    virtual IBase* Deserialize(FILE* fp) = 0;
    virtual bool GetType(int& type) = 0;
    IBase(){}
    virtual ~IBase(){}
};
#endif