#include "DreamStars.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/object_ext.h>
#include <system/math.h>
#include <cstdint>

#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Calc.h"
#include "Level.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3877150906u, ::Celeste::DreamStars::Stars, ThisTypeBaseTypesInfo);

DreamStars::Stars::Stars() : Speed(0), Size(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DreamStars::Stars::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::DreamStars::Stars::Position", this->Position);
}
#endif


RTTI_INFO_IMPL_HASH(599383367u, ::Celeste::DreamStars, ThisTypeBaseTypesInfo);

DreamStars::DreamStars() : lastCamera(Microsoft::Xna::Framework::Vector2::get_Zero())
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->stars = System::MakeArray<Celeste::DreamStars::Stars>(50);
    this->angle = Microsoft::Xna::Framework::Vector2::Normalize(Microsoft::Xna::Framework::Vector2(-2.f, -7.f));
    
    for (int32_t i = 0; i < this->stars->get_Length(); i++)
    {
        this->stars[i].Position = Microsoft::Xna::Framework::Vector2(Calc::NextFloat(Calc::Random, 320.f), Calc::NextFloat(Calc::Random, 180.f));
        this->stars[i].Speed = 24.f + Calc::NextFloat(Calc::Random, 24.f);
        this->stars[i].Size = 2.f + Calc::NextFloat(Calc::Random, 6.f);
    }
}

void DreamStars::Update(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::Backdrop::Update(scene);
    Microsoft::Xna::Framework::Vector2 position = (System::AsCast<Celeste::Level>(scene))->Camera->Position;
    Microsoft::Xna::Framework::Vector2 value = position - this->lastCamera;
    for (int32_t i = 0; i < this->stars->get_Length(); i++)
    {
        System::ArrayPtr<DreamStars::Stars> array = this->stars;
        int32_t num = i;
        array[num].Position = array[num].Position + (this->angle * this->stars[i].Speed * Engine::get_DeltaTime() - value * 0.5f);
    }
    this->lastCamera = position;
}

void DreamStars::Render(System::SharedPtr<Monocle::Scene> scene)
{
    for (int32_t i = 0; i < this->stars->get_Length(); i++)
    {
        Draw::HollowRect(Microsoft::Xna::Framework::Vector2(this->mod(this->stars[i].Position.X, 320.f), this->mod(this->stars[i].Position.Y, 180.f)), this->stars[i].Size, this->stars[i].Size, Microsoft::Xna::Framework::Color::get_Teal());
    }
}

float DreamStars::mod(float x, float m)
{
    return System::Math::Modulus((System::Math::Modulus(x,m) + m),m);
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DreamStars::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Backdrop::GetSharedMembers(result);
    
    result.Add("Celeste::DreamStars::stars", this->stars);
    result.Add("Celeste::DreamStars::angle", this->angle);
    result.Add("Celeste::DreamStars::lastCamera", this->lastCamera);
}
#endif

} // namespace Celeste
