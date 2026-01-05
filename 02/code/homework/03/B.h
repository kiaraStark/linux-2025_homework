#ifndef B_H
#define B_H
#include <stdio.h>
using namespace std;
class B{
private:
    int Bi;
    int Bj;
public:
    B();
    B(int Bi, int Bj);
    bool Serialize(FILE *fp);
    bool Deserialize(FILE *fp);
    void print();
};
#endif