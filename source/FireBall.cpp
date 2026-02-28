#include "FireBall.h"

#include <system/scope_guard.h>
#include <system/math.h>
#include <system/action.h>

#include "Tags.h"
#include "SoundSource.h"
#include "PlayerDeadBody.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/Wiggler.h"
#include "Monocle/Tracker.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Engine.h"
#include "Monocle/Collider.h"
#include "Monocle/Circle.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Level.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "CoreModeListener.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1963227134u, ::Celeste::FireBall, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> FireBall::P_FireTrail;
System::SharedPtr<Monocle::ParticleType> FireBall::P_IceTrail;
System::SharedPtr<Monocle::ParticleType> FireBall::P_IceBreak;
const float FireBall::FireSpeed = 60.f;
const float FireBall::IceSpeed = 30.f;
const float FireBall::IceSpeedMult = 0.5f;

FireBall::FireBall(System::ArrayPtr<Microsoft::Xna::Framework::Vector2> nodes, int32_t amount, int32_t index, float offset, float speedMult, bool notCoreMode)
    : amount(0), index(0), offset(0), speed(0), speedMult(0), percent(0), iceMode(false), broken(false), mult(0)
    , notCoreMode(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::TransitionUpdate));
    Monocle::Entity::set_Collider(System::MakeObject<Circle>(6.f, 0.f, 0.f));
    this->nodes = nodes;
    this->amount = amount;
    this->index = index;
    this->offset = offset;
    this->mult = speedMult;
    this->notCoreMode = notCoreMode;
    this->lengths = System::MakeArray<float>(nodes->get_Length(), 0.0f);
    for (int32_t i = 1; i < this->lengths->get_Length(); i++)
    {
        this->lengths[i] = this->lengths[i - 1] + Microsoft::Xna::Framework::Vector2::Distance(nodes[i - 1], nodes[i]);
    }
    this->speed = 60.f / this->lengths[this->lengths->get_Length() - 1] * this->mult;
    if (index == 0)
    {
        this->percent = 0.f;
    }
    else
    {
        this->percent = (float)index / (float)amount;
    }
    this->percent += 1.f / (float)amount * offset;
    this->percent = System::Math::Modulus(this->percent,1.f);
    this->Position = this->GetPercentPosition(this->percent);
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&FireBall::OnPlayer, this)), nullptr, nullptr));
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&FireBall::OnBounce, this)), System::MakeObject<Hitbox>(16.f, 6.f, -8.f, -3.f), nullptr));
    Monocle::Entity::Add(System::MakeObject<CoreModeListener>(static_cast<System::Action<Session::CoreModes>>(System::Delegate<void(Session::CoreModes)>(&FireBall::OnChangeMode, this))));
    Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(u"fireball"));
    Monocle::Entity::Add(this->hitWiggler = Wiggler::Create(1.2f, 2.f, static_cast<System::Action<float>>(nullptr), false, false));
    this->hitWiggler->StartZero = true;
    if (index == 0)
    {
        Monocle::Entity::Add(this->trackSfx = System::MakeObject<SoundSource>());
    }
}

FireBall::FireBall(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : FireBall(data->NodesWithPosition(offset), data->Int(u"amount", 1), 0, data->Float(u"offset", 0.f), data->Float(u"speed", 1.f), data->Bool(u"notCoreMode", false))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void FireBall::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    this->iceMode = (static_cast<Session::CoreModes>(Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->CoreMode) == Celeste::Session::CoreModes::Cold || this->notCoreMode);
    this->speedMult = (float)(this->iceMode ? 0 : 1);
    this->sprite->Play(this->iceMode ? System::String(u"ice") : System::String(u"hot"), false, true);
    if (this->index == 0)
    {
        for (int32_t i = 1; i < this->amount; i++)
        {
            Monocle::Entity::get_Scene()->Add(System::MakeObject<FireBall>(this->nodes, this->amount, i, this->offset, this->mult, this->notCoreMode));
        }
    }
    if (this->trackSfx != nullptr && !this->iceMode)
    {
        this->PositionTrackSfx();
        this->trackSfx->Play(u"event:/env/local/09_core/fireballs_idle", nullptr, 0.f);
    }
}

void FireBall::Update()
{
    if ((System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->get_Transitioning())
    {
        this->PositionTrackSfx();
        return;
    }
    Monocle::Entity::Update();
    this->speedMult = Calc::Approach(this->speedMult, this->iceMode ? 0.5f : 1.f, 2.f * Engine::get_DeltaTime());
    this->percent += this->speed * this->speedMult * Engine::get_DeltaTime();
    if (this->percent >= 1.f)
    {
        this->percent = System::Math::Modulus(this->percent,1.f);
        if (this->broken && this->nodes[this->nodes->get_Length() - 1] != this->nodes[0])
        {
            this->broken = false;
            this->Collidable = true;
            this->sprite->Play(this->iceMode ? System::String(u"ice") : System::String(u"hot"), false, true);
        }
    }
    this->Position = this->GetPercentPosition(this->percent);
    this->PositionTrackSfx();
    if (!this->broken && Monocle::Entity::get_Scene()->OnInterval(this->iceMode ? 0.08f : 0.05f))
    {
        Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->ParticlesBG->Emit(this->iceMode ? FireBall::P_IceTrail : FireBall::P_FireTrail, 1, Monocle::Entity::get_Center(), Microsoft::Xna::Framework::Vector2::get_One() * 4.f);
    }
}

void FireBall::PositionTrackSfx()
{
    if (this->trackSfx != nullptr)
    {
        System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (entity != nullptr)
        {
            System::Nullable<Microsoft::Xna::Framework::Vector2> vector;
            for (int32_t i = 1; i < this->nodes->get_Length(); i++)
            {
                Microsoft::Xna::Framework::Vector2 vector2 = Calc::ClosestPointOnLine(this->nodes[i - 1], this->nodes[i], entity->get_Center());
                if (vector == nullptr || (vector2 - entity->get_Center()).Length() < (vector.get_Value() - entity->get_Center()).Length())
                {
                    vector = System::Nullable<Microsoft::Xna::Framework::Vector2>(vector2);
                }
            }
            if (vector != nullptr)
            {
                this->trackSfx->Position = vector.get_Value() - this->Position;
                this->trackSfx->UpdateSfxPosition();
            }
        }
    }
}

void FireBall::Render()
{
    this->sprite->Position = this->hitDir * this->hitWiggler->get_Value() * 8.f;
    if (!this->broken)
    {
        this->sprite->DrawOutline(Microsoft::Xna::Framework::Color::get_Black(), 1);
    }
    Monocle::Entity::Render();
}

void FireBall::OnPlayer(System::SharedPtr<Player> player)
{
    if (!this->iceMode && !this->broken)
    {
        this->KillPlayer(player);
        return;
    }
    if (this->iceMode && !this->broken && player->get_Bottom() > Monocle::Entity::get_Y() + 4.f)
    {
        this->KillPlayer(player);
    }
}

void FireBall::KillPlayer(System::SharedPtr<Player> player)
{
    Microsoft::Xna::Framework::Vector2 direction = Calc::SafeNormalize((player->get_Center() - Monocle::Entity::get_Center()));
    if (player->Die(direction, false, true) != nullptr)
    {
        this->hitDir = direction;
        this->hitWiggler->Start();
    }
}

void FireBall::OnBounce(System::SharedPtr<Player> player)
{
    if (this->iceMode && !this->broken && player->get_Bottom() <= Monocle::Entity::get_Y() + 4.f && player->Speed.Y >= 0.f)
    {
        Audio::Play(u"event:/game/09_core/iceball_break", this->Position);
        this->sprite->Play(u"shatter", false, false);
        this->broken = true;
        this->Collidable = false;
        player->Bounce((float)((int32_t)(Monocle::Entity::get_Y() - 2.f)));
        Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Particles->Emit(FireBall::P_IceBreak, 18, Monocle::Entity::get_Center(), Microsoft::Xna::Framework::Vector2::get_One() * 6.f);
    }
}

void FireBall::OnChangeMode(Session::CoreModes mode)
{
    this->iceMode = (mode == Celeste::Session::CoreModes::Cold);
    if (!this->broken)
    {
        this->sprite->Play(this->iceMode ? System::String(u"ice") : System::String(u"hot"), false, true);
    }
    if (this->index == 0 && this->trackSfx != nullptr)
    {
        if (this->iceMode)
        {
            this->trackSfx->Stop(true);
            return;
        }
        this->PositionTrackSfx();
        this->trackSfx->Play(u"event:/env/local/09_core/fireballs_idle", nullptr, 0.f);
    }
}

Microsoft::Xna::Framework::Vector2 FireBall::GetPercentPosition(float percent)
{
    if (percent <= 0.f)
    {
        return this->nodes[0];
    }
    if (percent >= 1.f)
    {
        return this->nodes[this->nodes->get_Length() - 1];
    }
    float num = this->lengths[this->lengths->get_Length() - 1];
    float num2 = num * percent;
    int32_t num3 = 0;
    while (num3 < this->lengths->get_Length() - 1 && this->lengths[num3 + 1] <= num2)
    {
        num3++;
    }
    float min = this->lengths[num3] / num;
    float max = this->lengths[num3 + 1] / num;
    float num4 = Calc::ClampedMap(percent, min, max, 0.f, 1.f);
    return Microsoft::Xna::Framework::Vector2::Lerp(this->nodes[num3], this->nodes[num3 + 1], num4);
}

FireBall::~FireBall()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void FireBall::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::FireBall::nodes", this->nodes);
    result.Add("Celeste::FireBall::lengths", this->lengths);
    result.Add("Celeste::FireBall::trackSfx", this->trackSfx);
    result.Add("Celeste::FireBall::sprite", this->sprite);
    result.Add("Celeste::FireBall::hitWiggler", this->hitWiggler);
    result.Add("Celeste::FireBall::hitDir", this->hitDir);
}
#endif

} // namespace Celeste
