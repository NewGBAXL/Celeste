#pragma once

#include "Trigger.h"

namespace Celeste
{
class EntityData;
class Follower;
class Player;
} // namespace Celeste
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x020001D1 RID: 465
class DetachStrawberryTrigger : public Trigger
{
    typedef DetachStrawberryTrigger ThisType;
    typedef Trigger BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Microsoft::Xna::Framework::Vector2 Target;
    bool Global;
    
    DetachStrawberryTrigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void OnEnter(System::SharedPtr<Player> player) override;
    
protected:

    virtual ~DetachStrawberryTrigger();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<System::Collections::IEnumerator> DetatchFollower(System::SharedPtr<Follower> follower);
    
};

} // namespace Celeste


