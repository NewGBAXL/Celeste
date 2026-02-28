#include "BridgeFixed.h"

#include <system/scope_guard.h>
#include <system/object.h>
#include <cstdint>

#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Entity.h"
#include "Monocle/Atlas.h"
#include "GFX.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3710907362u, ::Celeste::BridgeFixed, ThisTypeBaseTypesInfo);

BridgeFixed::BridgeFixed(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Solid(data->Position + offset, (float)data->Width, 8.f, true)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    System::SharedPtr<MTexture> mtexture = GFX::Game->idx_get(u"scenery/bridge_fixed");
    int32_t num = 0;
    while ((float)num < Celeste::Solid::get_Width())
    {
        Microsoft::Xna::Framework::Rectangle rectangle(0, 0, mtexture->get_Width(), mtexture->get_Height());
        if ((float)(num + rectangle.Width) > Celeste::Solid::get_Width())
        {
            rectangle.Width = (int32_t)Celeste::Solid::get_Width() - num;
        }
        Monocle::Entity::Add([&]{ auto tmp_0 = System::MakeObject<Image>(mtexture); tmp_0->Position = Microsoft::Xna::Framework::Vector2((float)num, -8.f); return tmp_0; }());
        num += mtexture->get_Width();
    }
}

BridgeFixed::~BridgeFixed()
{
}

} // namespace Celeste
