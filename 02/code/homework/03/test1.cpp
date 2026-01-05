#include <stdio.h>
#include "A.h"
#include "B.h"
#include "SerializerForAll.h"
#include <vector>

int main(){
    A a1(1);
    Serialized s1;
    s1.nType = 0;
    s1.pObj = &a1;
    A a2(2);
    Serialized s4;
    s4.nType = 0;
    s4.pObj = &a2;
    B b1(3,4);
    Serialized s2;
    s2.nType = 1;
    s2.pObj = &b1;
    B b2(5,6);
    Serialized s3;
    s3.nType = 1;
    s3.pObj = &b2;

    vector<Serialized> v;
    v.push_back(s1);
    v.push_back(s2);
    v.push_back(s3);
    v.push_back(s4);

    SerializerForAll s;
    s.Serialize("data", v);
    v.clear();
    s.Deserialize("data", v);

    for(int i = 0; i < v.size(); i++){
        if(v[i].nType == 0){
            A *p = (A*)(v[i].pObj);
            p->print();
        }else if(v[i].nType == 1){
            B *p = (B*)(v[i].pObj);
            p->print();
        }
    }
    return 0;
}