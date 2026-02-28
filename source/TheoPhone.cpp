#include "TheoPhone.h"

#include <system/scope_guard.h>
#include <system/object.h>
#include <cstdint>

#include "VertexLight.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Atlas.h"
#include "GFX.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(672464999u, ::Celeste::TheoPhone, ThisTypeBaseTypesInfo);

TheoPhone::TheoPhone(Microsoft::Xna::Framework::Vector2 position) : Entity(position)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->light = System::MakeObject<VertexLight>(Microsoft::Xna::Framework::Color::get_LawnGreen(), 1.f, 8, 16));
    Monocle::Entity::Add(System::MakeObject<Image>(GFX::Game->idx_get(u"characters/theo/phone"))->JustifyOrigin(0.5f, 1.f));
}

void TheoPhone::Update()
{
    if (Monocle::Entity::get_Scene()->OnInterval(0.5f))
    {
        this->light->Visible = !this->light->Visible;
    }
    Monocle::Entity::Update();
}

TheoPhone::~TheoPhone()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void TheoPhone::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::TheoPhone::light", this->light);
}
#endif

} // namespace Celeste
