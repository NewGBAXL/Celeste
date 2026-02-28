#include "HeartGem.h"

#include <system/scope_guard.h>
#include <system/math.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator_ng.h>
#include <system/action.h>
#include <functional>

#include "VertexLight.h"
#include "TrailManager.h"
#include "Tags.h"
#include "Strawberry.h"
#include "SoundSource.h"
#include "SoundEmitter.h"
#include "Solid.h"
#include "SaveData.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "Poem.h"
#include "PlayerSprite.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/Wiggler.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/Tracker.h"
#include "Monocle/StateMachine.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/Hitbox.h"
#include "Monocle/EntityList.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Alarm.h"
#include "ModeProperties.h"
#include "MirrorReflection.h"
#include "LevelEndingHook.h"
#include "LevelData.h"
#include "Level.h"
#include "Leader.h"
#include "Language.h"
#include "InvisibleBarrier.h"
#include "Input.h"
#include "HoldableCollider.h"
#include "Holdable.h"
#include "Glitch.h"
#include "GFX.h"
#include "Follower.h"
#include "FMOD/Studio/EventInstance.h"
#include "Facings.h"
#include "EntityData.h"
#include "Dialog.h"
#include "CollisionData.h"
#include "Celeste.h"
#include "CameraTargetTrigger.h"
#include "CameraOffsetTrigger.h"
#include "BloomPoint.h"
#include "BirdNPC.h"
#include "Audio.h"
#include "AreaStats.h"
#include "AreaModeStats.h"
#include "AreaMode.h"
#include "AreaKey.h"
#include "AreaData.h"
#include "AngryOshiro.h"
#include "Achievements.h"
#include "Achievement.h"
#include "AbsorbOrb.h"

namespace Celeste
{
using Collision = System::MulticastDelegate<void(Celeste::CollisionData)>;
} // namespace Celeste


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1711976402u, ::Celeste::HeartGem, ThisTypeBaseTypesInfo);

const System::String HeartGem::FAKE_HEART_FLAG = u"fake_heart";
System::SharedPtr<Monocle::ParticleType> HeartGem::P_BlueShine;
System::SharedPtr<Monocle::ParticleType> HeartGem::P_RedShine;
System::SharedPtr<Monocle::ParticleType> HeartGem::P_GoldShine;
System::SharedPtr<Monocle::ParticleType> HeartGem::P_FakeShine;
const float HeartGem::GhostAlpha = 0.8f;

HeartGem::HeartGem(Microsoft::Xna::Framework::Vector2 position) : Entity(position), IsGhost(false), IsFake(false)
    , timer(0), collected(false), autoPulse(true), bounceSfxDelay(0), removeCameraTriggers(false)
    , walls(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<InvisibleBarrier>>>())
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->holdableCollider = System::MakeObject<HoldableCollider>(static_cast<System::Action<System::SharedPtr<Holdable>>>(System::Delegate<void(System::SharedPtr<Holdable>)>(&HeartGem::OnHoldable, this)), nullptr));
    Monocle::Entity::Add(System::MakeObject<MirrorReflection>());
}

HeartGem::HeartGem(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : HeartGem(data->Position + offset)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->removeCameraTriggers = data->Bool(u"removeCameraTriggers", false);
    this->IsFake = data->Bool(u"fake", false);
    this->entityID = EntityID(data->Level->Name, data->ID);
}

void HeartGem::_anonymous_method_0(System::SharedPtr<HeartGem> self, System::String anim)
{
    if (this->Visible && anim == u"spin" && this->autoPulse)
    {
        if (this->IsFake)
        {
            Audio::Play(u"event:/new_content/game/10_farewell/fakeheart_pulse", this->Position);
        }
        else
        {
            Audio::Play(u"event:/game/general/crystalheart_pulse", this->Position);
        }
        this->ScaleWiggler->Start();
        (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Displacement->AddBurst(this->Position, 0.35f, 8.f, 48.f, 0.25f, nullptr, nullptr);
    }
}

void HeartGem::_anonymous_method_1(System::SharedPtr<HeartGem> self, float f)
{
    this->sprite->Scale = Microsoft::Xna::Framework::Vector2::get_One() * (1.f + f * 0.25f);
}

void HeartGem::_anonymous_method_2(System::SharedPtr<HeartGem> self)
{
    this->FakeRemoveCameraTrigger();
    Monocle::Entity::RemoveSelf();
}

void HeartGem::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Awake(scene);
    AreaKey area = (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Session->Area;
    this->IsGhost = (!this->IsFake && SaveData::Instance->Areas->idx_get(area.ID)->Modes[(int32_t)area.Mode]->HeartGem);
    System::String id;
    if (this->IsFake)
    {
        id = u"heartgem3";
    }
    else if (this->IsGhost)
    {
        id = u"heartGemGhost";
    }
    else
    {
        id = System::String(u"heartgem") + (int32_t)area.Mode;
    }
    Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(id));
    this->sprite->Play(u"spin", false, false);
    this->sprite->OnLoop = std::bind(&HeartGem::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1);
    if (this->IsGhost)
    {
        this->sprite->Color = Microsoft::Xna::Framework::Color::get_White() * 0.8f;
    }
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(16.f, 16.f, -8.f, -8.f));
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&HeartGem::OnPlayer, this)), nullptr, nullptr));
    Monocle::Entity::Add(this->ScaleWiggler = Wiggler::Create(0.5f, 4.f, static_cast<System::Action<float>>(std::bind(&HeartGem::_anonymous_method_1, this, System::MakeSharedPtr(this), std::placeholders::_1)), false, false));
    Monocle::Entity::Add(this->bloom = System::MakeObject<BloomPoint>(0.75f, 16.f));
    Microsoft::Xna::Framework::Color color;
    if (this->IsFake)
    {
        color = Calc::HexToColor(u"dad8cc");
        this->shineParticle = HeartGem::P_FakeShine;
    }
    else if (area.Mode == Celeste::AreaMode::Normal)
    {
        color = Microsoft::Xna::Framework::Color::get_Aqua();
        this->shineParticle = HeartGem::P_BlueShine;
    }
    else if (area.Mode == Celeste::AreaMode::BSide)
    {
        color = Microsoft::Xna::Framework::Color::get_Red();
        this->shineParticle = HeartGem::P_RedShine;
    }
    else
    {
        color = Microsoft::Xna::Framework::Color::get_Gold();
        this->shineParticle = HeartGem::P_GoldShine;
    }
    color = Microsoft::Xna::Framework::Color::Lerp(color, Microsoft::Xna::Framework::Color::get_White(), 0.5f);
    Monocle::Entity::Add(this->light = System::MakeObject<VertexLight>(color, 1.f, 32, 64));
    if (this->IsFake)
    {
        this->bloom->Alpha = 0.f;
        this->light->Alpha = 0.f;
    }
    this->moveWiggler = Wiggler::Create(0.8f, 2.f, static_cast<System::Action<float>>(nullptr), false, false);
    this->moveWiggler->StartZero = true;
    Monocle::Entity::Add(this->moveWiggler);
    if (this->IsFake)
    {
        System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if ((entity != nullptr && entity->get_X() > Monocle::Entity::get_X()) || (System::AsCast<Celeste::Level>(scene))->Session->GetFlag(u"fake_heart"))
        {
            this->Visible = false;
            Alarm::Set(System::MakeSharedPtr(this), 0.0001f, static_cast<System::Action<>>(std::bind(&HeartGem::_anonymous_method_2, this, System::MakeSharedPtr(this))), Monocle::Alarm::AlarmMode::Oneshot);
            return;
        }
        scene->Add(this->fakeRightWall = System::MakeObject<InvisibleBarrier>(Microsoft::Xna::Framework::Vector2(Monocle::Entity::get_X() + 160.f, Monocle::Entity::get_Y() - 200.f), 8.f, 400.f));
    }
}

void HeartGem::Update()
{
    this->bounceSfxDelay -= Engine::get_DeltaTime();
    this->timer += Engine::get_DeltaTime();
    this->sprite->Position = Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)System::Math::Sin((double)(this->timer * 2.f)) * 2.f + this->moveWiggleDir * this->moveWiggler->get_Value() * -8.f;
    if (this->white != nullptr)
    {
        this->white->Position = this->sprite->Position;
        this->white->Scale = this->sprite->Scale;
        if (this->white->get_CurrentAnimationID() != this->sprite->get_CurrentAnimationID())
        {
            this->white->Play(this->sprite->get_CurrentAnimationID(), false, false);
        }
        this->white->SetAnimationFrame(this->sprite->get_CurrentAnimationFrame());
    }
    if (this->collected)
    {
        System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (entity == nullptr || entity->get_Dead())
        {
            this->EndCutscene();
        }
    }
    Monocle::Entity::Update();
    if (!this->collected && Monocle::Entity::get_Scene()->OnInterval(0.1f))
    {
        Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Particles->Emit(this->shineParticle, 1, Monocle::Entity::get_Center(), Microsoft::Xna::Framework::Vector2::get_One() * 8.f);
    }
}

void HeartGem::OnHoldable(System::SharedPtr<Holdable> h)
{
    System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (!this->collected && entity != nullptr && h->Dangerous(this->holdableCollider))
    {
        this->Collect(entity);
    }
}

void HeartGem::OnPlayer(System::SharedPtr<Player> player)
{
    if (!this->collected && !(System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Frozen)
    {
        if (player->get_DashAttacking())
        {
            this->Collect(player);
            return;
        }
        if (this->bounceSfxDelay <= 0.f)
        {
            if (this->IsFake)
            {
                Audio::Play(u"event:/new_content/game/10_farewell/fakeheart_bounce", this->Position);
            }
            else
            {
                Audio::Play(u"event:/game/general/crystalheart_bounce", this->Position);
            }
            this->bounceSfxDelay = 0.1f;
        }
        player->PointBounce(Monocle::Entity::get_Center());
        this->moveWiggler->Start();
        this->ScaleWiggler->Start();
        this->moveWiggleDir = Calc::SafeNormalize((Monocle::Entity::get_Center() - player->get_Center()), Microsoft::Xna::Framework::Vector2::get_UnitY());
        Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
    }
}

void HeartGem::Collect(System::SharedPtr<Player> player)
{
    System::SharedPtr<AngryOshiro> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<AngryOshiro> >();
    if (entity != nullptr)
    {
        entity->StopControllingTime();
    }
    Monocle::Entity::Add([&]{ auto tmp_0 = System::MakeObject<Coroutine>(this->CollectRoutine(player), true); tmp_0->UseRawDeltaTime = true; return tmp_0; }());
    this->collected = true;
    if (this->removeCameraTriggers)
    {
        auto cameraOffsetTrigger_enumerator = (Monocle::Entity::get_Scene()->get_Entities()->FindAll<System::SharedPtr<CameraOffsetTrigger> >())->GetEnumerator();
        while (cameraOffsetTrigger_enumerator->MoveNext())
        {
            auto&& cameraOffsetTrigger = cameraOffsetTrigger_enumerator->get_Current();
            
            cameraOffsetTrigger->RemoveSelf();
        }
    }
}

void HeartGem::_anonymous_method_3(System::SharedPtr<HeartGem> self)
{
    this->sfx->get_Source()->Stop(true);
}

System::SharedPtr<System::Collections::IEnumerator> HeartGem::CollectRoutine(System::SharedPtr<Player> player)
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    AreaKey area = level->Session->Area;
    System::String poemID = AreaData::Get(level)->Mode[(int32_t)area.Mode]->PoemID;
    bool completeArea = !this->IsFake && (area.Mode != Celeste::AreaMode::Normal || area.ID == 9);
    if (this->IsFake)
    {
        level->StartCutscene(System::Action<System::SharedPtr<Level>>(std::bind(&Celeste::HeartGem::SkipFakeHeartCutscene, System::WeakPtr<HeartGem>(this), std::placeholders::_1)), true, false, true);
    }
    else
    {
        level->CanRetry = false;
    }
    if (completeArea || this->IsFake)
    {
        Audio::SetMusic(nullptr, true, true);
        Audio::SetAmbience(nullptr, true);
    }
    if (completeArea)
    {
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Strawberry>>> list = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Strawberry>>>();
        
        {
            auto follower_enumerator = (player->Leader->Followers)->GetEnumerator();
            while (follower_enumerator->MoveNext())
            {
                auto&& follower = follower_enumerator->get_Current();
                
                if (System::ObjectExt::Is<Strawberry>(follower->get_Entity()))
                {
                    list->Add(System::AsCast<Celeste::Strawberry>(follower->get_Entity()));
                }
            }
        }
        
        {
            auto strawberry_enumerator = (list)->GetEnumerator();
            while (strawberry_enumerator->MoveNext())
            {
                auto&& strawberry = strawberry_enumerator->get_Current();
                
                strawberry->OnCollect();
            }
        }
    }
    System::String text = u"event:/game/general/crystalheart_blue_get";
    if (this->IsFake)
    {
        text = u"event:/new_content/game/10_farewell/fakeheart_get";
    }
    else if (area.Mode == Celeste::AreaMode::BSide)
    {
        text = u"event:/game/general/crystalheart_red_get";
    }
    else if (area.Mode == Celeste::AreaMode::CSide)
    {
        text = u"event:/game/general/crystalheart_gold_get";
    }
    this->sfx = SoundEmitter::Play(text, System::MakeSharedPtr(this), nullptr);
    Monocle::Entity::Add(System::MakeObject<LevelEndingHook>(static_cast<System::Action<>>(std::bind(&HeartGem::_anonymous_method_3, this, System::MakeSharedPtr(this)))));
    this->walls->Add(System::MakeObject<InvisibleBarrier>(Microsoft::Xna::Framework::Vector2((float)level->get_Bounds().get_Right(), (float)level->get_Bounds().get_Top()), 8.f, (float)level->get_Bounds().Height));
    this->walls->Add(System::MakeObject<InvisibleBarrier>(Microsoft::Xna::Framework::Vector2((float)(level->get_Bounds().get_Left() - 8), (float)level->get_Bounds().get_Top()), 8.f, (float)level->get_Bounds().Height));
    this->walls->Add(System::MakeObject<InvisibleBarrier>(Microsoft::Xna::Framework::Vector2((float)level->get_Bounds().get_Left(), (float)(level->get_Bounds().get_Top() - 8)), (float)level->get_Bounds().Width, 8.f));
    
    {
        auto entity_enumerator = (this->walls)->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            Monocle::Entity::get_Scene()->Add(entity);
        }
    }
    Monocle::Entity::Add(this->white = GFX::SpriteBank->Create(u"heartGemWhite"));
    Monocle::Entity::set_Depth(-2000000);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    Celeste::Celeste::Freeze(0.2f);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    Engine::TimeRate = 0.5f;
    player->set_Depth(-2000000);
    for (int32_t i = 0; i < 10; i++)
    {
        Monocle::Entity::get_Scene()->Add(System::MakeObject<AbsorbOrb>(this->Position, nullptr, nullptr));
    }
    level->Shake(0.3f);
    Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Medium);
    level->Flash(Microsoft::Xna::Framework::Color::get_White(), false);
    level->FormationBackdrop->Display = true;
    level->FormationBackdrop->Alpha = 1.f;
    this->light->Alpha = (this->bloom->Alpha = 0.f);
    this->Visible = false;
    for (float t = 0.f; t < 2.f; t += Engine::get_RawDeltaTime())
    {
        Engine::TimeRate = Calc::Approach(Engine::TimeRate, 0.f, Engine::get_RawDeltaTime() * 0.25f);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    if (player->get_Dead())
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 100f;
        
    }
    Engine::TimeRate = 1.f;
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::FrozenUpdate));
    level->Frozen = true;
    if (!this->IsFake)
    {
        this->RegisterAsCollected(level, poemID);
        if (completeArea)
        {
            level->TimerStopped = true;
            level->RegisterAreaComplete();
        }
    }
    System::String text2;
    if (!System::String::IsNullOrEmpty(poemID))
    {
        text2 = Dialog::Clean(System::String(u"poem_") + poemID, nullptr);
    }
    this->poem = System::MakeObject<Poem>(text2, (int32_t)(this->IsFake ? ((AreaMode)3) : area.Mode), (area.Mode == Celeste::AreaMode::CSide || this->IsFake) ? 1.f : 0.6f);
    this->poem->Alpha = 0.f;
    Monocle::Entity::get_Scene()->Add(this->poem);
    for (float t = 0.f; t < 1.f; t += Engine::get_RawDeltaTime())
    {
        this->poem->Alpha = Ease::CubeOut(t);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    if (this->IsFake)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.DoFakeRoutineWithBird (player);
        
    }
    else
    {
        while (!Input::MenuConfirm->get_Pressed() && !Input::MenuCancel->get_Pressed())
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        this->sfx->get_Source()->Param(u"end", 1.f);
        if (!completeArea)
        {
            level->FormationBackdrop->Display = false;
            for (float t = 0.f; t < 1.f; t += Engine::get_RawDeltaTime() * 2.f)
            {
                this->poem->Alpha = Ease::CubeIn(1.f - t);
                // CSPORTCPP: Unsupported statement type YieldReturnStatement
                //yield return null;
                
            }
            player->set_Depth(0);
            this->EndCutscene();
        }
        else
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return new FadeWipe (level, false, null) {
            	Duration = 3.25f
            }.Duration;
            
            level->CompleteArea(false, true, false);
        }
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void HeartGem::EndCutscene()
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    level->Frozen = false;
    level->CanRetry = true;
    level->FormationBackdrop->Display = false;
    Engine::TimeRate = 1.f;
    if (this->poem != nullptr)
    {
        this->poem->RemoveSelf();
    }
    
    {
        auto invisibleBarrier_enumerator = (this->walls)->GetEnumerator();
        while (invisibleBarrier_enumerator->MoveNext())
        {
            auto&& invisibleBarrier = invisibleBarrier_enumerator->get_Current();
            
            invisibleBarrier->RemoveSelf();
        }
    }
    Monocle::Entity::RemoveSelf();
}

void HeartGem::RegisterAsCollected(System::SharedPtr<Level> level, System::String poemID)
{
    level->Session->HeartGem = true;
    level->Session->UpdateLevelStartDashes();
    int32_t unlockedModes = SaveData::Instance->get_UnlockedModes();
    SaveData::Instance->RegisterHeartGem(level->Session->Area);
    if (!System::String::IsNullOrEmpty(poemID))
    {
        SaveData::Instance->RegisterPoemEntry(poemID);
    }
    if (unlockedModes < 3 && SaveData::Instance->get_UnlockedModes() >= 3)
    {
        level->Session->UnlockedCSide = true;
    }
    if (SaveData::Instance->get_TotalHeartGems() >= 24)
    {
        Achievements::Register(Celeste::Achievement::CSIDES);
    }
}

System::SharedPtr<System::Collections::IEnumerator> HeartGem::DoFakeRoutineWithBird(System::SharedPtr<Player> player)
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    int32_t panAmount = 64;
    Microsoft::Xna::Framework::Vector2 panFrom = level->Camera->Position;
    Microsoft::Xna::Framework::Vector2 panTo = level->Camera->Position + Microsoft::Xna::Framework::Vector2((float)(-(float)panAmount), 0.f);
    Microsoft::Xna::Framework::Vector2 birdFrom(panTo.X - 16.f, player->get_Y() - 20.f);
    Microsoft::Xna::Framework::Vector2 birdTo(panFrom.X + 320.f + 16.f, player->get_Y() - 20.f);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 2f;
    
    Glitch::Value = 0.75f;
    while (Glitch::Value > 0.f)
    {
        Glitch::Value = Calc::Approach(Glitch::Value, 0.f, Engine::get_RawDeltaTime() * 4.f);
        level->Shake(0.3f);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1.1f;
    
    Glitch::Value = 0.75f;
    while (Glitch::Value > 0.f)
    {
        Glitch::Value = Calc::Approach(Glitch::Value, 0.f, Engine::get_RawDeltaTime() * 4.f);
        level->Shake(0.3f);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.4f;
    
    for (float p = 0.f; p < 1.f; p += Engine::get_RawDeltaTime() / 2.f)
    {
        level->Camera->Position = panFrom + (panTo - panFrom) * Ease::CubeInOut(p);
        this->poem->Offset = Microsoft::Xna::Framework::Vector2((float)(panAmount * 8), 0.f) * Ease::CubeInOut(p);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->bird = System::MakeObject<BirdNPC>(birdFrom, Celeste::BirdNPC::Modes::None);
    this->bird->Sprite->Play(u"fly", false, false);
    this->bird->Sprite->UseRawDeltaTime = true;
    this->bird->Facing = Celeste::Facings::Right;
    this->bird->set_Depth(-2000100);
    this->bird->set_Tag(BitTag::to_Int32(Tags::FrozenUpdate));
    this->bird->Add(System::MakeObject<VertexLight>(Microsoft::Xna::Framework::Color::get_White(), 0.5f, 8, 32));
    this->bird->Add(System::MakeObject<BloomPoint>(0.5f, 12.f));
    level->Add(this->bird);
    for (float p = 0.f; p < 1.f; p += Engine::get_RawDeltaTime() / 2.6f)
    {
        level->Camera->Position = panTo + (panFrom - panTo) * Ease::CubeInOut(p);
        this->poem->Offset = Microsoft::Xna::Framework::Vector2((float)(panAmount * 8), 0.f) * Ease::CubeInOut(1.f - p);
        float num = 0.1f;
        float num2 = 0.9f;
        if (p > num && p <= num2)
        {
            float num3 = (p - num) / (num2 - num);
            this->bird->Position = birdFrom + (birdTo - birdFrom) * num3 + Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)System::Math::Sin((double)(num3 * 8.f)) * 8.f;
        }
        if (level->OnRawInterval(0.2f))
        {
            TrailManager::Add(this->bird, Calc::HexToColor(u"639bff"), 1.f, true, true);
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->bird->RemoveSelf();
    this->bird.reset();
    Engine::TimeRate = 0.f;
    level->Frozen = false;
    player->Active = false;
    player->StateMachine->set_State(11);
    while (Engine::TimeRate != 1.f)
    {
        Engine::TimeRate = Calc::Approach(Engine::TimeRate, 1.f, 0.5f * Engine::get_RawDeltaTime());
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Engine::TimeRate = 1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("CH9_FAKE_HEART", new Func<IEnumerator>[0]);
    
    this->sfx->get_Source()->Param(u"end", 1.f);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.283f;
    
    level->FormationBackdrop->Display = false;
    for (float p = 0.f; p < 1.f; p += Engine::get_RawDeltaTime() / 0.2f)
    {
        this->poem->TextAlpha = Ease::CubeIn(1.f - p);
        this->poem->ParticleSpeed = this->poem->TextAlpha;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->poem->Heart->Play(u"break", false, false);
    while (this->poem->Heart->get_Animating())
    {
        this->poem->Shake += Engine::get_DeltaTime();
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->poem->RemoveSelf();
    this->poem.reset();
    for (int32_t i = 0; i < 10; i++)
    {
        Microsoft::Xna::Framework::Vector2 position = level->Camera->Position + Microsoft::Xna::Framework::Vector2(320.f, 180.f) * 0.5f;
        Microsoft::Xna::Framework::Vector2 value = level->Camera->Position + Microsoft::Xna::Framework::Vector2(160.f, -64.f);
        Monocle::Entity::get_Scene()->Add(System::MakeObject<AbsorbOrb>(position, nullptr, System::Nullable<Microsoft::Xna::Framework::Vector2>(value)));
    }
    level->Shake(0.3f);
    Glitch::Value = 0.8f;
    while (Glitch::Value > 0.f)
    {
        Glitch::Value -= Engine::get_DeltaTime() * 4.f;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    level->Session->Audio->Music->Event = u"event:/new_content/music/lvl10/intermission_heartgroove";
    level->Session->Audio->Apply(false);
    player->Active = true;
    player->set_Depth(0);
    player->StateMachine->set_State(11);
    while (!player->OnGround(1) && player->get_Bottom() < (float)level->get_Bounds().get_Bottom())
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    player->Facing = Celeste::Facings::Right;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("CH9_KEEP_GOING", new Func<IEnumerator>[] {
    	new Func<IEnumerator> (this.PlayerStepForward)
    });
    
    this->SkipFakeHeartCutscene(level);
    level->EndCutscene();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> HeartGem::PlayerStepForward()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity != nullptr && entity->CollideCheck<System::SharedPtr<Solid> >(entity->Position + Microsoft::Xna::Framework::Vector2(12.f, 1.f)))
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return entity.DummyWalkToExact ((int)entity.X + 10, false, 1f, false);
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void HeartGem::SkipFakeHeartCutscene(System::SharedPtr<Level> level)
{
    Engine::TimeRate = 1.f;
    Glitch::Value = 0.f;
    if (this->sfx != nullptr)
    {
        this->sfx->get_Source()->Stop(true);
    }
    level->Session->SetFlag(u"fake_heart", true);
    level->Frozen = false;
    level->FormationBackdrop->Display = false;
    level->Session->Audio->Music->Event = u"event:/new_content/music/lvl10/intermission_heartgroove";
    level->Session->Audio->Apply(false);
    System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity != nullptr)
    {
        entity->Sprite->Play(u"idle", false, false);
        entity->Active = true;
        entity->StateMachine->set_State(0);
        entity->Dashes = 1;
        entity->Speed = Microsoft::Xna::Framework::Vector2::get_Zero();
        entity->MoveV(200.f, static_cast<Collision>(nullptr), nullptr);
        entity->set_Depth(0);
        for (int32_t i = 0; i < 10; i++)
        {
            entity->UpdateHair(true);
        }
    }
    
    {
        auto absorbOrb_enumerator = (Monocle::Entity::get_Scene()->get_Entities()->FindAll<System::SharedPtr<AbsorbOrb> >())->GetEnumerator();
        while (absorbOrb_enumerator->MoveNext())
        {
            auto&& absorbOrb = absorbOrb_enumerator->get_Current();
            
            absorbOrb->RemoveSelf();
        }
    }
    if (this->poem != nullptr)
    {
        this->poem->RemoveSelf();
    }
    if (this->bird != nullptr)
    {
        this->bird->RemoveSelf();
    }
    if (this->fakeRightWall != nullptr)
    {
        this->fakeRightWall->RemoveSelf();
    }
    this->FakeRemoveCameraTrigger();
    
    {
        auto invisibleBarrier_enumerator = (this->walls)->GetEnumerator();
        while (invisibleBarrier_enumerator->MoveNext())
        {
            auto&& invisibleBarrier = invisibleBarrier_enumerator->get_Current();
            
            invisibleBarrier->RemoveSelf();
        }
    }
    Monocle::Entity::RemoveSelf();
}

void HeartGem::FakeRemoveCameraTrigger()
{
    System::SharedPtr<CameraTargetTrigger> cameraTargetTrigger = Monocle::Entity::CollideFirst<System::SharedPtr<CameraTargetTrigger> >();
    if (cameraTargetTrigger != nullptr)
    {
        cameraTargetTrigger->LerpStrength = 0.f;
    }
}

HeartGem::~HeartGem()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void HeartGem::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::HeartGem::ScaleWiggler", this->ScaleWiggler);
    result.Add("Celeste::HeartGem::sprite", this->sprite);
    result.Add("Celeste::HeartGem::white", this->white);
    result.Add("Celeste::HeartGem::shineParticle", this->shineParticle);
    result.Add("Celeste::HeartGem::moveWiggler", this->moveWiggler);
    result.Add("Celeste::HeartGem::moveWiggleDir", this->moveWiggleDir);
    result.Add("Celeste::HeartGem::bloom", this->bloom);
    result.Add("Celeste::HeartGem::light", this->light);
    result.Add("Celeste::HeartGem::poem", this->poem);
    result.Add("Celeste::HeartGem::bird", this->bird);
    result.Add("Celeste::HeartGem::sfx", this->sfx);
    result.Add("Celeste::HeartGem::walls", this->walls);
    result.Add("Celeste::HeartGem::holdableCollider", this->holdableCollider);
    result.Add("Celeste::HeartGem::entityID", this->entityID);
    result.Add("Celeste::HeartGem::fakeRightWall", this->fakeRightWall);
}
#endif

} // namespace Celeste
