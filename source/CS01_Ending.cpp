#include "CS01_Ending.h"

#include <system/string.h>
#include <system/default.h>
#include <system/collections/ienumerator_ng.h>
#include <cstdint>

#include "PlayerSprite.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Level.h"
#include "FMOD/Studio/EventInstance.h"
#include "Facings.h"
#include "Bonfire.h"
#include "BirdNPC.h"
#include "Audio.h"


using namespace FMOD::Studio;
using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2199176876u, ::Celeste::CS01_Ending, ThisTypeBaseTypesInfo);

CS01_Ending::CS01_Ending(System::SharedPtr<Player> player) : CutsceneEntity(false, true)
{
    this->player = player;
}

void CS01_Ending::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    level->RegisterAreaComplete();
    this->bonfire = Celeste::CutsceneEntity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Bonfire> >();
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(level), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS01_Ending::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    this->player->StateMachine->set_State(11);
    this->player->Dashes = 1;
    level->Session->Audio->Music->Layer(3, false);
    level->Session->Audio->Apply(false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkTo (this.bonfire.X + 40f, false, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1.5f;
    
    this->player->Facing = Celeste::Facings::Left;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("CH1_END", new Func<IEnumerator>[] {
    	new Func<IEnumerator> (this.EndCityTrigger)
    });
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.3f;
    
    Celeste::CutsceneEntity::EndCutscene(level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS01_Ending::EndCityTrigger()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkTo (this.bonfire.X - 12f, false, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    this->player->Facing = Celeste::Facings::Right;
    this->player->DummyAutoAnimate = false;
    this->player->Sprite->Play(u"duck", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    if (this->bonfire != nullptr)
    {
        this->bonfire->SetMode(Celeste::Bonfire::Mode::Lit);
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    this->player->Sprite->Play(u"idle", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.4f;
    
    this->player->DummyAutoAnimate = true;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkTo (this.bonfire.X - 24f, false, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.4f;
    
    this->player->DummyAutoAnimate = false;
    this->player->Facing = Celeste::Facings::Right;
    this->player->Sprite->Play(u"sleep", false, false);
    Audio::Play(u"event:/char/madeline/campfire_sit", this->player->Position);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 4f;
    
    System::SharedPtr<BirdNPC> bird = System::MakeObject<BirdNPC>(this->player->Position + Microsoft::Xna::Framework::Vector2(88.f, -200.f), Celeste::BirdNPC::Modes::None);
    Celeste::CutsceneEntity::get_Scene()->Add(bird);
    System::SharedPtr<EventInstance> instance = Audio::Play(u"event:/game/general/bird_in", bird->Position);
    bird->Facing = Celeste::Facings::Left;
    bird->Sprite->Play(u"fall", false, false);
    Microsoft::Xna::Framework::Vector2 from = bird->Position;
    Microsoft::Xna::Framework::Vector2 to = this->player->Position + Microsoft::Xna::Framework::Vector2(1.f, -12.f);
    float percent = 0.f;
    while (percent < 1.f)
    {
        bird->Position = from + (to - from) * Ease::QuadOut(percent);
        Audio::Position(instance, bird->Position);
        if (percent > 0.5f)
        {
            bird->Sprite->Play(u"fly", false, false);
        }
        percent += Engine::get_DeltaTime() * 0.5f;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    bird->Position = to;
    bird->Sprite->Play(u"idle", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    bird->Sprite->Play(u"croak", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.6f;
    
    Audio::Play(u"event:/game/general/bird_squawk", bird->Position);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.9f;
    
    bird->Sprite->Play(u"sleep", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    bird.reset();
    instance.reset();
    from = System::Default<Microsoft::Xna::Framework::Vector2>();
    to = System::Default<Microsoft::Xna::Framework::Vector2>();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 2f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS01_Ending::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    level->CompleteArea(true, false, false);
}

CS01_Ending::~CS01_Ending()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS01_Ending::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS01_Ending::player", this->player);
    result.Add("Celeste::CS01_Ending::bonfire", this->bonfire);
}
#endif

} // namespace Celeste
