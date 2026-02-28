#include "Bumper.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/object_ext.h>
#include <system/details/lambda_capture_holder.h>
#include <system/action.h>
#include <functional>
#include <cstdint>

#include "VertexLight.h"
#include "SaveData.h"
#include "PlayerDeadBody.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/Wiggler.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/SineWave.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Collider.h"
#include "Monocle/Circle.h"
#include "Monocle/Calc.h"
#include "Level.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "CoreModeListener.h"
#include "BloomPoint.h"
#include "Audio.h"
#include "Assists.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3261139596u, ::Celeste::Bumper, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> Bumper::P_Ambience;
System::SharedPtr<Monocle::ParticleType> Bumper::P_Launch;
System::SharedPtr<Monocle::ParticleType> Bumper::P_FireAmbience;
System::SharedPtr<Monocle::ParticleType> Bumper::P_FireHit;
const float Bumper::RespawnTime = 0.6f;
const float Bumper::MoveCycleTime = 1.8181819f;
const float Bumper::SineCycleFreq = 0.44f;

void Bumper::_anonymous_method_0(System::SharedPtr<Bumper> self, System::SharedPtr<Monocle::Tween> t)
{
    this->goBack = !this->goBack;
}

void Bumper::_anonymous_method_1(System::SharedPtr<Bumper> self, float v)
{
    this->spriteEvil->Position = this->hitDir * this->hitWiggler->get_Value() * 8.f;
}

Bumper::Bumper(Microsoft::Xna::Framework::Vector2 position, System::Nullable<Microsoft::Xna::Framework::Vector2> node)
    : Entity(position), goBack(false), respawnTimer(0), fireMode(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Collider(System::MakeObject<Circle>(12.f, 0.f, 0.f));
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&Bumper::OnPlayer, this)), nullptr, nullptr));
    Monocle::Entity::Add(this->sine = System::MakeObject<SineWave>(0.44f, 0.f)->Randomize());
    Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(u"bumper"));
    Monocle::Entity::Add(this->spriteEvil = GFX::SpriteBank->Create(u"bumper_evil"));
    this->spriteEvil->Visible = false;
    Monocle::Entity::Add(this->light = System::MakeObject<VertexLight>(Microsoft::Xna::Framework::Color::get_Teal(), 1.f, 16, 32));
    Monocle::Entity::Add(this->bloom = System::MakeObject<BloomPoint>(0.5f, 16.f));
    this->node = node;
    this->anchor = this->Position;
    if (node != nullptr)
    {
        System::Details::LambdaCaptureHolder<Microsoft::Xna::Framework::Vector2> _lch_start = this->Position;
        Microsoft::Xna::Framework::Vector2 &start = _lch_start.GetCapture();
        System::Details::LambdaCaptureHolder<Microsoft::Xna::Framework::Vector2> _lch_end = node.get_Value();
        Microsoft::Xna::Framework::Vector2 &end = _lch_end.GetCapture();
        System::SharedPtr<Tween> tween = Tween::Create(Monocle::Tween::TweenMode::Looping, Ease::CubeInOut, 1.8181819f, true);
        auto self = System::SharedPtr<Bumper>(this);
        // TO DO: The lambda expression captures this by the strong reference, and is assigned to the class field or property
        tween->OnUpdate = System::Action<System::SharedPtr<Tween>>(static_cast<std::function<void(System::SharedPtr<Tween> t)>>([_lch_end, &end, _lch_start, &start, self](System::SharedPtr<Tween> t) -> void
        {
            if (self->goBack)
            {
                self->anchor = Microsoft::Xna::Framework::Vector2::Lerp(end, start, t->get_Eased());
                return;
            }
            self->anchor = Microsoft::Xna::Framework::Vector2::Lerp(start, end, t->get_Eased());
        })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("end", end).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("start", start).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("self", self);
        tween->OnComplete = std::bind(&Bumper::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1);
        Monocle::Entity::Add(tween);
    }
    this->UpdatePosition();
    Monocle::Entity::Add(this->hitWiggler = Wiggler::Create(1.2f, 2.f, static_cast<System::Action<float>>(std::bind(&Bumper::_anonymous_method_1, this, System::MakeSharedPtr(this), std::placeholders::_1)), false, false));
    Monocle::Entity::Add(System::MakeObject<CoreModeListener>(static_cast<System::Action<Session::CoreModes>>(System::Delegate<void(Session::CoreModes)>(&Bumper::OnChangeMode, this))));
}

Bumper::Bumper(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Bumper(data->Position + offset, data->FirstNodeNullable(System::Nullable<Microsoft::Xna::Framework::Vector2>(offset)))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void Bumper::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    this->fireMode = (static_cast<Session::CoreModes>(Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->CoreMode) == Celeste::Session::CoreModes::Hot);
    this->spriteEvil->Visible = this->fireMode;
    this->sprite->Visible = !this->fireMode;
}

void Bumper::OnChangeMode(Session::CoreModes coreMode)
{
    this->fireMode = (coreMode == Celeste::Session::CoreModes::Hot);
    this->spriteEvil->Visible = this->fireMode;
    this->sprite->Visible = !this->fireMode;
}

void Bumper::UpdatePosition()
{
    this->Position = this->anchor + Microsoft::Xna::Framework::Vector2(this->sine->get_Value() * 3.f, this->sine->get_ValueOverTwo() * 2.f);
}

void Bumper::Update()
{
    Monocle::Entity::Update();
    if (this->respawnTimer > 0.f)
    {
        this->respawnTimer -= Engine::get_DeltaTime();
        if (this->respawnTimer <= 0.f)
        {
            this->light->Visible = true;
            this->bloom->Visible = true;
            this->sprite->Play(u"on", false, false);
            this->spriteEvil->Play(u"on", false, false);
            if (!this->fireMode)
            {
                Audio::Play(u"event:/game/06_reflection/pinballbumper_reset", this->Position);
            }
        }
    }
    else if (Monocle::Entity::get_Scene()->OnInterval(0.05f))
    {
        float num = Calc::NextAngle(Calc::Random);
        System::SharedPtr<ParticleType> type = this->fireMode ? Bumper::P_FireAmbience : Bumper::P_Ambience;
        float direction = this->fireMode ? -1.5707964f : num;
        float length = (float)(this->fireMode ? 12 : 8);
        Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Particles->Emit(type, 1, Monocle::Entity::get_Center() + Calc::AngleToVector(num, length), Microsoft::Xna::Framework::Vector2::get_One() * 2.f, direction);
    }
    this->UpdatePosition();
}

void Bumper::OnPlayer(System::SharedPtr<Player> player)
{
    if (this->fireMode)
    {
        if (!SaveData::Instance->Assists.Invincible)
        {
            Microsoft::Xna::Framework::Vector2 vector = Calc::SafeNormalize((player->get_Center() - Monocle::Entity::get_Center()));
            this->hitDir = -vector;
            this->hitWiggler->Start();
            Audio::Play(u"event:/game/09_core/hotpinball_activate", this->Position);
            this->respawnTimer = 0.6f;
            player->Die(vector, false, true);
            Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Particles->Emit(Bumper::P_FireHit, 12, Monocle::Entity::get_Center() + vector * 12.f, Microsoft::Xna::Framework::Vector2::get_One() * 3.f, Calc::Angle(vector));
            return;
        }
    }
    else if (this->respawnTimer <= 0.f)
    {
        if ((System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Session->Area->ID == 9)
        {
            Audio::Play(u"event:/game/09_core/pinballbumper_hit", this->Position);
        }
        else
        {
            Audio::Play(u"event:/game/06_reflection/pinballbumper_hit", this->Position);
        }
        this->respawnTimer = 0.6f;
        Microsoft::Xna::Framework::Vector2 vector2 = player->ExplodeLaunch(this->Position, false, false);
        this->sprite->Play(u"hit", true, false);
        this->spriteEvil->Play(u"hit", true, false);
        this->light->Visible = false;
        this->bloom->Visible = false;
        Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->DirectionalShake(vector2, 0.15f);
        Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Displacement->AddBurst(Monocle::Entity::get_Center(), 0.3f, 8.f, 32.f, 0.8f, nullptr, nullptr);
        Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Particles->Emit(Bumper::P_Launch, 12, Monocle::Entity::get_Center() + vector2 * 12.f, Microsoft::Xna::Framework::Vector2::get_One() * 3.f, Calc::Angle(vector2));
    }
}

Bumper::~Bumper()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Bumper::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::Bumper::sprite", this->sprite);
    result.Add("Celeste::Bumper::spriteEvil", this->spriteEvil);
    result.Add("Celeste::Bumper::light", this->light);
    result.Add("Celeste::Bumper::bloom", this->bloom);
    result.Add("Celeste::Bumper::node", this->node);
    result.Add("Celeste::Bumper::anchor", this->anchor);
    result.Add("Celeste::Bumper::sine", this->sine);
    result.Add("Celeste::Bumper::hitWiggler", this->hitWiggler);
    result.Add("Celeste::Bumper::hitDir", this->hitDir);
}
#endif

} // namespace Celeste
