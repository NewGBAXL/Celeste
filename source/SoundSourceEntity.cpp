#include "SoundSourceEntity.h"

#include <system/scope_guard.h>

#include "Tags.h"
#include "SoundSource.h"
#include "SFX.h"
#include "Monocle/Scene.h"
#include "Monocle/BitTag.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1380836164u, ::Celeste::SoundSourceEntity, ThisTypeBaseTypesInfo);

SoundSourceEntity::SoundSourceEntity(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Entity(data->Position + offset)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::TransitionUpdate));
    Monocle::Entity::Add(this->sfx = System::MakeObject<SoundSource>());
    this->eventName = SFX::EventnameByHandle(data->Attr(u"sound", u""));
    this->Visible = true;
    Monocle::Entity::set_Depth(-8500);
}

void SoundSourceEntity::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Awake(scene);
    this->sfx->Play(this->eventName, nullptr, 0.f);
}

SoundSourceEntity::~SoundSourceEntity()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void SoundSourceEntity::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::SoundSourceEntity::sfx", this->sfx);
}
#endif

} // namespace Celeste
