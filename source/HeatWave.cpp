#include "HeatWave.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/object_ext.h>
#include <system/math.h>

#include "Session.h"
#include "Parallax.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Camera.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "GFX.h"
#include "Distort.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(778661432u, ::Celeste::HeatWave::Particle, ThisTypeBaseTypesInfo);

HeatWave::Particle::Particle() : Percent(0), Duration(0), Speed(0), Spin(0), Color(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void HeatWave::Particle::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::HeatWave::Particle::Position", this->Position);
    result.Add("Celeste::HeatWave::Particle::Direction", this->Direction);
}
#endif


RTTI_INFO_IMPL_HASH(3044826994u, ::Celeste::HeatWave, ThisTypeBaseTypesInfo);

System::ArrayPtr<Microsoft::Xna::Framework::Color> HeatWave::hotColors;
System::ArrayPtr<Microsoft::Xna::Framework::Color> HeatWave::coldColors;

HeatWave::__StaticConstructor__ HeatWave::s_constructor__;

HeatWave::HeatWave() : colorLerp(0), fade(0), heat(0), show(false), wasShow(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->particles = System::MakeArray<Celeste::HeatWave::Particle>(50);
    
    for (int32_t i = 0; i < this->particles->get_Length(); i++)
    {
        this->Reset(i, Calc::NextFloat(Calc::Random));
    }
    this->currentColors = System::MakeArray<Microsoft::Xna::Framework::Color>(HeatWave::hotColors->get_Length());
    this->colorLerp = 1.f;
    this->mist1 = System::MakeObject<Parallax>(GFX::Misc->idx_get(u"mist"));
    this->mist2 = System::MakeObject<Parallax>(GFX::Misc->idx_get(u"mist"));
}

void HeatWave::Reset(int32_t i, float p)
{
    this->particles[i].Percent = p;
    this->particles[i].Position = Microsoft::Xna::Framework::Vector2((float)Calc::Range(Calc::Random, 0, 320), (float)Calc::Range(Calc::Random, 0, 180));
    this->particles[i].Speed = (float)Calc::Range(Calc::Random, 4, 14);
    this->particles[i].Spin = Calc::Range(Calc::Random, 0.25f, 18.849556f);
    this->particles[i].Duration = Calc::Range(Calc::Random, 1.f, 4.f);
    this->particles[i].Direction = Calc::AngleToVector(Calc::NextFloat(Calc::Random, 6.2831855f), 1.f);
    this->particles[i].Color = Calc::Random->Next(HeatWave::hotColors->get_Length());
}

void HeatWave::Update(System::SharedPtr<Monocle::Scene> scene)
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(scene);
    this->show = (Celeste::Backdrop::IsVisible(level) && static_cast<Session::CoreModes>(level->CoreMode) > Celeste::Session::CoreModes::None);
    if (this->show)
    {
        if (!this->wasShow)
        {
            this->colorLerp = (float)((static_cast<Session::CoreModes>(level->CoreMode) == Celeste::Session::CoreModes::Hot) ? 1 : 0);
            level->NextColorGrade((static_cast<Session::CoreModes>(level->CoreMode) == Celeste::Session::CoreModes::Hot) ? System::String(u"hot") : System::String(u"cold"), 1.f);
        }
        else
        {
            level->SnapColorGrade((static_cast<Session::CoreModes>(level->CoreMode) == Celeste::Session::CoreModes::Hot) ? System::String(u"hot") : System::String(u"cold"));
        }
        this->colorLerp = Calc::Approach(this->colorLerp, (float)((static_cast<Session::CoreModes>(level->CoreMode) == Celeste::Session::CoreModes::Hot) ? 1 : 0), Engine::get_DeltaTime() * 100.f);
        for (int32_t i = 0; i < this->currentColors->get_Length(); i++)
        {
            this->currentColors[i] = Microsoft::Xna::Framework::Color::Lerp(HeatWave::coldColors[i], HeatWave::hotColors[i], this->colorLerp);
        }
    }
    else
    {
        level->NextColorGrade(u"none", 1.f);
    }
    for (int32_t j = 0; j < this->particles->get_Length(); j++)
    {
        if (this->particles[j].Percent >= 1.f)
        {
            this->Reset(j, 0.f);
        }
        float scaleFactor = 1.f;
        if (static_cast<Session::CoreModes>(level->CoreMode) == Celeste::Session::CoreModes::Cold)
        {
            scaleFactor = 0.25f;
        }
        System::ArrayPtr<HeatWave::Particle> array = this->particles;
        int32_t num = j;
        array[num].Percent = array[num].Percent + Engine::get_DeltaTime() / this->particles[j].Duration;
        System::ArrayPtr<HeatWave::Particle> array2 = this->particles;
        int32_t num2 = j;
        array2[num2].Position = array2[num2].Position + this->particles[j].Direction * this->particles[j].Speed * scaleFactor * Engine::get_DeltaTime();
        Calc::Rotate(this->particles[j].Direction, this->particles[j].Spin * Engine::get_DeltaTime());
        if (static_cast<Session::CoreModes>(level->CoreMode) == Celeste::Session::CoreModes::Hot)
        {
            System::ArrayPtr<HeatWave::Particle> array3 = this->particles;
            int32_t num3 = j;
            array3[num3].Position.Y = array3[num3].Position.Y - 10.f * Engine::get_DeltaTime();
        }
    }
    this->fade = Calc::Approach(this->fade, this->show ? 1.f : 0.f, Engine::get_DeltaTime());
    this->heat = Calc::Approach(this->heat, (this->show && static_cast<Session::CoreModes>(level->CoreMode) == Celeste::Session::CoreModes::Hot) ? 1.f : 0.f, Engine::get_DeltaTime() * 100.f);
    this->mist1->Color = Microsoft::Xna::Framework::Color::Lerp(Calc::HexToColor(u"639bff"), Calc::HexToColor(u"f1b22b"), this->heat) * this->fade * 0.7f;
    this->mist2->Color = Microsoft::Xna::Framework::Color::Lerp(Calc::HexToColor(u"5fcde4"), Calc::HexToColor(u"f12b3a"), this->heat) * this->fade * 0.7f;
    this->mist1->Speed = Microsoft::Xna::Framework::Vector2(4.f, -20.f) * this->heat;
    this->mist2->Speed = Microsoft::Xna::Framework::Vector2(4.f, -40.f) * this->heat;
    this->mist1->Update(scene);
    this->mist2->Update(scene);
    if (this->heat > 0.f)
    {
        Distort::WaterSineDirection = -1.f;
        Distort::set_WaterAlpha(this->heat * 0.5f);
    }
    else
    {
        Distort::set_WaterAlpha(1.f);
    }
    this->wasShow = this->show;
}

void HeatWave::RenderDisplacement(System::SharedPtr<Level> level)
{
    if (this->heat > 0.f)
    {
        Microsoft::Xna::Framework::Color color(0.5f, 0.5f, 0.1f, 1.f);
        Draw::Rect(level->Camera->X - 5.f, level->Camera->Y - 5.f, 370.f, 190.f, color);
    }
}

void HeatWave::Render(System::SharedPtr<Monocle::Scene> scene)
{
    if (this->fade <= 0.f)
    {
        return;
    }
    System::SharedPtr<Camera> camera = (System::AsCast<Celeste::Level>(scene))->Camera;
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
        Draw::Rect(position, 1.f, 1.f, this->currentColors[this->particles[i].Color] * (this->fade * num));
    }
    this->mist1->Render(scene);
    this->mist2->Render(scene);
}

float HeatWave::Mod(float x, float m)
{
    return System::Math::Modulus((System::Math::Modulus(x,m) + m),m);
}

HeatWave::__StaticConstructor__::__StaticConstructor__()
{
    hotColors = System::MakeArray<Microsoft::Xna::Framework::Color>({Microsoft::Xna::Framework::Color::get_Red(), Microsoft::Xna::Framework::Color::get_Orange()});
    coldColors = System::MakeArray<Microsoft::Xna::Framework::Color>({Microsoft::Xna::Framework::Color::get_LightSkyBlue(), Microsoft::Xna::Framework::Color::get_Teal()});
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void HeatWave::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Backdrop::GetSharedMembers(result);
    
    result.Add("Celeste::HeatWave::currentColors", this->currentColors);
    result.Add("Celeste::HeatWave::particles", this->particles);
    result.Add("Celeste::HeatWave::mist1", this->mist1);
    result.Add("Celeste::HeatWave::mist2", this->mist2);
}
#endif

} // namespace Celeste
