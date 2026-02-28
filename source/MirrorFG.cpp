#include "MirrorFG.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/object_ext.h>
#include <system/math.h>

#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Camera.h"
#include "Monocle/Calc.h"
#include "Level.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3974622255u, ::Celeste::MirrorFG::Particle, ThisTypeBaseTypesInfo);

MirrorFG::Particle::Particle() : Percent(0), Duration(0), Speed(0), Spin(0), Color(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void MirrorFG::Particle::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::MirrorFG::Particle::Position", this->Position);
    result.Add("Celeste::MirrorFG::Particle::Direction", this->Direction);
}
#endif


RTTI_INFO_IMPL_HASH(2473383657u, ::Celeste::MirrorFG, ThisTypeBaseTypesInfo);

System::ArrayPtr<Microsoft::Xna::Framework::Color> MirrorFG::colors;

MirrorFG::__StaticConstructor__ MirrorFG::s_constructor__;

MirrorFG::MirrorFG() : fade(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->particles = System::MakeArray<Celeste::MirrorFG::Particle>(50);
    
    for (int32_t i = 0; i < this->particles->get_Length(); i++)
    {
        this->Reset(i, Calc::NextFloat(Calc::Random));
    }
}

void MirrorFG::Reset(int32_t i, float p)
{
    this->particles[i].Percent = p;
    this->particles[i].Position = Microsoft::Xna::Framework::Vector2((float)Calc::Range(Calc::Random, 0, 320), (float)Calc::Range(Calc::Random, 0, 180));
    this->particles[i].Speed = (float)Calc::Range(Calc::Random, 4, 14);
    this->particles[i].Spin = Calc::Range(Calc::Random, 0.25f, 18.849556f);
    this->particles[i].Duration = Calc::Range(Calc::Random, 1.f, 4.f);
    this->particles[i].Direction = Calc::AngleToVector(Calc::NextFloat(Calc::Random, 6.2831855f), 1.f);
    this->particles[i].Color = Calc::Random->Next(MirrorFG::colors->get_Length());
}

void MirrorFG::Update(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::Backdrop::Update(scene);
    for (int32_t i = 0; i < this->particles->get_Length(); i++)
    {
        if (this->particles[i].Percent >= 1.f)
        {
            this->Reset(i, 0.f);
        }
        System::ArrayPtr<MirrorFG::Particle> array = this->particles;
        int32_t num = i;
        array[num].Percent = array[num].Percent + Engine::get_DeltaTime() / this->particles[i].Duration;
        System::ArrayPtr<MirrorFG::Particle> array2 = this->particles;
        int32_t num2 = i;
        array2[num2].Position = array2[num2].Position + this->particles[i].Direction * this->particles[i].Speed * Engine::get_DeltaTime();
        Calc::Rotate(this->particles[i].Direction, this->particles[i].Spin * Engine::get_DeltaTime());
    }
    this->fade = Calc::Approach(this->fade, this->Visible ? 1.f : 0.f, Engine::get_DeltaTime());
}

void MirrorFG::Render(System::SharedPtr<Monocle::Scene> level)
{
    if (this->fade <= 0.f)
    {
        return;
    }
    System::SharedPtr<Camera> camera = (System::AsCast<Celeste::Level>(level))->Camera;
    for (int32_t i = 0; i < this->particles->get_Length(); i++)
    {
        Microsoft::Xna::Framework::Vector2 position = [&]{ Microsoft::Xna::Framework::Vector2 tmp_0; tmp_0.X = this->Mod(this->particles[i].Position.X - camera->get_X(), 320.f); tmp_0.Y = this->Mod(this->particles[i].Position.Y - camera->get_Y(), 180.f); return tmp_0; }();
        float percent = this->particles[i].Percent;
        float num;
        if (percent < 0.7f)
        {
            num = Calc::ClampedMap(percent, 0.f, 0.3f, 0.f, 1.f);
        }
        else
        {
            num = Calc::ClampedMap(percent, 0.7f, 1.f, 1.f, 0.f);
        }
        Draw::Rect(position, 1.f, 1.f, MirrorFG::colors[this->particles[i].Color] * (this->fade * num));
    }
}

float MirrorFG::Mod(float x, float m)
{
    return System::Math::Modulus((System::Math::Modulus(x,m) + m),m);
}

MirrorFG::__StaticConstructor__::__StaticConstructor__()
{
    colors = System::MakeArray<Microsoft::Xna::Framework::Color>({Microsoft::Xna::Framework::Color::get_Red()});
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void MirrorFG::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Backdrop::GetSharedMembers(result);
    
    result.Add("Celeste::MirrorFG::particles", this->particles);
}
#endif

} // namespace Celeste
