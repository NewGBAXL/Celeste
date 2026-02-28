#pragma once

#include "Monocle/Entity.h"

namespace Monocle
{
class Entity;
} // namespace Monocle

namespace Celeste {

// Token: 0x020001BE RID: 446
class BackgroundFadeIn : public Monocle::Entity
{
    typedef BackgroundFadeIn ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Microsoft::Xna::Framework::Color Color;
    float Duration;
    float Delay;
    float Percent;
    
    BackgroundFadeIn(Microsoft::Xna::Framework::Color color, float delay, float duration);
    
    void Update() override;
    void Render() override;
    
protected:

    virtual ~BackgroundFadeIn();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


