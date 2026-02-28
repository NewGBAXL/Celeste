#include "BirdPathTrigger.h"

#include <system/object.h>

#include "Player.h"
#include "Monocle/Scene.h"
#include "Monocle/EntityList.h"
#include "Monocle/Entity.h"
#include "EntityData.h"
#include "BirdPath.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1559896241u, ::Celeste::BirdPathTrigger, ThisTypeBaseTypesInfo);

BirdPathTrigger::BirdPathTrigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Trigger(data, offset), triggered(false)
{
}

void BirdPathTrigger::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Awake(scene);
    System::SharedPtr<BirdPath> birdPath = Celeste::Trigger::get_Scene()->get_Entities()->FindFirst<System::SharedPtr<BirdPath> >();
    if (birdPath != nullptr)
    {
        this->bird = birdPath;
        this->bird->WaitForTrigger();
        return;
    }
    Monocle::Entity::RemoveSelf();
}

void BirdPathTrigger::OnEnter(System::SharedPtr<Player> player)
{
    Celeste::Trigger::OnEnter(player);
    if (!this->triggered)
    {
        this->bird->Trigger();
        this->triggered = true;
    }
}

BirdPathTrigger::~BirdPathTrigger()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void BirdPathTrigger::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Trigger::GetSharedMembers(result);
    
    result.Add("Celeste::BirdPathTrigger::bird", this->bird);
}
#endif

} // namespace Celeste
