#pragma once

#include <system/string.h>

#include "Monocle/Component.h"

namespace Monocle
{
class Component;
class Entity;
class Wiggler;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000153 RID: 339
class BadelineAutoAnimator : public Monocle::Component
{
    typedef BadelineAutoAnimator ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    bool Enabled;
    
    BadelineAutoAnimator();
    
    void _anonymous_method_0(System::SharedPtr<BadelineAutoAnimator> self, float f);
    void Added(System::SharedPtr<Monocle::Entity> entity) override;
    void Removed(System::SharedPtr<Monocle::Entity> entity) override;
    void SetReturnToAnimation(System::String anim);
    void Update() override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::String lastAnimation;
    bool wasSyncingSprite;
    System::SharedPtr<Monocle::Wiggler> pop;
    
};

} // namespace Celeste


