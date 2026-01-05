#ifndef A_H
#define A_H
#include <stdio.h>
#include "IBase.h"
class A:public IBase{
public:
    A();
    A(int iin);
    virtual bool GetType(int& type);
    virtual bool Serialize(FILE* fp);
    virtual IBase* Deserialize(FILE* fp);
    void print();
private:
    int Ai;
};
#endif