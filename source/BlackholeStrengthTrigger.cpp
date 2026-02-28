#include "BlackholeStrengthTrigger.h"

#include <system/scope_guard.h>
#include <system/object_ext.h>

#include "Player.h"
#include "Monocle/Scene.h"
#include "Level.h"
#include "EntityData.h"

namespace Celeste {

RTTI_INFO_IMPL_HASH(3931826017u, ::Celeste::BlackholeStrengthTrigger, ThisTypeBaseTypesInfo);

BlackholeStrengthTrigger::BlackholeStrengthTrigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Trigger(data, offset), strength(((Celeste::BlackholeBG::Strengths)0))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->strength = data->Enum<BlackholeBG::Strengths>(u"strength", Celeste::BlackholeBG::Strengths::Mild);
}

void BlackholeStrengthTrigger::OnEnter(System::SharedPtr<Player> player)
{
    Celeste::Trigger::OnEnter(player);
    System::SharedPtr<BlackholeBG> blackholeBG = (System::AsCast<Celeste::Level>(Celeste::Trigger::get_Scene()))->Background->Get<System::SharedPtr<BlackholeBG> >();
    if (blackholeBG != nullptr)
    {
        blackholeBG->NextStrength(System::AsCast<Celeste::Level>(Celeste::Trigger::get_Scene()), this->strength);
    }
}

BlackholeStrengthTrigger::~BlackholeStrengthTrigger()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void BlackholeStrengthTrigger::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Trigger::GetSharedMembers(result);
    
    result.Add("Celeste::BlackholeStrengthTrigger::strength", this->strength);
}
#endif

} // namespace Celeste
