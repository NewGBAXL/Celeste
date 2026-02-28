#include "Wire.h"

#include <system/scope_guard.h>

#include "Monocle/Draw.h"
#include "Monocle/Calc.h"
#include "Level.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2554972046u, ::Celeste::Wire, ThisTypeBaseTypesInfo);

Wire::Wire(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to, bool above) : sineX(0)
    , sineY(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Color = Calc::HexToColor(u"595866");
    
    this->Curve = SimpleCurve(from, to, Microsoft::Xna::Framework::Vector2::get_Zero());
    Monocle::Entity::set_Depth((above ? -8500 : 2000));
    System::SharedPtr<System::Random> random = System::MakeObject<System::Random>((int32_t)System::Math::Min(from.X, to.X));
    this->sineX = Calc::NextFloat(random, 4.f);
    this->sineY = Calc::NextFloat(random, 4.f);
}

Wire::Wire(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Wire(data->Position + offset, data->Nodes[0] + offset, data->Bool(u"above", false))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void Wire::Render()
{
    System::SharedPtr<Level> level = Monocle::Entity::SceneAs<System::SharedPtr<Level> >();
    Microsoft::Xna::Framework::Vector2 value = Microsoft::Xna::Framework::Vector2((float)System::Math::Sin((double)(this->sineX + level->WindSineTimer * 2.f)), (float)System::Math::Sin((double)(this->sineY + level->WindSineTimer * 2.8f))) * 8.f * level->get_VisualWind();
    this->Curve.Control = (this->Curve.Begin + this->Curve.End) / 2.f + Microsoft::Xna::Framework::Vector2(0.f, 24.f) + value;
    Microsoft::Xna::Framework::Vector2 start = this->Curve.Begin;
    for (int32_t i = 1; i <= 16; i++)
    {
        float percent = (float)i / 16.f;
        Microsoft::Xna::Framework::Vector2 point = this->Curve.GetPoint(percent);
        Draw::Line(start, point, this->Color);
        start = point;
    }
}

Wire::~Wire()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Wire::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::Wire::Color", this->Color);
    result.Add("Celeste::Wire::Curve", this->Curve);
}
#endif

} // namespace Celeste
