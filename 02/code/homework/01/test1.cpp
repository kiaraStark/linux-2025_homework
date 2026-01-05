#include <stdio.h>
#include "A.h"
int main(){
    A a(412);
    a.Serialize("data");
    A get = A::Deserialize("data");
    get.out();
    return 0;
}