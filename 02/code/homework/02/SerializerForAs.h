#ifndef SERIALIZERFORAS_H
#define SERIALIZERFORAS_H
#include <vector>
#include "A.h"
class SerializerForAs{
public:
    static int Serialize(const char* ptr,std::vector<A*> &vin);
    static int Deserialize(const char* ptr,std::vector<A*> &vout);
};
#endif