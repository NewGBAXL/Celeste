#include "Petals.h"

#include <system/scope_guard.h>
#include <system/random.h>

#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Camera.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "GFX.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1484527896u, ::Celeste::Petals::Particle, ThisTypeBaseTypesInfo);

Petals::Particle::Particle() : Speed(0), Spin(0), MaxRotate(0), Color(0), RotationCounter(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Petals::Particle::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::Petals::Particle::Position", this->Position);
}
#endif


RTTI_INFO_IMPL_HASH(4166793810u, ::Celeste::Petals, ThisTypeBaseTypesInfo);

System::ArrayPtr<Microsoft::Xna::Framework::Color> Petals::colors;

Petals::__StaticConstructor__ Petals::s_constructor__;

Petals::Petals() : fade(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->particles = System::MakeArray<Celeste::Petals::Particle>(40);
    
    for (int32_t i = 0; i < this->particles->get_Length(); i++)
    {
        this->Reset(i);
    }
}

void Petals::Reset(int32_t i)
{
    this->particles[i].Position = Microsoft::Xna::Framework::Vector2((float)Calc::Range(Calc::Random, 0, 352), (float)Calc::Range(Calc::Random, 0, 212));
    this->particles[i].Speed = Calc::Range(Calc::Random, 6.f, 16.f);
    this->particles[i].Spin = Calc::Range(Calc::Random, 8.f, 12.f) * 0.2f;
    this->particles[i].Color = Calc::Random->Next(Petals::colors->get_Length());
    this->particles[i].RotationCounter = Calc::NextAngle(Calc::Random);
    this->particles[i].MaxRotate = Calc::Range(Calc::Random, 0.3f, 0.6f) * 1.5707964f;
}

void Petals::Update(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::Backdrop::Update(scene);
    for (int32_t i = 0; i < this->particles->get_Length(); i++)
    {
        System::ArrayPtr<Petals::Particle> array = this->particles;
        int32_t num = i;
        array[num].Position.Y = array[num].Position.Y + this->particles[i].Speed * Engine::get_DeltaTime();
        System::ArrayPtr<Petals::Particle> array2 = this->particles;
        int32_t num2 = i;
        array2[num2].RotationCounter = array2[num2].RotationCounter + this->particles[i].Spin * Engine::get_DeltaTime();
    }
    this->fade = Calc::Approach(this->fade, this->Visible ? 1.f : 0.f, Engine::get_DeltaTime());
}

void Petals::Render(System::SharedPtr<Monocle::Scene> level)
{
    if (this->fade <= 0.f)
    {
        return;
    }
    System::SharedPtr<Camera> camera = (System::AsCast<Celeste::Level>(level))->Camera;
    System::SharedPtr<MTexture> mtexture = GFX::Game->idx_get(u"particles/petal");
    for (int32_t i = 0; i < this->particles->get_Length(); i++)
    {
        Microsoft::Xna::Framework::Vector2 vector = System::Default<Microsoft::Xna::Framework::Vector2>();
        vector.X = -16.f + this->Mod(this->particles[i].Position.X - camera->get_X(), 352.f);
        vector.Y = -16.f + this->Mod(this->particles[i].Position.Y - camera->get_Y(), 212.f);
        float num = (float)(1.5707963705062866 + System::Math::Sin((double)(this->particles[i].RotationCounter * this->particles[i].MaxRotate)) * 1.0);
        vector += Calc::AngleToVector(num, 4.f);
        mtexture->DrawCentered(vector, Petals::colors[this->particles[i].Color] * this->fade, 1.f, num - 0.8f);
    }
}

float Petals::Mod(float x, float m)
{
    return System::Math::Modulus((System::Math::Modulus(x,m) + m),m);
}

Petals::__StaticConstructor__::__StaticConstructor__()
{
    colors = System::MakeArray<Microsoft::Xna::Framework::Color>({Calc::HexToColor(u"ff3aa3")});
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Petals::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Backdrop::GetSharedMembers(result);
    
    result.Add("Celeste::Petals::particles", this->particles);
}
#endif

} // namespace Celeste
