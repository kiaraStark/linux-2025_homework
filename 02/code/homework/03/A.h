#ifndef A_H
#define A_H
#include <stdio.h>
using namespace std;
class A{
public:
    A();
    A(int iin);
    bool Serialize(FILE *fp);
    bool Deserialize(FILE *fp);
    void print();
private:
    int Ai;
};
#endif