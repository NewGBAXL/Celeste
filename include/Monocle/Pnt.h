#pragma once

#include <system/string.h>
#include <cstdint>

namespace Monocle {

// Token: 0x02000130 RID: 304
class Pnt : public System::Object, public System::Details::BoxableObjectBase
{
    typedef Pnt ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
    friend bool operator ==(Pnt a, Pnt b);
    friend bool operator !=(Pnt a, Pnt b);
    friend Pnt operator +(Pnt a, Pnt b);
    friend Pnt operator -(Pnt a, Pnt b);
    friend Pnt operator *(Pnt a, Pnt b);
    friend Pnt operator /(Pnt a, Pnt b);
    friend Pnt operator %(Pnt a, Pnt b);
    friend bool operator ==(Pnt a, int32_t b);
    friend bool operator !=(Pnt a, int32_t b);
    friend Pnt operator +(Pnt a, int32_t b);
    friend Pnt operator -(Pnt a, int32_t b);
    friend Pnt operator *(Pnt a, int32_t b);
    friend Pnt operator /(Pnt a, int32_t b);
    friend Pnt operator %(Pnt a, int32_t b);
    
public:

    static Pnt Zero;
    static Pnt UnitX;
    static Pnt UnitY;
    static Pnt One;
    int32_t X;
    int32_t Y;
    
    Pnt(int32_t x, int32_t y);
    
    bool Equals(System::SharedPtr<System::Object> obj) override;
    int32_t GetHashCode() const override;
    
    Pnt();
    
    System::String ToString() const override;
    
private:

    System::String ToString_NonConst();
    
};

bool operator ==(Pnt a, Pnt b);
bool operator !=(Pnt a, Pnt b);
Pnt operator +(Pnt a, Pnt b);
Pnt operator -(Pnt a, Pnt b);
Pnt operator *(Pnt a, Pnt b);
Pnt operator /(Pnt a, Pnt b);
Pnt operator %(Pnt a, Pnt b);
bool operator ==(Pnt a, int32_t b);
bool operator !=(Pnt a, int32_t b);
Pnt operator +(Pnt a, int32_t b);
Pnt operator -(Pnt a, int32_t b);
Pnt operator *(Pnt a, int32_t b);
Pnt operator /(Pnt a, int32_t b);
Pnt operator %(Pnt a, int32_t b);

} // namespace Monocle


