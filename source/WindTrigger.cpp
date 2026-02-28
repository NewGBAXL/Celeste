#include "WindTrigger.h"

#include <system/string.h>
#include <system/scope_guard.h>

#include "Player.h"
#include "Monocle/Scene.h"
#include "Monocle/EntityList.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1243759111u, ::Celeste::WindTrigger, ThisTypeBaseTypesInfo);

WindTrigger::WindTrigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Trigger(data, offset), Pattern(((Celeste::WindController::Patterns)0))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Pattern = data->Enum<WindController::Patterns>(u"pattern", Celeste::WindController::Patterns::None);
}

void WindTrigger::OnEnter(System::SharedPtr<Player> player)
{
    Celeste::Trigger::OnEnter(player);
    System::SharedPtr<WindController> windController = Celeste::Trigger::get_Scene()->get_Entities()->FindFirst<System::SharedPtr<WindController> >();
    if (windController == nullptr)
    {
        windController = System::MakeObject<WindController>(this->Pattern);
        Celeste::Trigger::get_Scene()->Add(windController);
        return;
    }
    windController->SetPattern(this->Pattern);
}

WindTrigger::~WindTrigger()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void WindTrigger::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Trigger::GetSharedMembers(result);
    
    result.Add("Celeste::WindTrigger::Pattern", this->Pattern);
}
#endif

} // namespace Celeste
