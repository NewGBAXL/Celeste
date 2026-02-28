#include "AmbienceParamTrigger.h"

#include <system/scope_guard.h>
#include <system/object_ext.h>

#include "Player.h"
#include "Monocle/Scene.h"
#include "Monocle/Calc.h"
#include "Level.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1163902706u, ::Celeste::AmbienceParamTrigger, ThisTypeBaseTypesInfo);

AmbienceParamTrigger::AmbienceParamTrigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Trigger(data, offset), From(0), To(0), PositionMode(((Celeste::Trigger::PositionModes)0))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Parameter = data->Attr(u"parameter", u"");
    this->From = data->Float(u"from", 0.f);
    this->To = data->Float(u"to", 0.f);
    this->PositionMode = data->Enum<Trigger::PositionModes>(u"direction", Celeste::Trigger::PositionModes::NoEffect);
}

void AmbienceParamTrigger::OnStay(System::SharedPtr<Player> player)
{
    float value = Calc::ClampedMap(Celeste::Trigger::GetPositionLerp(player, this->PositionMode), 0.f, 1.f, this->From, this->To);
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Celeste::Trigger::get_Scene());
    level->Session->Audio->Ambience->Param(this->Parameter, value);
    level->Session->Audio->Apply(false);
}

AmbienceParamTrigger::~AmbienceParamTrigger()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void AmbienceParamTrigger::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Trigger::GetSharedMembers(result);
    
    result.Add("Celeste::AmbienceParamTrigger::PositionMode", this->PositionMode);
}
#endif

} // namespace Celeste
