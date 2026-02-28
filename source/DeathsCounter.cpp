#include "DeathsCounter.h"

#include <system/scope_guard.h>
#include <system/convert.h>
#include <system/action.h>

#include "StrawberriesCounter.h"
#include "Monocle/Wiggler.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "GFX.h"
#include "AreaMode.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3168329364u, ::Celeste::DeathsCounter, ThisTypeBaseTypesInfo);

const int32_t DeathsCounter::IconWidth = 60;

int32_t DeathsCounter::get_Amount()
{
    return this->amount;
}

void DeathsCounter::set_Amount(int32_t value)
{
    if (this->amount != value)
    {
        this->amount = value;
        this->UpdateString();
        if (this->CanWiggle)
        {
            this->wiggler->Start();
            this->flashTimer = 0.5f;
        }
    }
}

int32_t DeathsCounter::get_MinDigits()
{
    return this->minDigits;
}

void DeathsCounter::set_MinDigits(int32_t value)
{
    if (this->minDigits != value)
    {
        this->minDigits = value;
        this->UpdateString();
    }
}

Microsoft::Xna::Framework::Vector2 DeathsCounter::get_RenderPosition()
{
    return Calc::Round((((Monocle::Component::get_Entity() != nullptr) ? Monocle::Component::get_Entity()->Position : Microsoft::Xna::Framework::Vector2::get_Zero()) + this->Position));
}

DeathsCounter::DeathsCounter(AreaMode mode, bool centeredX, int32_t amount, int32_t minDigits /* = 0*/)
    : Component(true, true), CenteredX(false), CanWiggle(true), Alpha(1.f), Scale(1.f), Stroke(2.f)
    , Color(Microsoft::Xna::Framework::Color::get_White()), amount(0), minDigits(0), flashTimer(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->CenteredX = centeredX;
    this->amount = amount;
    this->minDigits = minDigits;
    this->UpdateString();
    this->wiggler = Wiggler::Create(0.5f, 3.f, static_cast<System::Action<float>>(nullptr), false, false);
    this->wiggler->StartZero = true;
    this->wiggler->UseRawDeltaTime = true;
    this->iconWiggler = Wiggler::Create(0.5f, 3.f, static_cast<System::Action<float>>(nullptr), false, false);
    this->iconWiggler->UseRawDeltaTime = true;
    this->SetMode(mode);
    this->x = GFX::Gui->idx_get(u"x");
}

void DeathsCounter::UpdateString()
{
    if (this->minDigits > 0)
    {
        this->sAmount = System::Convert::ToString(this->amount, System::String(u"D") + this->minDigits);
        return;
    }
    this->sAmount = System::Convert::ToString(this->amount);
}

void DeathsCounter::SetMode(AreaMode mode)
{
    if (mode == Celeste::AreaMode::Normal)
    {
        this->icon = GFX::Gui->idx_get(u"collectables/skullBlue");
    }
    else if (mode == Celeste::AreaMode::BSide)
    {
        this->icon = GFX::Gui->idx_get(u"collectables/skullRed");
    }
    else
    {
        this->icon = GFX::Gui->idx_get(u"collectables/skullGold");
    }
    this->iconWiggler->Start();
}

void DeathsCounter::Wiggle()
{
    this->wiggler->Start();
    this->flashTimer = 0.5f;
}

void DeathsCounter::Update()
{
    Monocle::Component::Update();
    if (this->wiggler->Active)
    {
        this->wiggler->Update();
    }
    if (this->iconWiggler->Active)
    {
        this->iconWiggler->Update();
    }
    if (this->flashTimer > 0.f)
    {
        this->flashTimer -= Engine::get_RawDeltaTime();
    }
}

void DeathsCounter::Render()
{
    Microsoft::Xna::Framework::Vector2 value = this->get_RenderPosition();
    float num = ActiveFont::Measure(this->sAmount).X;
    float num2 = 62.f + (float)this->x->get_Width() + 2.f + num;
    Microsoft::Xna::Framework::Color color = this->Color;
    Microsoft::Xna::Framework::Color color2 = Microsoft::Xna::Framework::Color::get_Black();
    if (this->flashTimer > 0.f && Monocle::Component::get_Scene() != nullptr && Monocle::Component::get_Scene()->BetweenRawInterval(0.05f))
    {
        color = StrawberriesCounter::FlashColor;
    }
    if (this->Alpha < 1.f)
    {
        color *= this->Alpha;
        color2 *= this->Alpha;
    }
    if (this->CenteredX)
    {
        value -= Microsoft::Xna::Framework::Vector2::get_UnitX() * (num2 / 2.f) * this->Scale;
    }
    this->icon->DrawCentered(value + Microsoft::Xna::Framework::Vector2(30.f, 0.f) * this->Scale, Microsoft::Xna::Framework::Color::get_White() * this->Alpha, this->Scale * (1.f + this->iconWiggler->get_Value() * 0.2f));
    this->x->DrawCentered(value + Microsoft::Xna::Framework::Vector2(62.f + (float)(this->x->get_Width() / 2), 2.f) * this->Scale, color, this->Scale);
    ActiveFont::DrawOutline(this->sAmount, value + Microsoft::Xna::Framework::Vector2(num2 - num / 2.f, -this->wiggler->get_Value() * 18.f) * this->Scale, Microsoft::Xna::Framework::Vector2(0.5f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One() * this->Scale, color, this->Stroke, color2);
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DeathsCounter::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::DeathsCounter::Position", this->Position);
    result.Add("Celeste::DeathsCounter::Color", this->Color);
    result.Add("Celeste::DeathsCounter::wiggler", this->wiggler);
    result.Add("Celeste::DeathsCounter::iconWiggler", this->iconWiggler);
    result.Add("Celeste::DeathsCounter::icon", this->icon);
    result.Add("Celeste::DeathsCounter::x", this->x);
}
#endif

} // namespace Celeste
