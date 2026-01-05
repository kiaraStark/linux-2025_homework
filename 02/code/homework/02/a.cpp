#include "A.h"
#include <iostream>
#include <fstream>
A::A(){
    
}
A::A(int iin){
    i = iin;
}

int A::Serialize(const char* pBuffer){
    ofstream *in = new ofstream(pBuffer);
    in->write((char*)this,sizeof(this));
    in->close();
    delete in;
    return 1;
}

A A::Deserialize(const char* pBuffer){
    char buf[1000];
    ifstream out(pBuffer);
    out >> buf;
    A *a = (A*)buf;
    out.close();
    return(*a);
}

void A::out(){
    cout << "i = " << this->i << endl;
}