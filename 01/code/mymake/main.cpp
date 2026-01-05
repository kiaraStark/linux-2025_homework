#include <stdio.h>
#include <iostream>
#include "swap.h"
using namespace std;
int main(){
    int a = 5;
    int b = 7;
    cout <<"a = "<< a <<endl;
    cout <<"b = "<< b <<endl;
    Swap swap;
    swap.swap_f(a,b);
    cout <<"a = "<< a <<endl;
    cout <<"b = "<< b <<endl;
    return 0;
}