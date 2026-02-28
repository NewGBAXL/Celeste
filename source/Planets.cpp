#include "Planets.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/collections/list.h>

#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "GFX.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2263802218u, ::Celeste::Planets::Planet, ThisTypeBaseTypesInfo);

Planets::Planet::Planet()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Planets::Planet::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::Planets::Planet::Texture", this->Texture);
    result.Add("Celeste::Planets::Planet::Position", this->Position);
}
#endif


RTTI_INFO_IMPL_HASH(1125589938u, ::Celeste::Planets, ThisTypeBaseTypesInfo);

const int32_t Planets::MapWidth = 640;
const int32_t Planets::MapHeight = 360;

Planets::Planets(int32_t count, System::String size)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MTexture>>> atlasSubtextures = GFX::Game->GetAtlasSubtextures(System::String(u"bgs/10/") + size);
    this->planets = System::MakeArray<Celeste::Planets::Planet>(count);
    for (int32_t i = 0; i < this->planets->get_Length(); i++)
    {
        this->planets[i].Texture = Calc::Choose(Calc::Random, atlasSubtextures);
        this->planets[i].Position = [&]{ auto tmp_0 = Microsoft::Xna::Framework::Vector2(); tmp_0.X = Calc::NextFloat(Calc::Random, 640.f); tmp_0.Y = Calc::NextFloat(Calc::Random, 360.f); return tmp_0; }();
    }
}

void Planets::Render(System::SharedPtr<Monocle::Scene> scene)
{
    Microsoft::Xna::Framework::Vector2 position = (System::AsCast<Celeste::Level>(scene))->Camera->Position;
    Microsoft::Xna::Framework::Color color = this->Color * this->FadeAlphaMultiplier;
    for (int32_t i = 0; i < this->planets->get_Length(); i++)
    {
        Microsoft::Xna::Framework::Vector2 position2 = [&]{ Microsoft::Xna::Framework::Vector2 tmp_1; tmp_1.X = -32.f + this->Mod(this->planets[i].Position.X - position.X * this->Scroll.X, 640.f); tmp_1.Y = -32.f + this->Mod(this->planets[i].Position.Y - position.Y * this->Scroll.Y, 360.f); return tmp_1; }();
        this->planets[i].Texture->DrawCentered(position2, color);
    }
}

float Planets::Mod(float x, float m)
{
    return System::Math::Modulus((System::Math::Modulus(x,m) + m),m);
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Planets::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Backdrop::GetSharedMembers(result);
    
    result.Add("Celeste::Planets::planets", this->planets);
}
#endif

} // namespace Celeste
