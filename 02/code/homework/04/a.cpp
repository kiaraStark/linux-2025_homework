#include "A.h"
#include <iostream>
#include <fstream>
A::A(){
    
}
A::A(int iin){
    Ai = iin;
}
bool A::GetType(int& type){
    type = 0;
    return true;
}

bool A::Serialize(FILE *fp){
    if(fp == NULL)
        return false;
    fwrite(&Ai, sizeof(int), 1, fp);
    return true;
}
IBase* A::Deserialize(FILE *fp){
    A* apointer = new A();
    fread(&(apointer->Ai), sizeof(int), 1, fp);
    return apointer;
}

void A::print(){
    std::cout << "Ai = " << this->Ai << std::endl;
}