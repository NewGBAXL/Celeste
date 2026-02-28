#include "HangingLamp.h"

#include <system/setters_wrap.h>
#include <system/scope_guard.h>
#include <system/math.h>
#include <system/collections/list.h>

#include "VertexLight.h"
#include "SoundSource.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Engine.h"
#include "Monocle/ComponentList.h"
#include "Monocle/Component.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "GFX.h"
#include "EntityData.h"
#include "BloomPoint.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1803823391u, ::Celeste::HangingLamp, ThisTypeBaseTypesInfo);

HangingLamp::HangingLamp(Microsoft::Xna::Framework::Vector2 position, int32_t length) : Length(0)
    , images(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Image>>>()), speed(0)
    , rotation(0), soundDelay(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Position = position + Microsoft::Xna::Framework::Vector2::get_UnitX() * 4.f;
    this->Length = System::Math::Max(16, length);
    Monocle::Entity::set_Depth(2000);
    System::SharedPtr<MTexture> mtexture = GFX::Game->idx_get(u"objects/hanginglamp");
    System::SharedPtr<Image> image;
    for (int32_t i = 0; i < this->Length - 8; i += 8)
    {
        Monocle::Entity::Add(image = System::MakeObject<Image>(mtexture->GetSubtexture(0, 8, 8, 8, nullptr)));
        image->Origin.X = 4.f;
        image->Origin.Y = (float)(-(float)i);
        this->images->Add(image);
    }
    Monocle::Entity::Add(image = System::MakeObject<Image>(mtexture->GetSubtexture(0, 0, 8, 8, nullptr)));
    image->Origin.X = 4.f;
    Monocle::Entity::Add(image = System::MakeObject<Image>(mtexture->GetSubtexture(0, 16, 8, 8, nullptr)));
    image->Origin.X = 4.f;
    image->Origin.Y = (float)(-(float)(this->Length - 8));
    this->images->Add(image);
    Monocle::Entity::Add(this->bloom = System::MakeObject<BloomPoint>(Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)(this->Length - 4), 1.f, 48.f));
    Monocle::Entity::Add(this->light = System::MakeObject<VertexLight>(Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)(this->Length - 4), Microsoft::Xna::Framework::Color::get_White(), 1.f, 24, 48));
    Monocle::Entity::Add(this->sfx = System::MakeObject<SoundSource>());
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(8.f, (float)this->Length, -4.f, 0.f));
}

HangingLamp::HangingLamp(System::SharedPtr<EntityData> e, Microsoft::Xna::Framework::Vector2 position)
    : HangingLamp(position, System::Math::Max(16, e->Height))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void HangingLamp::Update()
{
    Monocle::Entity::Update();
    this->soundDelay -= Engine::get_DeltaTime();
    System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity != nullptr && Monocle::Entity::get_Collider()->Collide(entity))
    {
        this->speed = -entity->Speed.X * 0.005f * ((entity->get_Y() - Monocle::Entity::get_Y()) / (float)this->Length);
        if (System::Math::Abs(this->speed) < 0.1f)
        {
            this->speed = 0.f;
        }
        else if (this->soundDelay <= 0.f)
        {
            this->sfx->Play(u"event:/game/02_old_site/lantern_hit", nullptr, 0.f);
            this->soundDelay = 0.25f;
        }
    }
    float num = (System::Math::Sign(this->rotation) == System::Math::Sign(this->speed)) ? 8.f : 6.f;
    if (System::Math::Abs(this->rotation) < 0.5f)
    {
        num *= 0.5f;
    }
    if (System::Math::Abs(this->rotation) < 0.25f)
    {
        num *= 0.5f;
    }
    float value = this->rotation;
    this->speed += (float)(-(float)System::Math::Sign(this->rotation)) * num * Engine::get_DeltaTime();
    this->rotation += this->speed * Engine::get_DeltaTime();
    this->rotation = Calc::Clamp(this->rotation, -0.4f, 0.4f);
    if (System::Math::Abs(this->rotation) < 0.02f && System::Math::Abs(this->speed) < 0.2f)
    {
        this->rotation = (this->speed = 0.f);
    }
    else if (System::Math::Sign(this->rotation) != System::Math::Sign(value) && this->soundDelay <= 0.f && System::Math::Abs(this->speed) > 0.5f)
    {
        this->sfx->Play(u"event:/game/02_old_site/lantern_hit", nullptr, 0.f);
        this->soundDelay = 0.25f;
    }
    
    {
        auto image_enumerator = (this->images)->GetEnumerator();
        while (image_enumerator->MoveNext())
        {
            auto&& image = image_enumerator->get_Current();
            
            image->Rotation = this->rotation;
        }
    }
    Microsoft::Xna::Framework::Vector2 position = Calc::AngleToVector(this->rotation + 1.5707964f, (float)this->Length - 4.f);
    this->bloom->Position = (System::setter_wrap(static_cast<VertexLight*>(this->light.GetPointer()), &VertexLight::set_Position, position));
    this->sfx->Position = position;
}

void HangingLamp::Render()
{
    
    {
        auto component_enumerator = (Monocle::Entity::get_Components())->GetEnumerator();
        while (component_enumerator->MoveNext())
        {
            auto&& component = component_enumerator->get_Current();
            
            System::SharedPtr<Image> image = System::AsCast<Monocle::Image>(component);
            if (image != nullptr)
            {
                image->DrawOutline(1);
            }
        }
    }
    Monocle::Entity::Render();
}

HangingLamp::~HangingLamp()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void HangingLamp::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::HangingLamp::images", this->images);
    result.Add("Celeste::HangingLamp::bloom", this->bloom);
    result.Add("Celeste::HangingLamp::light", this->light);
    result.Add("Celeste::HangingLamp::sfx", this->sfx);
}
#endif

} // namespace Celeste
