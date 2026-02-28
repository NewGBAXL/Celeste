#include "StardustFG.h"

#include <system/scope_guard.h>
#include <system/random.h>

#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Camera.h"
#include "Monocle/Calc.h"
#include "Level.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(4203540756u, ::Celeste::StardustFG::Particle, ThisTypeBaseTypesInfo);

StardustFG::Particle::Particle() : Percent(0), Duration(0), Speed(0), Spin(0), Color(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void StardustFG::Particle::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::StardustFG::Particle::Position", this->Position);
    result.Add("Celeste::StardustFG::Particle::Direction", this->Direction);
}
#endif


RTTI_INFO_IMPL_HASH(4078127182u, ::Celeste::StardustFG, ThisTypeBaseTypesInfo);

System::ArrayPtr<Microsoft::Xna::Framework::Color> StardustFG::colors;

StardustFG::__StaticConstructor__ StardustFG::s_constructor__;

StardustFG::StardustFG() : fade(0), scale(Microsoft::Xna::Framework::Vector2::get_One())
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->particles = System::MakeArray<Celeste::StardustFG::Particle>(50);
    
    for (int32_t i = 0; i < this->particles->get_Length(); i++)
    {
        this->Reset(i, Calc::NextFloat(Calc::Random));
    }
}

void StardustFG::Reset(int32_t i, float p)
{
    this->particles[i].Percent = p;
    this->particles[i].Position = Microsoft::Xna::Framework::Vector2((float)Calc::Range(Calc::Random, 0, 320), (float)Calc::Range(Calc::Random, 0, 180));
    this->particles[i].Speed = (float)Calc::Range(Calc::Random, 4, 14);
    this->particles[i].Spin = Calc::Range(Calc::Random, 0.25f, 18.849556f);
    this->particles[i].Duration = Calc::Range(Calc::Random, 1.f, 4.f);
    this->particles[i].Direction = Calc::AngleToVector(Calc::NextFloat(Calc::Random, 6.2831855f), 1.f);
    this->particles[i].Color = Calc::Random->Next(StardustFG::colors->get_Length());
}

void StardustFG::Update(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::Backdrop::Update(scene);
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(scene);
    bool flag = level->Wind->Y == 0.f;
    Microsoft::Xna::Framework::Vector2 zero = Microsoft::Xna::Framework::Vector2::get_Zero();
    if (flag)
    {
        this->scale.X = System::Math::Max(1.f, System::Math::Abs(level->Wind->X) / 100.f);
        this->scale.Y = 1.f;
        zero = Microsoft::Xna::Framework::Vector2(level->Wind->X, 0.f);
    }
    else
    {
        this->scale.X = 1.f;
        this->scale.Y = System::Math::Max(1.f, System::Math::Abs(level->Wind->Y) / 40.f);
        zero = Microsoft::Xna::Framework::Vector2(0.f, level->Wind->Y * 2.f);
    }
    for (int32_t i = 0; i < this->particles->get_Length(); i++)
    {
        if (this->particles[i].Percent >= 1.f)
        {
            this->Reset(i, 0.f);
        }
        System::ArrayPtr<StardustFG::Particle> array = this->particles;
        int32_t num = i;
        array[num].Percent = array[num].Percent + Engine::get_DeltaTime() / this->particles[i].Duration;
        System::ArrayPtr<StardustFG::Particle> array2 = this->particles;
        int32_t num2 = i;
        array2[num2].Position = array2[num2].Position + (this->particles[i].Direction * this->particles[i].Speed + zero) * Engine::get_DeltaTime();
        Calc::Rotate(this->particles[i].Direction, this->particles[i].Spin * Engine::get_DeltaTime());
    }
    this->fade = Calc::Approach(this->fade, this->Visible ? 1.f : 0.f, Engine::get_DeltaTime());
}

void StardustFG::Render(System::SharedPtr<Monocle::Scene> level)
{
    if (this->fade <= 0.f)
    {
        return;
    }
    System::SharedPtr<Camera> camera = (System::AsCast<Celeste::Level>(level))->Camera;
    for (int32_t i = 0; i < this->particles->get_Length(); i++)
    {
        Microsoft::Xna::Framework::Vector2 position = System::Default<Microsoft::Xna::Framework::Vector2>();
        position.X = this->mod(this->particles[i].Position.X - camera->get_X(), 320.f);
        position.Y = this->mod(this->particles[i].Position.Y - camera->get_Y(), 180.f);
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
        num *= this->FadeAlphaMultiplier;
        Draw::Rect(position, this->scale.X, this->scale.Y, StardustFG::colors[this->particles[i].Color] * (this->fade * num));
    }
}

float StardustFG::mod(float x, float m)
{
    return System::Math::Modulus((System::Math::Modulus(x,m) + m),m);
}

StardustFG::__StaticConstructor__::__StaticConstructor__()
{
    colors = System::MakeArray<Microsoft::Xna::Framework::Color>({Calc::HexToColor(u"4cccef"), Calc::HexToColor(u"f243bd"), Calc::HexToColor(u"42f1dd")});
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void StardustFG::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Backdrop::GetSharedMembers(result);
    
    result.Add("Celeste::StardustFG::particles", this->particles);
    result.Add("Celeste::StardustFG::scale", this->scale);
}
#endif

} // namespace Celeste
