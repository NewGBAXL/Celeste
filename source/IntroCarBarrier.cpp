#include "IntroCarBarrier.h"

#include <system/scope_guard.h>
#include <system/object.h>

#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Atlas.h"
#include "GFX.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1405088646u, ::Celeste::IntroCarBarrier, ThisTypeBaseTypesInfo);

IntroCarBarrier::IntroCarBarrier(Microsoft::Xna::Framework::Vector2 position, int32_t depth, Microsoft::Xna::Framework::Color color)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Position = position;
    Monocle::Entity::set_Depth(depth);
    System::SharedPtr<Image> image = System::MakeObject<Image>(GFX::Game->idx_get(u"scenery/car/barrier"));
    image->Origin = Microsoft::Xna::Framework::Vector2(0.f, image->get_Height());
    image->Color = color;
    Monocle::Entity::Add(image);
}

IntroCarBarrier::~IntroCarBarrier()
{
}

} // namespace Celeste
