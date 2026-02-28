#include "DreamHeartGem.h"

#include <system/string.h>
#include <system/scope_guard.h>
#include <system/math.h>
#include <cstdint>

#include "VertexLight.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "GFX.h"
#include "EntityData.h"
#include "BloomPoint.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(71000579u, ::Celeste::DreamHeartGem, ThisTypeBaseTypesInfo);

DreamHeartGem::DreamHeartGem(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Entity(data->Position + offset)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(u"heartgem0"));
    this->sprite->Color = Microsoft::Xna::Framework::Color::get_White() * 0.25f;
    this->sprite->Play(u"spin", false, false);
    Monocle::Entity::Add(System::MakeObject<BloomPoint>(0.5f, 16.f));
    Monocle::Entity::Add(System::MakeObject<VertexLight>(Microsoft::Xna::Framework::Color::get_Aqua(), 1.f, 32, 64));
}

void DreamHeartGem::Render()
{
    int32_t num = 0;
    while ((float)num < this->sprite->get_Height())
    {
        this->sprite->DrawSubrect(Microsoft::Xna::Framework::Vector2((float)System::Math::Sin((double)(Monocle::Entity::get_Scene()->TimeActive * 2.f + (float)num * 0.4f)) * 2.f, (float)num), Microsoft::Xna::Framework::Rectangle(0, num, (int32_t)this->sprite->get_Width(), 1));
        num++;
    }
}

DreamHeartGem::~DreamHeartGem()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DreamHeartGem::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::DreamHeartGem::sprite", this->sprite);
}
#endif

} // namespace Celeste
