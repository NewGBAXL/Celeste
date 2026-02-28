#include "MiniTextboxTrigger.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <functional>

#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "MiniTextbox.h"
#include "Level.h"
#include "HoldableCollider.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3210118170u, ::Celeste::MiniTextboxTrigger, ThisTypeBaseTypesInfo);

void MiniTextboxTrigger::_anonymous_method_0(System::SharedPtr<MiniTextboxTrigger> self, System::SharedPtr<Holdable> c)
{
    this->Trigger();
}

MiniTextboxTrigger::MiniTextboxTrigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset, EntityID id)
    : Celeste::Trigger(data, offset), mode(((Celeste::MiniTextboxTrigger::Modes)0)), triggered(false), onlyOnce(false)
    , deathCount(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->id = id;
    this->mode = data->Enum<MiniTextboxTrigger::Modes>(u"mode", Celeste::MiniTextboxTrigger::Modes::OnPlayerEnter);
    this->dialogOptions = data->Attr(u"dialog_id", u"").Split(System::MakeArray<char16_t>({u','}));
    this->onlyOnce = data->Bool(u"only_once", false);
    this->deathCount = data->Int(u"death_count", -1);
    if (this->mode == Celeste::MiniTextboxTrigger::Modes::OnTheoEnter)
    {
        Monocle::Entity::Add(System::MakeObject<HoldableCollider>(static_cast<System::Action<System::SharedPtr<Holdable>>>(std::bind(&MiniTextboxTrigger::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1)), nullptr));
    }
}

void MiniTextboxTrigger::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Awake(scene);
    if (this->mode == Celeste::MiniTextboxTrigger::Modes::OnLevelStart)
    {
        this->Trigger();
    }
}

void MiniTextboxTrigger::OnEnter(System::SharedPtr<Player> player)
{
    if (this->mode == Celeste::MiniTextboxTrigger::Modes::OnPlayerEnter)
    {
        this->Trigger();
    }
}

void MiniTextboxTrigger::Trigger()
{
    if (this->triggered)
    {
        return;
    }
    if (this->deathCount >= 0 && (System::AsCast<Celeste::Level>(Celeste::Trigger::get_Scene()))->Session->DeathsInCurrentLevel != this->deathCount)
    {
        return;
    }
    this->triggered = true;
    Celeste::Trigger::get_Scene()->Add(System::MakeObject<MiniTextbox>(Calc::Choose(Calc::Random, this->dialogOptions)));
    if (this->onlyOnce)
    {
        (System::AsCast<Celeste::Level>(Celeste::Trigger::get_Scene()))->Session->DoNotLoad->Add(this->id);
    }
}

MiniTextboxTrigger::~MiniTextboxTrigger()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void MiniTextboxTrigger::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Trigger::GetSharedMembers(result);
    
    result.Add("Celeste::MiniTextboxTrigger::id", this->id);
    result.Add("Celeste::MiniTextboxTrigger::dialogOptions", this->dialogOptions);
    result.Add("Celeste::MiniTextboxTrigger::mode", this->mode);
}
#endif

} // namespace Celeste
