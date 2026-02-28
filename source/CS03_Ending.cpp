#include "CS03_Ending.h"

#include <system/setters_wrap.h>
#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/multicast_delegate.h>
#include <system/math.h>
#include <system/default.h>
#include <system/collections/ienumerator_ng.h>
#include <system/action.h>
#include <functional>

#include "VertexLight.h"
#include "SpotlightWipe.h"
#include "SoundSource.h"
#include "Solid.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "ResortRoofEnding.h"
#include "PlayerSprite.h"
#include "Player.h"
#include "Monocle/StateMachine.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/Hitbox.h"
#include "Monocle/EntityList.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Collider.h"
#include "Monocle/Camera.h"
#include "Monocle/Calc.h"
#include "Level.h"
#include "Input.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "Facings.h"
#include "Door.h"
#include "Distort.h"
#include "CollisionData.h"
#include "Celeste.h"
#include "Audio.h"
#include "AngryOshiro.h"

namespace Celeste
{
using Collision = System::MulticastDelegate<void(Celeste::CollisionData)>;
} // namespace Celeste


using namespace FMOD::Studio;
using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2506042081u, ::Celeste::CS03_Ending::BgFlash, ThisTypeBaseTypesInfo);

CS03_Ending::BgFlash::BgFlash() : Alpha(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Depth(10100);
}

void CS03_Ending::BgFlash::Render()
{
    System::SharedPtr<Camera> camera = (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Camera;
    Draw::Rect(camera->get_X() - 10.f, camera->get_Y() - 10.f, 340.f, 200.f, Microsoft::Xna::Framework::Color::get_Black() * this->Alpha);
}

CS03_Ending::BgFlash::~BgFlash()
{
}


RTTI_INFO_IMPL_HASH(3375901226u, ::Celeste::CS03_Ending, ThisTypeBaseTypesInfo);

const System::String CS03_Ending::Flag = u"oshiroEnding";

CS03_Ending::CS03_Ending(System::SharedPtr<ResortRoofEnding> roof, System::SharedPtr<Player> player)
    : CutsceneEntity(false, true), smashRumble(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->roof = roof;
    this->player = player;
    Celeste::CutsceneEntity::set_Depth(-1000000);
}

void CS03_Ending::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    level->RegisterAreaComplete();
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(level), true));
}

void CS03_Ending::Update()
{
    Celeste::CutsceneEntity::Update();
    if (this->smashRumble)
    {
        Input::Rumble(Celeste::RumbleStrength::Light, Celeste::RumbleLength::Short);
    }
}

void CS03_Ending::_anonymous_method_0(System::SharedPtr<CS03_Ending> self, System::SharedPtr<Monocle::Tween> t)
{
    this->angryOshiro->Sprite->Rotation = t->get_Eased() * -100.f * 0.017453292f;
}

System::SharedPtr<System::Collections::IEnumerator> CS03_Ending::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    this->player->StateMachine->set_State(11);
    this->player->StateMachine->Locked = true;
    this->player->ForceCameraUpdate = false;
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->player->DummyRunTo(this->roof->get_X() + this->roof->get_Width() - 32.f, true), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    this->player->DummyAutoAnimate = false;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    this->angryOshiro = Celeste::CutsceneEntity::get_Scene()->get_Entities()->FindFirst<System::SharedPtr<AngryOshiro> >();
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->MoveGhostTo(Microsoft::Xna::Framework::Vector2(this->roof->get_X() + 40.f, this->roof->get_Y() - 12.f)), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    this->player->DummyAutoAnimate = true;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return level.ZoomTo (new Vector2 (130f, 60f), 2f, 0.5f);
    
    this->player->Facing = Celeste::Facings::Left;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("CH3_OSHIRO_CHASE_END", new Func<IEnumerator>[] {
    	new Func<IEnumerator> (this.GhostSmash)
    });
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.GhostSmash (0.5f, true);
    
    Audio::SetMusic(nullptr, true, true);
    this->oshiroSprite.reset();
    System::SharedPtr<CS03_Ending::BgFlash> bgFlash = System::MakeObject<CS03_Ending::BgFlash>();
    bgFlash->Alpha = 1.f;
    level->Add(bgFlash);
    Distort::set_GameRate(0.f);
    System::SharedPtr<Sprite> sprite = GFX::SpriteBank->Create(u"oshiro_boss_lightning");
    sprite->Position = this->angryOshiro->Position + Microsoft::Xna::Framework::Vector2(140.f, -100.f);
    sprite->Rotation = Calc::Angle(sprite->Position, this->angryOshiro->Position + Microsoft::Xna::Framework::Vector2(0.f, 10.f));
    sprite->Play(u"once", false, false);
    Monocle::Entity::Add(sprite);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    Celeste::Celeste::Freeze(0.3f);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    level->Shake(0.3f);
    Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Long);
    this->smashRumble = false;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    Distort::set_GameRate(1.f);
    level->Flash(Microsoft::Xna::Framework::Color::get_White(), false);
    this->player->DummyGravity = false;
    this->angryOshiro->Sprite->Play(u"transformBack", false, false);
    this->player->Sprite->Play(u"fall", false, false);
    this->roof->BeginFalling = true;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    Engine::TimeRate = 0.01f;
    this->player->Sprite->Play(u"fallFast", false, false);
    this->player->DummyGravity = true;
    this->player->Speed.Y = -200.f;
    this->player->Speed.X = 300.f;
    Microsoft::Xna::Framework::Vector2 oshiroFallSpeed(-100.f, -250.f);
    System::SharedPtr<Tween> tween = Tween::Create(Monocle::Tween::TweenMode::Oneshot, Ease::SineInOut, 1.5f, true);
    tween->OnUpdate = std::bind(&CS03_Ending::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1);
    Monocle::Entity::Add(tween);
    float t2;
    for (t2 = 0.f; t2 < 2.f; t2 += Engine::get_DeltaTime())
    {
        oshiroFallSpeed.X = Calc::Approach(oshiroFallSpeed.X, 0.f, Engine::get_DeltaTime() * 400.f);
        oshiroFallSpeed.Y += Engine::get_DeltaTime() * 800.f;
        this->angryOshiro->Position += oshiroFallSpeed * Engine::get_DeltaTime();
        bgFlash->Alpha = Calc::Approach(bgFlash->Alpha, 0.f, Engine::get_RawDeltaTime());
        Engine::TimeRate = Calc::Approach(Engine::TimeRate, 1.f, Engine::get_RawDeltaTime() * 0.6f);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    level->DirectionalShake(Microsoft::Xna::Framework::Vector2(0.f, -1.f), 0.5f);
    Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Long);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    bgFlash.reset();
    oshiroFallSpeed = System::Default<Microsoft::Xna::Framework::Vector2>();
    while (!this->player->OnGround(1))
    {
        this->player->MoveV(1.f, static_cast<Collision>(nullptr), nullptr);
    }
    this->player->DummyAutoAnimate = false;
    this->player->Sprite->Play(u"tired", false, false);
    this->angryOshiro->RemoveSelf();
    Celeste::CutsceneEntity::get_Scene()->Add(this->oshiro = System::MakeObject<Entity>(Microsoft::Xna::Framework::Vector2((float)(level->get_Bounds().get_Left() + 110), this->player->get_Y())));
    this->oshiro->Add(this->oshiroSprite = GFX::SpriteBank->Create(u"oshiro"));
    this->oshiroSprite->Play(u"fall", false, false);
    this->oshiroSprite->Scale.X = 1.f;
    this->oshiro->set_Collider(System::MakeObject<Hitbox>(8.f, 8.f, -4.f, -8.f));
    this->oshiro->Add(System::MakeObject<VertexLight>(Microsoft::Xna::Framework::Vector2(0.f, -8.f), Microsoft::Xna::Framework::Color::get_White(), 1.f, 16, 32));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return CutsceneEntity.CameraTo (this.player.CameraTarget + new Vector2 (0f, 40f), 1f, Ease.CubeOut, 0f);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1.5f;
    
    Audio::SetMusic(u"event:/music/lvl3/intro", true, true);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 3f;
    
    Audio::Play(u"event:/char/oshiro/chat_get_up", this->oshiro->Position);
    this->oshiroSprite->Play(u"recover", false, false);
    float target = this->oshiro->get_Y() + 4.f;
    while (this->oshiro->get_Y() != target)
    {
        this->oshiro->set_Y(Calc::Approach(this->oshiro->get_Y(), target, 6.f * Engine::get_DeltaTime()));
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.6f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("CH3_ENDING", new Func<IEnumerator>[] {
    	new Func<IEnumerator> (this.OshiroTurns)
    });
    
    Monocle::Entity::Add(System::MakeObject<Coroutine>(CutsceneEntity::CameraTo(level->Camera->Position + Microsoft::Xna::Framework::Vector2(-80.f, 0.f), 3.f, static_cast<Ease::Easer>(nullptr), 0.f), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    this->oshiroSprite->Scale.X = -1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    t2 = 0.f;
    this->oshiro->Add(System::MakeObject<SoundSource>(u"event:/char/oshiro/move_08_roof07_exit"));
    while (this->oshiro->get_X() > (float)(level->get_Bounds().get_Left() - 16))
    {
        System::setter_sub_wrap(static_cast<Entity*>(this->oshiro.GetPointer()), &Entity::get_X, &Entity::set_X, 40.f * Engine::get_DeltaTime());
        this->oshiroSprite->set_Y((float)System::Math::Sin((double)(t2 += Engine::get_DeltaTime() * 2.f)) * 2.f);
        System::SharedPtr<Door> door = this->oshiro->CollideFirst<System::SharedPtr<Door> >();
        if (door != nullptr)
        {
            door->Open(this->oshiro->get_X());
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Monocle::Entity::Add(System::MakeObject<Coroutine>(CutsceneEntity::CameraTo(level->Camera->Position + Microsoft::Xna::Framework::Vector2(80.f, 0.f), 2.f, static_cast<Ease::Easer>(nullptr), 0.f), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1.2f;
    
    this->player->DummyAutoAnimate = true;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkTo (this.player.X - 16f, false, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 2f;
    
    this->player->Facing = Celeste::Facings::Right;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    this->player->ForceCameraUpdate = false;
    this->player->Add(System::MakeObject<Coroutine>(this->RunPlayerRight(), true));
    Celeste::CutsceneEntity::EndCutscene(level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS03_Ending::OshiroTurns()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    this->oshiroSprite->Scale.X = -1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS03_Ending::MoveGhostTo(Microsoft::Xna::Framework::Vector2 target)
{
    if (this->angryOshiro == nullptr)
    {
        // CSPORTCPP: Unsupported statement type YieldBreakStatement
        //yield break;
        
    }
    target.Y -= this->angryOshiro->get_Height() / 2.f;
    this->angryOshiro->EnterDummyMode();
    this->angryOshiro->Collidable = false;
    while (this->angryOshiro->Position != target)
    {
        this->angryOshiro->Position = Calc::Approach(this->angryOshiro->Position, target, 64.f * Engine::get_DeltaTime());
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS03_Ending::GhostSmash()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.GhostSmash (0f, false);
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS03_Ending::GhostSmash(float topDelay, bool final)
{
    if (this->angryOshiro == nullptr)
    {
        // CSPORTCPP: Unsupported statement type YieldBreakStatement
        //yield break;
        
    }
    if (final)
    {
        this->smashSfx = Audio::Play(u"event:/char/oshiro/boss_slam_final", this->angryOshiro->Position);
    }
    else
    {
        this->smashSfx = Audio::Play(u"event:/char/oshiro/boss_slam_first", this->angryOshiro->Position);
    }
    float from = this->angryOshiro->get_Y();
    float to = this->angryOshiro->get_Y() - 32.f;
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() * 2.f)
    {
        this->angryOshiro->set_Y(Microsoft::Xna::Framework::MathHelper::Lerp(from, to, Ease::CubeOut(p)));
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return topDelay;
    
    float ground = from + 20.f;
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() * 8.f)
    {
        this->angryOshiro->set_Y(Microsoft::Xna::Framework::MathHelper::Lerp(to, ground, Ease::CubeOut(p)));
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->angryOshiro->Squish();
    this->Level->Shake(0.5f);
    Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Medium);
    this->smashRumble = true;
    this->roof->StartShaking(0.5f);
    if (!final)
    {
        for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() * 16.f)
        {
            this->angryOshiro->set_Y(Microsoft::Xna::Framework::MathHelper::Lerp(ground, from, Ease::CubeOut(p)));
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
    }
    else
    {
        this->angryOshiro->set_Y((ground + from) / 2.f);
    }
    if (this->angryOshiro == nullptr)
    {
        // CSPORTCPP: Unsupported statement type YieldBreakStatement
        //yield break;
        
    }
    this->player->DummyAutoAnimate = false;
    this->player->Sprite->Play(u"shaking", false, false);
    this->roof->Wobble(this->angryOshiro, final);
    if (!final)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.5f;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS03_Ending::RunPlayerRight()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.75f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyRunTo (this.player.X + 128f, false);
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS03_Ending::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    Audio::SetMusic(u"event:/music/lvl3/intro", true, true);
    Audio::Stop(this->smashSfx, true);
    level->CompleteArea(true, false, false);
    SpotlightWipe::FocusPoint = Microsoft::Xna::Framework::Vector2(192.f, 120.f);
}

CS03_Ending::~CS03_Ending()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS03_Ending::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS03_Ending::roof", this->roof);
    result.Add("Celeste::CS03_Ending::angryOshiro", this->angryOshiro);
    result.Add("Celeste::CS03_Ending::player", this->player);
    result.Add("Celeste::CS03_Ending::oshiro", this->oshiro);
    result.Add("Celeste::CS03_Ending::oshiroSprite", this->oshiroSprite);
    result.Add("Celeste::CS03_Ending::smashSfx", this->smashSfx);
}
#endif

} // namespace Celeste
