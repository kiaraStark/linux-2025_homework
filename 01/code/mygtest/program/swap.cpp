#include "swap.h"
void Swap::swap_f(int &a,int &b){
    temp = a;
    a = b;
    b = temp;
}
Swap::Swap(int &a,int &b): a(a), b(b) {
    temp = a;
    a = b;
    b = temp;
}
Swap::Swap(){
    
}