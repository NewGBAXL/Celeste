#pragma once

#include "Monocle/Component.h"

namespace Monocle
{
class Component;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000336 RID: 822
class BloomPoint : public Monocle::Component
{
    typedef BloomPoint ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    float get_X();
    void set_X(float value);
    float get_Y();
    void set_Y(float value);
    
    Microsoft::Xna::Framework::Vector2 Position;
    float Alpha;
    float Radius;
    
    BloomPoint(float alpha, float radius);
    BloomPoint(Microsoft::Xna::Framework::Vector2 position, float alpha, float radius);
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


