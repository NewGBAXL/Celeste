#pragma once

#include <system/nullable.h>
#include <system/action.h>

#include "Monocle/Component.h"

namespace Monocle
{
class Component;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000156 RID: 342
class DeathEffect : public Monocle::Component
{
    typedef DeathEffect ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Microsoft::Xna::Framework::Vector2 Position;
    Microsoft::Xna::Framework::Color Color;
    float Percent;
    float Duration;
    System::Action<float> OnUpdate;
    System::Action<> OnEnd;
    
    DeathEffect(Microsoft::Xna::Framework::Color color, System::Nullable<Microsoft::Xna::Framework::Vector2> offset = nullptr);
    
    void Update() override;
    void Render() override;
    static void Draw(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, float ease);
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


