#include "B.h"
#include <iostream>
#include <cstring>

B::B(){
    
}
B::B(int iin,int jin){
    Bi = iin;
    Bj = jin;
}

bool B::GetType(int& type){
    type = 1;
    return true;
}

bool B::Serialize(FILE *fp){
    if(fp == NULL)
            return false;
    fwrite(&Bi, sizeof(int), 1, fp);
    fwrite(&Bj, sizeof(int), 1, fp);
    return true;
}

IBase* B::Deserialize(FILE *fp){
    B* bpointer = new B();
    fread(&(bpointer->Bi), sizeof(int), 1, fp);
    fread(&(bpointer->Bj), sizeof(int), 1, fp);
    return bpointer;
}

void B::print(){
    std::cout << "Bi = " << this->Bi << ",";
    std::cout << "Bj = " << this->Bj << std::endl;
}