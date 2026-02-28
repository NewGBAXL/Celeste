#include "CS06_StarJumpEnd.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/object_ext.h>
#include <system/math.h>
#include <system/details/lambda_capture_holder.h>
#include <system/default.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator_ng.h>
#include <system/collections/ienumerator.h>
#include <system/action.h>
#include <functional>

#include "TrailManager.h"
#include "StarJumpController.h"
#include "StarJumpBlock.h"
#include "SoundSource.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "ReflectionTentacles.h"
#include "PlayerSprite.h"
#include "Player.h"
#include "Plateau.h"
#include "OverworldReflectionsFall.h"
#include "NPC.h"
#include "NorthernLights.h"
#include "Monocle/Tween.h"
#include "Monocle/Tracker.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Sprite.h"
#include "Monocle/SineWave.h"
#include "Monocle/Scene.h"
#include "Monocle/Pooler.h"
#include "Monocle/EntityList.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "LightOcclude.h"
#include "Level.h"
#include "JumpThru.h"
#include "Input.h"
#include "FMOD/Studio/EventInstance.h"
#include "FlyFeather.h"
#include "FallEffects.h"
#include "FadeWipe.h"
#include "Facings.h"
#include "Distort.h"
#include "Debris.h"
#include "CrystalStaticSpinner.h"
#include "BreathingRumbler.h"
#include "BreathingMinigame.h"
#include "Bonfire.h"
#include "BadelineDummy.h"
#include "BadelineAutoAnimator.h"
#include "BackgroundFadeIn.h"
#include "Audio.h"
#include "AreaData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2512275739u, ::Celeste::CS06_StarJumpEnd, ThisTypeBaseTypesInfo);

const System::String CS06_StarJumpEnd::Flag = u"plateau_2";

CS06_StarJumpEnd::CS06_StarJumpEnd(System::SharedPtr<NPC> theo, System::SharedPtr<Player> player, Microsoft::Xna::Framework::Vector2 playerStart, Microsoft::Xna::Framework::Vector2 cameraStart)
    : CutsceneEntity(true, false), waiting(true), shaking(false)
    , tentacles(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<ReflectionTentacles>>>())
    , anxietyFade(0), anxietyJitter(0), hidingNorthingLights(false), charactersSpinning(false), maddySine(0)
    , maddySineTarget(0), maddySineAnchorY(0), baddyCircling(false), tentacleIndex(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Celeste::CutsceneEntity::set_Depth(10100);
    this->theo = theo;
    this->player = player;
    this->playerStart = playerStart;
    this->cameraStart = cameraStart;
    Monocle::Entity::Add(this->anxietySine = System::MakeObject<SineWave>(0.3f, 0.f));
}

void CS06_StarJumpEnd::Added(System::SharedPtr<Monocle::Scene> scene)
{
    this->Level = (System::AsCast<Celeste::Level>(scene));
    this->bonfire = scene->get_Entities()->FindFirst<System::SharedPtr<Bonfire> >();
    this->plateau = scene->get_Entities()->FindFirst<System::SharedPtr<Plateau> >();
}

void CS06_StarJumpEnd::Update()
{
    Celeste::CutsceneEntity::Update();
    if (this->waiting && this->player->get_Y() <= (float)(this->Level->get_Bounds().get_Top() + 160))
    {
        this->waiting = false;
        Celeste::CutsceneEntity::Start();
    }
    if (this->shaking)
    {
        this->Level->Shake(0.2f);
    }
    if (this->Level != nullptr && this->Level->OnInterval(0.1f))
    {
        this->anxietyJitter = Calc::Range(Calc::Random, -0.1f, 0.1f);
    }
    Distort::set_Anxiety(this->anxietyFade * System::Math::Max(0.f, 0.f + this->anxietyJitter + this->anxietySine->get_Value() * 0.6f));
    this->maddySine = Calc::Approach(this->maddySine, this->maddySineTarget, 12.f * Engine::get_DeltaTime());
    if (this->maddySine > 0.f)
    {
        this->player->set_Y(this->maddySineAnchorY + (float)System::Math::Sin((double)(this->Level->TimeActive * 2.f)) * 3.f * this->maddySine);
    }
}

void CS06_StarJumpEnd::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(level), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS06_StarJumpEnd::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    System::Details::LambdaCaptureHolder<System::SharedPtr<Celeste::Level>> _lch_level = level;
    System::SharedPtr<Celeste::Level>& _level = _lch_level.GetCapture();
    System::SharedPtr<StarJumpController> starJumpController = level->get_Entities()->FindFirst<System::SharedPtr<StarJumpController> >();
    if (starJumpController != nullptr)
    {
        starJumpController->RemoveSelf();
    }
    
    {
        auto starJumpBlock_enumerator = (level->get_Entities()->FindAll<System::SharedPtr<StarJumpBlock> >())->GetEnumerator();
        while (starJumpBlock_enumerator->MoveNext())
        {
            auto&& starJumpBlock = starJumpBlock_enumerator->get_Current();
            
            starJumpBlock->Collidable = false;
        }
    }
    int32_t center = level->get_Bounds().X + 160;
    Microsoft::Xna::Framework::Vector2 cutsceneCenter((float)center, (float)(level->get_Bounds().get_Top() + 150));
    System::Details::LambdaCaptureHolder<System::SharedPtr<NorthernLights>> _lch_bg = level->Background->Get<System::SharedPtr<NorthernLights> >();
    System::SharedPtr<NorthernLights> &bg = _lch_bg.GetCapture();
    level->CameraOffset->Y = -30.f;
    Monocle::Entity::Add(System::MakeObject<Coroutine>(CutsceneEntity::CameraTo(cutsceneCenter + Microsoft::Xna::Framework::Vector2(-160.f, -70.f), 1.5f, Ease::CubeOut, 0.f), true));
    Monocle::Entity::Add(System::MakeObject<Coroutine>(CutsceneEntity::CameraTo(cutsceneCenter + Microsoft::Xna::Framework::Vector2(-160.f, -120.f), 2.f, Ease::CubeInOut, 1.5f), true));
    Tween::Set(System::MakeSharedPtr(this), Monocle::Tween::TweenMode::Oneshot, 3.f, Ease::CubeInOut, static_cast<System::Action<System::SharedPtr<Tween>>>(static_cast<std::function<void(System::SharedPtr<Tween> t)>>([_lch_bg, &bg](System::SharedPtr<Tween> t) -> void
    {
        bg->OffsetY = t->get_Eased() * 32.f;
    })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("bg", bg), static_cast<System::Action<System::SharedPtr<Tween>>>(nullptr));
    if (this->player->StateMachine->get_State() == 19)
    {
        Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
    }
    this->player->Dashes = 0;
    this->player->StateMachine->set_State(11);
    this->player->DummyGravity = false;
    this->player->DummyAutoAnimate = false;
    this->player->Sprite->Play(u"fallSlow", false, false);
    this->player->Dashes = 1;
    this->player->Speed = Microsoft::Xna::Framework::Vector2(0.f, -80.f);
    this->player->Facing = Celeste::Facings::Right;
    this->player->ForceCameraUpdate = false;
    while (this->player->Speed.Length() > 0.f || this->player->Position != cutsceneCenter)
    {
        this->player->Speed = Calc::Approach(this->player->Speed, Microsoft::Xna::Framework::Vector2::get_Zero(), 200.f * Engine::get_DeltaTime());
        this->player->Position = Calc::Approach(this->player->Position, cutsceneCenter, 64.f * Engine::get_DeltaTime());
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->player->Sprite->Play(u"spin", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 3.5f;
    
    this->player->Facing = Celeste::Facings::Right;
    level->Add(this->badeline = System::MakeObject<BadelineDummy>(this->player->Position));
    level->Displacement->AddBurst(this->player->Position, 0.5f, 8.f, 48.f, 0.5f, nullptr, nullptr);
    Input::Rumble(Celeste::RumbleStrength::Light, Celeste::RumbleLength::Medium);
    this->player->CreateSplitParticles();
    Audio::Play(u"event:/char/badeline/maddy_split");
    this->badeline->Sprite->Scale.X = -1.f;
    Microsoft::Xna::Framework::Vector2 start = this->player->Position;
    Microsoft::Xna::Framework::Vector2 target = cutsceneCenter + Microsoft::Xna::Framework::Vector2(-30.f, 0.f);
    this->maddySineAnchorY = cutsceneCenter.Y;
    for (float p = 0.f; p <= 1.f; p += 2.f * Engine::get_DeltaTime())
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
        if (p > 1.f)
        {
            p = 1.f;
        }
        this->player->Position = Microsoft::Xna::Framework::Vector2::Lerp(start, target, Ease::CubeOut(p));
        this->badeline->Position = Microsoft::Xna::Framework::Vector2((float)center + ((float)center - this->player->get_X()), this->player->get_Y());
    }
    start = System::Default<Microsoft::Xna::Framework::Vector2>();
    target = System::Default<Microsoft::Xna::Framework::Vector2>();
    this->charactersSpinning = true;
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->SpinCharacters(), true));
    this->SetMusicLayer(2);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("ch6_dreaming", new Func<IEnumerator>[] {
    	new Func<IEnumerator> (this.TentaclesAppear),
    	new Func<IEnumerator> (this.TentaclesGrab),
    	new Func<IEnumerator> (this.FeatherMinigame),
    	new Func<IEnumerator> (this.EndFeatherMinigame),
    	new Func<IEnumerator> (this.StartCirclingPlayer)
    });
    
    Audio::Play(u"event:/game/06_reflection/badeline_pull_whooshdown");
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->BadelineFlyDown(), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.7f;
    
    
    {
        auto flyFeather_enumerator = (level->get_Entities()->FindAll<System::SharedPtr<FlyFeather> >())->GetEnumerator();
        while (flyFeather_enumerator->MoveNext())
        {
            auto&& flyFeather = flyFeather_enumerator->get_Current();
            
            flyFeather->RemoveSelf();
        }
    }
    
    {
        auto starJumpBlock2_enumerator = (level->get_Entities()->FindAll<System::SharedPtr<StarJumpBlock> >())->GetEnumerator();
        while (starJumpBlock2_enumerator->MoveNext())
        {
            auto&& starJumpBlock2 = starJumpBlock2_enumerator->get_Current();
            
            starJumpBlock2->RemoveSelf();
        }
    }
    
    {
        auto jumpThru_enumerator = (level->get_Entities()->FindAll<System::SharedPtr<JumpThru> >())->GetEnumerator();
        while (jumpThru_enumerator->MoveNext())
        {
            auto&& jumpThru = jumpThru_enumerator->get_Current();
            
            jumpThru->RemoveSelf();
        }
    }
    level->Shake(0.3f);
    Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Short);
    level->CameraOffset->Y = 0.f;
    this->player->Sprite->Play(u"tentacle_pull", false, false);
    this->player->Speed.Y = 160.f;
    FallEffects::Show(true);
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() / 3.f)
    {
        System::SharedPtr<Player> player = this->player;
        player->Speed.Y = player->Speed.Y + Engine::get_DeltaTime() * 100.f;
        if (this->player->get_X() < (float)(level->get_Bounds().X + 32))
        {
            this->player->set_X((float)(level->get_Bounds().X + 32));
        }
        if (this->player->get_X() > (float)(level->get_Bounds().get_Right() - 32))
        {
            this->player->set_X((float)(level->get_Bounds().get_Right() - 32));
        }
        if (p > 0.7f)
        {
            System::SharedPtr<Celeste::Level> level2 = level;
            level2->CameraOffset->Y = level2->CameraOffset->Y - 100.f * Engine::get_DeltaTime();
        }
        
        {
            auto reflectionTentacles_enumerator = (this->tentacles)->GetEnumerator();
            while (reflectionTentacles_enumerator->MoveNext())
            {
                auto&& reflectionTentacles = reflectionTentacles_enumerator->get_Current();
                
                reflectionTentacles->Nodes->idx_set(0, Microsoft::Xna::Framework::Vector2((float)level->get_Bounds().get_Center().X, this->player->get_Y() + 300.f));
                reflectionTentacles->Nodes->idx_set(1, Microsoft::Xna::Framework::Vector2((float)level->get_Bounds().get_Center().X, this->player->get_Y() + 600.f));
            }
        }
        FallEffects::SpeedMultiplier += Engine::get_DeltaTime() * 0.75f;
        Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Short);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Audio::Play(u"event:/game/06_reflection/badeline_pull_impact");
    FallEffects::Show(false);
    Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Medium);
    level->Flash(Microsoft::Xna::Framework::Color::get_White(), false);
    level->Session->Dreaming = false;
    level->CameraOffset->Y = 0.f;
    level->Camera->Position = this->cameraStart;
    this->SetBloom(0.f);
    this->bonfire->SetMode(Celeste::Bonfire::Mode::Smoking);
    this->plateau->set_Depth(this->player->get_Depth() + 10);
    this->plateau->Remove(this->plateau->Occluder);
    this->player->Position = this->playerStart + Microsoft::Xna::Framework::Vector2(0.f, 8.f);
    this->player->Speed = Microsoft::Xna::Framework::Vector2::get_Zero();
    this->player->Sprite->Play(u"tentacle_dangling", false, false);
    this->player->Facing = Celeste::Facings::Left;
    System::SharedPtr<NPC> npc = this->theo;
    npc->Position.X = npc->Position.X - 24.f;
    this->theo->Sprite->Play(u"alert", false, false);
    
    {
        auto reflectionTentacles2_enumerator = (this->tentacles)->GetEnumerator();
        while (reflectionTentacles2_enumerator->MoveNext())
        {
            auto&& reflectionTentacles2 = reflectionTentacles2_enumerator->get_Current();
            
            reflectionTentacles2->Index = 0;
            reflectionTentacles2->Nodes->idx_set(0, Microsoft::Xna::Framework::Vector2((float)level->get_Bounds().get_Center().X, this->player->get_Y() + 32.f));
            reflectionTentacles2->Nodes->idx_set(1, Microsoft::Xna::Framework::Vector2((float)level->get_Bounds().get_Center().X, this->player->get_Y() + 400.f));
            reflectionTentacles2->SnapTentacles();
        }
    }
    this->shaking = true;
    Monocle::Entity::Add(this->shakingLoopSfx = System::MakeObject<SoundSource>());
    this->shakingLoopSfx->Play(u"event:/game/06_reflection/badeline_pull_rumble_loop", nullptr, 0.f);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("ch6_theo_watchout", new Func<IEnumerator>[0]);
    
    Audio::Play(u"event:/game/06_reflection/badeline_pull_cliffbreak");
    Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Long);
    this->shakingLoopSfx->Stop(true);
    this->shaking = false;
    int32_t num = 0;
    while ((float)num < this->plateau->get_Width())
    {
        level->Add(Engine::get_Pooler()->Create<System::SharedPtr<Debris> >()->Init(this->plateau->Position + Microsoft::Xna::Framework::Vector2((float)num + Calc::NextFloat(Calc::Random, 8.f), Calc::NextFloat(Calc::Random, 8.f)), u'3', true)->BlastFrom(this->plateau->get_Center() + Microsoft::Xna::Framework::Vector2(0.f, 8.f)));
        level->Add(Engine::get_Pooler()->Create<System::SharedPtr<Debris> >()->Init(this->plateau->Position + Microsoft::Xna::Framework::Vector2((float)num + Calc::NextFloat(Calc::Random, 8.f), Calc::NextFloat(Calc::Random, 8.f)), u'3', true)->BlastFrom(this->plateau->get_Center() + Microsoft::Xna::Framework::Vector2(0.f, 8.f)));
        num += 8;
    }
    this->plateau->RemoveSelf();
    this->bonfire->RemoveSelf();
    level->Shake(0.3f);
    this->player->Speed.Y = 160.f;
    this->player->Sprite->Play(u"tentacle_pull", false, false);
    this->player->ForceCameraUpdate = false;
    auto self = System::SharedPtr<CS06_StarJumpEnd>(this);
    System::SharedPtr<FadeWipe> wipe = System::MakeObject<FadeWipe>(level, false, static_cast<System::Action<>>(static_cast<std::function<void()>>([_lch_level, &_level, self]() -> void
    {
        self->EndCutscene(_level, true);
    })).template AddHeldVariable<System::Action<>>("_level", _level).template AddHeldVariable<System::Action<>>("self", self));
    wipe->Duration = 3.f;
    target = level->Camera->Position;
    start = level->Camera->Position + Microsoft::Xna::Framework::Vector2(0.f, 400.f);
    while (wipe->Percent < 1.f)
    {
        level->Camera->Position = Microsoft::Xna::Framework::Vector2::Lerp(target, start, Ease::CubeIn(wipe->Percent));
        System::SharedPtr<Player> player2 = this->player;
        player2->Speed.Y = player2->Speed.Y + 400.f * Engine::get_DeltaTime();
        
        {
            auto reflectionTentacles3_enumerator = (this->tentacles)->GetEnumerator();
            while (reflectionTentacles3_enumerator->MoveNext())
            {
                auto&& reflectionTentacles3 = reflectionTentacles3_enumerator->get_Current();
                
                reflectionTentacles3->Nodes->idx_set(0, Microsoft::Xna::Framework::Vector2((float)level->get_Bounds().get_Center().X, this->player->get_Y() + 300.f));
                reflectionTentacles3->Nodes->idx_set(1, Microsoft::Xna::Framework::Vector2((float)level->get_Bounds().get_Center().X, this->player->get_Y() + 600.f));
            }
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    wipe.reset();
    target = System::Default<Microsoft::Xna::Framework::Vector2>();
    start = System::Default<Microsoft::Xna::Framework::Vector2>();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS06_StarJumpEnd::SetMusicLayer(int32_t index)
{
    for (int32_t i = 1; i <= 3; i++)
    {
        this->Level->Session->Audio->Music->Layer(i, index == i);
    }
    this->Level->Session->Audio->Apply(false);
}

System::SharedPtr<System::Collections::IEnumerator> CS06_StarJumpEnd::TentaclesAppear()
{
    Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Medium);
    if (this->tentacleIndex == 0)
    {
        Audio::Play(u"event:/game/06_reflection/badeline_freakout_1");
    }
    else if (this->tentacleIndex == 1)
    {
        Audio::Play(u"event:/game/06_reflection/badeline_freakout_2");
    }
    else if (this->tentacleIndex == 2)
    {
        Audio::Play(u"event:/game/06_reflection/badeline_freakout_3");
    }
    else
    {
        Audio::Play(u"event:/game/06_reflection/badeline_freakout_4");
    }
    if (!this->hidingNorthingLights)
    {
        Monocle::Entity::Add(System::MakeObject<Coroutine>(this->NothernLightsDown(), true));
        this->hidingNorthingLights = true;
    }
    this->Level->Shake(0.3f);
    this->anxietyFade += 0.1f;
    if (this->tentacleIndex == 0)
    {
        this->SetMusicLayer(3);
    }
    int32_t num = 400;
    int32_t num2 = 140;
    System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>> list = System::MakeObject<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>>();
    list->Add(Microsoft::Xna::Framework::Vector2(this->Level->Camera->X + 160.f, this->Level->Camera->Y + (float)num));
    list->Add(Microsoft::Xna::Framework::Vector2(this->Level->Camera->X + 160.f, this->Level->Camera->Y + (float)num + 200.f));
    System::SharedPtr<ReflectionTentacles> reflectionTentacles = System::MakeObject<ReflectionTentacles>();
    reflectionTentacles->Create(0.f, 0, this->tentacles->get_Count(), list);
    reflectionTentacles->Nodes->idx_set(0, Microsoft::Xna::Framework::Vector2(reflectionTentacles->Nodes->idx_get(0).X, this->Level->Camera->Y + (float)num2));
    this->Level->Add(reflectionTentacles);
    this->tentacles->Add(reflectionTentacles);
    this->charactersSpinning = false;
    this->tentacleIndex++;
    this->badeline->Sprite->Play(u"angry", false, false);
    this->maddySineTarget = 1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS06_StarJumpEnd::TentaclesGrab()
{
    this->maddySineTarget = 0.f;
    Audio::Play(u"event:/game/06_reflection/badeline_freakout_5");
    this->player->Sprite->Play(u"tentacle_grab", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Long);
    this->Level->Shake(0.3f);
    this->rumbler = System::MakeObject<BreathingRumbler>();
    this->Level->Add(this->rumbler);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS06_StarJumpEnd::StartCirclingPlayer()
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->BadelineCirclePlayer(), true));
    System::Details::LambdaCaptureHolder<Microsoft::Xna::Framework::Vector2> _lch_from = this->player->Position;
    Microsoft::Xna::Framework::Vector2 &from = _lch_from.GetCapture();
    System::Details::LambdaCaptureHolder<Microsoft::Xna::Framework::Vector2> _lch_to((float)this->Level->get_Bounds().get_Center().X, this->player->get_Y());
    Microsoft::Xna::Framework::Vector2 &to = _lch_to.GetCapture();
    auto self = System::SharedPtr<CS06_StarJumpEnd>(this);
    Tween::Set(System::MakeSharedPtr(this), Monocle::Tween::TweenMode::Oneshot, 0.5f, Ease::CubeOut, static_cast<System::Action<System::SharedPtr<Tween>>>(static_cast<std::function<void(System::SharedPtr<Tween> t)>>([_lch_from, &from, _lch_to, &to, self](System::SharedPtr<Tween> t) -> void
    {
        self->player->Position = Microsoft::Xna::Framework::Vector2::Lerp(from, to, t->get_Eased());
    })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("from", from).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("to", to).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("self", self), static_cast<System::Action<System::SharedPtr<Tween>>>(nullptr));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS06_StarJumpEnd::EndCirclingPlayer()
{
    this->baddyCircling = false;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS06_StarJumpEnd::BadelineCirclePlayer()
{
    float offset = 0.f;
    float dist = (this->badeline->Position - this->player->Position).Length();
    this->baddyCircling = true;
    while (this->baddyCircling)
    {
        offset -= Engine::get_DeltaTime() * 4.f;
        dist = Calc::Approach(dist, 24.f, Engine::get_DeltaTime() * 32.f);
        this->badeline->Position = this->player->Position + Calc::AngleToVector(offset, dist);
        int32_t num = System::Math::Sign(this->player->get_X() - this->badeline->get_X());
        if (num != 0)
        {
            this->badeline->Sprite->Scale.X = (float)num;
        }
        if (this->Level->OnInterval(0.1f))
        {
            TrailManager::Add(this->badeline, Player::NormalHairColor, 1.f, false, false);
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->badeline->Sprite->Scale.X = -1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.badeline.FloatTo (this.player.Position + new Vector2 (40f, -16f), new int? (-1), false, false, false);
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS06_StarJumpEnd::FeatherMinigame()
{
    this->breathing = System::MakeObject<BreathingMinigame>(false, this->rumbler);
    this->Level->Add(this->breathing);
    while (!this->breathing->Pausing)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS06_StarJumpEnd::EndFeatherMinigame()
{
    this->baddyCircling = false;
    this->breathing->Pausing = false;
    while (!this->breathing->Completed)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->breathing.reset();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS06_StarJumpEnd::BadelineFlyDown()
{
    this->badeline->Sprite->Play(u"fallFast", false, false);
    this->badeline->FloatSpeed = 600.f;
    this->badeline->FloatAccel = 1200.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.badeline.FloatTo (new Vector2 (this.badeline.X, this.Level.Camera.Y + 200f), null, true, true, false);
    
    this->badeline->RemoveSelf();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS06_StarJumpEnd::NothernLightsDown()
{
    System::SharedPtr<NorthernLights> bg = this->Level->Background->Get<System::SharedPtr<NorthernLights> >();
    if (bg != nullptr)
    {
        while (bg->NorthernLightsAlpha > 0.f)
        {
            bg->NorthernLightsAlpha -= Engine::get_DeltaTime() * 0.5f;
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS06_StarJumpEnd::SpinCharacters()
{
    Microsoft::Xna::Framework::Vector2 maddyStart = this->player->Position;
    Microsoft::Xna::Framework::Vector2 baddyStart = this->badeline->Position;
    Microsoft::Xna::Framework::Vector2 center = (maddyStart + baddyStart) / 2.f;
    float dist = System::Math::Abs(maddyStart.X - center.X);
    float timer = 1.5707964f;
    this->player->Sprite->Play(u"spin", false, false);
    this->badeline->Sprite->Play(u"spin", false, false);
    this->badeline->Sprite->Scale.X = 1.f;
    while (this->charactersSpinning)
    {
        int32_t num = (int32_t)(timer / 6.2831855f * 14.f + 10.f);
        this->player->Sprite->SetAnimationFrame(num);
        this->badeline->Sprite->SetAnimationFrame(num + 7);
        float num2 = (float)System::Math::Sin((double)timer);
        float num3 = (float)System::Math::Cos((double)timer);
        this->player->Position = center - Microsoft::Xna::Framework::Vector2(num2 * dist, num3 * 8.f);
        this->badeline->Position = center + Microsoft::Xna::Framework::Vector2(num2 * dist, num3 * 8.f);
        timer += Engine::get_DeltaTime() * 2.f;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->player->Facing = Celeste::Facings::Right;
    this->player->Sprite->Play(u"fallSlow", false, false);
    this->badeline->Sprite->Scale.X = -1.f;
    this->badeline->Sprite->Play(u"angry", false, false);
    this->badeline->AutoAnimator->Enabled = false;
    Microsoft::Xna::Framework::Vector2 maddyFrom = this->player->Position;
    Microsoft::Xna::Framework::Vector2 baddyFrom = this->badeline->Position;
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() * 3.f)
    {
        this->player->Position = Microsoft::Xna::Framework::Vector2::Lerp(maddyFrom, maddyStart, Ease::CubeOut(p));
        this->badeline->Position = Microsoft::Xna::Framework::Vector2::Lerp(baddyFrom, baddyStart, Ease::CubeOut(p));
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS06_StarJumpEnd::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    System::Details::LambdaCaptureHolder<System::SharedPtr<Celeste::Level>> _lch_level = level;
    System::SharedPtr<Celeste::Level>& _level = _lch_level.GetCapture();
    if (this->rumbler != nullptr)
    {
        this->rumbler->RemoveSelf();
        this->rumbler.reset();
    }
    if (this->breathing != nullptr)
    {
        this->breathing->RemoveSelf();
    }
    this->SetBloom(0.f);
    level->Session->Audio->Music->Event.reset();
    level->Session->Audio->Apply(false);
    level->Remove(this->player);
    level->UnloadLevel();
    level->EndCutscene();
    level->Session->SetFlag(u"plateau_2", true);
    level->SnapColorGrade(AreaData::Get(level)->ColorGrade);
    level->Session->Dreaming = false;
    level->Session->FirstLevel = false;
    if (this->WasSkipped)
    {
        level->OnEndOfFrame.connect(static_cast<std::function<void()>>([_lch_level, &_level]() -> void
        {
            _level->Session->Level = u"00";
            _level->Session->RespawnPoint = System::Nullable<Microsoft::Xna::Framework::Vector2>(_level->GetSpawnPoint(Microsoft::Xna::Framework::Vector2((float)_level->get_Bounds().get_Left(), (float)_level->get_Bounds().get_Bottom())));
            _level->LoadLevel(Celeste::Player::IntroTypes::None, false);
            FallEffects::Show(false);
            _level->Session->Audio->Music->Event = u"event:/music/lvl6/main";
            _level->Session->Audio->Apply(false);
        }));
        return;
    }
    Engine::set_Scene(System::MakeObject<OverworldReflectionsFall>(level, static_cast<System::Action<>>(static_cast<std::function<void()>>([_lch_level, &_level]() -> void
    {
        Audio::SetAmbience(nullptr, true);
        _level->Session->Level = u"04";
        _level->Session->RespawnPoint = System::Nullable<Microsoft::Xna::Framework::Vector2>(_level->GetSpawnPoint(Microsoft::Xna::Framework::Vector2((float)_level->get_Bounds().get_Center().X, (float)_level->get_Bounds().get_Top())));
        _level->LoadLevel(Celeste::Player::IntroTypes::Fall, false);
        _level->Add(System::MakeObject<BackgroundFadeIn>(Microsoft::Xna::Framework::Color::get_Black(), 2.f, 30.f));
        _level->get_Entities()->UpdateLists();
        
        {
            auto entity_enumerator = (_level->get_Tracker()->GetEntities<System::SharedPtr<CrystalStaticSpinner> >())->GetEnumerator();
            while (entity_enumerator->MoveNext())
            {
                auto&& entity = entity_enumerator->get_Current();
                
                (System::ExplicitCast<Celeste::CrystalStaticSpinner>(entity))->ForceInstantiate();
            }
        }
    })).template AddHeldVariable<System::Action<>>("_level", _level)));
}

void CS06_StarJumpEnd::SetBloom(float add)
{
    this->Level->Session->BloomBaseAdd = add;
    this->Level->Bloom->Base = AreaData::Get(this->Level)->BloomBase + add;
}

CS06_StarJumpEnd::~CS06_StarJumpEnd()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS06_StarJumpEnd::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS06_StarJumpEnd::theo", this->theo);
    result.Add("Celeste::CS06_StarJumpEnd::player", this->player);
    result.Add("Celeste::CS06_StarJumpEnd::bonfire", this->bonfire);
    result.Add("Celeste::CS06_StarJumpEnd::badeline", this->badeline);
    result.Add("Celeste::CS06_StarJumpEnd::plateau", this->plateau);
    result.Add("Celeste::CS06_StarJumpEnd::breathing", this->breathing);
    result.Add("Celeste::CS06_StarJumpEnd::tentacles", this->tentacles);
    result.Add("Celeste::CS06_StarJumpEnd::playerStart", this->playerStart);
    result.Add("Celeste::CS06_StarJumpEnd::cameraStart", this->cameraStart);
    result.Add("Celeste::CS06_StarJumpEnd::anxietySine", this->anxietySine);
    result.Add("Celeste::CS06_StarJumpEnd::shakingLoopSfx", this->shakingLoopSfx);
    result.Add("Celeste::CS06_StarJumpEnd::rumbler", this->rumbler);
}
#endif

} // namespace Celeste
