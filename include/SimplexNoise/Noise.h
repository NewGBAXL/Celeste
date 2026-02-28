#pragma once

#include <system/array.h>
#include <cstdint>

namespace SimplexNoise {

// Token: 0x02000002 RID: 2
class Noise : public System::Object
{
    typedef Noise ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static System::ArrayPtr<uint8_t> perm;
    
    static float Generate(float x);
    static float Generate(float x, float y);
    static float Generate(float x, float y, float z);
    
private:

    static int32_t FastFloor(float x);
    static int32_t Mod(int32_t x, int32_t m);
    static float grad(int32_t hash, float x);
    static float grad(int32_t hash, float x, float y);
    static float grad(int32_t hash, float x, float y, float z);
    static float grad(int32_t hash, float x, float y, float z, float t);
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace SimplexNoise


