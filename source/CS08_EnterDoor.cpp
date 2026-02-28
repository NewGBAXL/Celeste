#include "CS08_EnterDoor.h"

#include <system/string.h>
#include <system/nullable.h>
#include <system/details/lambda_capture_holder.h>
#include <system/collections/ienumerator_ng.h>
#include <system/action.h>
#include <functional>
#include <cstdint>

#include "Player.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Entity.h"
#include "Monocle/Coroutine.h"
#include "Level.h"
#include "CS08_Ending.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1450820232u, ::Celeste::CS08_EnterDoor, ThisTypeBaseTypesInfo);

CS08_EnterDoor::CS08_EnterDoor(System::SharedPtr<Player> player, float targetX) : CutsceneEntity(true, false)
    , targetX(0)
{
    this->player = player;
    this->targetX = targetX;
}

void CS08_EnterDoor::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(level), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS08_EnterDoor::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    this->player->StateMachine->set_State(11);
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->player->DummyWalkToExact((int32_t)this->targetX, false, 0.7f, false), true));
    Monocle::Entity::Add(System::MakeObject<Coroutine>(level->ZoomTo(Microsoft::Xna::Framework::Vector2(this->targetX - level->Camera->X, 90.f), 2.f, 2.f), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return new FadeWipe (level, false, null) {
    	Duration = 2f
    }.Wait ();
    
    Celeste::CutsceneEntity::EndCutscene(level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS08_EnterDoor::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    System::Details::LambdaCaptureHolder<System::SharedPtr<Celeste::Level>> _lch_level = level;
    System::SharedPtr<Celeste::Level>& _level = _lch_level.GetCapture();
    auto self = System::SharedPtr<CS08_EnterDoor>(this);
    level->OnEndOfFrame.connect(static_cast<std::function<void()>>([_lch_level, &_level, self]() -> void
    {
        _level->Remove(self->player);
        _level->UnloadLevel();
        _level->Session->Level = u"inside";
        _level->Session->RespawnPoint = System::Nullable<Microsoft::Xna::Framework::Vector2>(_level->GetSpawnPoint(Microsoft::Xna::Framework::Vector2((float)_level->get_Bounds().get_Left(), (float)_level->get_Bounds().get_Top())));
        _level->LoadLevel(Celeste::Player::IntroTypes::None, false);
        _level->Add(System::MakeObject<CS08_Ending>());
    }));
}

CS08_EnterDoor::~CS08_EnterDoor()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS08_EnterDoor::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS08_EnterDoor::player", this->player);
}
#endif

} // namespace Celeste
