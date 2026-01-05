#ifndef SERIALIZERFORALL_H
#define SERIALIZERFORALL_H
#include <vector>
#include "A.h"
#include "B.h"
struct Serialized{
    int nType;
    void *pObj;
};
class SerializerForAll{
public:
    static bool Serialize(const char* inptr,std::vector<Serialized> &vin);
    static int Deserialize(const char* outptr,vector<Serialized> &vout);
};
#endif