#include "Monocle/SimpleCurve.h"

#include "Monocle/Draw.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(1541542116u, ::Monocle::SimpleCurve, ThisTypeBaseTypesInfo);

SimpleCurve::SimpleCurve(Microsoft::Xna::Framework::Vector2 begin, Microsoft::Xna::Framework::Vector2 end, Microsoft::Xna::Framework::Vector2 control)
{
    (*this).Begin = begin;
    (*this).End = end;
    (*this).Control = control;
}

void SimpleCurve::DoubleControl()
{
    Microsoft::Xna::Framework::Vector2 value = (*this).End - (*this).Begin;
    Microsoft::Xna::Framework::Vector2 value2 = (*this).Begin + value / 2.f;
    Microsoft::Xna::Framework::Vector2 value3 = (*this).Control - value2;
    (*this).Control += value3;
}

Microsoft::Xna::Framework::Vector2 SimpleCurve::GetPoint(float percent)
{
    float num = 1.f - percent;
    return num * num * (*this).Begin + 2.f * num * percent * (*this).Control + percent * percent * (*this).End;
}

float SimpleCurve::GetLengthParametric(int32_t resolution)
{
    Microsoft::Xna::Framework::Vector2 value = (*this).Begin;
    float num = 0.f;
    for (int32_t i = 1; i <= resolution; i++)
    {
        Microsoft::Xna::Framework::Vector2 point = (*this).GetPoint((float)i / (float)resolution);
        num += (point - value).Length();
        value = point;
    }
    return num;
}

void SimpleCurve::Render(Microsoft::Xna::Framework::Vector2 offset, Microsoft::Xna::Framework::Color color, int32_t resolution)
{
    Microsoft::Xna::Framework::Vector2 start = offset + (*this).Begin;
    for (int32_t i = 1; i <= resolution; i++)
    {
        Microsoft::Xna::Framework::Vector2 vector = offset + (*this).GetPoint((float)i / (float)resolution);
        Draw::Line(start, vector, color);
        start = vector;
    }
}

void SimpleCurve::Render(Microsoft::Xna::Framework::Vector2 offset, Microsoft::Xna::Framework::Color color, int32_t resolution, float thickness)
{
    Microsoft::Xna::Framework::Vector2 start = offset + (*this).Begin;
    for (int32_t i = 1; i <= resolution; i++)
    {
        Microsoft::Xna::Framework::Vector2 vector = offset + (*this).GetPoint((float)i / (float)resolution);
        Draw::Line(start, vector, color, thickness);
        start = vector;
    }
}

void SimpleCurve::Render(Microsoft::Xna::Framework::Color color, int32_t resolution)
{
    (*this).Render(Microsoft::Xna::Framework::Vector2::get_Zero(), color, resolution);
}

void SimpleCurve::Render(Microsoft::Xna::Framework::Color color, int32_t resolution, float thickness)
{
    (*this).Render(Microsoft::Xna::Framework::Vector2::get_Zero(), color, resolution, thickness);
}

SimpleCurve::SimpleCurve()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void SimpleCurve::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Monocle::SimpleCurve::Begin", this->Begin);
    result.Add("Monocle::SimpleCurve::End", this->End);
    result.Add("Monocle::SimpleCurve::Control", this->Control);
}
#endif

} // namespace Monocle
