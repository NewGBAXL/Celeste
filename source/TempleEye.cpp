#include "TempleEye.h"

#include <system/random.h>
#include <functional>

#include "TheoCrystal.h"
#include "Solid.h"
#include "Monocle/Tracker.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "GFX.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3557173723u, ::Celeste::TempleEye, ThisTypeBaseTypesInfo);

TempleEye::TempleEye(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Entity(data->Position + offset), blinkTimer(0), bursting(false), isBG(false)
{
}

void TempleEye::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    this->isBG = !scene->CollideCheck<System::SharedPtr<Solid> >(this->Position);
    if (this->isBG)
    {
        this->eyeTexture = GFX::Game->idx_get(u"scenery/temple/eye/bg_eye");
        this->pupilTexture = GFX::Game->idx_get(u"scenery/temple/eye/bg_pupil");
        Monocle::Entity::Add(this->eyelid = System::MakeObject<Sprite>(GFX::Game, u"scenery/temple/eye/bg_lid"));
        Monocle::Entity::set_Depth(8990);
    }
    else
    {
        this->eyeTexture = GFX::Game->idx_get(u"scenery/temple/eye/fg_eye");
        this->pupilTexture = GFX::Game->idx_get(u"scenery/temple/eye/fg_pupil");
        Monocle::Entity::Add(this->eyelid = System::MakeObject<Sprite>(GFX::Game, u"scenery/temple/eye/fg_lid"));
        Monocle::Entity::set_Depth(-10001);
    }
    this->eyelid->AddLoop(u"open", u"", 0.f, System::MakeArray<int32_t>(1, 0));
    this->eyelid->Add(u"blink", u"", 0.08f, u"open", System::MakeArray<int32_t>({0, 1, 1, 2, 3, 0}));
    this->eyelid->Play(u"open", false, false);
    this->eyelid->CenterOrigin();
    this->SetBlinkTimer();
}

void TempleEye::SetBlinkTimer()
{
    this->blinkTimer = Calc::Range(Calc::Random, 1.f, 15.f);
}

void TempleEye::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Awake(scene);
    System::SharedPtr<TheoCrystal> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<TheoCrystal> >();
    if (entity != nullptr)
    {
        this->pupilTarget = Calc::SafeNormalize((entity->get_Center() - this->Position));
        this->pupilPosition = this->pupilTarget * 3.f;
    }
}

void TempleEye::Update()
{
    if (!this->bursting)
    {
        this->pupilPosition = Calc::Approach(this->pupilPosition, this->pupilTarget * 3.f, Engine::get_DeltaTime() * 16.f);
        System::SharedPtr<TheoCrystal> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<TheoCrystal> >();
        if (entity != nullptr)
        {
            this->pupilTarget = Calc::SafeNormalize((entity->get_Center() - this->Position));
            if (Monocle::Entity::get_Scene()->OnInterval(0.25f) && Calc::Chance(Calc::Random, 0.01f))
            {
                this->eyelid->Play(u"blink", false, false);
            }
        }
        this->blinkTimer -= Engine::get_DeltaTime();
        if (this->blinkTimer <= 0.f)
        {
            this->SetBlinkTimer();
            this->eyelid->Play(u"blink", false, false);
        }
    }
    Monocle::Entity::Update();
}

void TempleEye::_anonymous_method_0(System::SharedPtr<TempleEye> self, System::String f)
{
    Monocle::Entity::RemoveSelf();
}

void TempleEye::Burst()
{
    this->bursting = true;
    System::SharedPtr<Sprite> sprite = System::MakeObject<Sprite>(GFX::Game, this->isBG ? System::String(u"scenery/temple/eye/bg_burst") : System::String(u"scenery/temple/eye/fg_burst"));
    sprite->Add(u"burst", u"", 0.08f);
    sprite->Play(u"burst", false, false);
    sprite->OnLastFrame = std::bind(&TempleEye::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1);
    sprite->CenterOrigin();
    Monocle::Entity::Add(sprite);
    Monocle::Entity::Remove(this->eyelid);
}

void TempleEye::Render()
{
    if (!this->bursting)
    {
        this->eyeTexture->DrawCentered(this->Position);
        this->pupilTexture->DrawCentered(this->Position + this->pupilPosition);
    }
    Monocle::Entity::Render();
}

TempleEye::~TempleEye()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void TempleEye::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::TempleEye::eyeTexture", this->eyeTexture);
    result.Add("Celeste::TempleEye::pupilTexture", this->pupilTexture);
    result.Add("Celeste::TempleEye::eyelid", this->eyelid);
    result.Add("Celeste::TempleEye::pupilPosition", this->pupilPosition);
    result.Add("Celeste::TempleEye::pupilTarget", this->pupilTarget);
}
#endif

} // namespace Celeste
