#include "KevinsPC.h"

#include <system/string.h>
#include <system/scope_guard.h>
#include <system/math.h>

#include "SoundSource.h"
#include "Solid.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Atlas.h"
#include "GFX.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3154192526u, ::Celeste::KevinsPC, ThisTypeBaseTypesInfo);

KevinsPC::KevinsPC(Microsoft::Xna::Framework::Vector2 position) : Actor(position), timer(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->image = System::MakeObject<Image>(GFX::Game->idx_get(u"objects/kevinspc/pc")));
    this->image->JustifyOrigin(0.5f, 1.f);
    Celeste::Actor::set_Depth(8999);
    this->spectogram = GFX::Game->idx_get(u"objects/kevinspc/spectogram");
    this->subtex = this->spectogram->GetSubtexture(0, 0, 32, 18, this->subtex);
    Monocle::Entity::Add(this->sfx = System::MakeObject<SoundSource>(u"event:/new_content/env/local/kevinpc"));
    this->sfx->Position = Microsoft::Xna::Framework::Vector2(0.f, -16.f);
    this->timer = 0.f;
}

KevinsPC::KevinsPC(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : KevinsPC(data->Position + offset)
{
}

bool KevinsPC::IsRiding(System::SharedPtr<Solid> solid)
{
    return Celeste::Actor::get_Scene()->CollideCheck(Microsoft::Xna::Framework::Rectangle((int32_t)Celeste::Actor::get_X() - 4, (int32_t)Celeste::Actor::get_Y(), 8, 2), solid);
}

void KevinsPC::Update()
{
    Celeste::Actor::Update();
    this->timer += Engine::get_DeltaTime();
    int32_t num = this->spectogram->get_Width() - 32;
    int32_t x = (int32_t)(System::Math::Modulus(this->timer * ((float)num / 22.f),(float)num));
    this->subtex = this->spectogram->GetSubtexture(x, 0, 32, 18, this->subtex);
}

void KevinsPC::Render()
{
    Monocle::Entity::Render();
    if (this->subtex != nullptr)
    {
        this->subtex->Draw(this->Position + Microsoft::Xna::Framework::Vector2(-16.f, -39.f));
        Draw::Rect(Celeste::Actor::get_X() - 16.f, Celeste::Actor::get_Y() - 39.f, 32.f, 18.f, Microsoft::Xna::Framework::Color::get_Black() * 0.25f);
    }
}

KevinsPC::~KevinsPC()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void KevinsPC::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Actor::GetSharedMembers(result);
    
    result.Add("Celeste::KevinsPC::image", this->image);
    result.Add("Celeste::KevinsPC::spectogram", this->spectogram);
    result.Add("Celeste::KevinsPC::subtex", this->subtex);
    result.Add("Celeste::KevinsPC::sfx", this->sfx);
}
#endif

} // namespace Celeste
