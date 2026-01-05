#include <stdio.h>
#include "A.h"
#include "SerializerForAs.h"
#include <vector>
int main(){
    A a1(412);
    A a2(1126);
    A a3;
    A a4;

    vector<A*> vin;
    vector<A*> vout;

    vin.push_back(&a1);
    vin.push_back(&a2);
    vout.push_back(&a3);
    vout.push_back(&a4);

    SerializerForAs::Serialize("data",vin);
    SerializerForAs::Deserialize("data",vout);

    a3.out();
    a4.out();
    
    return 0;
}