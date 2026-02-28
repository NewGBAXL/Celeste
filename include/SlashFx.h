#pragma once

#include "Monocle/Entity.h"

namespace Monocle
{
class Entity;
class Sprite;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200038F RID: 911
class SlashFx : public Monocle::Entity
{
    typedef SlashFx ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<Monocle::Sprite> Sprite;
    Microsoft::Xna::Framework::Vector2 Direction;
    
    void _anonymous_method_0(System::SharedPtr<SlashFx> self, System::String anim);
    
    SlashFx();
    
    void Update() override;
    static System::SharedPtr<SlashFx> Burst(Microsoft::Xna::Framework::Vector2 position, float direction);
    
protected:

    virtual ~SlashFx();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


