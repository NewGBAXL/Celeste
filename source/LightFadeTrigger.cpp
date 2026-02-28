#include "LightFadeTrigger.h"

#include <system/scope_guard.h>

#include "Tags.h"
#include "Session.h"
#include "Player.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "Monocle/BitTag.h"
#include "Level.h"
#include "EntityData.h"

namespace Celeste {

RTTI_INFO_IMPL_HASH(1823618287u, ::Celeste::LightFadeTrigger, ThisTypeBaseTypesInfo);

LightFadeTrigger::LightFadeTrigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Trigger(data, offset), LightAddFrom(0), LightAddTo(0), PositionMode(((Celeste::Trigger::PositionModes)0))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::AddTag(Monocle::BitTag::to_Int32(Tags::TransitionUpdate));
    this->LightAddFrom = data->Float(u"lightAddFrom", 0.f);
    this->LightAddTo = data->Float(u"lightAddTo", 0.f);
    this->PositionMode = data->Enum<Trigger::PositionModes>(u"positionMode", Celeste::Trigger::PositionModes::NoEffect);
}

void LightFadeTrigger::OnStay(System::SharedPtr<Player> player)
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Celeste::Trigger::get_Scene());
    System::SharedPtr<Session> session = level->Session;
    float num = this->LightAddFrom + (this->LightAddTo - this->LightAddFrom) * Microsoft::Xna::Framework::MathHelper::Clamp(Celeste::Trigger::GetPositionLerp(player, this->PositionMode), 0.f, 1.f);
    session->LightingAlphaAdd = num;
    level->Lighting->Alpha = level->BaseLightingAlpha + num;
}

LightFadeTrigger::~LightFadeTrigger()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void LightFadeTrigger::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Trigger::GetSharedMembers(result);
    
    result.Add("Celeste::LightFadeTrigger::PositionMode", this->PositionMode);
}
#endif

} // namespace Celeste
