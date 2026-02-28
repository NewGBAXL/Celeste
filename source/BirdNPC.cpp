#include "BirdNPC.h"

#include <system/setters_wrap.h>
#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/math.h>
#include <system/details/lambda_capture_holder.h>
#include <system/default.h>
#include <system/collections/ienumerator_ng.h>
#include <system/action.h>
#include <functional>

#include "VertexLight.h"
#include "Tags.h"
#include "StaticMover.h"
#include "SoundSource.h"
#include "Solid.h"
#include "SaveData.h"
#include "Player.h"
#include "Monocle/Tween.h"
#include "Monocle/Tracker.h"
#include "Monocle/StateMachine.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/SimpleCurve.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/MTexture.h"
#include "Monocle/EntityList.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Camera.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "Lightning.h"
#include "LevelData.h"
#include "Level.h"
#include "Language.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "Facings.h"
#include "EntityData.h"
#include "Dust.h"
#include "Dialog.h"
#include "CS00_Ending.h"
#include "Bridge.h"
#include "BirdTutorialGui.h"
#include "Audio.h"
#include "Assists.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(4029656799u, ::Celeste::BirdNPC, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> BirdNPC::P_Feather;
System::String BirdNPC::FlownFlag = u"bird_fly_away_";

void BirdNPC::_anonymous_method_0(System::SharedPtr<BirdNPC> self, System::String spr)
{
    if (this->level != nullptr && Celeste::Actor::get_X() > this->level->Camera->Left + 64.f && Celeste::Actor::get_X() < this->level->Camera->Right - 64.f && (System::ObjectExt::Equals(spr, u"peck") || System::ObjectExt::Equals(spr, u"peckRare")) && this->Sprite->get_CurrentAnimationFrame() == 6)
    {
        Audio::Play(u"event:/game/general/bird_peck", this->Position);
    }
    if (this->level != nullptr && this->level->Session->Area->ID == 10 && !this->DisableFlapSfx)
    {
        BirdNPC::FlapSfxCheck(this->Sprite);
    }
}

BirdNPC::BirdNPC(Microsoft::Xna::Framework::Vector2 position, BirdNPC::Modes mode) : Actor(position)
    , Facing(Celeste::Facings::Left), AutoFly(false), FlyAwayUp(true), WaitForLightningPostDelay(0)
    , DisableFlapSfx(false), mode(((Celeste::BirdNPC::Modes)0)), onlyOnce(false), onlyIfPlayerLeft(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->Sprite = GFX::SpriteBank->Create(u"bird"));
    this->Sprite->Scale.X = (float)this->Facing;
    this->Sprite->UseRawDeltaTime = true;
    this->Sprite->OnFrameChange = std::bind(&BirdNPC::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1);
    Monocle::Entity::Add(this->Light = System::MakeObject<VertexLight>(Microsoft::Xna::Framework::Vector2(0.f, -8.f), Microsoft::Xna::Framework::Color::get_White(), 1.f, 8, 32));
    this->StartPosition = this->Position;
    this->SetMode(mode);
}

BirdNPC::BirdNPC(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : BirdNPC(data->Position + offset, data->Enum<BirdNPC::Modes>(u"mode", Celeste::BirdNPC::Modes::None))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->EntityID = Celeste::EntityID(data->Level->Name, data->ID);
    this->nodes = data->NodesOffset(offset);
    this->onlyOnce = data->Bool(u"onlyOnce", false);
    this->onlyIfPlayerLeft = data->Bool(u"onlyIfPlayerLeft", false);
}

void BirdNPC::SetMode(BirdNPC::Modes mode)
{
    this->mode = mode;
    if (this->tutorialRoutine != nullptr)
    {
        this->tutorialRoutine->RemoveSelf();
    }
    if (mode == Celeste::BirdNPC::Modes::ClimbingTutorial)
    {
        Monocle::Entity::Add(this->tutorialRoutine = System::MakeObject<Coroutine>(this->ClimbingTutorial(), true));
        return;
    }
    if (mode == Celeste::BirdNPC::Modes::DashingTutorial)
    {
        Monocle::Entity::Add(this->tutorialRoutine = System::MakeObject<Coroutine>(this->DashingTutorial(), true));
        return;
    }
    if (mode == Celeste::BirdNPC::Modes::DreamJumpTutorial)
    {
        Monocle::Entity::Add(this->tutorialRoutine = System::MakeObject<Coroutine>(this->DreamJumpTutorial(), true));
        return;
    }
    if (mode == Celeste::BirdNPC::Modes::SuperWallJumpTutorial)
    {
        Monocle::Entity::Add(this->tutorialRoutine = System::MakeObject<Coroutine>(this->SuperWallJumpTutorial(), true));
        return;
    }
    if (mode == Celeste::BirdNPC::Modes::HyperJumpTutorial)
    {
        Monocle::Entity::Add(this->tutorialRoutine = System::MakeObject<Coroutine>(this->HyperJumpTutorial(), true));
        return;
    }
    if (mode == Celeste::BirdNPC::Modes::FlyAway)
    {
        Monocle::Entity::Add(this->tutorialRoutine = System::MakeObject<Coroutine>(this->WaitRoutine(), true));
        return;
    }
    if (mode == Celeste::BirdNPC::Modes::Sleeping)
    {
        this->Sprite->Play(u"sleep", false, false);
        this->Facing = Celeste::Facings::Right;
        return;
    }
    if (mode == Celeste::BirdNPC::Modes::MoveToNodes)
    {
        Monocle::Entity::Add(this->tutorialRoutine = System::MakeObject<Coroutine>(this->MoveToNodesRoutine(), true));
        return;
    }
    if (mode == Celeste::BirdNPC::Modes::WaitForLightningOff)
    {
        Monocle::Entity::Add(this->tutorialRoutine = System::MakeObject<Coroutine>(this->WaitForLightningOffRoutine(), true));
    }
}

void BirdNPC::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    this->level = (System::AsCast<Celeste::Level>(scene));
    if (this->mode == Celeste::BirdNPC::Modes::ClimbingTutorial && this->level->Session->GetLevelFlag(u"2"))
    {
        Monocle::Entity::RemoveSelf();
        return;
    }
    if (this->mode == Celeste::BirdNPC::Modes::FlyAway && this->level->Session->GetFlag(BirdNPC::FlownFlag + this->level->Session->Level))
    {
        Monocle::Entity::RemoveSelf();
    }
}

void BirdNPC::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Awake(scene);
    if (this->mode == Celeste::BirdNPC::Modes::SuperWallJumpTutorial)
    {
        System::SharedPtr<Player> entity = scene->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (entity != nullptr && entity->get_Y() < Celeste::Actor::get_Y() + 32.f)
        {
            Monocle::Entity::RemoveSelf();
        }
    }
    if (this->onlyIfPlayerLeft)
    {
        System::SharedPtr<Player> entity2 = this->level->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (entity2 != nullptr && entity2->get_X() > Celeste::Actor::get_X())
        {
            Monocle::Entity::RemoveSelf();
        }
    }
}

bool BirdNPC::IsRiding(System::SharedPtr<Solid> solid)
{
    return Celeste::Actor::get_Scene()->CollideCheck(Microsoft::Xna::Framework::Rectangle((int32_t)Celeste::Actor::get_X() - 4, (int32_t)Celeste::Actor::get_Y(), 8, 2), solid);
}

void BirdNPC::Update()
{
    this->Sprite->Scale.X = (float)this->Facing;
    Celeste::Actor::Update();
}

System::SharedPtr<System::Collections::IEnumerator> BirdNPC::Caw()
{
    this->Sprite->Play(u"croak", false, false);
    while (this->Sprite->get_CurrentAnimationFrame() < 9)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Audio::Play(u"event:/game/general/bird_squawk", this->Position);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> BirdNPC::ShowTutorial(System::SharedPtr<BirdTutorialGui> gui, bool caw /* = false*/)
{
    if (caw)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.Caw ();
        
    }
    this->gui = gui;
    gui->Open = true;
    Celeste::Actor::get_Scene()->Add(gui);
    while (gui->Scale < 1.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> BirdNPC::HideTutorial()
{
    if (this->gui != nullptr)
    {
        this->gui->Open = false;
        while (this->gui->Scale > 0.f)
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        Celeste::Actor::get_Scene()->Remove(this->gui);
        this->gui.reset();
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> BirdNPC::StartleAndFlyAway()
{
    Celeste::Actor::set_Depth(-1000000);
    this->level->Session->SetFlag(BirdNPC::FlownFlag + this->level->Session->Level, true);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Startle ("event:/game/general/bird_startle", 0.8f, null);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.FlyAway (1f);
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> BirdNPC::FlyAway(float upwardsMultiplier /* = 1.f*/)
{
    if (this->staticMover != nullptr)
    {
        this->staticMover->RemoveSelf();
        this->staticMover.reset();
    }
    this->Sprite->Play(u"fly", false, false);
    this->Facing = (Facings)-this->Facing;
    Microsoft::Xna::Framework::Vector2 speed((float)(this->Facing * (Facings)20), -40.f * upwardsMultiplier);
    while (Celeste::Actor::get_Y() > (float)this->level->get_Bounds().get_Top())
    {
        speed += Microsoft::Xna::Framework::Vector2((float)(this->Facing * (Facings)140), -120.f * upwardsMultiplier) * Engine::get_DeltaTime();
        this->Position += speed * Engine::get_DeltaTime();
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Monocle::Entity::RemoveSelf();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> BirdNPC::ClimbingTutorial()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    System::SharedPtr<Player> p = Celeste::Actor::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    while (System::Math::Abs(p->get_X() - Celeste::Actor::get_X()) > 120.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    System::SharedPtr<BirdTutorialGui> tut = System::MakeObject<BirdTutorialGui>(System::MakeSharedPtr(this), Microsoft::Xna::Framework::Vector2(0.f, -16.f), System::ExplicitCast<System::Object>(Dialog::Clean(u"tutorial_climb", nullptr)), System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(Dialog::Clean(u"tutorial_hold", nullptr)), System::ExplicitCast<System::Object>(Celeste::BirdTutorialGui::ButtonPrompt::Grab)}));
    System::SharedPtr<BirdTutorialGui> tut2 = System::MakeObject<BirdTutorialGui>(System::MakeSharedPtr(this), Microsoft::Xna::Framework::Vector2(0.f, -16.f), System::ExplicitCast<System::Object>(Dialog::Clean(u"tutorial_climb", nullptr)), System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(Celeste::BirdTutorialGui::ButtonPrompt::Grab), System::ExplicitCast<System::Object>(u"+"), System::ExplicitCast<System::Object>(Microsoft::Xna::Framework::Vector2(0.f, -1.f))}));
    bool first = true;
    bool willEnd;
    do
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.ShowTutorial (tut, first);
        
        first = false;
        while (p->StateMachine->get_State() != 1 && p->get_Y() > Celeste::Actor::get_Y())
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        if (p->get_Y() > Celeste::Actor::get_Y())
        {
            Audio::Play(u"event:/ui/game/tutorial_note_flip_back");
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return this.HideTutorial ();
            
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return this.ShowTutorial (tut2, false);
            
        }
        while (p->get_Scene() != nullptr && (!p->OnGround(1) || p->StateMachine->get_State() == 1))
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        willEnd = (p->get_Y() <= Celeste::Actor::get_Y() + 4.f);
        if (!willEnd)
        {
            Audio::Play(u"event:/ui/game/tutorial_note_flip_front");
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.HideTutorial ();
        
    } while (!willEnd);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.StartleAndFlyAway ();
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> BirdNPC::DashingTutorial()
{
    Celeste::Actor::set_Y((float)this->level->get_Bounds().get_Top());
    System::setter_add_wrap(this, &Actor::get_X, &Actor::set_X, 32.f);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    System::SharedPtr<Player> player = Celeste::Actor::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    System::SharedPtr<Bridge> bridge = Celeste::Actor::get_Scene()->get_Entities()->FindFirst<System::SharedPtr<Bridge> >();
    while ((player == nullptr || player->get_X() <= this->StartPosition.X - 92.f || player->get_Y() <= this->StartPosition.Y - 20.f || player->get_Y() >= this->StartPosition.Y - 10.f) && (!SaveData::Instance->Assists.Invincible || player == nullptr || player->get_X() <= this->StartPosition.X - 60.f || player->get_Y() <= this->StartPosition.Y || player->get_Y() >= this->StartPosition.Y + 34.f))
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Celeste::Actor::get_Scene()->Add(System::MakeObject<CS00_Ending>(player, System::MakeSharedPtr(this), bridge));
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> BirdNPC::DreamJumpTutorial()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.ShowTutorial (new BirdTutorialGui (this, new Vector2 (0f, -16f), Dialog.Clean ("tutorial_dreamjump", null), new object[] {
    	new Vector2 (1f, 0f),
    	"+",
    	BirdTutorialGui.ButtonPrompt.Jump
    }), true);
    
    for (; ; )
    {
        System::SharedPtr<Player> entity = Celeste::Actor::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (entity != nullptr && (entity->get_X() > Celeste::Actor::get_X() || (this->Position - entity->Position).Length() < 32.f))
        {
            break;
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.HideTutorial ();
    
    for (; ; )
    {
        System::SharedPtr<Player> entity2 = Celeste::Actor::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (entity2 != nullptr && (this->Position - entity2->Position).Length() < 24.f)
        {
            break;
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.StartleAndFlyAway ();
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> BirdNPC::SuperWallJumpTutorial()
{
    this->Facing = Celeste::Facings::Right;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    bool caw = true;
    System::SharedPtr<BirdTutorialGui> tut = System::MakeObject<BirdTutorialGui>(System::MakeSharedPtr(this), Microsoft::Xna::Framework::Vector2(0.f, -16.f), GFX::Gui->idx_get(u"hyperjump/tutorial00"), System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(Dialog::Clean(u"TUTORIAL_DASH", nullptr)), System::ExplicitCast<System::Object>(Microsoft::Xna::Framework::Vector2(0.f, -1.f))}));
    System::SharedPtr<BirdTutorialGui> tut2 = System::MakeObject<BirdTutorialGui>(System::MakeSharedPtr(this), Microsoft::Xna::Framework::Vector2(0.f, -16.f), GFX::Gui->idx_get(u"hyperjump/tutorial01"), System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(Dialog::Clean(u"TUTORIAL_DREAMJUMP", nullptr))}));
    System::SharedPtr<Player> entity;
    do
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.ShowTutorial (tut, caw);
        
        this->Sprite->Play(u"idleRarePeck", false, false);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 2f;
        
        this->gui = tut2;
        this->gui->Open = true;
        this->gui->Scale = 1.f;
        Celeste::Actor::get_Scene()->Add(this->gui);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
        tut->Open = false;
        tut->Scale = 0.f;
        Celeste::Actor::get_Scene()->Remove(tut);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 2f;
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.HideTutorial ();
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 2f;
        
        caw = false;
        entity = Celeste::Actor::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    } while (entity == nullptr || entity->get_Y() > Celeste::Actor::get_Y() || entity->get_X() <= Celeste::Actor::get_X() + 144.f);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.StartleAndFlyAway ();
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> BirdNPC::HyperJumpTutorial()
{
    this->Facing = Celeste::Facings::Left;
    System::SharedPtr<BirdTutorialGui> tut = System::MakeObject<BirdTutorialGui>(System::MakeSharedPtr(this), Microsoft::Xna::Framework::Vector2(0.f, -16.f), System::ExplicitCast<System::Object>(Dialog::Clean(u"TUTORIAL_DREAMJUMP", nullptr)), System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(Microsoft::Xna::Framework::Vector2(1.f, 1.f)), System::ExplicitCast<System::Object>(u"+"), System::ExplicitCast<System::Object>(Celeste::BirdTutorialGui::ButtonPrompt::Dash), GFX::Gui->idx_get(u"tinyarrow"), System::ExplicitCast<System::Object>(Celeste::BirdTutorialGui::ButtonPrompt::Jump)}));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.3f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.ShowTutorial (tut, true);
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> BirdNPC::WaitRoutine()
{
    while (!this->AutoFly)
    {
        System::SharedPtr<Player> entity = Celeste::Actor::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (entity != nullptr && System::Math::Abs(entity->get_X() - Celeste::Actor::get_X()) < 120.f)
        {
            break;
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Caw ();
    
    while (!this->AutoFly)
    {
        System::SharedPtr<Player> entity2 = Celeste::Actor::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (entity2 != nullptr && (entity2->get_Center() - this->Position).Length() < 32.f)
        {
            break;
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.StartleAndFlyAway ();
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> BirdNPC::Startle(System::String startleSound, float duration /* = 0.8f*/, System::Nullable<Microsoft::Xna::Framework::Vector2> multiplier /* = nullptr*/)
{
    System::Details::LambdaCaptureHolder<System::Nullable<Microsoft::Xna::Framework::Vector2>> _lch_multiplier = multiplier;
    System::Nullable<Microsoft::Xna::Framework::Vector2>& _multiplier = _lch_multiplier.GetCapture();
    if (multiplier == nullptr)
    {
        multiplier = System::Nullable<Microsoft::Xna::Framework::Vector2>(Microsoft::Xna::Framework::Vector2(1.f, 1.f));
    }
    if (!System::String::IsNullOrWhiteSpace(startleSound))
    {
        Audio::Play(startleSound, this->Position);
    }
    Dust::Burst(this->Position, -1.5707964f, 8, nullptr);
    this->Sprite->Play(u"jump", false, false);
    System::SharedPtr<Tween> tween = Tween::Create(Monocle::Tween::TweenMode::Oneshot, Ease::CubeOut, duration, true);
    auto self = System::SharedPtr<BirdNPC>(this);
    // TO DO: The lambda expression captures this by the strong reference, and is assigned to the class field or property
    tween->OnUpdate = System::Action<System::SharedPtr<Tween>>(static_cast<std::function<void(System::SharedPtr<Tween> t)>>([_lch_multiplier, &_multiplier, self](System::SharedPtr<Tween> t) -> void
    {
        if (t->get_Eased() < 0.5f && self->get_Scene()->OnInterval(0.05f))
        {
            self->level->Particles->Emit(BirdNPC::P_Feather, 2, self->Position + Microsoft::Xna::Framework::Vector2::get_UnitY() * -6.f, Microsoft::Xna::Framework::Vector2::get_One() * 4.f);
        }
        Microsoft::Xna::Framework::Vector2 value = Microsoft::Xna::Framework::Vector2::Lerp(Microsoft::Xna::Framework::Vector2(100.f, -100.f) * _multiplier.get_Value(), Microsoft::Xna::Framework::Vector2(20.f, -20.f) * _multiplier.get_Value(), t->get_Eased());
        value.X *= (float)(-(float)self->Facing);
        self->Position += value * Engine::get_DeltaTime();
    })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("_multiplier", _multiplier).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("self", self);
    Monocle::Entity::Add(tween);
    while (tween->Active)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> BirdNPC::FlyTo(Microsoft::Xna::Framework::Vector2 target, float durationMult /* = 1.f*/, bool relocateSfx /* = true*/)
{
    this->Sprite->Play(u"fly", false, false);
    if (relocateSfx)
    {
        Monocle::Entity::Add(System::MakeObject<SoundSource>()->Play(u"event:/new_content/game/10_farewell/bird_relocate", nullptr, 0.f));
    }
    int32_t num = System::Math::Sign(target.X - Celeste::Actor::get_X());
    if (num != 0)
    {
        this->Facing = (Facings)num;
    }
    Microsoft::Xna::Framework::Vector2 position = this->Position;
    Microsoft::Xna::Framework::Vector2 vector = target;
    SimpleCurve curve(position, vector, position + (vector - position) * 0.75f - Microsoft::Xna::Framework::Vector2::get_UnitY() * 30.f);
    float duration = (vector - position).Length() / 100.f * durationMult;
    for (float p = 0.f; p < 0.95f; p += Engine::get_DeltaTime() / duration)
    {
        this->Position = Calc::Floor(curve.GetPoint(Ease::SineInOut(p)));
        this->Sprite->Rate = 1.f - p * 0.5f;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Dust::Burst(this->Position, -1.5707964f, 8, nullptr);
    this->Position = target;
    this->Facing = Celeste::Facings::Left;
    this->Sprite->Rate = 1.f;
    this->Sprite->Play(u"idle", false, false);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> BirdNPC::MoveToNodesRoutine()
{
    int32_t index = 0;
    for (; ; )
    {
        System::SharedPtr<Player> entity = Celeste::Actor::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (entity == nullptr || (entity->get_Center() - this->Position).Length() >= 80.f)
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        else
        {
            Celeste::Actor::set_Depth(-1000000);
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return this.Startle ("event:/new_content/game/10_farewell/bird_startle", 0.2f, null);
            
            if (index < this->nodes->get_Length())
            {
                // CSPORTCPP: Unsupported statement type YieldReturnStatement
                //yield return this.FlyTo (this.nodes [index], 0.6f, true);
                
                int32_t num = index;
                index = num + 1;
            }
            else
            {
                Celeste::Actor::set_Tag(BitTag::to_Int32(Tags::Persistent));
                Monocle::Entity::Add(System::MakeObject<SoundSource>()->Play(u"event:/new_content/game/10_farewell/bird_relocate", nullptr, 0.f));
                if (this->onlyOnce)
                {
                    this->level->Session->DoNotLoad->Add(this->EntityID);
                }
                this->Sprite->Play(u"fly", false, false);
                this->Facing = Celeste::Facings::Right;
                Microsoft::Xna::Framework::Vector2 speed((float)(this->Facing * (Facings)20), -40.f);
                while (Celeste::Actor::get_Y() > (float)(this->level->get_Bounds().get_Top() - 200))
                {
                    speed += Microsoft::Xna::Framework::Vector2((float)(this->Facing * (Facings)140), -60.f) * Engine::get_DeltaTime();
                    this->Position += speed * Engine::get_DeltaTime();
                    // CSPORTCPP: Unsupported statement type YieldReturnStatement
                    //yield return null;
                    
                }
                Monocle::Entity::RemoveSelf();
                speed = System::Default<Microsoft::Xna::Framework::Vector2>();
            }
        }
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> BirdNPC::WaitForLightningOffRoutine()
{
    this->Sprite->Play(u"hoverStressed", false, false);
    while (Celeste::Actor::get_Scene()->get_Entities()->FindFirst<System::SharedPtr<Lightning> >() != nullptr)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    if (this->WaitForLightningPostDelay > 0.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.WaitForLightningPostDelay;
        
    }
    if (!this->FlyAwayUp)
    {
        this->Sprite->Play(u"fly", false, false);
        Microsoft::Xna::Framework::Vector2 speed((float)(this->Facing * (Facings)20), -10.f);
        while (Celeste::Actor::get_Y() > (float)this->level->get_Bounds().get_Top())
        {
            speed += Microsoft::Xna::Framework::Vector2((float)(this->Facing * (Facings)140), -10.f) * Engine::get_DeltaTime();
            this->Position += speed * Engine::get_DeltaTime();
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        speed = System::Default<Microsoft::Xna::Framework::Vector2>();
    }
    else
    {
        this->Sprite->Play(u"flyup", false, false);
        Microsoft::Xna::Framework::Vector2 speed(0.f, -32.f);
        while (Celeste::Actor::get_Y() > (float)this->level->get_Bounds().get_Top())
        {
            speed += Microsoft::Xna::Framework::Vector2(0.f, -100.f) * Engine::get_DeltaTime();
            this->Position += speed * Engine::get_DeltaTime();
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        speed = System::Default<Microsoft::Xna::Framework::Vector2>();
    }
    Monocle::Entity::RemoveSelf();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void BirdNPC::SceneEnd(System::SharedPtr<Monocle::Scene> scene)
{
    Engine::TimeRate = 1.f;
    Monocle::Entity::SceneEnd(scene);
}

void BirdNPC::DebugRender(System::SharedPtr<Monocle::Camera> camera)
{
    Monocle::Entity::DebugRender(camera);
    if (this->mode == Celeste::BirdNPC::Modes::DashingTutorial)
    {
        float x = this->StartPosition.X - 92.f;
        float x2 = (float)this->level->get_Bounds().get_Right();
        float y = this->StartPosition.Y - 20.f;
        float y2 = this->StartPosition.Y - 10.f;
        Draw::Line(Microsoft::Xna::Framework::Vector2(x, y), Microsoft::Xna::Framework::Vector2(x, y2), Microsoft::Xna::Framework::Color::get_Aqua());
        Draw::Line(Microsoft::Xna::Framework::Vector2(x, y), Microsoft::Xna::Framework::Vector2(x2, y), Microsoft::Xna::Framework::Color::get_Aqua());
        Draw::Line(Microsoft::Xna::Framework::Vector2(x2, y), Microsoft::Xna::Framework::Vector2(x2, y2), Microsoft::Xna::Framework::Color::get_Aqua());
        Draw::Line(Microsoft::Xna::Framework::Vector2(x, y2), Microsoft::Xna::Framework::Vector2(x2, y2), Microsoft::Xna::Framework::Color::get_Aqua());
        float x3 = this->StartPosition.X - 60.f;
        float x4 = (float)this->level->get_Bounds().get_Right();
        float y3 = this->StartPosition.Y;
        float y4 = this->StartPosition.Y + 34.f;
        Draw::Line(Microsoft::Xna::Framework::Vector2(x3, y3), Microsoft::Xna::Framework::Vector2(x3, y4), Microsoft::Xna::Framework::Color::get_Aqua());
        Draw::Line(Microsoft::Xna::Framework::Vector2(x3, y3), Microsoft::Xna::Framework::Vector2(x4, y3), Microsoft::Xna::Framework::Color::get_Aqua());
        Draw::Line(Microsoft::Xna::Framework::Vector2(x4, y3), Microsoft::Xna::Framework::Vector2(x4, y4), Microsoft::Xna::Framework::Color::get_Aqua());
        Draw::Line(Microsoft::Xna::Framework::Vector2(x3, y4), Microsoft::Xna::Framework::Vector2(x4, y4), Microsoft::Xna::Framework::Color::get_Aqua());
    }
}

void BirdNPC::FlapSfxCheck(System::SharedPtr<Monocle::Sprite> sprite)
{
    if (sprite->get_Entity() != nullptr && sprite->get_Entity()->get_Scene() != nullptr)
    {
        System::SharedPtr<Camera> camera = (System::AsCast<Celeste::Level>(sprite->get_Entity()->get_Scene()))->Camera;
        Microsoft::Xna::Framework::Vector2 renderPosition = sprite->get_RenderPosition();
        if (renderPosition.X < camera->get_X() - 32.f || renderPosition.Y < camera->get_Y() - 32.f || renderPosition.X > camera->get_X() + 320.f + 32.f || renderPosition.Y > camera->get_Y() + 180.f + 32.f)
        {
            return;
        }
    }
    System::String currentAnimationID = sprite->get_CurrentAnimationID();
    int32_t currentAnimationFrame = sprite->get_CurrentAnimationFrame();
    if ((currentAnimationID == u"hover" && currentAnimationFrame == 0) || (currentAnimationID == u"hoverStressed" && currentAnimationFrame == 0) || (currentAnimationID == u"fly" && currentAnimationFrame == 0))
    {
        Audio::Play(u"event:/new_content/game/10_farewell/bird_wingflap", sprite->get_RenderPosition());
    }
}

BirdNPC::~BirdNPC()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void BirdNPC::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Actor::GetSharedMembers(result);
    
    result.Add("Celeste::BirdNPC::Facing", this->Facing);
    result.Add("Celeste::BirdNPC::Sprite", this->Sprite);
    result.Add("Celeste::BirdNPC::StartPosition", this->StartPosition);
    result.Add("Celeste::BirdNPC::Light", this->Light);
    result.Add("Celeste::BirdNPC::EntityID", this->EntityID);
    result.Add("Celeste::BirdNPC::tutorialRoutine", this->tutorialRoutine);
    result.Add("Celeste::BirdNPC::mode", this->mode);
    result.Add("Celeste::BirdNPC::gui", this->gui);
    result.Add("Celeste::BirdNPC::level", this->level);
    result.Add("Celeste::BirdNPC::nodes", this->nodes);
    result.Add("Celeste::BirdNPC::staticMover", this->staticMover);
}
#endif

} // namespace Celeste
