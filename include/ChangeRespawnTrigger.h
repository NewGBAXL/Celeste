#pragma once

#include "Trigger.h"

namespace Celeste
{
class EntityData;
class Player;
} // namespace Celeste
namespace Monocle
{
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200022C RID: 556
class ChangeRespawnTrigger : public Trigger
{
    typedef ChangeRespawnTrigger ThisType;
    typedef Trigger BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Microsoft::Xna::Framework::Vector2 Target;
    
    ChangeRespawnTrigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void OnEnter(System::SharedPtr<Player> player) override;
    
protected:

    virtual ~ChangeRespawnTrigger();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool SolidCheck();
    
};

} // namespace Celeste


