#include <stdio.h>
#include "A.h"
#include "B.h"
#include "SerializerForAll.h"
#include <vector>
//反序列化
int main()
{
    SerializerForAll s;
	A a;
	B b;
	s.Register(new A());
    s.Register(new B());

        std::vector<IBase*> v;
        s.Deserialize("data", v);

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
