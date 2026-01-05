#include "B.h"
#include <iostream>
#include <cstring>

B::B(){
    
}
B::B(int iin,int jin){
    Bi = iin;
    Bj = jin;
}

bool B::Serialize(FILE *fp){
    if(fp == NULL)
            return false;
    fwrite(&Bi, sizeof(int), 1, fp);
    fwrite(&Bj, sizeof(int), 1, fp);
    return true;
}

bool B::Deserialize(FILE *fp){
    fread(&(this->Bi), sizeof(int), 1, fp);
    fread(&(this->Bj), sizeof(int), 1, fp);
    return true;
}

void B::print(){
    cout << "Bi = " << this->Bi << ",";
    cout << "Bj = " << this->Bj << endl;
}