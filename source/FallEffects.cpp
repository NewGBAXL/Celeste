#include "FallEffects.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/object_ext.h>
#include <system/math.h>

#include "Tags.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Camera.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Level.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3498032100u, ::Celeste::FallEffects::Particle, ThisTypeBaseTypesInfo);

FallEffects::Particle::Particle() : Speed(0), Color(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void FallEffects::Particle::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::FallEffects::Particle::Position", this->Position);
}
#endif


RTTI_INFO_IMPL_HASH(2689342238u, ::Celeste::FallEffects, ThisTypeBaseTypesInfo);

System::ArrayPtr<Microsoft::Xna::Framework::Color> FallEffects::colors;
System::ArrayPtr<Microsoft::Xna::Framework::Color> FallEffects::faded;
float FallEffects::SpeedMultiplier = 1.f;

FallEffects::__StaticConstructor__ FallEffects::s_constructor__;

FallEffects::FallEffects() : fade(0), enabled(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->particles = System::MakeArray<Celeste::FallEffects::Particle>(50);
    
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::Global));
    Monocle::Entity::set_Depth(-1000000);
    for (int32_t i = 0; i < this->particles->get_Length(); i++)
    {
        this->particles[i].Position = Microsoft::Xna::Framework::Vector2((float)Calc::Range(Calc::Random, 0, 320), (float)Calc::Range(Calc::Random, 0, 180));
        this->particles[i].Speed = (float)Calc::Range(Calc::Random, 120, 240);
        this->particles[i].Color = Calc::Random->Next(FallEffects::colors->get_Length());
    }
}

void FallEffects::Show(bool visible)
{
    System::SharedPtr<FallEffects> fallEffects = Engine::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<FallEffects> >();
    if (fallEffects == nullptr && visible)
    {
        Engine::get_Scene()->Add(fallEffects = System::MakeObject<FallEffects>());
    }
    if (fallEffects != nullptr)
    {
        fallEffects->enabled = visible;
    }
    FallEffects::SpeedMultiplier = 1.f;
}

void FallEffects::Update()
{
    Monocle::Entity::Update();
    for (int32_t i = 0; i < this->particles->get_Length(); i++)
    {
        System::ArrayPtr<FallEffects::Particle> array = this->particles;
        int32_t num = i;
        array[num].Position = array[num].Position - Microsoft::Xna::Framework::Vector2::get_UnitY() * this->particles[i].Speed * FallEffects::SpeedMultiplier * Engine::get_DeltaTime();
    }
    this->fade = Calc::Approach(this->fade, this->enabled ? 1.f : 0.f, (float)(this->enabled ? 1 : 4) * Engine::get_DeltaTime());
}

void FallEffects::Render()
{
    if (this->fade <= 0.f)
    {
        return;
    }
    System::SharedPtr<Camera> camera = (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Camera;
    for (int32_t i = 0; i < FallEffects::faded->get_Length(); i++)
    {
        FallEffects::faded[i] = FallEffects::colors[i] * this->fade;
    }
    for (int32_t j = 0; j < this->particles->get_Length(); j++)
    {
        float num = 8.f * FallEffects::SpeedMultiplier;
        Microsoft::Xna::Framework::Vector2 value = [&]{ auto tmp_0 = Microsoft::Xna::Framework::Vector2(); tmp_0.X = this->mod(this->particles[j].Position.X - camera->get_X(), 320.f); tmp_0.Y = this->mod(this->particles[j].Position.Y - camera->get_Y() - 16.f, 212.f); return tmp_0; }() + camera->get_Position();
        Draw::Rect(value - Microsoft::Xna::Framework::Vector2(0.f, num / 2.f), 1.f, num, FallEffects::faded[this->particles[j].Color]);
    }
}

float FallEffects::mod(float x, float m)
{
    return System::Math::Modulus((System::Math::Modulus(x,m) + m),m);
}

FallEffects::__StaticConstructor__::__StaticConstructor__()
{
    colors = System::MakeArray<Microsoft::Xna::Framework::Color>({Microsoft::Xna::Framework::Color::get_White(), Microsoft::Xna::Framework::Color::get_LightGray()});
    faded = System::MakeArray<Microsoft::Xna::Framework::Color>(2);
}

FallEffects::~FallEffects()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void FallEffects::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::FallEffects::particles", this->particles);
}
#endif

} // namespace Celeste
