#include "CliffFlags.h"

#include <system/scope_guard.h>
#include <cstdint>

#include "Monocle/Calc.h"
#include "Flagline.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3094155792u, ::Celeste::CliffFlags, ThisTypeBaseTypesInfo);

System::ArrayPtr<Microsoft::Xna::Framework::Color> CliffFlags::colors;
Microsoft::Xna::Framework::Color CliffFlags::lineColor;
Microsoft::Xna::Framework::Color CliffFlags::pinColor = Microsoft::Xna::Framework::Color::get_Gray();

CliffFlags::__StaticConstructor__ CliffFlags::s_constructor__;

CliffFlags::CliffFlags(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Depth(8999);
    this->Position = from;
    System::SharedPtr<Flagline> flagline;
    Monocle::Entity::Add(flagline = System::MakeObject<Flagline>(to, CliffFlags::lineColor, CliffFlags::pinColor, CliffFlags::colors, 10, 10, 10, 10, 2, 8));
    flagline->ClothDroopAmount = 0.2f;
}

CliffFlags::CliffFlags(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : CliffFlags(data->Position + offset, data->Nodes[0] + offset)
{
}

CliffFlags::__StaticConstructor__::__StaticConstructor__()
{
    colors = System::MakeArray<Microsoft::Xna::Framework::Color>({Calc::HexToColor(u"d85f2f"), Calc::HexToColor(u"d82f63"), Calc::HexToColor(u"2fd8a2"), Calc::HexToColor(u"d8d62f")});
    lineColor = Microsoft::Xna::Framework::Color::Lerp(Microsoft::Xna::Framework::Color::get_Gray(), Microsoft::Xna::Framework::Color::get_DarkBlue(), 0.25f);
}

CliffFlags::~CliffFlags()
{
}

} // namespace Celeste
