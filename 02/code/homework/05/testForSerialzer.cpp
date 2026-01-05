#include <stdio.h>
#include "A.h"
#include "B.h"
#include "SerializerForAll.h"
#include <vector>
//序列化
int main()
{
    FILE *fp = fopen("hello.txt", "r+");
    char buf[100];
    int len;
    while(fgets(buf,100,fp) != NULL);
    A a1(1);
    B b1(2,3);
    A a2(4);
    B b2(5,6);

    std::vector<IBase*> v;

    v.push_back(&a1);
    v.push_back(&b1);
    v.push_back(&b2);
    v.push_back(&a2);

    SerializerForAll s;
    s.Serialize(buf, v);
    return 0;
}
