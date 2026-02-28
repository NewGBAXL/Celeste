#include "ChangeRespawnTrigger.h"

#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/nullable.h>
#include <system/array.h>
#include <cstdint>

#include "Solid.h"
#include "Session.h"
#include "Player.h"
#include "Monocle/Scene.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Entity.h"
#include "Monocle/Collider.h"
#include "Level.h"
#include "FloatySpaceBlock.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3616493769u, ::Celeste::ChangeRespawnTrigger, ThisTypeBaseTypesInfo);

ChangeRespawnTrigger::ChangeRespawnTrigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Trigger(data, offset)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Celeste::Trigger::set_Collider(System::MakeObject<Hitbox>((float)data->Width, (float)data->Height, 0.f, 0.f));
    if (data->Nodes != nullptr && data->Nodes->get_Length() != 0)
    {
        this->Target = data->Nodes[0] + offset;
    }
    else
    {
        this->Target = Celeste::Trigger::get_Center();
    }
    this->Visible = (this->Active = false);
}

void ChangeRespawnTrigger::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    this->Target = Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->GetSpawnPoint(this->Target);
}

void ChangeRespawnTrigger::OnEnter(System::SharedPtr<Player> player)
{
    Celeste::Trigger::OnEnter(player);
    System::SharedPtr<Session> session = (System::AsCast<Celeste::Level>(Celeste::Trigger::get_Scene()))->Session;
    if (this->SolidCheck() && (session->RespawnPoint == nullptr || session->RespawnPoint.get_Value() != this->Target))
    {
        session->HitCheckpoint = true;
        session->RespawnPoint = System::Nullable<Microsoft::Xna::Framework::Vector2>(this->Target);
        session->UpdateLevelStartDashes();
    }
}

bool ChangeRespawnTrigger::SolidCheck()
{
    Microsoft::Xna::Framework::Vector2 point = this->Target + Microsoft::Xna::Framework::Vector2::get_UnitY() * -4.f;
    return !Celeste::Trigger::get_Scene()->CollideCheck<System::SharedPtr<Solid> >(point) || Celeste::Trigger::get_Scene()->CollideCheck<System::SharedPtr<FloatySpaceBlock> >(point);
}

ChangeRespawnTrigger::~ChangeRespawnTrigger()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void ChangeRespawnTrigger::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Trigger::GetSharedMembers(result);
    
    result.Add("Celeste::ChangeRespawnTrigger::Target", this->Target);
}
#endif

} // namespace Celeste
