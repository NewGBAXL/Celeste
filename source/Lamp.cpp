#include "Lamp.h"

#include <system/scope_guard.h>
#include <system/object.h>
#include <cstdint>

#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Atlas.h"
#include "GFX.h"
#include "BloomPoint.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2492027425u, ::Celeste::Lamp, ThisTypeBaseTypesInfo);

Lamp::Lamp(Microsoft::Xna::Framework::Vector2 position, bool broken)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Position = position;
    Monocle::Entity::set_Depth(5);
    Monocle::Entity::Add(this->sprite = System::MakeObject<Image>(GFX::Game->idx_get(u"scenery/lamp")->GetSubtexture(broken ? 16 : 0, 0, 16, 80, nullptr)));
    this->sprite->Origin = Microsoft::Xna::Framework::Vector2(this->sprite->get_Width() / 2.f, this->sprite->get_Height());
    if (!broken)
    {
        Monocle::Entity::Add(System::MakeObject<BloomPoint>(Microsoft::Xna::Framework::Vector2(0.f, -66.f), 1.f, 16.f));
    }
}

Lamp::~Lamp()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Lamp::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::Lamp::sprite", this->sprite);
}
#endif

} // namespace Celeste
