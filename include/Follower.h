#pragma once

#include <system/shared_ptr.h>
#include <system/action.h>
#include <cstdint>

#include "Monocle/Component.h"
#include "EntityID.h"

namespace Celeste
{
class Leader;
} // namespace Celeste
namespace Monocle
{
class Component;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000338 RID: 824
class Follower : public Monocle::Component
{
    typedef Follower ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    bool get_HasLeader();
    int32_t get_FollowIndex();
    
    EntityID ParentEntityID;
    System::SharedPtr<Celeste::Leader> Leader;
    System::Action<> OnGainLeader;
    System::Action<> OnLoseLeader;
    bool PersistentFollow;
    float FollowDelay;
    float DelayTimer;
    bool MoveTowardsLeader;
    
    Follower(System::Action<> onGainLeader = nullptr, System::Action<> onLoseLeader = nullptr);
    Follower(EntityID entityID, System::Action<> onGainLeader = nullptr, System::Action<> onLoseLeader = nullptr);
    
    void Update() override;
    void OnLoseLeaderUtil();
    void OnGainLeaderUtil(System::SharedPtr<Celeste::Leader> leader);
    
protected:

    virtual ~Follower();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


