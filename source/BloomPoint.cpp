#include "BloomPoint.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(855714710u, ::Celeste::BloomPoint, ThisTypeBaseTypesInfo);

float BloomPoint::get_X()
{
    return this->Position.X;
}

void BloomPoint::set_X(float value)
{
    this->Position.X = value;
}

float BloomPoint::get_Y()
{
    return this->Position.Y;
}

void BloomPoint::set_Y(float value)
{
    this->Position.Y = value;
}

BloomPoint::BloomPoint(float alpha, float radius) : Component(false, true)
    , Position(Microsoft::Xna::Framework::Vector2::get_Zero()), Alpha(1.f), Radius(8.f)
{
    this->Alpha = alpha;
    this->Radius = radius;
}

BloomPoint::BloomPoint(Microsoft::Xna::Framework::Vector2 position, float alpha, float radius)
    : Component(false, true), Position(Microsoft::Xna::Framework::Vector2::get_Zero()), Alpha(1.f), Radius(8.f)
{
    this->Position = position;
    this->Alpha = alpha;
    this->Radius = radius;
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void BloomPoint::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::BloomPoint::Position", this->Position);
}
#endif

} // namespace Celeste
