#include "ClimbBlocker.h"

#include <system/object_ext.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>

#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(283985774u, ::Celeste::ClimbBlocker, ThisTypeBaseTypesInfo);

ClimbBlocker::ClimbBlocker(bool edge) : Component(false, false), Blocking(true), Edge(false)
{
    this->Edge = edge;
}

bool ClimbBlocker::Check(System::SharedPtr<Monocle::Scene> scene, System::SharedPtr<Monocle::Entity> entity, Microsoft::Xna::Framework::Vector2 at)
{
    Microsoft::Xna::Framework::Vector2 position = entity->Position;
    entity->Position = at;
    bool result = ClimbBlocker::Check(scene, entity);
    entity->Position = position;
    return result;
}

bool ClimbBlocker::Check(System::SharedPtr<Monocle::Scene> scene, System::SharedPtr<Monocle::Entity> entity)
{
    
    {
        auto component_enumerator = (scene->get_Tracker()->GetComponents<System::SharedPtr<ClimbBlocker> >())->GetEnumerator();
        while (component_enumerator->MoveNext())
        {
            auto&& component = component_enumerator->get_Current();
            
            System::SharedPtr<ClimbBlocker> climbBlocker = System::ExplicitCast<Celeste::ClimbBlocker>(component);
            if (climbBlocker->Blocking && entity->CollideCheck(climbBlocker->get_Entity()))
            {
                return true;
            }
        }
    }
    return false;
}

bool ClimbBlocker::EdgeCheck(System::SharedPtr<Monocle::Scene> scene, System::SharedPtr<Monocle::Entity> entity, int32_t dir)
{
    
    {
        auto component_enumerator = (scene->get_Tracker()->GetComponents<System::SharedPtr<ClimbBlocker> >())->GetEnumerator();
        while (component_enumerator->MoveNext())
        {
            auto&& component = component_enumerator->get_Current();
            
            System::SharedPtr<ClimbBlocker> climbBlocker = System::ExplicitCast<Celeste::ClimbBlocker>(component);
            if (climbBlocker->Blocking && climbBlocker->Edge && entity->CollideCheck(climbBlocker->get_Entity(), entity->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)dir))
            {
                return true;
            }
        }
    }
    return false;
}

} // namespace Celeste
