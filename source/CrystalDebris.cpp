#include "CrystalDebris.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/object_ext.h>
#include <system/math.h>

#include "Solid.h"
#include "Monocle/Scene.h"
#include "Monocle/Pooler.h"
#include "Monocle/ParticleType.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Hitbox.h"
#include "Monocle/GraphicsComponent.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "GFX.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(453387720u, ::Celeste::CrystalDebris, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> CrystalDebris::P_Dust;

CrystalDebris::CrystalDebris() : Actor(Microsoft::Xna::Framework::Vector2::get_Zero()), percent(0), duration(0)
    , bossShatter(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Celeste::Actor::set_Depth(-9990);
    Celeste::Actor::set_Collider(System::MakeObject<Hitbox>(2.f, 2.f, -1.f, -1.f));
    this->collideH = System::Delegate<void(CollisionData)>(&CrystalDebris::OnCollideH, this);
    this->collideV = System::Delegate<void(CollisionData)>(&CrystalDebris::OnCollideV, this);
    this->image = System::MakeObject<Image>(GFX::Game->idx_get(u"particles/shard"));
    this->image->CenterOrigin();
    Monocle::Entity::Add(this->image);
}

void CrystalDebris::Init(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, bool boss)
{
    this->Position = position;
    System::SharedPtr<GraphicsComponent> graphicsComponent = this->image;
    this->color = color;
    graphicsComponent->Color = color;
    this->image->Scale = Microsoft::Xna::Framework::Vector2::get_One();
    this->percent = 0.f;
    this->duration = (boss ? Calc::Range(Calc::Random, 0.25f, 1.f) : Calc::Range(Calc::Random, 1.f, 2.f));
    this->speed = Calc::AngleToVector(Calc::NextAngle(Calc::Random), (float)(boss ? Calc::Range(Calc::Random, 200, 240) : Calc::Range(Calc::Random, 60, 160)));
    this->bossShatter = boss;
}

void CrystalDebris::Update()
{
    Celeste::Actor::Update();
    if (this->percent > 1.f)
    {
        Monocle::Entity::RemoveSelf();
        return;
    }
    this->percent += Engine::get_DeltaTime() / this->duration;
    if (!this->bossShatter)
    {
        this->speed.X = Calc::Approach(this->speed.X, 0.f, Engine::get_DeltaTime() * 20.f);
        this->speed.Y = this->speed.Y + 200.f * Engine::get_DeltaTime();
    }
    else
    {
        float num = this->speed.Length();
        num = Calc::Approach(num, 0.f, 300.f * Engine::get_DeltaTime());
        this->speed = Calc::SafeNormalize(this->speed) * num;
    }
    if (this->speed.Length() > 0.f)
    {
        this->image->Rotation = Calc::Angle(this->speed);
    }
    this->image->Scale = Microsoft::Xna::Framework::Vector2::get_One() * Calc::ClampedMap(this->percent, 0.8f, 1.f, 1.f, 0.f);
    System::SharedPtr<Image> image = this->image;
    image->Scale.X = image->Scale.X * Calc::ClampedMap(this->speed.Length(), 0.f, 400.f, 1.f, 2.f);
    System::SharedPtr<Image> image2 = this->image;
    image2->Scale.Y = image2->Scale.Y * Calc::ClampedMap(this->speed.Length(), 0.f, 400.f, 1.f, 0.2f);
    Celeste::Actor::MoveH(this->speed.X * Engine::get_DeltaTime(), this->collideH, nullptr);
    Celeste::Actor::MoveV(this->speed.Y * Engine::get_DeltaTime(), this->collideV, nullptr);
    if (Celeste::Actor::get_Scene()->OnInterval(0.05f))
    {
        (System::AsCast<Celeste::Level>(Celeste::Actor::get_Scene()))->ParticlesFG->Emit(CrystalDebris::P_Dust, this->Position);
    }
}

void CrystalDebris::Render()
{
    Microsoft::Xna::Framework::Color color = this->image->Color;
    this->image->Color = Microsoft::Xna::Framework::Color::get_Black();
    this->image->Position = Microsoft::Xna::Framework::Vector2(-1.f, 0.f);
    this->image->Render();
    this->image->Position = Microsoft::Xna::Framework::Vector2(0.f, -1.f);
    this->image->Render();
    this->image->Position = Microsoft::Xna::Framework::Vector2(1.f, 0.f);
    this->image->Render();
    this->image->Position = Microsoft::Xna::Framework::Vector2(0.f, 1.f);
    this->image->Render();
    this->image->Position = Microsoft::Xna::Framework::Vector2::get_Zero();
    this->image->Color = color;
    Monocle::Entity::Render();
}

void CrystalDebris::OnCollideH(CollisionData hit)
{
    this->speed.X = this->speed.X * -0.8f;
}

void CrystalDebris::OnCollideV(CollisionData hit)
{
    if (this->bossShatter)
    {
        Monocle::Entity::RemoveSelf();
        return;
    }
    if (System::Math::Sign(this->speed.X) != 0)
    {
        this->speed.X = this->speed.X + (float)(System::Math::Sign(this->speed.X) * 5);
    }
    else
    {
        this->speed.X = this->speed.X + (float)(Calc::Choose(Calc::Random, -1, 1) * 5);
    }
    this->speed.Y = this->speed.Y * -1.2f;
}

void CrystalDebris::Burst(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, bool boss, int32_t count /* = 1*/)
{
    for (int32_t i = 0; i < count; i++)
    {
        System::SharedPtr<CrystalDebris> crystalDebris = Engine::get_Pooler()->Create<System::SharedPtr<CrystalDebris> >();
        Microsoft::Xna::Framework::Vector2 position2 = position + Microsoft::Xna::Framework::Vector2((float)Calc::Range(Calc::Random, -4, 4), (float)Calc::Range(Calc::Random, -4, 4));
        crystalDebris->Init(position2, color, boss);
        Engine::get_Scene()->Add(crystalDebris);
    }
}

CrystalDebris::~CrystalDebris()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CrystalDebris::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Actor::GetSharedMembers(result);
    
    result.Add("Celeste::CrystalDebris::image", this->image);
    result.Add("Celeste::CrystalDebris::speed", this->speed);
    result.Add("Celeste::CrystalDebris::collideH", this->collideH);
    result.Add("Celeste::CrystalDebris::collideV", this->collideV);
    result.Add("Celeste::CrystalDebris::color", this->color);
}
#endif

} // namespace Celeste
