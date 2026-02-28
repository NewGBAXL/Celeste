#include "FlingBird.h"

#include <system/scope_guard.h>
#include <system/math.h>
#include <system/comparison.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator_ng.h>
#include <system/action.h>
#include <functional>

#include "TransitionListener.h"
#include "TrailManager.h"
#include "SoundSource.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/SimpleCurve.h"
#include "Monocle/Scene.h"
#include "Monocle/EntityList.h"
#include "Monocle/Engine.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Collider.h"
#include "Monocle/Circle.h"
#include "Monocle/Calc.h"
#include "Lightning.h"
#include "LevelData.h"
#include "Level.h"
#include "Input.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "Celeste.h"
#include "BirdNPC.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2596007116u, ::Celeste::FlingBird, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> FlingBird::P_Feather;
const float FlingBird::SkipDist = 100.f;
Microsoft::Xna::Framework::Vector2 FlingBird::FlingSpeed = Microsoft::Xna::Framework::Vector2(380.f, -100.f);

void FlingBird::_anonymous_method_0(System::SharedPtr<FlingBird> self, System::String spr)
{
    BirdNPC::FlapSfxCheck(this->sprite);
}

void FlingBird::_anonymous_method_1(System::SharedPtr<FlingBird> self, float t)
{
    this->sprite->Color = Microsoft::Xna::Framework::Color::get_White() * (1.f - Calc::Map(t, 0.f, 0.4f, 0.f, 1.f));
}

FlingBird::FlingBird(System::ArrayPtr<Microsoft::Xna::Framework::Vector2> nodes, bool skippable) : Entity(nodes[0])
    , LightningRemoved(false), spriteOffset(Microsoft::Xna::Framework::Vector2(0.f, 8.f))
    , state(((Celeste::FlingBird::States)0)), flingAccel(0), segmentIndex(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->trailColor = Calc::HexToColor(u"639bff");
    
    Monocle::Entity::set_Depth(-1);
    Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(u"bird"));
    this->sprite->Play(u"hover", false, false);
    this->sprite->Scale.X = -1.f;
    this->sprite->Position = this->spriteOffset;
    this->sprite->OnFrameChange = std::bind(&FlingBird::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1);
    Monocle::Entity::set_Collider(System::MakeObject<Circle>(16.f, 0.f, 0.f));
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&FlingBird::OnPlayer, this)), nullptr, nullptr));
    Monocle::Entity::Add(this->moveSfx = System::MakeObject<SoundSource>());
    this->NodeSegments = System::MakeObject<System::Collections::Generic::List<System::ArrayPtr<Microsoft::Xna::Framework::Vector2>>>();
    this->NodeSegments->Add(nodes);
    this->SegmentsWaiting = System::MakeObject<System::Collections::Generic::List<bool>>();
    this->SegmentsWaiting->Add(skippable);
    Monocle::Entity::Add([&]{ auto tmp_0 = System::MakeObject<TransitionListener>(); tmp_0->OnOut = std::bind(&FlingBird::_anonymous_method_1, this, System::MakeSharedPtr(this), std::placeholders::_1); return tmp_0; }());
}

FlingBird::FlingBird(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 levelOffset)
    : FlingBird(data->NodesWithPosition(levelOffset), data->Bool(u"waiting", false))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->entityData = data;
}

void FlingBird::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Awake(scene);
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<FlingBird>>> list = Monocle::Entity::get_Scene()->get_Entities()->FindAll<System::SharedPtr<FlingBird> >();
    for (int32_t i = list->get_Count() - 1; i >= 0; i--)
    {
        if (list->idx_get(i)->entityData->Level->Name != this->entityData->Level->Name)
        {
            list->RemoveAt(i);
        }
    }
    list->Sort(static_cast<System::Comparison<System::SharedPtr<FlingBird>>>(static_cast<std::function<int32_t(System::SharedPtr<FlingBird> a, System::SharedPtr<FlingBird> b)>>([](System::SharedPtr<FlingBird> a, System::SharedPtr<FlingBird> b) -> int32_t
    {
        return System::Math::Sign(a->get_X() - b->get_X());
    })), true);
    if (list->idx_get(0) == this)
    {
        for (int32_t j = 1; j < list->get_Count(); j++)
        {
            this->NodeSegments->Add(list->idx_get(j)->NodeSegments->idx_get(0));
            this->SegmentsWaiting->Add(list->idx_get(j)->SegmentsWaiting->idx_get(0));
            list->idx_get(j)->RemoveSelf();
        }
    }
    if (this->SegmentsWaiting->idx_get(0))
    {
        this->sprite->Play(u"hoverStressed", false, false);
        this->sprite->Scale.X = 1.f;
    }
    System::SharedPtr<Player> entity = scene->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity != nullptr && entity->get_X() > Monocle::Entity::get_X())
    {
        Monocle::Entity::RemoveSelf();
    }
}

void FlingBird::Skip()
{
    this->state = Celeste::FlingBird::States::Move;
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->MoveRoutine(), true));
}

void FlingBird::OnPlayer(System::SharedPtr<Player> player)
{
    if (this->state == Celeste::FlingBird::States::Wait && player->DoFlingBird(System::MakeSharedPtr(this)))
    {
        this->flingSpeed = player->Speed * 0.4f;
        this->flingSpeed.Y = 120.f;
        this->flingTargetSpeed = Microsoft::Xna::Framework::Vector2::get_Zero();
        this->flingAccel = 1000.f;
        player->Speed = Microsoft::Xna::Framework::Vector2::get_Zero();
        this->state = Celeste::FlingBird::States::Fling;
        Monocle::Entity::Add(System::MakeObject<Coroutine>(this->DoFlingRoutine(player), true));
        Audio::Play(u"event:/new_content/game/10_farewell/bird_throw", Monocle::Entity::get_Center());
    }
}

void FlingBird::Update()
{
    Monocle::Entity::Update();
    if (this->state != Celeste::FlingBird::States::Wait)
    {
        this->sprite->Position = Calc::Approach(this->sprite->Position, this->spriteOffset, 32.f * Engine::get_DeltaTime());
    }
    switch (this->state)
    {
        case Celeste::FlingBird::States::Wait:
            {
                System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
                if (entity != nullptr && entity->get_X() - Monocle::Entity::get_X() >= 100.f)
                {
                    this->Skip();
                    return;
                }
                if (this->SegmentsWaiting->idx_get(this->segmentIndex) && this->LightningRemoved)
                {
                    this->Skip();
                    return;
                }
                if (entity != nullptr)
                {
                    float scaleFactor = Calc::ClampedMap((entity->get_Center() - this->Position).Length(), 16.f, 64.f, 12.f, 0.f);
                    Microsoft::Xna::Framework::Vector2 value = Calc::SafeNormalize((entity->get_Center() - this->Position));
                    this->sprite->Position = Calc::Approach(this->sprite->Position, this->spriteOffset + value * scaleFactor, 32.f * Engine::get_DeltaTime());
                    return;
                }
                break;
            }
        
        case Celeste::FlingBird::States::Fling:
            if (this->flingAccel > 0.f)
            {
                this->flingSpeed = Calc::Approach(this->flingSpeed, this->flingTargetSpeed, this->flingAccel * Engine::get_DeltaTime());
            }
            this->Position += this->flingSpeed * Engine::get_DeltaTime();
            return;
        
        case Celeste::FlingBird::States::Move:
            break;
        
        case Celeste::FlingBird::States::WaitForLightningClear:
            if (Monocle::Entity::get_Scene()->get_Entities()->FindFirst<System::SharedPtr<Lightning> >() == nullptr || Monocle::Entity::get_X() > (float)(System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->get_Bounds().get_Right())
            {
                this->sprite->Scale.X = 1.f;
                this->state = Celeste::FlingBird::States::Leaving;
                Monocle::Entity::Add(System::MakeObject<Coroutine>(this->LeaveRoutine(), true));
            }
            break;
        
        default: 
            return;
        
    }
}

System::SharedPtr<System::Collections::IEnumerator> FlingBird::DoFlingRoutine(System::SharedPtr<Player> player)
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    Microsoft::Xna::Framework::Vector2 position = level->Camera->Position;
    Microsoft::Xna::Framework::Vector2 vector = player->Position - position;
    vector.X = Calc::Clamp(vector.X, 145.f, 215.f);
    vector.Y = Calc::Clamp(vector.Y, 85.f, 95.f);
    Monocle::Entity::Add(System::MakeObject<Coroutine>(level->ZoomTo(vector, 1.1f, 0.2f), true));
    Engine::TimeRate = 0.8f;
    Input::Rumble(Celeste::RumbleStrength::Light, Celeste::RumbleLength::Medium);
    while (this->flingSpeed != Microsoft::Xna::Framework::Vector2::get_Zero())
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->sprite->Play(u"throw", false, false);
    this->sprite->Scale.X = 1.f;
    this->flingSpeed = Microsoft::Xna::Framework::Vector2(-140.f, 140.f);
    this->flingTargetSpeed = Microsoft::Xna::Framework::Vector2::get_Zero();
    this->flingAccel = 1400.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    Celeste::Celeste::Freeze(0.05f);
    this->flingTargetSpeed = FlingBird::FlingSpeed;
    this->flingAccel = 6000.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Medium);
    Engine::TimeRate = 1.f;
    level->Shake(0.3f);
    Monocle::Entity::Add(System::MakeObject<Coroutine>(level->ZoomBack(0.1f), true));
    player->FinishFlingBird();
    this->flingTargetSpeed = Microsoft::Xna::Framework::Vector2::get_Zero();
    this->flingAccel = 4000.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.3f;
    
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->MoveRoutine(), true));
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> FlingBird::MoveRoutine()
{
    this->state = Celeste::FlingBird::States::Move;
    this->sprite->Play(u"fly", false, false);
    this->sprite->Scale.X = 1.f;
    this->moveSfx->Play(u"event:/new_content/game/10_farewell/bird_relocate", nullptr, 0.f);
    for (int32_t nodeIndex = 1; nodeIndex < this->NodeSegments->idx_get(this->segmentIndex)->get_Length() - 1; nodeIndex += 2)
    {
        Microsoft::Xna::Framework::Vector2 position = this->Position;
        Microsoft::Xna::Framework::Vector2 anchor = this->NodeSegments->idx_get(this->segmentIndex)[nodeIndex];
        Microsoft::Xna::Framework::Vector2 to = this->NodeSegments->idx_get(this->segmentIndex)[nodeIndex + 1];
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.MoveOnCurve (position, anchor, to);
        
    }
    this->segmentIndex++;
    bool atEnding = this->segmentIndex >= this->NodeSegments->get_Count();
    if (!atEnding)
    {
        Microsoft::Xna::Framework::Vector2 position2 = this->Position;
        Microsoft::Xna::Framework::Vector2 anchor2 = this->NodeSegments->idx_get(this->segmentIndex - 1)[this->NodeSegments->idx_get(this->segmentIndex - 1)->get_Length() - 1];
        Microsoft::Xna::Framework::Vector2 to2 = this->NodeSegments->idx_get(this->segmentIndex)[0];
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.MoveOnCurve (position2, anchor2, to2);
        
    }
    this->sprite->Rotation = 0.f;
    this->sprite->Scale = Microsoft::Xna::Framework::Vector2::get_One();
    if (atEnding)
    {
        this->sprite->Play(u"hoverStressed", false, false);
        this->sprite->Scale.X = 1.f;
        this->state = Celeste::FlingBird::States::WaitForLightningClear;
    }
    else
    {
        if (this->SegmentsWaiting->idx_get(this->segmentIndex))
        {
            this->sprite->Play(u"hoverStressed", false, false);
        }
        else
        {
            this->sprite->Play(u"hover", false, false);
        }
        this->sprite->Scale.X = -1.f;
        this->state = Celeste::FlingBird::States::Wait;
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> FlingBird::LeaveRoutine()
{
    this->sprite->Scale.X = 1.f;
    this->sprite->Play(u"fly", false, false);
    Microsoft::Xna::Framework::Vector2 vector((float)((System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->get_Bounds().get_Right() + 32), Monocle::Entity::get_Y());
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.MoveOnCurve (this.Position, (this.Position + vector) * 0.5f - Vector2.UnitY * 12f, vector);
    
    Monocle::Entity::RemoveSelf();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> FlingBird::MoveOnCurve(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 anchor, Microsoft::Xna::Framework::Vector2 to)
{
    SimpleCurve curve(from, to, anchor);
    float duration = curve.GetLengthParametric(32) / 500.f;
    Microsoft::Xna::Framework::Vector2 was = from;
    for (float t = 0.016f; t <= 1.f; t += Engine::get_DeltaTime() / duration)
    {
        this->Position = Calc::Floor(curve.GetPoint(t));
        this->sprite->Rotation = Calc::Angle(curve.GetPoint(System::Math::Max(0.f, t - 0.05f)), curve.GetPoint(System::Math::Min(1.f, t + 0.05f)));
        this->sprite->Scale.X = 1.25f;
        this->sprite->Scale.Y = 0.7f;
        if ((was - this->Position).Length() > 32.f)
        {
            TrailManager::Add(System::MakeSharedPtr(this), this->trailColor, 1.f, false, false);
            was = this->Position;
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->Position = to;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void FlingBird::Render()
{
    Monocle::Entity::Render();
}

void FlingBird::DrawLine(Microsoft::Xna::Framework::Vector2 a, Microsoft::Xna::Framework::Vector2 anchor, Microsoft::Xna::Framework::Vector2 b)
{
    SimpleCurve simpleCurve(a, b, anchor);
    simpleCurve.Render(Microsoft::Xna::Framework::Color::get_Red(), 32);
}

FlingBird::~FlingBird()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void FlingBird::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::FlingBird::NodeSegments", this->NodeSegments);
    result.Add("Celeste::FlingBird::SegmentsWaiting", this->SegmentsWaiting);
    result.Add("Celeste::FlingBird::spriteOffset", this->spriteOffset);
    result.Add("Celeste::FlingBird::sprite", this->sprite);
    result.Add("Celeste::FlingBird::state", this->state);
    result.Add("Celeste::FlingBird::flingSpeed", this->flingSpeed);
    result.Add("Celeste::FlingBird::flingTargetSpeed", this->flingTargetSpeed);
    result.Add("Celeste::FlingBird::trailColor", this->trailColor);
    result.Add("Celeste::FlingBird::entityData", this->entityData);
    result.Add("Celeste::FlingBird::moveSfx", this->moveSfx);
}
#endif

} // namespace Celeste
