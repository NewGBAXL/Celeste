#include "WaveDashTutorialMachine.h"

#include <system/scope_guard.h>
#include <system/collections/ienumerator_ng.h>

#include "WaveDashPresentation.h"
#include "TalkComponent.h"
#include "Tags.h"
#include "SoundSource.h"
#include "Solid.h"
#include "Player.h"
#include "Platform.h"
#include "Monocle/Tracker.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "FMOD/RESULT.h"
#include "EntityData.h"
#include "Audio.h"


using namespace FMOD::Studio;
using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(805297877u, ::Celeste::WaveDashTutorialMachine, ThisTypeBaseTypesInfo);

WaveDashTutorialMachine::WaveDashTutorialMachine(Microsoft::Xna::Framework::Vector2 position)
    : JumpThru(position, 88, true), insideEase(0), cameraEase(0), playerInside(false), inCutscene(false)
    , interactStartZoom(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Celeste::JumpThru::set_Tag(BitTag::to_Int32(Tags::TransitionUpdate));
    Celeste::JumpThru::set_Depth(1000);
    Celeste::JumpThru::get_Hitbox()->Position = Microsoft::Xna::Framework::Vector2(-41.f, -59.f);
    Monocle::Entity::Add(this->backSprite = System::MakeObject<Image>(GFX::Game->idx_get(u"objects/wavedashtutorial/building_back")));
    this->backSprite->JustifyOrigin(0.5f, 1.f);
    Monocle::Entity::Add(this->noise = System::MakeObject<Sprite>(GFX::Game, u"objects/wavedashtutorial/noise"));
    this->noise->AddLoop(u"static", u"", 0.05f);
    this->noise->Play(u"static", false, false);
    this->noise->CenterOrigin();
    this->noise->Position = Microsoft::Xna::Framework::Vector2(0.f, -30.f);
    this->noise->Color = Microsoft::Xna::Framework::Color::get_White() * 0.5f;
    Monocle::Entity::Add(this->frontLeftSprite = System::MakeObject<Image>(GFX::Game->idx_get(u"objects/wavedashtutorial/building_front_left")));
    this->frontLeftSprite->JustifyOrigin(0.5f, 1.f);
    Monocle::Entity::Add(this->talk = System::MakeObject<TalkComponent>(Microsoft::Xna::Framework::Rectangle(-12, -8, 24, 8), Microsoft::Xna::Framework::Vector2(0.f, -50.f), static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&WaveDashTutorialMachine::OnInteract, this)), nullptr));
    this->talk->Enabled = false;
    this->SurfaceSoundIndex = 42;
}

WaveDashTutorialMachine::WaveDashTutorialMachine(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 position)
    : WaveDashTutorialMachine(data->Position + position)
{
}

void WaveDashTutorialMachine::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    scene->Add(this->frontEntity = System::MakeObject<Entity>(this->Position));
    this->frontEntity->set_Tag(BitTag::to_Int32(Tags::TransitionUpdate));
    this->frontEntity->set_Depth(-10500);
    this->frontEntity->Add(this->frontRightSprite = System::MakeObject<Image>(GFX::Game->idx_get(u"objects/wavedashtutorial/building_front_right")));
    this->frontRightSprite->JustifyOrigin(0.5f, 1.f);
    this->frontEntity->Add(this->neon = System::MakeObject<Sprite>(GFX::Game, u"objects/wavedashtutorial/neon_"));
    this->neon->AddLoop(u"loop", u"", 0.07f);
    this->neon->Play(u"loop", false, false);
    this->neon->JustifyOrigin(0.5f, 1.f);
    scene->Add(this->frontWall = System::MakeObject<Solid>(this->Position + Microsoft::Xna::Framework::Vector2(-41.f, -59.f), 88.f, 38.f, true));
    this->frontWall->SurfaceSoundIndex = 42;
}

void WaveDashTutorialMachine::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::JumpThru::Awake(scene);
    Monocle::Entity::Add(this->signSfx = System::MakeObject<SoundSource>(Microsoft::Xna::Framework::Vector2(8.f, -16.f), u"event:/new_content/env/local/cafe_sign"));
}

void WaveDashTutorialMachine::Update()
{
    Celeste::Platform::Update();
    if (!this->inCutscene)
    {
        System::SharedPtr<Player> entity = Celeste::JumpThru::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (entity != nullptr)
        {
            this->frontWall->Collidable = true;
            bool flag = (entity->get_X() > Celeste::JumpThru::get_X() - 37.f && entity->get_X() < Celeste::JumpThru::get_X() + 46.f && entity->get_Y() > Celeste::JumpThru::get_Y() - 58.f) || this->frontWall->CollideCheck(entity);
            if (flag != this->playerInside)
            {
                this->playerInside = flag;
                if (this->playerInside)
                {
                    this->signSfx->Stop(true);
                    this->snapshot = Audio::CreateSnapshot(u"snapshot:/game_10_inside_cafe", true);
                }
                else
                {
                    this->signSfx->Play(u"event:/new_content/env/local/cafe_sign", nullptr, 0.f);
                    Audio::ReleaseSnapshot(this->snapshot);
                    this->snapshot.reset();
                }
            }
        }
        Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->ZoomSnap(Microsoft::Xna::Framework::Vector2(160.f, 90.f), 1.f + Ease::QuadInOut(this->cameraEase) * 0.75f);
    }
    this->talk->Enabled = this->playerInside;
    this->frontWall->Collidable = !this->playerInside;
    this->insideEase = Calc::Approach(this->insideEase, this->playerInside ? 1.f : 0.f, Engine::get_DeltaTime() * 4.f);
    this->cameraEase = Calc::Approach(this->cameraEase, this->playerInside ? 1.f : 0.f, Engine::get_DeltaTime() * 2.f);
    this->frontRightSprite->Color = Microsoft::Xna::Framework::Color::get_White() * (1.f - this->insideEase);
    this->frontLeftSprite->Color = this->frontRightSprite->Color;
    this->neon->Color = this->frontRightSprite->Color;
    this->frontRightSprite->Visible = (this->insideEase < 1.f);
    this->frontLeftSprite->Visible = (this->insideEase < 1.f);
    this->neon->Visible = (this->insideEase < 1.f);
    if (Celeste::JumpThru::get_Scene()->OnInterval(0.05f))
    {
        this->noise->Scale = Calc::Choose(Calc::Random, Microsoft::Xna::Framework::Vector2(1.f, 1.f), Microsoft::Xna::Framework::Vector2(-1.f, 1.f), Microsoft::Xna::Framework::Vector2(1.f, -1.f), Microsoft::Xna::Framework::Vector2(-1.f, -1.f));
    }
}

void WaveDashTutorialMachine::OnInteract(System::SharedPtr<Player> player)
{
    if (!this->inCutscene)
    {
        System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Celeste::JumpThru::get_Scene());
        if (this->usingSfx != nullptr)
        {
            Audio::SetParameter(this->usingSfx, u"end", 1.f);
            Audio::Stop(this->usingSfx, true);
        }
        this->inCutscene = true;
        this->interactStartZoom = level->ZoomTarget;
        level->StartCutscene(System::Action<System::SharedPtr<Level>>(std::bind(&Celeste::WaveDashTutorialMachine::SkipInteraction, System::WeakPtr<WaveDashTutorialMachine>(this), std::placeholders::_1)), true, false, false);
        Monocle::Entity::Add(this->routine = System::MakeObject<Coroutine>(this->InteractRoutine(player), true));
    }
}

System::SharedPtr<System::Collections::IEnumerator> WaveDashTutorialMachine::InteractRoutine(System::SharedPtr<Player> player)
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Celeste::JumpThru::get_Scene());
    player->StateMachine->set_State(11);
    player->StateMachine->Locked = true;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return CutsceneEntity.CameraTo (new Vector2 (base.X, base.Y - 30f) - new Vector2 (160f, 90f), 0.25f, Ease.CubeOut, 0f);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return level.ZoomTo (new Vector2 (160f, 90f), 10f, 1f);
    
    this->usingSfx = Audio::Play(u"event:/state/cafe_computer_active", player->Position);
    Audio::Play(u"event:/new_content/game/10_farewell/cafe_computer_on", player->Position);
    Audio::Play(u"event:/new_content/game/10_farewell/cafe_computer_startupsfx", player->Position);
    this->presentation = System::MakeObject<WaveDashPresentation>(this->usingSfx);
    Celeste::JumpThru::get_Scene()->Add(this->presentation);
    while (this->presentation->get_Viewing())
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return level.ZoomTo (new Vector2 (160f, 90f), this.interactStartZoom, 1f);
    
    player->StateMachine->Locked = false;
    player->StateMachine->set_State(0);
    this->inCutscene = false;
    level->EndCutscene();
    Audio::SetAltMusic(nullptr);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void WaveDashTutorialMachine::SkipInteraction(System::SharedPtr<Level> level)
{
    Audio::SetAltMusic(nullptr);
    this->inCutscene = false;
    level->ZoomSnap(Microsoft::Xna::Framework::Vector2(160.f, 90.f), this->interactStartZoom);
    if (this->usingSfx != nullptr)
    {
        Audio::SetParameter(this->usingSfx, u"end", 1.f);
        this->usingSfx->release();
    }
    if (this->presentation != nullptr)
    {
        this->presentation->RemoveSelf();
    }
    this->presentation.reset();
    if (this->routine != nullptr)
    {
        this->routine->RemoveSelf();
    }
    this->routine.reset();
    System::SharedPtr<Player> entity = level->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity != nullptr)
    {
        entity->StateMachine->Locked = false;
        entity->StateMachine->set_State(0);
    }
}

void WaveDashTutorialMachine::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Removed(scene);
    this->Dispose();
}

void WaveDashTutorialMachine::SceneEnd(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::SceneEnd(scene);
    this->Dispose();
}

void WaveDashTutorialMachine::Dispose()
{
    if (this->usingSfx != nullptr)
    {
        Audio::SetParameter(this->usingSfx, u"quit", 1.f);
        this->usingSfx->release();
        this->usingSfx.reset();
    }
    Audio::ReleaseSnapshot(this->snapshot);
    this->snapshot.reset();
}

WaveDashTutorialMachine::~WaveDashTutorialMachine()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void WaveDashTutorialMachine::GetSharedMembers(System::Object::shared_members_type& result) const
{
    JumpThru::GetSharedMembers(result);
    
    result.Add("Celeste::WaveDashTutorialMachine::frontEntity", this->frontEntity);
    result.Add("Celeste::WaveDashTutorialMachine::backSprite", this->backSprite);
    result.Add("Celeste::WaveDashTutorialMachine::frontRightSprite", this->frontRightSprite);
    result.Add("Celeste::WaveDashTutorialMachine::frontLeftSprite", this->frontLeftSprite);
    result.Add("Celeste::WaveDashTutorialMachine::noise", this->noise);
    result.Add("Celeste::WaveDashTutorialMachine::neon", this->neon);
    result.Add("Celeste::WaveDashTutorialMachine::frontWall", this->frontWall);
    result.Add("Celeste::WaveDashTutorialMachine::routine", this->routine);
    result.Add("Celeste::WaveDashTutorialMachine::presentation", this->presentation);
    result.Add("Celeste::WaveDashTutorialMachine::snapshot", this->snapshot);
    result.Add("Celeste::WaveDashTutorialMachine::usingSfx", this->usingSfx);
    result.Add("Celeste::WaveDashTutorialMachine::signSfx", this->signSfx);
    result.Add("Celeste::WaveDashTutorialMachine::talk", this->talk);
}
#endif

} // namespace Celeste
