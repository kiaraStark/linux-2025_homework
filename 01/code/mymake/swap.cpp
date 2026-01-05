#include "swap.h"
void Swap::swap_f(int &a,int &b){
    temp = a;
    a = b;
    b = temp;
}