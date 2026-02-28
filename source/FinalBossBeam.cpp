#include "FinalBossBeam.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/object_ext.h>
#include <system/action.h>
#include <functional>

#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "PlayerDeadBody.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"
#include "Level.h"
#include "Input.h"
#include "GFX.h"
#include "GameplayRenderer.h"
#include "FinalBoss.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1179932073u, ::Celeste::FinalBossBeam, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> FinalBossBeam::P_Dissipate;
const float FinalBossBeam::ChargeTime = 1.4f;
const float FinalBossBeam::FollowTime = 0.9f;
const float FinalBossBeam::ActiveTime = 0.12f;
const float FinalBossBeam::AngleStartOffset = 100.f;
const float FinalBossBeam::RotationSpeed = 200.f;
const float FinalBossBeam::CollideCheckSep = 2.f;
const float FinalBossBeam::BeamLength = 2000.f;
const float FinalBossBeam::BeamStartDist = 12.f;
const int32_t FinalBossBeam::BeamsDrawn = 15;
const float FinalBossBeam::SideDarknessAlpha = 0.35f;

void FinalBossBeam::_anonymous_method_0(System::SharedPtr<FinalBossBeam> self, System::String anim)
{
    if (anim == u"shoot")
    {
        this->Destroy();
    }
}

FinalBossBeam::FinalBossBeam() : chargeTimer(0), followTimer(0), activeTimer(0), angle(0), beamAlpha(0)
    , sideFadeAlpha(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->fade = System::MakeArray<Microsoft::Xna::Framework::Graphics::VertexPositionColor>(24);
    
    Monocle::Entity::Add(this->beamSprite = GFX::SpriteBank->Create(u"badeline_beam"));
    this->beamSprite->OnLastFrame = std::bind(&FinalBossBeam::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1);
    Monocle::Entity::Add(this->beamStartSprite = GFX::SpriteBank->Create(u"badeline_beam_start"));
    this->beamSprite->Visible = false;
    Monocle::Entity::set_Depth(-1000000);
}

System::SharedPtr<FinalBossBeam> FinalBossBeam::Init(System::SharedPtr<FinalBoss> boss, System::SharedPtr<Player> target)
{
    this->boss = boss;
    this->chargeTimer = 1.4f;
    this->followTimer = 0.9f;
    this->activeTimer = 0.12f;
    this->beamSprite->Play(u"charge", false, false);
    this->sideFadeAlpha = 0.f;
    this->beamAlpha = 0.f;
    int32_t num;
    if (target->get_Y() <= boss->get_Y() + 16.f)
    {
        num = 1;
    }
    else
    {
        num = -1;
    }
    if (target->get_X() >= boss->get_X())
    {
        num *= -1;
    }
    this->angle = Calc::Angle(boss->get_BeamOrigin(), target->get_Center());
    Microsoft::Xna::Framework::Vector2 vector = Calc::ClosestPointOnLine(boss->get_BeamOrigin(), boss->get_BeamOrigin() + Calc::AngleToVector(this->angle, 2000.f), target->get_Center());
    vector += Calc::SafeNormalize(Calc::Perpendicular((target->get_Center() - boss->get_BeamOrigin())), 100.f) * (float)num;
    this->angle = Calc::Angle(boss->get_BeamOrigin(), vector);
    return System::MakeSharedPtr(this);
}

void FinalBossBeam::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    if (this->boss->Moving)
    {
        Monocle::Entity::RemoveSelf();
    }
}

void FinalBossBeam::Update()
{
    Monocle::Entity::Update();
    this->player = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    this->beamAlpha = Calc::Approach(this->beamAlpha, 1.f, 2.f * Engine::get_DeltaTime());
    if (this->chargeTimer > 0.f)
    {
        this->sideFadeAlpha = Calc::Approach(this->sideFadeAlpha, 1.f, Engine::get_DeltaTime());
        if (this->player != nullptr && !this->player->get_Dead())
        {
            this->followTimer -= Engine::get_DeltaTime();
            this->chargeTimer -= Engine::get_DeltaTime();
            if (this->followTimer > 0.f && this->player->get_Center() != this->boss->get_BeamOrigin())
            {
                Microsoft::Xna::Framework::Vector2 vector = Calc::ClosestPointOnLine(this->boss->get_BeamOrigin(), this->boss->get_BeamOrigin() + Calc::AngleToVector(this->angle, 2000.f), this->player->get_Center());
                Microsoft::Xna::Framework::Vector2 center = this->player->get_Center();
                vector = Calc::Approach(vector, center, 200.f * Engine::get_DeltaTime());
                this->angle = Calc::Angle(this->boss->get_BeamOrigin(), vector);
            }
            else if (this->beamSprite->get_CurrentAnimationID() == u"charge")
            {
                this->beamSprite->Play(u"lock", false, false);
            }
            if (this->chargeTimer <= 0.f)
            {
                Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->DirectionalShake(Calc::AngleToVector(this->angle, 1.f), 0.15f);
                Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
                this->DissipateParticles();
                return;
            }
        }
    }
    else if (this->activeTimer > 0.f)
    {
        this->sideFadeAlpha = Calc::Approach(this->sideFadeAlpha, 0.f, Engine::get_DeltaTime() * 8.f);
        if (this->beamSprite->get_CurrentAnimationID() != u"shoot")
        {
            this->beamSprite->Play(u"shoot", false, false);
            this->beamStartSprite->Play(u"shoot", true, false);
        }
        this->activeTimer -= Engine::get_DeltaTime();
        if (this->activeTimer > 0.f)
        {
            this->PlayerCollideCheck();
        }
    }
}

void FinalBossBeam::DissipateParticles()
{
    System::SharedPtr<Level> level = Monocle::Entity::SceneAs<System::SharedPtr<Level> >();
    Microsoft::Xna::Framework::Vector2 vector = level->Camera->Position + Microsoft::Xna::Framework::Vector2(160.f, 90.f);
    Microsoft::Xna::Framework::Vector2 vector2 = this->boss->get_BeamOrigin() + Calc::AngleToVector(this->angle, 12.f);
    Microsoft::Xna::Framework::Vector2 vector3 = this->boss->get_BeamOrigin() + Calc::AngleToVector(this->angle, 2000.f);
    Microsoft::Xna::Framework::Vector2 vector4 = Calc::SafeNormalize(Calc::Perpendicular((vector3 - vector2)));
    Microsoft::Xna::Framework::Vector2 value = Calc::SafeNormalize((vector3 - vector2));
    Microsoft::Xna::Framework::Vector2 min = -vector4 * 1.f;
    Microsoft::Xna::Framework::Vector2 max = vector4 * 1.f;
    float direction = Calc::Angle(vector4);
    float direction2 = Calc::Angle((-vector4));
    float num = Microsoft::Xna::Framework::Vector2::Distance(vector, vector2) - 12.f;
    vector = Calc::ClosestPointOnLine(vector2, vector3, vector);
    for (int32_t i = 0; i < 200; i += 12)
    {
        for (int32_t j = -1; j <= 1; j += 2)
        {
            level->ParticlesFG->Emit(FinalBossBeam::P_Dissipate, vector + value * (float)i + vector4 * 2.f * (float)j + Calc::Range(Calc::Random, min, max), direction);
            level->ParticlesFG->Emit(FinalBossBeam::P_Dissipate, vector + value * (float)i - vector4 * 2.f * (float)j + Calc::Range(Calc::Random, min, max), direction2);
            if (i != 0 && (float)i < num)
            {
                level->ParticlesFG->Emit(FinalBossBeam::P_Dissipate, vector - value * (float)i + vector4 * 2.f * (float)j + Calc::Range(Calc::Random, min, max), direction);
                level->ParticlesFG->Emit(FinalBossBeam::P_Dissipate, vector - value * (float)i - vector4 * 2.f * (float)j + Calc::Range(Calc::Random, min, max), direction2);
            }
        }
    }
}

void FinalBossBeam::PlayerCollideCheck()
{
    Microsoft::Xna::Framework::Vector2 vector = this->boss->get_BeamOrigin() + Calc::AngleToVector(this->angle, 12.f);
    Microsoft::Xna::Framework::Vector2 vector2 = this->boss->get_BeamOrigin() + Calc::AngleToVector(this->angle, 2000.f);
    Microsoft::Xna::Framework::Vector2 value = Calc::SafeNormalize(Calc::Perpendicular((vector2 - vector)), 2.f);
    System::SharedPtr<Player> player = Monocle::Entity::get_Scene()->CollideFirst<System::SharedPtr<Player> >(vector + value, vector2 + value);
    if (player == nullptr)
    {
        player = Monocle::Entity::get_Scene()->CollideFirst<System::SharedPtr<Player> >(vector - value, vector2 - value);
    }
    if (player == nullptr)
    {
        player = Monocle::Entity::get_Scene()->CollideFirst<System::SharedPtr<Player> >(vector, vector2);
    }
    if (player != nullptr)
    {
        player->Die(Calc::SafeNormalize((player->get_Center() - this->boss->get_BeamOrigin())), false, true);
    }
}

void FinalBossBeam::Render()
{
    Microsoft::Xna::Framework::Vector2 vector = this->boss->get_BeamOrigin();
    Microsoft::Xna::Framework::Vector2 vector2 = Calc::AngleToVector(this->angle, this->beamSprite->get_Width());
    this->beamSprite->Rotation = this->angle;
    this->beamSprite->Color = Microsoft::Xna::Framework::Color::get_White() * this->beamAlpha;
    this->beamStartSprite->Rotation = this->angle;
    this->beamStartSprite->Color = Microsoft::Xna::Framework::Color::get_White() * this->beamAlpha;
    if (this->beamSprite->get_CurrentAnimationID() == u"shoot")
    {
        vector += Calc::AngleToVector(this->angle, 8.f);
    }
    for (int32_t i = 0; i < 15; i++)
    {
        this->beamSprite->set_RenderPosition(vector);
        this->beamSprite->Render();
        vector += vector2;
    }
    if (this->beamSprite->get_CurrentAnimationID() == u"shoot")
    {
        this->beamStartSprite->set_RenderPosition(this->boss->get_BeamOrigin());
        this->beamStartSprite->Render();
    }
    GameplayRenderer::End();
    Microsoft::Xna::Framework::Vector2 vector3 = Calc::SafeNormalize(vector2);
    Microsoft::Xna::Framework::Vector2 vector4 = Calc::Perpendicular(vector3);
    Microsoft::Xna::Framework::Color color = Microsoft::Xna::Framework::Color::get_Black() * this->sideFadeAlpha * 0.35f;
    Microsoft::Xna::Framework::Color transparent = Microsoft::Xna::Framework::Color::get_Transparent();
    vector3 *= 4000.f;
    vector4 *= 120.f;
    int32_t num = 0;
    this->Quad(System::Ref(num), vector, -vector3 + vector4 * 2.f, vector3 + vector4 * 2.f, vector3 + vector4, -vector3 + vector4, color, color);
    this->Quad(System::Ref(num), vector, -vector3 + vector4, vector3 + vector4, vector3, -vector3, color, transparent);
    this->Quad(System::Ref(num), vector, -vector3, vector3, vector3 - vector4, -vector3 - vector4, transparent, color);
    this->Quad(System::Ref(num), vector, -vector3 - vector4, vector3 - vector4, vector3 - vector4 * 2.f, -vector3 - vector4 * 2.f, color, color);
    GFX::DrawVertices<Microsoft::Xna::Framework::Graphics::VertexPositionColor>((System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Camera->Matrix, this->fade, this->fade->get_Length(), nullptr, nullptr);
    GameplayRenderer::Begin();
}

void FinalBossBeam::Quad(int32_t& v, Microsoft::Xna::Framework::Vector2 offset, Microsoft::Xna::Framework::Vector2 a, Microsoft::Xna::Framework::Vector2 b, Microsoft::Xna::Framework::Vector2 c, Microsoft::Xna::Framework::Vector2 d, Microsoft::Xna::Framework::Color ab, Microsoft::Xna::Framework::Color cd)
{
    this->fade[v].Position.X = offset.X + a.X;
    this->fade[v].Position.Y = offset.Y + a.Y;
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array = this->fade;
    int32_t num = v;
    v = num + 1;
    array[num].Color = ab;
    this->fade[v].Position.X = offset.X + b.X;
    this->fade[v].Position.Y = offset.Y + b.Y;
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array2 = this->fade;
    num = v;
    v = num + 1;
    array2[num].Color = ab;
    this->fade[v].Position.X = offset.X + c.X;
    this->fade[v].Position.Y = offset.Y + c.Y;
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array3 = this->fade;
    num = v;
    v = num + 1;
    array3[num].Color = cd;
    this->fade[v].Position.X = offset.X + a.X;
    this->fade[v].Position.Y = offset.Y + a.Y;
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array4 = this->fade;
    num = v;
    v = num + 1;
    array4[num].Color = ab;
    this->fade[v].Position.X = offset.X + c.X;
    this->fade[v].Position.Y = offset.Y + c.Y;
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array5 = this->fade;
    num = v;
    v = num + 1;
    array5[num].Color = cd;
    this->fade[v].Position.X = offset.X + d.X;
    this->fade[v].Position.Y = offset.Y + d.Y;
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array6 = this->fade;
    num = v;
    v = num + 1;
    array6[num].Color = cd;
}

void FinalBossBeam::Destroy()
{
    Monocle::Entity::RemoveSelf();
}

FinalBossBeam::~FinalBossBeam()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void FinalBossBeam::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::FinalBossBeam::boss", this->boss);
    result.Add("Celeste::FinalBossBeam::player", this->player);
    result.Add("Celeste::FinalBossBeam::beamSprite", this->beamSprite);
    result.Add("Celeste::FinalBossBeam::beamStartSprite", this->beamStartSprite);
    result.Add("Celeste::FinalBossBeam::fade", this->fade);
}
#endif

} // namespace Celeste
