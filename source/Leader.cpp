#include "Leader.h"

#include <system/math.h>
#include <system/collections/ienumerator.h>

#include "Tags.h"
#include "Strawberry.h"
#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/BitTag.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(756835314u, ::Celeste::Leader, ThisTypeBaseTypesInfo);

const int32_t Leader::MaxPastPoints = 350;
System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Strawberry>>> Leader::storedBerries;
System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>> Leader::storedOffsets;

Leader::Leader() : Component(true, false)
    , Followers(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Follower>>>())
    , PastPoints(System::MakeObject<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>>())
{
}

Leader::Leader(Microsoft::Xna::Framework::Vector2 position) : Component(true, false)
    , Followers(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Follower>>>())
    , PastPoints(System::MakeObject<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>>())
{
    this->Position = position;
}

void Leader::GainFollower(System::SharedPtr<Follower> follower)
{
    this->Followers->Add(follower);
    follower->OnGainLeaderUtil(System::MakeSharedPtr(this));
}

void Leader::LoseFollower(System::SharedPtr<Follower> follower)
{
    this->Followers->Remove(follower);
    follower->OnLoseLeaderUtil();
}

void Leader::LoseFollowers()
{
    
    {
        auto follower_enumerator = (this->Followers)->GetEnumerator();
        while (follower_enumerator->MoveNext())
        {
            auto&& follower = follower_enumerator->get_Current();
            
            follower->OnLoseLeaderUtil();
        }
    }
    this->Followers->Clear();
}

void Leader::Update()
{
    Microsoft::Xna::Framework::Vector2 vector = Monocle::Component::get_Entity()->Position + this->Position;
    if (Monocle::Component::get_Scene()->OnInterval(0.02f) && (this->PastPoints->get_Count() == 0 || (vector - this->PastPoints->idx_get(0)).Length() >= 3.f))
    {
        this->PastPoints->Insert(0, vector);
        if (this->PastPoints->get_Count() > 350)
        {
            this->PastPoints->RemoveAt(this->PastPoints->get_Count() - 1);
        }
    }
    int32_t num = 5;
    
    {
        auto follower_enumerator = (this->Followers)->GetEnumerator();
        while (follower_enumerator->MoveNext())
        {
            auto&& follower = follower_enumerator->get_Current();
            
            if (num >= this->PastPoints->get_Count())
            {
                break;
            }
            Microsoft::Xna::Framework::Vector2 value = this->PastPoints->idx_get(num);
            if (follower->DelayTimer <= 0.f && follower->MoveTowardsLeader)
            {
                follower->get_Entity()->Position = follower->get_Entity()->Position + (value - follower->get_Entity()->Position) * (1.f - (float)System::Math::Pow(0.009999999776482582, (double)Engine::get_DeltaTime()));
            }
            num += 5;
        }
    }
}

void Leader::TransferFollowers()
{
    for (int32_t i = 0; i < this->Followers->get_Count(); i++)
    {
        System::SharedPtr<Follower> follower = this->Followers->idx_get(i);
        if (!follower->get_Entity()->TagCheck(BitTag::to_Int32(Tags::Persistent)))
        {
            this->LoseFollower(follower);
            i--;
        }
    }
}

void Leader::StoreStrawberries(System::SharedPtr<Leader> leader)
{
    Leader::storedBerries = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Strawberry>>>();
    Leader::storedOffsets = System::MakeObject<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>>();
    
    {
        auto follower_enumerator = (leader->Followers)->GetEnumerator();
        while (follower_enumerator->MoveNext())
        {
            auto&& follower = follower_enumerator->get_Current();
            
            if (System::ObjectExt::Is<Strawberry>(follower->get_Entity()))
            {
                Leader::storedBerries->Add(System::AsCast<Celeste::Strawberry>(follower->get_Entity()));
                Leader::storedOffsets->Add(follower->get_Entity()->Position - leader->get_Entity()->Position);
            }
        }
    }
    
    {
        auto strawberry_enumerator = (Leader::storedBerries)->GetEnumerator();
        while (strawberry_enumerator->MoveNext())
        {
            auto&& strawberry = strawberry_enumerator->get_Current();
            
            leader->Followers->Remove(strawberry->Follower);
            strawberry->Follower->Leader.reset();
            strawberry->AddTag(BitTag::to_Int32(Tags::Global));
        }
    }
}

void Leader::RestoreStrawberries(System::SharedPtr<Leader> leader)
{
    leader->PastPoints->Clear();
    for (int32_t i = 0; i < Leader::storedBerries->get_Count(); i++)
    {
        System::SharedPtr<Strawberry> strawberry = Leader::storedBerries->idx_get(i);
        leader->GainFollower(strawberry->Follower);
        strawberry->Position = leader->get_Entity()->Position + Leader::storedOffsets->idx_get(i);
        strawberry->RemoveTag(BitTag::to_Int32(Tags::Global));
    }
}

Leader::~Leader()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Leader::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::Leader::Followers", this->Followers);
    result.Add("Celeste::Leader::PastPoints", this->PastPoints);
    result.Add("Celeste::Leader::Position", this->Position);
}
#endif

} // namespace Celeste
