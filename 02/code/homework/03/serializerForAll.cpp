#include "SerializerForAll.h"
#include <stdio.h>

bool SerializerForAll::Serialize(const char* inptr,vector<Serialized> &vin){
    FILE* fp = fopen(inptr,"w+");
    if(!fp) return false;
    for(int i = 0; i < vin.size(); i++){
        fwrite(&vin[i],sizeof(int),1,fp);
        if(0  == vin[i].nType){
            A *p = (A*)(vin[i].pObj);
            p->Serialize(fp);
        }else if(1 == vin[i].nType){
            B *p = (B*)(vin[i].pObj);
            p->Serialize(fp);
        }
    }
    fclose(fp);
    return 1;
}

int SerializerForAll::Deserialize(const char* outptr,vector<Serialized> &vout){
    FILE* fp = fopen(outptr,"r+");
    for(;;){
        int nType;
        int r = fread(&nType, sizeof(int), 1, fp);
        if(r == -1 || r == 0) break;
        if(0 == nType){
            A *a = new A();
            a->Deserialize(fp);
            Serialized s;
            s.nType = 0;
            s.pObj = a;
            vout.push_back(s);
        }else if(1 == nType){
            B *b= new B();
            b->Deserialize(fp);
            Serialized s;
            s.nType = 1;
            s.pObj = b;
            vout.push_back(s);
        }

    }
    fclose(fp);
    return 1;
}