#include "IntroPavement.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/object.h>

#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Entity.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "GFX.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(637808129u, ::Celeste::IntroPavement, ThisTypeBaseTypesInfo);

IntroPavement::IntroPavement(Microsoft::Xna::Framework::Vector2 position, int32_t width)
    : Solid(position, (float)width, 8.f, true), columns(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->columns = width / 8;
    Celeste::Solid::set_Depth(-10);
    this->SurfaceSoundIndex = 1;
    this->SurfaceSoundPriority = 10;
}

void IntroPavement::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    for (int32_t i = 0; i < this->columns; i++)
    {
        int32_t num;
        if (i < this->columns - 2)
        {
            num = Calc::Random->Next(0, 2);
        }
        else if (i == this->columns - 2)
        {
            num = 2;
        }
        else
        {
            num = 3;
        }
        Monocle::Entity::Add([&]{ auto tmp_0 = System::MakeObject<Image>(GFX::Game->idx_get(u"scenery/car/pavement")->GetSubtexture(num * 8, 0, 8, 8, nullptr)); tmp_0->Position = Microsoft::Xna::Framework::Vector2((float)(i * 8), 0.f); return tmp_0; }());
    }
}

IntroPavement::~IntroPavement()
{
}

} // namespace Celeste
