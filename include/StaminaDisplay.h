#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Component.h"

namespace Celeste
{
class Level;
class Player;
} // namespace Celeste
namespace Monocle
{
class Component;
class Entity;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000322 RID: 802
class StaminaDisplay : public Monocle::Component
{
    typedef StaminaDisplay ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    StaminaDisplay();
    
    void Added(System::SharedPtr<Monocle::Entity> entity) override;
    void Update() override;
    void RenderHUD();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Player> player;
    float drawStamina;
    float displayTimer;
    System::SharedPtr<Level> level;
    
};

} // namespace Celeste


