#include "SpaceController.h"

#include <system/object.h>

#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Level.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3605005369u, ::Celeste::SpaceController, ThisTypeBaseTypesInfo);

void SpaceController::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    this->level = Monocle::Entity::SceneAs<System::SharedPtr<Level> >();
}

void SpaceController::Update()
{
    Monocle::Entity::Update();
    System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity != nullptr)
    {
        if (entity->get_Top() > this->level->Camera->Bottom + 12.f)
        {
            entity->set_Bottom(this->level->Camera->Top - 4.f);
            return;
        }
        if (entity->get_Bottom() < this->level->Camera->Top - 4.f)
        {
            entity->set_Top(this->level->Camera->Bottom + 12.f);
        }
    }
}

SpaceController::~SpaceController()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void SpaceController::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::SpaceController::level", this->level);
}
#endif

} // namespace Celeste
