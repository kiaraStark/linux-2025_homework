#ifndef SERIALIZERFORALL_H
#define SERIALIZERFORALL_H
#include <vector>
#include "IBase.h"
struct Serialized{
    int nType;
    void *pObj;
};
class SerializerForAll{
public:
    bool Serialize(const char* inptr,std::vector<IBase*> &vin);
    bool Deserialize(const char* outptr,std::vector<IBase*> &vout);
    void Register(IBase *pSerialized);
private:
    std::vector<IBase*> myvector;
};
#endif