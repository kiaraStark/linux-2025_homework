#include "SerializerForAs.h"
#include <stdio.h>
int SerializerForAs::Serialize(const char* inptr,vector<A*> &vin){
    FILE* fp = fopen(inptr,"w+");
    for(int i = 0; i < vin.size(); i++){
        fwrite(vin[i],sizeof(int),1,fp);
    }
    fclose(fp);
    return 1;
}

int SerializerForAs::Deserialize(const char* outptr,vector<A*> &vout){
    FILE* fp = fopen(outptr,"r");
    for(int i=0; i < vout.size(); i++){
        fread(vout[i],sizeof(int),1,fp);
    }
    fclose(fp);
    return 1;
}