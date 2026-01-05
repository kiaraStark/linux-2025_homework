#include <stdio.h>
#include "A.h"
#include "B.h"
#include "SerializerForAll.h"
#include <vector>
//反序列化
int main()
{
    FILE *fp = fopen("hello.txt", "r+");
    char buf[100];
    int len;
    while(fgets(buf,100,fp) != NULL);
    SerializerForAll s;
    A a;
    B b;
    s.Register(&a);
    s.Register(&b);

    std::vector<IBase*> v;
    s.Deserialize(buf, v);

    for(int i = 0; i < v.size(); i++)
    {
        A *p = dynamic_cast<A *>(v[i]);
        if(p != NULL)
            p->print();

        B *q = dynamic_cast<B *>(v[i]);
        if(q != NULL)
            q->print();
    }
    return 0;
}
