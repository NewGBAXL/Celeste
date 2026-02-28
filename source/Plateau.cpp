#include "Plateau.h"

#include <system/setters_wrap.h>
#include <system/scope_guard.h>

#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Entity.h"
#include "Monocle/Collider.h"
#include "Monocle/Atlas.h"
#include "LightOcclude.h"
#include "GFX.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1512899457u, ::Celeste::Plateau, ThisTypeBaseTypesInfo);

Plateau::Plateau(System::SharedPtr<EntityData> e, Microsoft::Xna::Framework::Vector2 offset)
    : Solid(e->Position + offset, 104.f, 4.f, true)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    System::setter_add_wrap(static_cast<Monocle::Collider*>(Celeste::Solid::get_Collider().GetPointer()), &Monocle::Collider::get_Left, &Monocle::Collider::set_Left, 8.f);
    Monocle::Entity::Add(this->sprite = System::MakeObject<Image>(GFX::Game->idx_get(u"scenery/fallplateau")));
    Monocle::Entity::Add(this->Occluder = System::MakeObject<LightOcclude>(1.f));
    this->SurfaceSoundIndex = 23;
    this->EnableAssistModeChecks = false;
}

Plateau::~Plateau()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Plateau::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Solid::GetSharedMembers(result);
    
    result.Add("Celeste::Plateau::Occluder", this->Occluder);
    result.Add("Celeste::Plateau::sprite", this->sprite);
}
#endif

} // namespace Celeste
