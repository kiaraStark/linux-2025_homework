#ifndef B_H
#define B_H
#include <stdio.h>
#include "IBase.h"
class B:public IBase{
private:
    int Bi;
    int Bj;
public:
    B();
    B(int Bi, int Bj);
    virtual bool GetType(int& type);
    virtual bool Serialize(FILE* fp);
    virtual IBase* Deserialize(FILE* fp);
    void print();
};
#endif