#include "SerializerForAll.h"
#include <stdio.h>
bool SerializerForAll::Serialize(const char* inptr,std::vector<IBase*> &vin){
    FILE* fp = fopen(inptr,"wb+");
    if(!fp) return false;
    for(int i = 0; i < vin.size(); i++){
        int type;
        vin[i]->GetType(type);
        fwrite(&type,sizeof(int),1,fp);//写入需要序列化的类型
        vin[i]->Serialize(fp);//写入数据
        // [0][100]
        //  ↑   ↑
        // 类型  数据
    }
    fclose(fp);
    return true;
}

bool SerializerForAll::Deserialize(const char* outptr,std::vector<IBase*> &vout){
    FILE* fp = fopen(outptr,"rb+");
    if(!fp) return false;
    for(;;){//一直读
        int typeinit = -1;
        size_t readtype = fread(&typeinit,sizeof(int), 1, fp);//读取内存里序列化的第一个值类型
        if(readtype != 1) break;
        for(int i = 0; i < myvector.size(); i++){
            int vouttype;
            myvector[i]->GetType(vouttype);//在vout注册容器里找对应类型
            if(vouttype == typeinit){//类型匹配，反序列化
                IBase* p = myvector[i]->Deserialize(fp);
                if(p != NULL) vout.push_back(p);
            }
            if(readtype == 0)
                break;
        }
    }   
    fclose(fp);
    return true;
}

void SerializerForAll::Register(IBase* num){
    myvector.push_back(num);
}