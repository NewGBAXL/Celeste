#include "RainFG.h"

#include <system/scope_guard.h>
#include <cstdint>

#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Camera.h"
#include "Monocle/Calc.h"
#include "Level.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(330508644u, ::Celeste::RainFG::Particle, ThisTypeBaseTypesInfo);

void RainFG::Particle::Init()
{
    (*this).Position = Microsoft::Xna::Framework::Vector2(-32.f + Calc::NextFloat(Calc::Random, 384.f), -32.f + Calc::NextFloat(Calc::Random, 244.f));
    (*this).Rotation = 1.5707964f + Calc::Range(Calc::Random, -0.05f, 0.05f);
    (*this).Speed = Calc::AngleToVector((*this).Rotation, Calc::Range(Calc::Random, 200.f, 600.f));
    (*this).Scale = Microsoft::Xna::Framework::Vector2(4.f + ((*this).Speed.Length() - 200.f) / 400.f * 12.f, 1.f);
}

RainFG::Particle::Particle() : Rotation(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void RainFG::Particle::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::RainFG::Particle::Position", this->Position);
    result.Add("Celeste::RainFG::Particle::Speed", this->Speed);
    result.Add("Celeste::RainFG::Particle::Scale", this->Scale);
}
#endif


RTTI_INFO_IMPL_HASH(460933278u, ::Celeste::RainFG, ThisTypeBaseTypesInfo);

RainFG::RainFG() : Alpha(1.f), visibleFade(1.f), linearFade(1.f)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->particles = System::MakeArray<Celeste::RainFG::Particle>(240);
    
    for (int32_t i = 0; i < this->particles->get_Length(); i++)
    {
        this->particles[i].Init();
    }
}

void RainFG::Update(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::Backdrop::Update(scene);
    bool flag = Celeste::Backdrop::IsVisible(System::AsCast<Celeste::Level>(scene));
    (System::AsCast<Celeste::Level>(scene))->Raining = flag;
    this->visibleFade = Calc::Approach(this->visibleFade, (float)(flag ? 1 : 0), Engine::get_DeltaTime() * (flag ? 10.f : 0.25f));
    if (this->FadeX != nullptr)
    {
        this->linearFade = this->FadeX->Value((System::AsCast<Celeste::Level>(scene))->Camera->X + 160.f);
    }
    for (int32_t i = 0; i < this->particles->get_Length(); i++)
    {
        System::ArrayPtr<RainFG::Particle> array = this->particles;
        int32_t num = i;
        array[num].Position = array[num].Position + this->particles[i].Speed * Engine::get_DeltaTime();
    }
}

void RainFG::Render(System::SharedPtr<Monocle::Scene> scene)
{
    if (this->Alpha <= 0.f || this->visibleFade <= 0.f || this->linearFade <= 0.f)
    {
        return;
    }
    Microsoft::Xna::Framework::Color color = Calc::HexToColor(u"161933") * 0.5f * this->Alpha * this->linearFade * this->visibleFade;
    System::SharedPtr<Camera> camera = (System::AsCast<Celeste::Level>(scene))->Camera;
    for (int32_t i = 0; i < this->particles->get_Length(); i++)
    {
        Microsoft::Xna::Framework::Vector2 position(this->mod(this->particles[i].Position.X - camera->get_X() - 32.f, 384.f), this->mod(this->particles[i].Position.Y - camera->get_Y() - 32.f, 244.f));
        Draw::Pixel->DrawCentered(position, color, this->particles[i].Scale, this->particles[i].Rotation);
    }
}

float RainFG::mod(float x, float m)
{
    return System::Math::Modulus((System::Math::Modulus(x,m) + m),m);
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void RainFG::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Backdrop::GetSharedMembers(result);
    
    result.Add("Celeste::RainFG::particles", this->particles);
}
#endif

} // namespace Celeste
