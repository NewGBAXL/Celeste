#include "CS10_CatchTheBird.h"

#include <system/setters_wrap.h>
#include <system/object_ext.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator_ng.h>
#include <system/collections/ienumerator.h>

#include "SoundEmitter.h"
#include "Solid.h"
#include "PlayerSprite.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/EntityList.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "LightningRenderer.h"
#include "Lightning.h"
#include "Level.h"
#include "FMOD/Studio/EventInstance.h"
#include "FlingBirdIntro.h"
#include "Facings.h"
#include "Dust.h"
#include "CutsceneNode.h"
#include "CollisionData.h"
#include "BirdNPC.h"
#include "BadelineDummy.h"
#include "BadelineBoost.h"
#include "BadelineAutoAnimator.h"
#include "Audio.h"

namespace Celeste
{
using Collision = System::MulticastDelegate<void(Celeste::CollisionData)>;
} // namespace Celeste


using namespace FMOD::Studio;
using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3105558870u, ::Celeste::CS10_CatchTheBird, ThisTypeBaseTypesInfo);

CS10_CatchTheBird::CS10_CatchTheBird(System::SharedPtr<Player> player, System::SharedPtr<FlingBirdIntro> flingBird)
    : CutsceneEntity(true, false)
{
    this->player = player;
    this->flingBird = flingBird;
    this->birdWaitPosition = flingBird->BirdEndPosition;
}

void CS10_CatchTheBird::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(level), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS10_CatchTheBird::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    Audio::SetMusic(u"event:/new_content/music/lvl10/cinematic/bird_crash_second", true, true);
    System::SharedPtr<BadelineBoost> boost = Celeste::CutsceneEntity::get_Scene()->get_Entities()->FindFirst<System::SharedPtr<BadelineBoost> >();
    if (boost != nullptr)
    {
        boost->Active = (boost->Visible = (boost->Collidable = false));
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.flingBird.DoGrabbingRoutine (this.player);
    
    this->flingBird->Sprite->Play(u"hurt", false, false);
    System::setter_add_wrap(this->flingBird.GetPointer(), &FlingBirdIntro::get_X, &FlingBirdIntro::set_X, 8.f);
    while (!this->player->OnGround(1))
    {
        this->player->MoveVExact(1, static_cast<Collision>(nullptr), nullptr);
    }
    while (this->player->CollideCheck<System::SharedPtr<Solid> >())
    {
        System::SharedPtr<Player> player = this->player;
        float y = player->get_Y();
        player->set_Y(y - 1.f);
    }
    Engine::TimeRate = 0.65f;
    float ground = this->player->Position.Y;
    this->player->Dashes = 1;
    this->player->Sprite->Play(u"roll", false, false);
    this->player->Speed.X = 200.f;
    this->player->DummyFriction = false;
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime())
    {
        this->player->Speed.X = Calc::Approach(this->player->Speed.X, 0.f, 160.f * Engine::get_DeltaTime());
        if (this->player->Speed.X != 0.f && Celeste::CutsceneEntity::get_Scene()->OnInterval(0.1f))
        {
            Dust::BurstFG(this->player->Position, -1.5707964f, 2, 4.f, nullptr);
        }
        System::SharedPtr<FlingBirdIntro> flingBirdIntro = this->flingBird;
        flingBirdIntro->Position.X = flingBirdIntro->Position.X + Engine::get_DeltaTime() * 80.f * Ease::CubeOut(1.f - p);
        this->flingBird->Position.Y = ground;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->player->Speed.X = 0.f;
    this->player->DummyFriction = true;
    this->player->DummyGravity = true;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    while (Engine::TimeRate < 1.f)
    {
        Engine::TimeRate = Calc::Approach(Engine::TimeRate, 1.f, 4.f * Engine::get_DeltaTime());
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->player->ForceCameraUpdate = false;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.6f;
    
    this->player->Sprite->Play(u"rollGetUp", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.8f;
    
    level->Session->Audio->Music->Event = u"event:/new_content/music/lvl10/reconciliation";
    level->Session->Audio->Apply(false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("CH9_CATCH_THE_BIRD", new Func<IEnumerator>[] {
    	new Func<IEnumerator> (this.BirdLooksHurt),
    	new Func<IEnumerator> (this.BirdSquakOnGround),
    	new Func<IEnumerator> (this.ApproachBird),
    	new Func<IEnumerator> (this.ApproachBirdAgain),
    	new Func<IEnumerator> (this.BadelineAppears),
    	new Func<IEnumerator> (this.WaitABeat),
    	new Func<IEnumerator> (this.MadelineSits),
    	new Func<IEnumerator> (this.BadelineHugs),
    	new Func<IEnumerator> (this.StandUp),
    	new Func<IEnumerator> (this.ShiftCameraToBird)
    });
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return level.ZoomBack (0.5f);
    
    if (this->badeline != nullptr)
    {
        this->badeline->Vanish();
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    if (boost != nullptr)
    {
        this->Level->Displacement->AddBurst(boost->get_Center(), 0.5f, 8.f, 32.f, 0.5f, nullptr, nullptr);
        Audio::Play(u"event:/new_content/char/badeline/booster_first_appear", boost->get_Center());
        boost->Active = (boost->Visible = (boost->Collidable = true));
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.2f;
        
    }
    Celeste::CutsceneEntity::EndCutscene(level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_CatchTheBird::BirdTwitches(System::String sfx /* = nullptr*/)
{
    this->flingBird->Sprite->Scale.Y = 1.6f;
    if (!System::String::IsNullOrWhiteSpace(sfx))
    {
        Audio::Play(sfx, this->flingBird->Position);
    }
    while (this->flingBird->Sprite->Scale.Y > 1.f)
    {
        this->flingBird->Sprite->Scale.Y = Calc::Approach(this->flingBird->Sprite->Scale.Y, 1.f, 2.f * Engine::get_DeltaTime());
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_CatchTheBird::BirdLooksHurt()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.8f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.BirdTwitches ("event:/new_content/game/10_farewell/bird_crashscene_twitch_1");
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.4f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.BirdTwitches ("event:/new_content/game/10_farewell/bird_crashscene_twitch_2");
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_CatchTheBird::BirdSquakOnGround()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.6f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.BirdTwitches ("event:/new_content/game/10_farewell/bird_crashscene_twitch_3");
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.8f;
    
    Audio::Play(u"event:/new_content/game/10_farewell/bird_crashscene_recover", this->flingBird->Position);
    this->flingBird->RemoveSelf();
    Celeste::CutsceneEntity::get_Scene()->Add(this->bird = System::MakeObject<BirdNPC>(this->flingBird->Position, Celeste::BirdNPC::Modes::None));
    this->bird->Facing = Celeste::Facings::Right;
    this->bird->Sprite->Play(u"recover", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.6f;
    
    this->bird->Facing = Celeste::Facings::Left;
    this->bird->Sprite->Play(u"idle", false, false);
    System::setter_add_wrap(this->bird.GetPointer(), &BirdNPC::get_X, &BirdNPC::set_X, 3.f);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.4f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.bird.Caw ();
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_CatchTheBird::ApproachBird()
{
    this->player->DummyAutoAnimate = true;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.bird.Caw ();
    
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->player->DummyWalkTo(this->player->get_X() + 20.f, false, 1.f, false), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    Audio::Play(u"event:/game/general/bird_startle", this->bird->Position);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.bird.Startle ("event:/new_content/game/10_farewell/bird_crashscene_relocate", 0.8f, null);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.bird.FlyTo (new Vector2 (this.player.X + 80f, this.player.Y), 3f, false);
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_CatchTheBird::ApproachBirdAgain()
{
    Audio::Play(u"event:/new_content/game/10_farewell/bird_crashscene_leave", this->bird->Position);
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->bird->FlyTo(this->birdWaitPosition, 2.f, false), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkTo (this.player.X + 20f, false, 1f, false);
    
    this->snapshot = Audio::CreateSnapshot(u"snapshot:/game_10_bird_wings_silenced", true);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.8f;
    
    this->bird->RemoveSelf();
    Celeste::CutsceneEntity::get_Scene()->Add(this->bird = System::MakeObject<BirdNPC>(this->birdWaitPosition, Celeste::BirdNPC::Modes::WaitForLightningOff));
    this->bird->Facing = Celeste::Facings::Right;
    this->bird->FlyAwayUp = false;
    this->bird->WaitForLightningPostDelay = 1.f;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_CatchTheBird::BadelineAppears()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkToExact ((int)this.player.X + 20, false, 0.5f, false);
    
    this->Level->Add(this->badeline = System::MakeObject<BadelineDummy>(this->player->Position + Microsoft::Xna::Framework::Vector2(24.f, -8.f)));
    this->Level->Displacement->AddBurst(this->badeline->get_Center(), 0.5f, 8.f, 32.f, 0.5f, nullptr, nullptr);
    Audio::Play(u"event:/char/badeline/maddy_split", this->player->Position);
    this->badeline->Sprite->Scale.X = -1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_CatchTheBird::WaitABeat()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkToExact ((int)this.player.X - 4, true, 0.5f, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.8f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_CatchTheBird::MadelineSits()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkToExact ((int)this.player.X - 16, false, 0.25f, false);
    
    this->player->DummyAutoAnimate = false;
    this->player->Sprite->Play(u"sitDown", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1.5f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_CatchTheBird::BadelineHugs()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.badeline.FloatTo (this.badeline.Position + new Vector2 (0f, 8f), null, true, false, true);
    
    this->badeline->Floatness = 0.f;
    this->badeline->AutoAnimator->Enabled = false;
    this->badeline->Sprite->Play(u"idle", false, false);
    Audio::Play(u"event:/char/badeline/landing", this->badeline->Position);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.badeline.WalkTo (this.player.X - 9f, 40f);
    
    this->badeline->Sprite->Scale.X = 1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    Audio::Play(u"event:/char/badeline/duck", this->badeline->Position);
    this->badeline->set_Depth(this->player->get_Depth() + 5);
    this->badeline->Sprite->Play(u"hug", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_CatchTheBird::StandUp()
{
    Audio::Play(u"event:/char/badeline/stand", this->badeline->Position);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.badeline.WalkTo (this.badeline.X - 8f, 64f);
    
    this->badeline->Sprite->Scale.X = 1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    this->player->DummyAutoAnimate = true;
    this->Level->NextColorGrade(u"none", 0.25f);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_CatchTheBird::ShiftCameraToBird()
{
    Audio::ReleaseSnapshot(this->snapshot);
    this->snapshot.reset();
    Audio::Play(u"event:/new_content/char/badeline/birdcrash_scene_float", this->badeline->Position);
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->badeline->FloatTo(this->player->Position + Microsoft::Xna::Framework::Vector2(-16.f, -16.f), System::Nullable<int32_t>(1), true, false, false), true));
    System::SharedPtr<Celeste::Level> level = System::AsCast<Celeste::Level>(Celeste::CutsceneEntity::get_Scene());
    this->player->Facing = Celeste::Facings::Right;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return level.ZoomAcross (level.ZoomFocusPoint + new Vector2 (70f, 0f), 1.5f, 1f);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.4;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS10_CatchTheBird::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    Audio::ReleaseSnapshot(this->snapshot);
    this->snapshot.reset();
    if (this->WasSkipped)
    {
        System::SharedPtr<CutsceneNode> cutsceneNode = CutsceneNode::Find(u"player_skip");
        if (cutsceneNode != nullptr)
        {
            this->player->Sprite->Play(u"idle", false, false);
            this->player->Position = Calc::Floor(cutsceneNode->Position);
            level->Camera->Position = this->player->get_CameraTarget();
        }
        
        {
            auto lightning_enumerator = (Celeste::CutsceneEntity::get_Scene()->get_Entities()->FindAll<System::SharedPtr<Lightning> >())->GetEnumerator();
            while (lightning_enumerator->MoveNext())
            {
                auto&& lightning = lightning_enumerator->get_Current();
                
                lightning->ToggleCheck();
            }
        }
        System::SharedPtr<LightningRenderer> entity = Celeste::CutsceneEntity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<LightningRenderer> >();
        if (entity != nullptr)
        {
            entity->ToggleEdges(true);
        }
        level->Session->Audio->Music->Event = u"event:/new_content/music/lvl10/reconciliation";
        level->Session->Audio->Apply(false);
    }
    this->player->Speed = Microsoft::Xna::Framework::Vector2::get_Zero();
    this->player->DummyGravity = true;
    this->player->DummyFriction = true;
    this->player->DummyAutoAnimate = true;
    this->player->ForceCameraUpdate = false;
    this->player->StateMachine->set_State(0);
    System::SharedPtr<BadelineBoost> badelineBoost = Celeste::CutsceneEntity::get_Scene()->get_Entities()->FindFirst<System::SharedPtr<BadelineBoost> >();
    if (badelineBoost != nullptr)
    {
        badelineBoost->Active = (badelineBoost->Visible = (badelineBoost->Collidable = true));
    }
    if (this->badeline != nullptr)
    {
        this->badeline->RemoveSelf();
    }
    if (this->flingBird != nullptr)
    {
        if (this->flingBird->CrashSfxEmitter != nullptr)
        {
            this->flingBird->CrashSfxEmitter->RemoveSelf();
        }
        this->flingBird->RemoveSelf();
    }
    if (this->WasSkipped)
    {
        if (this->bird != nullptr)
        {
            this->bird->RemoveSelf();
        }
        Celeste::CutsceneEntity::get_Scene()->Add(this->bird = System::MakeObject<BirdNPC>(this->birdWaitPosition, Celeste::BirdNPC::Modes::WaitForLightningOff));
        this->bird->Facing = Celeste::Facings::Right;
        this->bird->FlyAwayUp = false;
        this->bird->WaitForLightningPostDelay = 1.f;
        level->SnapColorGrade(u"none");
    }
    level->ResetZoom();
}

void CS10_CatchTheBird::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    Audio::ReleaseSnapshot(this->snapshot);
    this->snapshot.reset();
    Monocle::Entity::Removed(scene);
}

void CS10_CatchTheBird::SceneEnd(System::SharedPtr<Monocle::Scene> scene)
{
    Audio::ReleaseSnapshot(this->snapshot);
    this->snapshot.reset();
    Monocle::Entity::SceneEnd(scene);
}

void CS10_CatchTheBird::HandlePostCutsceneSpawn(System::SharedPtr<FlingBirdIntro> flingBird, System::SharedPtr<Celeste::Level> level)
{
    System::SharedPtr<BadelineBoost> badelineBoost = level->get_Entities()->FindFirst<System::SharedPtr<BadelineBoost> >();
    if (badelineBoost != nullptr)
    {
        badelineBoost->Active = (badelineBoost->Visible = (badelineBoost->Collidable = true));
    }
    if (flingBird != nullptr)
    {
        flingBird->RemoveSelf();
    }
    System::SharedPtr<BirdNPC> birdNPC;
    level->Add(birdNPC = System::MakeObject<BirdNPC>(flingBird->BirdEndPosition, Celeste::BirdNPC::Modes::WaitForLightningOff));
    birdNPC->Facing = Celeste::Facings::Right;
    birdNPC->FlyAwayUp = false;
}

CS10_CatchTheBird::~CS10_CatchTheBird()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS10_CatchTheBird::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS10_CatchTheBird::player", this->player);
    result.Add("Celeste::CS10_CatchTheBird::flingBird", this->flingBird);
    result.Add("Celeste::CS10_CatchTheBird::badeline", this->badeline);
    result.Add("Celeste::CS10_CatchTheBird::bird", this->bird);
    result.Add("Celeste::CS10_CatchTheBird::birdWaitPosition", this->birdWaitPosition);
    result.Add("Celeste::CS10_CatchTheBird::snapshot", this->snapshot);
}
#endif

} // namespace Celeste
