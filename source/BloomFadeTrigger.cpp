#include "BloomFadeTrigger.h"

#include <system/scope_guard.h>
#include <system/object_ext.h>

#include "Session.h"
#include "Player.h"
#include "Monocle/Scene.h"
#include "Level.h"
#include "EntityData.h"
#include "AreaData.h"

namespace Celeste {

RTTI_INFO_IMPL_HASH(2794821314u, ::Celeste::BloomFadeTrigger, ThisTypeBaseTypesInfo);

BloomFadeTrigger::BloomFadeTrigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Trigger(data, offset), BloomAddFrom(0), BloomAddTo(0), PositionMode(((Celeste::Trigger::PositionModes)0))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->BloomAddFrom = data->Float(u"bloomAddFrom", 0.f);
    this->BloomAddTo = data->Float(u"bloomAddTo", 0.f);
    this->PositionMode = data->Enum<Trigger::PositionModes>(u"positionMode", Celeste::Trigger::PositionModes::NoEffect);
}

void BloomFadeTrigger::OnStay(System::SharedPtr<Player> player)
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Celeste::Trigger::get_Scene());
    System::SharedPtr<Session> session = level->Session;
    float num = this->BloomAddFrom + (this->BloomAddTo - this->BloomAddFrom) * Microsoft::Xna::Framework::MathHelper::Clamp(Celeste::Trigger::GetPositionLerp(player, this->PositionMode), 0.f, 1.f);
    session->BloomBaseAdd = num;
    level->Bloom->Base = AreaData::Get(level)->BloomBase + num;
}

BloomFadeTrigger::~BloomFadeTrigger()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void BloomFadeTrigger::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Trigger::GetSharedMembers(result);
    
    result.Add("Celeste::BloomFadeTrigger::PositionMode", this->PositionMode);
}
#endif

} // namespace Celeste
