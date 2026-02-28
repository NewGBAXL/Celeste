#include "FlingBirdIntro.h"

#include <system/scope_guard.h>
#include <system/math.h>
#include <system/collections/ienumerator_ng.h>
#include <system/action.h>
#include <functional>

#include "SoundSource.h"
#include "SoundEmitter.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "PlayerSprite.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/StateMachine.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/SimpleCurve.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Collider.h"
#include "Monocle/Circle.h"
#include "Monocle/Calc.h"
#include "Level.h"
#include "InvisibleBarrier.h"
#include "Input.h"
#include "GFX.h"
#include "FlingBird.h"
#include "Facings.h"
#include "EntityData.h"
#include "CS10_MissTheBird.h"
#include "CS10_CatchTheBird.h"
#include "Celeste.h"
#include "CassetteBlockManager.h"
#include "BirdNPC.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(435060352u, ::Celeste::FlingBirdIntro, ThisTypeBaseTypesInfo);

void FlingBirdIntro::_anonymous_method_0(System::SharedPtr<FlingBirdIntro> self, System::String anim)
{
    if (!this->inCutscene)
    {
        BirdNPC::FlapSfxCheck(this->Sprite);
    }
}

FlingBirdIntro::FlingBirdIntro(Microsoft::Xna::Framework::Vector2 position, System::ArrayPtr<Microsoft::Xna::Framework::Vector2> nodes, bool crashes)
    : Entity(position), startedRoutine(false), crashes(false), emitParticles(false), inCutscene(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->crashes = crashes;
    Monocle::Entity::Add(this->Sprite = GFX::SpriteBank->Create(u"bird"));
    this->Sprite->Play(crashes ? System::String(u"hoverStressed") : System::String(u"hover"), false, false);
    this->Sprite->Scale.X = (float)(crashes ? -1 : 1);
    this->Sprite->OnFrameChange = std::bind(&FlingBirdIntro::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1);
    Monocle::Entity::set_Collider(System::MakeObject<Circle>(16.f, 0.f, -8.f));
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&FlingBirdIntro::OnPlayer, this)), nullptr, nullptr));
    this->nodes = nodes;
    this->start = position;
    this->BirdEndPosition = nodes[nodes->get_Length() - 1];
}

FlingBirdIntro::FlingBirdIntro(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 levelOffset)
    : FlingBirdIntro(data->Position + levelOffset, data->NodesOffset(levelOffset), data->Bool(u"crashes", false))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void FlingBirdIntro::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Awake(scene);
    if (!this->crashes && (System::AsCast<Celeste::Level>(scene))->Session->GetFlag(u"MissTheBird"))
    {
        Monocle::Entity::RemoveSelf();
        return;
    }
    System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity != nullptr && entity->get_X() > Monocle::Entity::get_X())
    {
        if (this->crashes)
        {
            CS10_CatchTheBird::HandlePostCutsceneSpawn(System::MakeSharedPtr(this), System::AsCast<Celeste::Level>(scene));
        }
        System::SharedPtr<CassetteBlockManager> entity2 = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<CassetteBlockManager> >();
        if (entity2 != nullptr)
        {
            entity2->StopBlocks();
            entity2->Finish();
        }
        Monocle::Entity::RemoveSelf();
    }
    else
    {
        scene->Add(this->fakeRightWall = System::MakeObject<InvisibleBarrier>(Microsoft::Xna::Framework::Vector2(Monocle::Entity::get_X() + 160.f, Monocle::Entity::get_Y() - 200.f), 8.f, 400.f));
    }
    if (!this->crashes)
    {
        Microsoft::Xna::Framework::Vector2 position = this->Position;
        this->Position = Microsoft::Xna::Framework::Vector2(Monocle::Entity::get_X() - 150.f, (float)((System::AsCast<Celeste::Level>(scene))->get_Bounds().get_Top() - 8));
        Monocle::Entity::Add(this->flyToRoutine = System::MakeObject<Coroutine>(this->FlyTo(position), true));
    }
}

System::SharedPtr<System::Collections::IEnumerator> FlingBirdIntro::FlyTo(Microsoft::Xna::Framework::Vector2 to)
{
    Monocle::Entity::Add(System::MakeObject<SoundSource>()->Play(u"event:/new_content/game/10_farewell/bird_flappyscene_entry", nullptr, 0.f));
    this->Sprite->Play(u"fly", false, false);
    Microsoft::Xna::Framework::Vector2 from = this->Position;
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() * 0.3f)
    {
        this->Position = from + (to - from) * Ease::SineOut(p);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->Sprite->Play(u"hover", false, false);
    float sine = 0.f;
    for (; ; )
    {
        this->Position = to + Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)System::Math::Sin((double)sine) * 8.f;
        sine += Engine::get_DeltaTime() * 2.f;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void FlingBirdIntro::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    if (this->fakeRightWall != nullptr)
    {
        this->fakeRightWall->RemoveSelf();
    }
    this->fakeRightWall.reset();
    Monocle::Entity::Removed(scene);
}

void FlingBirdIntro::OnPlayer(System::SharedPtr<Player> player)
{
    if (!player->get_Dead() && !this->startedRoutine)
    {
        if (this->flyToRoutine != nullptr)
        {
            this->flyToRoutine->RemoveSelf();
        }
        this->startedRoutine = true;
        player->Speed = Microsoft::Xna::Framework::Vector2::get_Zero();
        Monocle::Entity::set_Depth(player->get_Depth() - 5);
        this->Sprite->Play(u"hoverStressed", false, false);
        this->Sprite->Scale.X = 1.f;
        this->fakeRightWall->RemoveSelf();
        this->fakeRightWall.reset();
        if (!this->crashes)
        {
            Monocle::Entity::get_Scene()->Add(System::MakeObject<CS10_MissTheBird>(player, System::MakeSharedPtr(this)));
            return;
        }
        System::SharedPtr<CassetteBlockManager> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<CassetteBlockManager> >();
        if (entity != nullptr)
        {
            entity->StopBlocks();
            entity->Finish();
        }
        Monocle::Entity::get_Scene()->Add(System::MakeObject<CS10_CatchTheBird>(player, System::MakeSharedPtr(this)));
    }
}

void FlingBirdIntro::Update()
{
    if (!this->startedRoutine && this->fakeRightWall != nullptr)
    {
        System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
        if (level->Camera->X > this->fakeRightWall->get_X() - 320.f - 16.f)
        {
            level->Camera->X = this->fakeRightWall->get_X() - 320.f - 16.f;
        }
    }
    if (this->emitParticles && Monocle::Entity::get_Scene()->OnInterval(0.1f))
    {
        Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->ParticlesBG->Emit(FlingBird::P_Feather, 1, this->Position + Microsoft::Xna::Framework::Vector2(0.f, -8.f), Microsoft::Xna::Framework::Vector2(6.f, 4.f));
    }
    Monocle::Entity::Update();
}

System::SharedPtr<System::Collections::IEnumerator> FlingBirdIntro::DoGrabbingRoutine(System::SharedPtr<Player> player)
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    this->inCutscene = true;
    if (!this->crashes)
    {
        this->CrashSfxEmitter = SoundEmitter::Play(u"event:/new_content/game/10_farewell/bird_flappyscene", System::MakeSharedPtr(this), nullptr);
    }
    else
    {
        this->CrashSfxEmitter = SoundEmitter::Play(u"event:/new_content/game/10_farewell/bird_crashscene_start", System::MakeSharedPtr(this), nullptr);
    }
    player->StateMachine->set_State(11);
    player->DummyGravity = false;
    player->DummyAutoAnimate = false;
    player->ForceCameraUpdate = true;
    player->Sprite->Play(u"jumpSlow_carry", false, false);
    player->Speed = Microsoft::Xna::Framework::Vector2::get_Zero();
    player->Facing = Celeste::Facings::Right;
    Celeste::Celeste::Freeze(0.1f);
    level->Shake(0.3f);
    Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Short);
    this->emitParticles = true;
    Monocle::Entity::Add(System::MakeObject<Coroutine>(level->ZoomTo(Microsoft::Xna::Framework::Vector2(140.f, 120.f), 1.5f, 4.f), true));
    float sin = 0.f;
    int32_t index = 0;
    while (index < this->nodes->get_Length() - 1)
    {
        Microsoft::Xna::Framework::Vector2 position = this->Position;
        Microsoft::Xna::Framework::Vector2 vector = this->nodes[index];
        SimpleCurve curve(position, vector, position + (vector - position) * 0.5f + Microsoft::Xna::Framework::Vector2(0.f, -24.f));
        float lengthParametric = curve.GetLengthParametric(32);
        float duration = lengthParametric / 100.f;
        if (vector.Y < position.Y)
        {
            duration *= 1.1f;
            this->Sprite->Rate = 2.f;
        }
        else
        {
            duration *= 0.8f;
            this->Sprite->Rate = 1.f;
        }
        if (!this->crashes)
        {
            if (index == 0)
            {
                duration = 0.7f;
            }
            if (index == 1)
            {
                duration += 0.191f;
            }
            if (index == 2)
            {
                duration += 0.191f;
            }
        }
        for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() / duration)
        {
            sin += Engine::get_DeltaTime() * 10.f;
            this->Position = Calc::Floor((curve.GetPoint(p) + Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)System::Math::Sin((double)sin) * 8.f));
            player->Position = this->Position + Microsoft::Xna::Framework::Vector2(2.f, 10.f);
            int32_t currentAnimationFrame = this->Sprite->get_CurrentAnimationFrame();
            if (currentAnimationFrame == 1)
            {
                player->Position += Microsoft::Xna::Framework::Vector2(1.f, -1.f);
            }
            else if (currentAnimationFrame == 2)
            {
                player->Position += Microsoft::Xna::Framework::Vector2(-1.f, 0.f);
            }
            else if (currentAnimationFrame == 3)
            {
                player->Position += Microsoft::Xna::Framework::Vector2(-1.f, 1.f);
            }
            else if (currentAnimationFrame == 4)
            {
                player->Position += Microsoft::Xna::Framework::Vector2(1.f, 3.f);
            }
            else if (currentAnimationFrame == 5)
            {
                player->Position += Microsoft::Xna::Framework::Vector2(2.f, 5.f);
            }
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        level->Shake(0.3f);
        Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Short);
        int32_t num = index;
        index = num + 1;
        curve = System::Default<SimpleCurve>();
    }
    this->Sprite->Rate = 1.f;
    Celeste::Celeste::Freeze(0.05f);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    level->Shake(0.3f);
    Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Long);
    level->Flash(Microsoft::Xna::Framework::Color::get_White(), false);
    this->emitParticles = false;
    this->inCutscene = false;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

FlingBirdIntro::~FlingBirdIntro()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void FlingBirdIntro::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::FlingBirdIntro::BirdEndPosition", this->BirdEndPosition);
    result.Add("Celeste::FlingBirdIntro::Sprite", this->Sprite);
    result.Add("Celeste::FlingBirdIntro::CrashSfxEmitter", this->CrashSfxEmitter);
    result.Add("Celeste::FlingBirdIntro::nodes", this->nodes);
    result.Add("Celeste::FlingBirdIntro::start", this->start);
    result.Add("Celeste::FlingBirdIntro::fakeRightWall", this->fakeRightWall);
    result.Add("Celeste::FlingBirdIntro::flyToRoutine", this->flyToRoutine);
}
#endif

} // namespace Celeste
