#pragma once

#include "Monocle/Sprite.h"

namespace Monocle
{
class Entity;
class Wiggler;
} // namespace Monocle
namespace System
{
class String;
} // namespace System

namespace Celeste {

// Token: 0x02000262 RID: 610
class OshiroSprite : public Monocle::Sprite
{
    typedef OshiroSprite ThisType;
    typedef Monocle::Sprite BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    bool AllowSpriteChanges;
    bool AllowTurnInvisible;
    
    OshiroSprite(int32_t facing);
    
    void _anonymous_method_0(System::SharedPtr<OshiroSprite> self, float f);
    void Added(System::SharedPtr<Monocle::Entity> entity) override;
    void Update() override;
    void Wiggle();
    void Pop(System::String name, bool flip);
    
protected:

    virtual ~OshiroSprite();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::Wiggler> wiggler;
    
};

} // namespace Celeste


