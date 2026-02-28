#include "BridgeTile.h"

#include <system/setters_wrap.h>
#include <system/scope_guard.h>
#include <system/random.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>
#include <cstdint>

#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "Platform.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/GraphicsComponent.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "Input.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "Dust.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1148761216u, ::Celeste::BridgeTile, ThisTypeBaseTypesInfo);

bool BridgeTile::get_Fallen()
{
    return pr_Fallen;
}

void BridgeTile::set_Fallen(bool value)
{
    pr_Fallen = value;
}

BridgeTile::BridgeTile(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Rectangle tileSize)
    : JumpThru(position, tileSize.Width, false), pr_Fallen(false), shakeTimer(0), speedY(0), colorLerp(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->images = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Image>>>();
    if (tileSize.Width == 16)
    {
        int32_t num = 24;
        int32_t i = 0;
        while (i < tileSize.Height)
        {
            System::SharedPtr<Image> image;
            Monocle::Entity::Add(image = System::MakeObject<Image>(GFX::Game->idx_get(u"scenery/bridge")->GetSubtexture(tileSize.X, i, tileSize.Width, num, nullptr)));
            image->Origin = Microsoft::Xna::Framework::Vector2(image->get_Width() / 2.f, 0.f);
            image->set_X(image->get_Width() / 2.f);
            image->set_Y((float)(i - 8));
            this->images->Add(image);
            i += num;
            num = 12;
        }
        return;
    }
    System::SharedPtr<Image> image2;
    Monocle::Entity::Add(image2 = System::MakeObject<Image>(GFX::Game->idx_get(u"scenery/bridge")->GetSubtexture(tileSize)));
    image2->Origin = Microsoft::Xna::Framework::Vector2(image2->get_Width() / 2.f, 0.f);
    image2->set_X(image2->get_Width() / 2.f);
    image2->set_Y(-8.f);
    this->images->Add(image2);
}

void BridgeTile::Update()
{
    Celeste::Platform::Update();
    bool flag = this->images->idx_get(0)->get_Width() == 16.f;
    if (this->get_Fallen())
    {
        if (this->shakeTimer > 0.f)
        {
            this->shakeTimer -= Engine::get_DeltaTime();
            if (Celeste::JumpThru::get_Scene()->OnInterval(0.02f))
            {
                this->shakeOffset = Calc::ShakeVector(Calc::Random);
            }
            if (this->shakeTimer <= 0.f)
            {
                this->Collidable = false;
                Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Shake(0.1f);
                Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
                if (flag)
                {
                    Audio::Play(u"event:/game/00_prologue/bridge_support_break", this->Position);
                    
                    {
                        auto image_enumerator = (this->images)->GetEnumerator();
                        while (image_enumerator->MoveNext())
                        {
                            auto&& image = image_enumerator->get_Current();
                            
                            if (image->get_RenderPosition().Y > Celeste::JumpThru::get_Y() + 4.f)
                            {
                                Dust::Burst(image->get_RenderPosition(), -1.5707964f, 8, nullptr);
                            }
                        }
                    }
                }
            }
            this->images->idx_get(0)->Position = Microsoft::Xna::Framework::Vector2(this->images->idx_get(0)->get_Width() / 2.f, -8.f) + this->shakeOffset;
            return;
        }
        this->colorLerp = Calc::Approach(this->colorLerp, 1.f, 10.f * Engine::get_DeltaTime());
        this->images->idx_get(0)->Color = Microsoft::Xna::Framework::Color::Lerp(Microsoft::Xna::Framework::Color::get_White(), Microsoft::Xna::Framework::Color::get_Gray(), this->colorLerp);
        this->shakeOffset = Microsoft::Xna::Framework::Vector2::get_Zero();
        if (flag)
        {
            int32_t num = 0;
            
            {
                auto image2_enumerator = (this->images)->GetEnumerator();
                while (image2_enumerator->MoveNext())
                {
                    auto&& image2 = image2_enumerator->get_Current();
                    
                    image2->Rotation -= (float)((num % 2 == 0) ? -1 : 1) * Engine::get_DeltaTime() * (float)num * 2.f;
                    System::setter_add_wrap(image2.GetPointer(), &GraphicsComponent::get_Y, &GraphicsComponent::set_Y, (float)num * Engine::get_DeltaTime() * 16.f);
                    num++;
                }
            }
            this->speedY = Calc::Approach(this->speedY, 120.f, 600.f * Engine::get_DeltaTime());
        }
        else
        {
            this->speedY = Calc::Approach(this->speedY, 200.f, 900.f * Engine::get_DeltaTime());
        }
        Celeste::Platform::MoveV(this->speedY * Engine::get_DeltaTime());
        if (Celeste::JumpThru::get_Top() > 220.f)
        {
            Monocle::Entity::RemoveSelf();
        }
    }
}

void BridgeTile::Fall(float timer /* = 0.2f*/)
{
    if (!this->get_Fallen())
    {
        this->set_Fallen(true);
        this->shakeTimer = timer;
    }
}

BridgeTile::~BridgeTile()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void BridgeTile::GetSharedMembers(System::Object::shared_members_type& result) const
{
    JumpThru::GetSharedMembers(result);
    
    result.Add("Celeste::BridgeTile::images", this->images);
    result.Add("Celeste::BridgeTile::shakeOffset", this->shakeOffset);
}
#endif

} // namespace Celeste
