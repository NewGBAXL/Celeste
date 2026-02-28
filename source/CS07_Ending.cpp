#include "CS07_Ending.h"

#include <system/collections/ienumerator_ng.h>

#include "ScreenWipe.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "PlayerSprite.h"
#include "Player.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Entity.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Level.h"
#include "Input.h"
#include "FMOD/Studio/EventInstance.h"
#include "Facings.h"
#include "BadelineDummy.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1434382630u, ::Celeste::CS07_Ending, ThisTypeBaseTypesInfo);

CS07_Ending::CS07_Ending(System::SharedPtr<Player> player, Microsoft::Xna::Framework::Vector2 target)
    : CutsceneEntity(false, true)
{
    this->player = player;
    this->target = target;
}

void CS07_Ending::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    level->RegisterAreaComplete();
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(level), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS07_Ending::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    Audio::SetMusic(nullptr, true, true);
    this->player->StateMachine->set_State(11);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkTo (this.target.X, false, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    Monocle::Entity::Add(System::MakeObject<Coroutine>(CutsceneEntity::CameraTo(this->target + Microsoft::Xna::Framework::Vector2(-160.f, -130.f), 3.f, Ease::CubeInOut, 0.f), true));
    this->player->Facing = Celeste::Facings::Right;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    this->player->Sprite->Play(u"idle", false, false);
    this->player->DummyAutoAnimate = false;
    this->player->Dashes = 1;
    level->Session->Inventory->Dashes = 1;
    level->Add(this->badeline = System::MakeObject<BadelineDummy>(this->player->get_Center()));
    this->player->CreateSplitParticles();
    Input::Rumble(Celeste::RumbleStrength::Light, Celeste::RumbleLength::Medium);
    this->Level->Displacement->AddBurst(this->player->get_Center(), 0.4f, 8.f, 32.f, 0.5f, nullptr, nullptr);
    this->badeline->Sprite->Scale.X = 1.f;
    Audio::Play(u"event:/char/badeline/maddy_split", this->player->Position);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.badeline.FloatTo (this.target + new Vector2 (-10f, -30f), new int? (1), false, false, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("CH7_ENDING", new Func<IEnumerator>[] {
    	new Func<IEnumerator> (this.WaitABit),
    	new Func<IEnumerator> (this.SitDown),
    	new Func<IEnumerator> (this.BadelineApproaches)
    });
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    Celeste::CutsceneEntity::EndCutscene(level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS07_Ending::WaitABit()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 3f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS07_Ending::SitDown()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    this->player->DummyAutoAnimate = true;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkTo (this.player.X + 16f, false, 0.25f, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    this->player->DummyAutoAnimate = false;
    this->player->Sprite->Play(u"sitDown", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS07_Ending::BadelineApproaches()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    this->badeline->Sprite->Scale.X = -1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    this->badeline->Sprite->Scale.X = 1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    Monocle::Entity::Add(System::MakeObject<Coroutine>(CutsceneEntity::CameraTo(this->Level->Camera->Position + Microsoft::Xna::Framework::Vector2(88.f, 0.f), 6.f, Ease::CubeInOut, 0.f), true));
    this->badeline->FloatSpeed = 40.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.badeline.FloatTo (new Vector2 (this.player.X - 10f, this.player.Y - 4f), null, true, false, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS07_Ending::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    Audio::SetMusic(nullptr, true, true);
    System::SharedPtr<ScreenWipe> screenWipe = level->CompleteArea(false, false, false);
    if (screenWipe != nullptr)
    {
        screenWipe->Duration = 2.f;
        screenWipe->EndTimer = 1.f;
    }
}

CS07_Ending::~CS07_Ending()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS07_Ending::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS07_Ending::player", this->player);
    result.Add("Celeste::CS07_Ending::badeline", this->badeline);
    result.Add("Celeste::CS07_Ending::target", this->target);
}
#endif

} // namespace Celeste
