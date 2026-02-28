#include "Snow.h"

#include <system/scope_guard.h>

#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Camera.h"
#include "Monocle/Calc.h"
#include "Level.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(821890866u, ::Celeste::Snow::Particle, ThisTypeBaseTypesInfo);

void Snow::Particle::Init(int32_t maxColors, float speedMin, float speedMax)
{
    (*this).Position = Microsoft::Xna::Framework::Vector2(Calc::NextFloat(Calc::Random, 320.f), Calc::NextFloat(Calc::Random, 180.f));
    (*this).Color = Calc::Random->Next(maxColors);
    (*this).Speed = Calc::Range(Calc::Random, speedMin, speedMax);
    (*this).Sin = Calc::NextFloat(Calc::Random, 6.2831855f);
}

Snow::Particle::Particle() : Color(0), Speed(0), Sin(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Snow::Particle::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::Snow::Particle::Position", this->Position);
}
#endif


RTTI_INFO_IMPL_HASH(3768701292u, ::Celeste::Snow, ThisTypeBaseTypesInfo);

System::ArrayPtr<Microsoft::Xna::Framework::Color> Snow::ForegroundColors;
System::ArrayPtr<Microsoft::Xna::Framework::Color> Snow::BackgroundColors;

Snow::__StaticConstructor__ Snow::s_constructor__;

Snow::Snow(bool foreground) : Alpha(1.f), visibleFade(1.f), linearFade(1.f)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->particles = System::MakeArray<Celeste::Snow::Particle>(60);
    
    this->colors = (foreground ? Snow::ForegroundColors : Snow::BackgroundColors);
    this->blendedColors = System::MakeArray<Microsoft::Xna::Framework::Color>(this->colors->get_Length());
    int32_t num = foreground ? 120 : 40;
    int32_t num2 = foreground ? 300 : 100;
    for (int32_t i = 0; i < this->particles->get_Length(); i++)
    {
        this->particles[i].Init(this->colors->get_Length(), (float)num, (float)num2);
    }
}

void Snow::Update(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::Backdrop::Update(scene);
    this->visibleFade = Calc::Approach(this->visibleFade, (float)(Celeste::Backdrop::IsVisible(System::AsCast<Celeste::Level>(scene)) ? 1 : 0), Engine::get_DeltaTime() * 2.f);
    if (this->FadeX != nullptr)
    {
        this->linearFade = this->FadeX->Value((System::AsCast<Celeste::Level>(scene))->Camera->X + 160.f);
    }
    for (int32_t i = 0; i < this->particles->get_Length(); i++)
    {
        System::ArrayPtr<Snow::Particle> array = this->particles;
        int32_t num = i;
        array[num].Position.X = array[num].Position.X - this->particles[i].Speed * Engine::get_DeltaTime();
        System::ArrayPtr<Snow::Particle> array2 = this->particles;
        int32_t num2 = i;
        array2[num2].Position.Y = array2[num2].Position.Y + (float)System::Math::Sin((double)this->particles[i].Sin) * this->particles[i].Speed * 0.2f * Engine::get_DeltaTime();
        System::ArrayPtr<Snow::Particle> array3 = this->particles;
        int32_t num3 = i;
        array3[num3].Sin = array3[num3].Sin + Engine::get_DeltaTime();
    }
}

void Snow::Render(System::SharedPtr<Monocle::Scene> scene)
{
    if (this->Alpha <= 0.f || this->visibleFade <= 0.f || this->linearFade <= 0.f)
    {
        return;
    }
    for (int32_t i = 0; i < this->blendedColors->get_Length(); i++)
    {
        this->blendedColors[i] = this->colors[i] * (this->Alpha * this->visibleFade * this->linearFade);
    }
    System::SharedPtr<Camera> camera = (System::AsCast<Celeste::Level>(scene))->Camera;
    for (int32_t j = 0; j < this->particles->get_Length(); j++)
    {
        Microsoft::Xna::Framework::Vector2 position(this->mod(this->particles[j].Position.X - camera->get_X(), 320.f), this->mod(this->particles[j].Position.Y - camera->get_Y(), 180.f));
        Microsoft::Xna::Framework::Color color = this->blendedColors[this->particles[j].Color];
        Draw::Pixel->DrawCentered(position, color);
    }
}

float Snow::mod(float x, float m)
{
    return System::Math::Modulus((System::Math::Modulus(x,m) + m),m);
}

Snow::__StaticConstructor__::__StaticConstructor__()
{
    ForegroundColors = System::MakeArray<Microsoft::Xna::Framework::Color>({Microsoft::Xna::Framework::Color::get_White(), Microsoft::Xna::Framework::Color::get_CornflowerBlue()});
    BackgroundColors = System::MakeArray<Microsoft::Xna::Framework::Color>({Microsoft::Xna::Framework::Color(0.2f, 0.2f, 0.2f, 1.f), Microsoft::Xna::Framework::Color(0.1f, 0.2f, 0.5f, 1.f)});
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Snow::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Backdrop::GetSharedMembers(result);
    
    result.Add("Celeste::Snow::colors", this->colors);
    result.Add("Celeste::Snow::blendedColors", this->blendedColors);
    result.Add("Celeste::Snow::particles", this->particles);
}
#endif

} // namespace Celeste
