#include "CS04_MirrorPortal.h"

#include <system/setters_wrap.h>
#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/multicast_delegate.h>
#include <system/math.h>
#include <system/details/lambda_capture_holder.h>
#include <system/default.h>
#include <system/collections/ienumerator_ng.h>
#include <system/action.h>
#include <functional>
#include <cstdint>

#include "TempleMirrorPortal.h"
#include "Tags.h"
#include "SoundSource.h"
#include "Solid.h"
#include "PlayerSprite.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Camera.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Level.h"
#include "Leader.h"
#include "Glitch.h"
#include "Facings.h"
#include "CollisionData.h"
#include "Audio.h"
#include "AreaMode.h"

namespace Celeste
{
using Collision = System::MulticastDelegate<void(Celeste::CollisionData)>;
} // namespace Celeste


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(410864137u, ::Celeste::CS04_MirrorPortal::Fader, ThisTypeBaseTypesInfo);

CS04_MirrorPortal::Fader::Fader() : Target(0), Ended(false), fade(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Depth(-1000000);
}

void CS04_MirrorPortal::Fader::Update()
{
    this->fade = Calc::Approach(this->fade, this->Target, Engine::get_DeltaTime() * 0.5f);
    if (this->Target <= 0.f && this->fade <= 0.f && this->Ended)
    {
        Monocle::Entity::RemoveSelf();
    }
    Monocle::Entity::Update();
}

void CS04_MirrorPortal::Fader::Render()
{
    System::SharedPtr<Camera> camera = (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Camera;
    if (this->fade > 0.f)
    {
        Draw::Rect(camera->get_X() - 10.f, camera->get_Y() - 10.f, 340.f, 200.f, Microsoft::Xna::Framework::Color::get_Black() * this->fade);
    }
    System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity != nullptr && !entity->OnGround(2))
    {
        entity->Render();
    }
}

CS04_MirrorPortal::Fader::~Fader()
{
}


RTTI_INFO_IMPL_HASH(3325683853u, ::Celeste::CS04_MirrorPortal, ThisTypeBaseTypesInfo);

CS04_MirrorPortal::CS04_MirrorPortal(System::SharedPtr<Player> player, System::SharedPtr<TempleMirrorPortal> portal)
    : CutsceneEntity(true, false)
{
    this->player = player;
    this->portal = portal;
}

void CS04_MirrorPortal::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(level), true));
    level->Add(this->fader = System::MakeObject<CS04_MirrorPortal::Fader>());
}

System::SharedPtr<System::Collections::IEnumerator> CS04_MirrorPortal::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    this->player->StateMachine->set_State(11);
    this->player->StateMachine->Locked = true;
    this->player->Dashes = 1;
    if (static_cast<AreaMode>(level->Session->Area->Mode) == Celeste::AreaMode::Normal)
    {
        Audio::SetMusic(nullptr, true, true);
    }
    else
    {
        Monocle::Entity::Add(System::MakeObject<Coroutine>(this->MusicFadeOutBSide(), true));
    }
    Monocle::Entity::Add(this->sfx = System::MakeObject<SoundSource>());
    this->sfx->Position = this->portal->get_Center();
    this->sfx->Play(u"event:/music/lvl5/mirror_cutscene", nullptr, 0.f);
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->CenterCamera(), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkToExact ((int)this.portal.X, false, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkToExact ((int)this.portal.X - 16, false, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkToExact ((int)this.portal.X + 16, false, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    this->player->Facing = Celeste::Facings::Left;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkToExact ((int)this.portal.X, false, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    this->player->DummyAutoAnimate = false;
    this->player->Sprite->Play(u"lookUp", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    this->player->DummyAutoAnimate = true;
    this->portal->Activate();
    Monocle::Entity::Add(System::MakeObject<Coroutine>(level->ZoomTo(Microsoft::Xna::Framework::Vector2(160.f, 90.f), 3.f, 12.f), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    this->player->ForceStrongWindHair.X = -1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkToExact ((int)this.player.X + 12, true, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    this->player->Facing = Celeste::Facings::Right;
    this->player->DummyAutoAnimate = false;
    this->player->DummyGravity = false;
    this->player->Sprite->Play(u"runWind", false, false);
    while (this->player->Sprite->Rate > 0.f)
    {
        this->player->MoveH(this->player->Sprite->Rate * 10.f * Engine::get_DeltaTime(), static_cast<Collision>(nullptr), nullptr);
        this->player->MoveV(-(1.f - this->player->Sprite->Rate) * 6.f * Engine::get_DeltaTime(), static_cast<Collision>(nullptr), nullptr);
        this->player->Sprite->Rate -= Engine::get_DeltaTime() * 0.15f;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    this->player->Sprite->Play(u"fallFast", false, false);
    this->player->Sprite->Rate = 1.f;
    Microsoft::Xna::Framework::Vector2 target = this->portal->get_Center() + Microsoft::Xna::Framework::Vector2(0.f, 8.f);
    Microsoft::Xna::Framework::Vector2 from = this->player->Position;
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() * 2.f)
    {
        this->player->Position = from + (target - from) * Ease::SineInOut(p);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->player->ForceStrongWindHair.X = 0.f;
    target = System::Default<Microsoft::Xna::Framework::Vector2>();
    from = System::Default<Microsoft::Xna::Framework::Vector2>();
    this->fader->Target = 1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 2f;
    
    this->player->Sprite->Play(u"sleep", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return level.ZoomBack (1f);
    
    if (static_cast<AreaMode>(level->Session->Area->Mode) == Celeste::AreaMode::Normal)
    {
        level->Session->ColorGrade = u"templevoid";
        for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime())
        {
            Glitch::Value = p * 0.05f;
            level->ScreenPadding = 32.f * p;
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
    }
    while ((this->portal->DistortionFade -= Engine::get_DeltaTime() * 2.f) > 0.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Celeste::CutsceneEntity::EndCutscene(level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS04_MirrorPortal::CenterCamera()
{
    System::SharedPtr<Camera> camera = this->Level->Camera;
    Microsoft::Xna::Framework::Vector2 target = this->portal->get_Center() - Microsoft::Xna::Framework::Vector2(160.f, 90.f);
    while ((camera->get_Position() - target).Length() > 1.f)
    {
        System::setter_add_wrap(static_cast<Camera*>(camera.GetPointer()), &Camera::get_Position, &Camera::set_Position, (target - camera->get_Position()) * (1.f - (float)System::Math::Pow(0.009999999776482582, (double)Engine::get_DeltaTime())));
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS04_MirrorPortal::MusicFadeOutBSide()
{
    for (float p = 1.f; p > 0.f; p -= Engine::get_DeltaTime())
    {
        Audio::SetMusicParam(u"fade", p);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Audio::SetMusicParam(u"fade", 0.f);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS04_MirrorPortal::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    System::Details::LambdaCaptureHolder<System::SharedPtr<Celeste::Level>> _lch_level = level;
    System::SharedPtr<Celeste::Level>& _level = _lch_level.GetCapture();
    auto self = System::SharedPtr<CS04_MirrorPortal>(this);
    level->OnEndOfFrame.connect(static_cast<std::function<void()>>([_lch_level, &_level, self]() -> void
    {
        if (self->fader != nullptr && !self->WasSkipped)
        {
            self->fader->set_Tag(BitTag::to_Int32(Tags::Global));
            self->fader->Target = 0.f;
            self->fader->Ended = true;
        }
        Leader::StoreStrawberries(self->player->Leader);
        _level->Remove(self->player);
        _level->UnloadLevel();
        _level->Session->Dreaming = true;
        _level->Session->Keys->Clear();
        if (static_cast<AreaMode>(_level->Session->Area->Mode) == Celeste::AreaMode::Normal)
        {
            _level->Session->Level = u"void";
            _level->Session->RespawnPoint = System::Nullable<Microsoft::Xna::Framework::Vector2>(_level->GetSpawnPoint(Microsoft::Xna::Framework::Vector2((float)_level->get_Bounds().get_Left(), (float)_level->get_Bounds().get_Top())));
            _level->LoadLevel(Celeste::Player::IntroTypes::TempleMirrorVoid, false);
        }
        else
        {
            _level->Session->Level = u"c-00";
            _level->Session->RespawnPoint = System::Nullable<Microsoft::Xna::Framework::Vector2>(_level->GetSpawnPoint(Microsoft::Xna::Framework::Vector2((float)_level->get_Bounds().get_Left(), (float)_level->get_Bounds().get_Top())));
            _level->LoadLevel(Celeste::Player::IntroTypes::WakeUp, false);
            Audio::SetMusicParam(u"fade", 1.f);
        }
        Leader::RestoreStrawberries(_level->get_Tracker()->GetEntity<System::SharedPtr<Player> >()->Leader);
        _level->Camera->Y -= 8.f;
        if (!self->WasSkipped && _level->Wipe != nullptr)
        {
            _level->Wipe->Cancel();
        }
        if (self->fader != nullptr)
        {
            self->fader->RemoveTag(BitTag::to_Int32(Tags::Global));
        }
    }));
}

CS04_MirrorPortal::~CS04_MirrorPortal()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS04_MirrorPortal::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS04_MirrorPortal::player", this->player);
    result.Add("Celeste::CS04_MirrorPortal::portal", this->portal);
    result.Add("Celeste::CS04_MirrorPortal::fader", this->fader);
    result.Add("Celeste::CS04_MirrorPortal::sfx", this->sfx);
}
#endif

} // namespace Celeste
