#include "CS10_MoonIntro.h"

#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/math.h>
#include <system/details/lambda_capture_holder.h>
#include <system/collections/ienumerator_ng.h>
#include <system/action.h>
#include <functional>

#include "Solid.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "PlayerSprite.h"
#include "Player.h"
#include "Monocle/Wiggler.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Scene.h"
#include "Monocle/EntityList.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Camera.h"
#include "Monocle/Calc.h"
#include "Level.h"
#include "Input.h"
#include "FMOD/Studio/EventInstance.h"
#include "FadeWipe.h"
#include "Facings.h"
#include "EntityID.h"
#include "CollisionData.h"
#include "BirdNPC.h"
#include "BadelineDummy.h"
#include "Audio.h"

namespace Celeste
{
using Collision = System::MulticastDelegate<void(Celeste::CollisionData)>;
} // namespace Celeste


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3341001764u, ::Celeste::CS10_MoonIntro, ThisTypeBaseTypesInfo);

const System::String CS10_MoonIntro::Flag = u"moon_intro";

CS10_MoonIntro::CS10_MoonIntro(System::SharedPtr<Player> player) : CutsceneEntity(true, false), fade(1.f), targetX(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Celeste::CutsceneEntity::set_Depth(-8500);
    this->player = player;
    this->targetX = player->get_CameraTarget().X + 8.f;
}

void CS10_MoonIntro::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    this->bird = Celeste::CutsceneEntity::get_Scene()->get_Entities()->FindFirst<System::SharedPtr<BirdNPC> >();
    this->player->StateMachine->set_State(11);
    if (level->Wipe != nullptr)
    {
        level->Wipe->Cancel();
    }
    level->Wipe = System::MakeObject<FadeWipe>(level, true, static_cast<System::Action<>>(nullptr));
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(level), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS10_MoonIntro::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    this->player->StateMachine->set_State(11);
    this->player->Visible = false;
    this->player->Active = false;
    this->player->Dashes = 2;
    for (float t = 0.f; t < 1.f; t += Engine::get_DeltaTime() / 0.9f)
    {
        level->Wipe->Percent = 0.f;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->FadeIn(5.f), true));
    level->Camera->Position = level->get_LevelOffset() + Microsoft::Xna::Framework::Vector2(-100.f, 0.f);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return CutsceneEntity.CameraTo (new Vector2 (this.targetX, level.Camera.Y), 6f, Ease.SineOut, 0f);
    
    level->Camera->Position = Microsoft::Xna::Framework::Vector2(this->targetX, level->Camera->Y);
    if (this->bird != nullptr)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.bird.StartleAndFlyAway ();
        
        level->Session->DoNotLoad->Add(this->bird->EntityID);
        this->bird.reset();
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    this->player->Speed = Microsoft::Xna::Framework::Vector2::get_Zero();
    this->player->Position = level->GetSpawnPoint(this->player->Position);
    this->player->Active = true;
    this->player->StateMachine->set_State(23);
    while (this->player->get_Top() > (float)level->get_Bounds().get_Bottom())
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    Audio::Play(u"event:/new_content/char/madeline/screenentry_lowgrav", this->player->Position);
    while (this->player->StateMachine->get_State() == 23)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->player->set_X((float)((int32_t)this->player->get_X()));
    this->player->set_Y((float)((int32_t)this->player->get_Y()));
    while (!this->player->OnGround(1) && this->player->get_Bottom() < (float)level->get_Bounds().get_Bottom())
    {
        this->player->MoveVExact(16, static_cast<Collision>(nullptr), nullptr);
    }
    this->player->StateMachine->set_State(11);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.BadelineAppears ();
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("CH9_LANDING", new Func<IEnumerator>[] {
    	new Func<IEnumerator> (this.BadelineTurns),
    	new Func<IEnumerator> (this.BadelineVanishes)
    });
    
    Celeste::CutsceneEntity::EndCutscene(level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_MoonIntro::BadelineTurns()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    int32_t num = System::Math::Sign(this->badeline->Sprite->Scale.X);
    System::Details::LambdaCaptureHolder<int32_t> _lch_target = num * -1;
    int32_t &target = _lch_target.GetCapture();
    auto self = System::SharedPtr<CS10_MoonIntro>(this);
    System::SharedPtr<Wiggler> component = Wiggler::Create(0.5f, 3.f, static_cast<System::Action<float>>(static_cast<std::function<void(float v)>>([_lch_target, &target, self](float v) -> void
    {
        self->badeline->Sprite->Scale = Microsoft::Xna::Framework::Vector2((float)target, 1.f) * (1.f + 0.2f * v);
    })).template AddHeldVariable<System::Action<float>>("target", target).template AddHeldVariable<System::Action<float>>("self", self), true, true);
    Monocle::Entity::Add(component);
    Audio::Play((target < 0) ? System::String(u"event:/char/badeline/jump_wall_left") : System::String(u"event:/char/badeline/jump_wall_left"), this->badeline->Position);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.6f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_MoonIntro::BadelineAppears()
{
    this->Level->Session->Inventory->Dashes = 1;
    this->player->Dashes = 1;
    this->Level->Add(this->badeline = System::MakeObject<BadelineDummy>(this->player->Position));
    this->Level->Displacement->AddBurst(this->player->get_Center(), 0.5f, 8.f, 32.f, 0.5f, nullptr, nullptr);
    Audio::Play(u"event:/char/badeline/maddy_split", this->player->Position);
    this->badeline->Sprite->Scale.X = 1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.badeline.FloatTo (this.player.Position + new Vector2 (-16f, -16f), new int? (1), false, false, false);
    
    this->player->Facing = Celeste::Facings::Left;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_MoonIntro::BadelineVanishes()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    this->badeline->Vanish();
    Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
    this->badeline.reset();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.8f;
    
    this->player->Facing = Celeste::Facings::Right;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.6f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_MoonIntro::FadeIn(float duration)
{
    while (this->fade > 0.f)
    {
        this->fade = Calc::Approach(this->fade, 0.f, Engine::get_DeltaTime() / duration);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS10_MoonIntro::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    level->Session->Inventory->Dashes = 1;
    this->player->Dashes = 1;
    this->player->set_Depth(0);
    this->player->Speed = Microsoft::Xna::Framework::Vector2::get_Zero();
    this->player->Position = level->GetSpawnPoint(this->player->Position) + Microsoft::Xna::Framework::Vector2(0.f, -32.f);
    this->player->Active = true;
    this->player->Visible = true;
    this->player->StateMachine->set_State(0);
    this->player->set_X((float)((int32_t)this->player->get_X()));
    this->player->set_Y((float)((int32_t)this->player->get_Y()));
    while (!this->player->OnGround(1) && this->player->get_Bottom() < (float)level->get_Bounds().get_Bottom())
    {
        this->player->MoveVExact(16, static_cast<Collision>(nullptr), nullptr);
    }
    if (this->badeline != nullptr)
    {
        this->badeline->RemoveSelf();
    }
    if (this->bird != nullptr)
    {
        this->bird->RemoveSelf();
        level->Session->DoNotLoad->Add(this->bird->EntityID);
    }
    level->Camera->Position = Microsoft::Xna::Framework::Vector2(this->targetX, level->Camera->Y);
    level->Session->SetFlag(u"moon_intro", true);
}

void CS10_MoonIntro::Render()
{
    System::SharedPtr<Camera> camera = (System::AsCast<Celeste::Level>(Celeste::CutsceneEntity::get_Scene()))->Camera;
    Draw::Rect(camera->get_X() - 10.f, camera->get_Y() - 10.f, 340.f, 200.f, Microsoft::Xna::Framework::Color::get_Black() * this->fade);
}

CS10_MoonIntro::~CS10_MoonIntro()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS10_MoonIntro::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS10_MoonIntro::player", this->player);
    result.Add("Celeste::CS10_MoonIntro::badeline", this->badeline);
    result.Add("Celeste::CS10_MoonIntro::bird", this->bird);
}
#endif

} // namespace Celeste
