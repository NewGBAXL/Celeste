#include "ClutterCabinet.h"

#include <system/string.h>
#include <system/scope_guard.h>
#include <cstdint>

#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "GFX.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2196030344u, ::Celeste::ClutterCabinet, ThisTypeBaseTypesInfo);

bool ClutterCabinet::get_Opened()
{
    return pr_Opened;
}

void ClutterCabinet::set_Opened(bool value)
{
    pr_Opened = value;
}

ClutterCabinet::ClutterCabinet(Microsoft::Xna::Framework::Vector2 position) : Entity(position), pr_Opened(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(u"clutterCabinet"));
    this->sprite->Position = Microsoft::Xna::Framework::Vector2(8.f);
    this->sprite->Play(u"idle", false, false);
    Monocle::Entity::set_Depth(-10001);
}

ClutterCabinet::ClutterCabinet(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : ClutterCabinet(data->Position + offset)
{
}

void ClutterCabinet::Open()
{
    this->sprite->Play(u"open", false, false);
    this->set_Opened(true);
}

void ClutterCabinet::Close()
{
    this->sprite->Play(u"close", false, false);
    this->set_Opened(false);
}

ClutterCabinet::~ClutterCabinet()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void ClutterCabinet::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::ClutterCabinet::sprite", this->sprite);
}
#endif

} // namespace Celeste
