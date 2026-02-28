#include "MoonCreature.h"

#include <system/scope_guard.h>

#include "Tags.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Level.h"
#include "GFX.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3222024927u, ::Celeste::MoonCreature::TrailNode, ThisTypeBaseTypesInfo);

MoonCreature::TrailNode::TrailNode()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void MoonCreature::TrailNode::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::MoonCreature::TrailNode::Position", this->Position);
    result.Add("Celeste::MoonCreature::TrailNode::Color", this->Color);
}
#endif


RTTI_INFO_IMPL_HASH(4120873225u, ::Celeste::MoonCreature, ThisTypeBaseTypesInfo);

const float MoonCreature::Acceleration = 90.f;
const float MoonCreature::FollowAcceleration = 120.f;
const float MoonCreature::MaxSpeed = 40.f;
const float MoonCreature::MaxFollowSpeed = 70.f;
const float MoonCreature::MaxFollowDistance = 200.f;

MoonCreature::MoonCreature(Microsoft::Xna::Framework::Vector2 position) : targetTimer(0), followingTime(0), spawn(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::TransitionUpdate));
    Monocle::Entity::set_Depth(-13010);
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(20.f, 20.f, -10.f, -10.f));
    this->start = position;
    this->targetTimer = 0.f;
    this->GetRandomTarget();
    this->Position = this->target;
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&MoonCreature::OnPlayer, this)), nullptr, nullptr));
    this->OrbColor = Calc::HexToColor(u"b0e6ff");
    this->CenterColor = Calc::Choose(Calc::Random, Calc::HexToColor(u"c34fc7"), Calc::HexToColor(u"4f95c7"), Calc::HexToColor(u"53c74f"));
    Microsoft::Xna::Framework::Color value = Microsoft::Xna::Framework::Color::Lerp(this->CenterColor, Calc::HexToColor(u"bde4ee"), 0.5f);
    Microsoft::Xna::Framework::Color value2 = Microsoft::Xna::Framework::Color::Lerp(this->CenterColor, Calc::HexToColor(u"2f2941"), 0.5f);
    this->trail = System::MakeArray<Celeste::MoonCreature::TrailNode>(10);
    for (int32_t i = 0; i < 10; i++)
    {
        this->trail[i] = [&]{ auto tmp_0 = MoonCreature::TrailNode(); tmp_0.Position = this->Position; tmp_0.Color = Microsoft::Xna::Framework::Color::Lerp(value, value2, (float)i / 9.f); return tmp_0; }();
    }
    Monocle::Entity::Add(this->Sprite = GFX::SpriteBank->Create(u"moonCreatureTiny"));
}

MoonCreature::MoonCreature(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : MoonCreature(data->Position + offset)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->spawn = data->Int(u"number", 1) - 1;
}

void MoonCreature::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    for (int32_t i = 0; i < this->spawn; i++)
    {
        scene->Add(System::MakeObject<MoonCreature>(this->Position + Microsoft::Xna::Framework::Vector2((float)Calc::Range(Calc::Random, -4, 4), (float)Calc::Range(Calc::Random, -4, 4))));
    }
    this->originLevelBounds = (System::AsCast<Celeste::Level>(scene))->get_Bounds();
}

void MoonCreature::OnPlayer(System::SharedPtr<Player> player)
{
    Microsoft::Xna::Framework::Vector2 vector = Calc::SafeNormalize((this->Position - player->get_Center()), player->Speed.Length() * 0.3f);
    if (vector.LengthSquared() > this->bump.LengthSquared())
    {
        this->bump = vector;
        if ((player->get_Center() - this->start).Length() < 200.f)
        {
            this->following = player;
            this->followingTime = Calc::Range(Calc::Random, 6.f, 12.f);
            this->GetFollowOffset();
        }
    }
}

void MoonCreature::GetFollowOffset()
{
    this->followingOffset = Microsoft::Xna::Framework::Vector2((float)(Calc::Choose(Calc::Random, -1, 1) * Calc::Range(Calc::Random, 8, 16)), Calc::Range(Calc::Random, -20.f, 0.f));
}

void MoonCreature::GetRandomTarget()
{
    Microsoft::Xna::Framework::Vector2 value = this->target;
    do
    {
        float length = Calc::NextFloat(Calc::Random, 32.f);
        float angleRadians = Calc::NextFloat(Calc::Random, 6.2831855f);
        this->target = this->start + Calc::AngleToVector(angleRadians, length);
    } while ((value - this->target).Length() < 8.f);
}

void MoonCreature::Update()
{
    Monocle::Entity::Update();
    if (this->following == nullptr)
    {
        this->targetTimer -= Engine::get_DeltaTime();
        if (this->targetTimer <= 0.f)
        {
            this->targetTimer = Calc::Range(Calc::Random, 0.8f, 4.f);
            this->GetRandomTarget();
        }
    }
    else
    {
        this->followingTime -= Engine::get_DeltaTime();
        this->targetTimer -= Engine::get_DeltaTime();
        if (this->targetTimer <= 0.f)
        {
            this->targetTimer = Calc::Range(Calc::Random, 0.8f, 2.f);
            this->GetFollowOffset();
        }
        this->target = this->following->get_Center() + this->followingOffset;
        if ((this->Position - this->start).Length() > 200.f || this->followingTime <= 0.f)
        {
            this->following.reset();
            this->targetTimer = 0.f;
        }
    }
    Microsoft::Xna::Framework::Vector2 value = Calc::SafeNormalize((this->target - this->Position));
    this->speed += value * ((this->following == nullptr) ? 90.f : 120.f) * Engine::get_DeltaTime();
    this->speed = Calc::SafeNormalize(this->speed) * System::Math::Min(this->speed.Length(), (this->following == nullptr) ? 40.f : 70.f);
    this->bump = Calc::SafeNormalize(this->bump) * Calc::Approach(this->bump.Length(), 0.f, Engine::get_DeltaTime() * 80.f);
    this->Position += (this->speed + this->bump) * Engine::get_DeltaTime();
    Microsoft::Xna::Framework::Vector2 position = this->Position;
    for (int32_t i = 0; i < this->trail->get_Length(); i++)
    {
        Microsoft::Xna::Framework::Vector2 vector = Calc::SafeNormalize((this->trail[i].Position - position));
        if (vector == Microsoft::Xna::Framework::Vector2::get_Zero())
        {
            vector = Microsoft::Xna::Framework::Vector2(0.f, 1.f);
        }
        vector.Y += 0.05f;
        Microsoft::Xna::Framework::Vector2 vector2 = position + vector * 2.f;
        this->trail[i].Position = Calc::Approach(this->trail[i].Position, vector2, 128.f * Engine::get_DeltaTime());
        position = this->trail[i].Position;
    }
    Monocle::Entity::set_X(Calc::Clamp(Monocle::Entity::get_X(), (float)(this->originLevelBounds.get_Left() + 4), (float)(this->originLevelBounds.get_Right() - 4)));
    Monocle::Entity::set_Y(Calc::Clamp(Monocle::Entity::get_Y(), (float)(this->originLevelBounds.get_Top() + 4), (float)(this->originLevelBounds.get_Bottom() - 4)));
}

void MoonCreature::Render()
{
    Microsoft::Xna::Framework::Vector2 position = this->Position;
    this->Position = Calc::Floor(this->Position);
    for (int32_t i = this->trail->get_Length() - 1; i >= 0; i--)
    {
        Microsoft::Xna::Framework::Vector2 position2 = this->trail[i].Position;
        float num = Calc::ClampedMap((float)i, 0.f, (float)(this->trail->get_Length() - 1), 3.f, 1.f);
        Draw::Rect(position2.X - num / 2.f, position2.Y - num / 2.f, num, num, this->trail[i].Color);
    }
    Monocle::Entity::Render();
    this->Position = position;
}

MoonCreature::~MoonCreature()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void MoonCreature::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::MoonCreature::trail", this->trail);
    result.Add("Celeste::MoonCreature::start", this->start);
    result.Add("Celeste::MoonCreature::target", this->target);
    result.Add("Celeste::MoonCreature::speed", this->speed);
    result.Add("Celeste::MoonCreature::bump", this->bump);
    result.Add("Celeste::MoonCreature::following", this->following);
    result.Add("Celeste::MoonCreature::followingOffset", this->followingOffset);
    result.Add("Celeste::MoonCreature::OrbColor", this->OrbColor);
    result.Add("Celeste::MoonCreature::CenterColor", this->CenterColor);
    result.Add("Celeste::MoonCreature::Sprite", this->Sprite);
    result.Add("Celeste::MoonCreature::originLevelBounds", this->originLevelBounds);
}
#endif

} // namespace Celeste
