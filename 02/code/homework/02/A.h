#ifndef A_H
#define A_H

using namespace std;
class A{
public:
    A();
    A(int iin);
    int Serialize(const char* pBuffer);
    static A Deserialize(const char* pBuffer);
    void out();
private:
    int i;
};
#endif