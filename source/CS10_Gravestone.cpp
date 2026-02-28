#include "CS10_Gravestone.h"

#include <system/collections/ienumerator_ng.h>

#include "PlayerSprite.h"
#include "Player.h"
#include "NPC10_Gravestone.h"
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
#include "BirdNPC.h"
#include "BadelineDummy.h"
#include "BadelineBoost.h"
#include "Audio.h"


using namespace FMOD::Studio;
using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2089491591u, ::Celeste::CS10_Gravestone, ThisTypeBaseTypesInfo);

CS10_Gravestone::CS10_Gravestone(System::SharedPtr<Player> player, System::SharedPtr<NPC10_Gravestone> gravestone, Microsoft::Xna::Framework::Vector2 boostTarget)
    : CutsceneEntity(true, false), addedBooster(false)
{
    this->player = player;
    this->gravestone = gravestone;
    this->boostTarget = boostTarget;
}

void CS10_Gravestone::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS10_Gravestone::Cutscene()
{
    this->player->StateMachine->set_State(11);
    this->player->ForceCameraUpdate = true;
    this->player->DummyGravity = false;
    this->player->Speed.Y = 0.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkToExact ((int)this.gravestone.X - 30, false, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    this->player->Facing = Celeste::Facings::Right;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Level.ZoomTo (new Vector2 (160f, 90f), 2f, 3f);
    
    this->player->ForceCameraUpdate = false;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("CH9_GRAVESTONE", new Func<IEnumerator>[] {
    	new Func<IEnumerator> (this.StepForward),
    	new Func<IEnumerator> (this.BadelineAppears),
    	new Func<IEnumerator> (this.SitDown)
    });
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.BirdStuff ();
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.BadelineRejoin ();
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Level.ZoomBack (0.5f);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.3f;
    
    this->addedBooster = true;
    this->Level->Displacement->AddBurst(this->boostTarget, 0.5f, 8.f, 32.f, 0.5f, nullptr, nullptr);
    Audio::Play(u"event:/new_content/char/badeline/booster_first_appear", this->boostTarget);
    this->Level->Add(System::MakeObject<BadelineBoost>(System::MakeArray<Microsoft::Xna::Framework::Vector2>({this->boostTarget}), false, false, false, false, false));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    Celeste::CutsceneEntity::EndCutscene(this->Level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_Gravestone::StepForward()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkTo (this.player.X + 8f, false, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_Gravestone::BadelineAppears()
{
    this->Level->Session->Inventory->Dashes = 1;
    this->player->Dashes = 1;
    Microsoft::Xna::Framework::Vector2 vector = this->player->Position + Microsoft::Xna::Framework::Vector2(-12.f, -10.f);
    this->Level->Displacement->AddBurst(vector, 0.5f, 8.f, 32.f, 0.5f, nullptr, nullptr);
    this->Level->Add(this->badeline = System::MakeObject<BadelineDummy>(vector));
    Audio::Play(u"event:/char/badeline/maddy_split", vector);
    this->badeline->Sprite->Scale.X = 1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.badeline.FloatTo (vector + new Vector2 (0f, -6f), new int? (1), false, false, false);
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_Gravestone::SitDown()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    this->player->DummyAutoAnimate = false;
    this->player->Sprite->Play(u"sitDown", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.3f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_Gravestone::BirdStuff()
{
    this->bird = System::MakeObject<BirdNPC>(this->player->Position + Microsoft::Xna::Framework::Vector2(88.f, -200.f), Celeste::BirdNPC::Modes::None);
    this->bird->DisableFlapSfx = true;
    Celeste::CutsceneEntity::get_Scene()->Add(this->bird);
    System::SharedPtr<EventInstance> instance = Audio::Play(u"event:/game/general/bird_in", this->bird->Position);
    this->bird->Facing = Celeste::Facings::Left;
    this->bird->Sprite->Play(u"fall", false, false);
    Microsoft::Xna::Framework::Vector2 from = this->bird->Position;
    Microsoft::Xna::Framework::Vector2 to = this->gravestone->Position + Microsoft::Xna::Framework::Vector2(1.f, -16.f);
    float percent = 0.f;
    while (percent < 1.f)
    {
        this->bird->Position = from + (to - from) * Ease::QuadOut(percent);
        Audio::Position(instance, this->bird->Position);
        if (percent > 0.5f)
        {
            this->bird->Sprite->Play(u"fly", false, false);
        }
        percent += Engine::get_DeltaTime() * 0.5f;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->bird->Position = to;
    this->bird->Sprite->Play(u"idle", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    this->bird->Sprite->Play(u"croak", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.6f;
    
    Audio::Play(u"event:/game/general/bird_squawk", this->bird->Position);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.9f;
    
    Audio::Play(u"event:/char/madeline/stand", this->player->Position);
    this->player->Sprite->Play(u"idle", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.bird.StartleAndFlyAway ();
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_Gravestone::BadelineRejoin()
{
    Audio::Play(u"event:/new_content/char/badeline/maddy_join_quick", this->badeline->Position);
    Microsoft::Xna::Framework::Vector2 from = this->badeline->Position;
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() / 0.25f)
    {
        this->badeline->Position = Microsoft::Xna::Framework::Vector2::Lerp(from, this->player->Position, Ease::CubeIn(p));
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->Level->Displacement->AddBurst(this->player->get_Center(), 0.5f, 8.f, 32.f, 0.5f, nullptr, nullptr);
    this->Level->Session->Inventory->Dashes = 2;
    this->player->Dashes = 2;
    this->badeline->RemoveSelf();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS10_Gravestone::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    this->player->Facing = Celeste::Facings::Right;
    this->player->DummyAutoAnimate = true;
    this->player->DummyGravity = true;
    this->player->StateMachine->set_State(0);
    this->Level->Session->Inventory->Dashes = 2;
    this->player->Dashes = 2;
    if (this->badeline != nullptr)
    {
        this->badeline->RemoveSelf();
    }
    if (this->bird != nullptr)
    {
        this->bird->RemoveSelf();
    }
    if (!this->addedBooster)
    {
        level->Add(System::MakeObject<BadelineBoost>(System::MakeArray<Microsoft::Xna::Framework::Vector2>({this->boostTarget}), false, false, false, false, false));
    }
    level->ResetZoom();
}

CS10_Gravestone::~CS10_Gravestone()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS10_Gravestone::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS10_Gravestone::player", this->player);
    result.Add("Celeste::CS10_Gravestone::gravestone", this->gravestone);
    result.Add("Celeste::CS10_Gravestone::badeline", this->badeline);
    result.Add("Celeste::CS10_Gravestone::bird", this->bird);
    result.Add("Celeste::CS10_Gravestone::boostTarget", this->boostTarget);
}
#endif

} // namespace Celeste
