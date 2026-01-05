#ifndef SWAP_H
#define SWAP_H

class Swap{
private:
    int temp = 0;
    int a;
    int b;
public:
    Swap();
    Swap(int &a,int &b);
    void swap_f(int &a,int &b);
};
#endif