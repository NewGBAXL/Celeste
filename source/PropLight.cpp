#include "PropLight.h"

#include <system/string.h>
#include <system/scope_guard.h>
#include <cstdint>

#include "VertexLight.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3373761386u, ::Celeste::PropLight, ThisTypeBaseTypesInfo);

PropLight::PropLight(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, float alpha)
    : Entity(position)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(System::MakeObject<VertexLight>(color, alpha, 128, 256));
}

PropLight::PropLight(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : PropLight(data->Position + offset, data->HexColor(u"color", System::Default<Microsoft::Xna::Framework::Color>()), data->Float(u"alpha", 0.f))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

PropLight::~PropLight()
{
}

} // namespace Celeste
