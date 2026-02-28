#include "Follower.h"

#include <system/collections/list.h>

#include "Tags.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/BitTag.h"
#include "Leader.h"

namespace System
{
template <typename> class SmartPtr;
} // namespace System


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(150168967u, ::Celeste::Follower, ThisTypeBaseTypesInfo);

bool Follower::get_HasLeader()
{
    return this->Leader != nullptr;
}

int32_t Follower::get_FollowIndex()
{
    if (this->Leader == nullptr)
    {
        return -1;
    }
    return this->Leader->Followers->IndexOf(System::MakeSharedPtr(this));
}

Follower::Follower(System::Action<> onGainLeader /* = nullptr*/, System::Action<> onLoseLeader /* = nullptr*/)
    : Component(true, false), PersistentFollow(true), FollowDelay(0.5f), DelayTimer(0), MoveTowardsLeader(true)
{
    this->OnGainLeader = onGainLeader;
    this->OnLoseLeader = onLoseLeader;
}

Follower::Follower(EntityID entityID, System::Action<> onGainLeader /* = nullptr*/, System::Action<> onLoseLeader /* = nullptr*/)
    : Component(true, false), PersistentFollow(true), FollowDelay(0.5f), DelayTimer(0), MoveTowardsLeader(true)
{
    this->ParentEntityID = entityID;
    this->OnGainLeader = onGainLeader;
    this->OnLoseLeader = onLoseLeader;
}

void Follower::Update()
{
    Monocle::Component::Update();
    if (this->DelayTimer > 0.f)
    {
        this->DelayTimer -= Engine::get_DeltaTime();
    }
}

void Follower::OnLoseLeaderUtil()
{
    if (this->PersistentFollow)
    {
        Monocle::Component::get_Entity()->RemoveTag(BitTag::to_Int32(Tags::Persistent));
    }
    this->Leader.reset();
    if (this->OnLoseLeader != nullptr)
    {
        this->OnLoseLeader();
    }
}

void Follower::OnGainLeaderUtil(System::SharedPtr<Celeste::Leader> leader)
{
    if (this->PersistentFollow)
    {
        Monocle::Component::get_Entity()->AddTag(BitTag::to_Int32(Tags::Persistent));
    }
    this->Leader = leader;
    this->DelayTimer = this->FollowDelay;
    if (this->OnGainLeader != nullptr)
    {
        this->OnGainLeader();
    }
}

Follower::~Follower()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Follower::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::Follower::ParentEntityID", this->ParentEntityID);
    result.Add("Celeste::Follower::Leader", this->Leader);
    result.Add("Celeste::Follower::OnGainLeader", this->OnGainLeader);
    result.Add("Celeste::Follower::OnLoseLeader", this->OnLoseLeader);
}
#endif

} // namespace Celeste
