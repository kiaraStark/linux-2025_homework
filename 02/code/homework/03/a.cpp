#include "A.h"
#include <iostream>
#include <fstream>
A::A(){
    
}
A::A(int iin){
    Ai = iin;
}

bool A::Serialize(FILE *fp){
    if(fp == NULL)
        return false;
    fwrite(&Ai, sizeof(int), 1, fp);
    return true;
}

bool A::Deserialize(FILE *fp){
    fread(&(this->Ai), sizeof(int), 1, fp);
    return true;
}

void A::print(){
    cout << "Ai = " << this->Ai << endl;
}