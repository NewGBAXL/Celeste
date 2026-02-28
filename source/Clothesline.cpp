#include "Clothesline.h"

#include <system/scope_guard.h>
#include <cstdint>

#include "Monocle/Calc.h"
#include "Flagline.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2322067827u, ::Celeste::Clothesline, ThisTypeBaseTypesInfo);

System::ArrayPtr<Microsoft::Xna::Framework::Color> Clothesline::colors;
Microsoft::Xna::Framework::Color Clothesline::lineColor;
Microsoft::Xna::Framework::Color Clothesline::pinColor = Microsoft::Xna::Framework::Color::get_Gray();

Clothesline::__StaticConstructor__ Clothesline::s_constructor__;

Clothesline::Clothesline(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Depth(8999);
    this->Position = from;
    Monocle::Entity::Add(System::MakeObject<Flagline>(to, Clothesline::lineColor, Clothesline::pinColor, Clothesline::colors, 8, 20, 8, 16, 2, 8));
}

Clothesline::Clothesline(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Clothesline(data->Position + offset, data->Nodes[0] + offset)
{
}

Clothesline::__StaticConstructor__::__StaticConstructor__()
{
    colors = System::MakeArray<Microsoft::Xna::Framework::Color>({Calc::HexToColor(u"0d2e6b"), Calc::HexToColor(u"3d2688"), Calc::HexToColor(u"4f6e9d"), Calc::HexToColor(u"47194a")});
    lineColor = Microsoft::Xna::Framework::Color::Lerp(Microsoft::Xna::Framework::Color::get_Gray(), Microsoft::Xna::Framework::Color::get_DarkBlue(), 0.25f);
}

Clothesline::~Clothesline()
{
}

} // namespace Celeste
