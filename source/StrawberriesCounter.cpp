#include "StrawberriesCounter.h"

#include <system/scope_guard.h>
#include <system/convert.h>

#include "Monocle/Wiggler.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "Audio.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1577036038u, ::Celeste::StrawberriesCounter, ThisTypeBaseTypesInfo);

Microsoft::Xna::Framework::Color StrawberriesCounter::FlashColor;
const int32_t StrawberriesCounter::IconWidth = 60;

StrawberriesCounter::__StaticConstructor__ StrawberriesCounter::s_constructor__;

int32_t StrawberriesCounter::get_Amount()
{
    return this->amount;
}

void StrawberriesCounter::set_Amount(int32_t value)
{
    if (this->amount != value)
    {
        this->amount = value;
        this->UpdateStrings();
        if (this->CanWiggle)
        {
            if (this->OverworldSfx)
            {
                Audio::Play(this->Golden ? System::String(u"event:/ui/postgame/goldberry_count") : System::String(u"event:/ui/postgame/strawberry_count"));
            }
            else
            {
                Audio::Play(u"event:/ui/game/increment_strawberry");
            }
            this->wiggler->Start();
            this->flashTimer = 0.5f;
        }
    }
}

int32_t StrawberriesCounter::get_OutOf()
{
    return this->outOf;
}

void StrawberriesCounter::set_OutOf(int32_t value)
{
    this->outOf = value;
    this->UpdateStrings();
}

bool StrawberriesCounter::get_ShowOutOf()
{
    return this->showOutOf;
}

void StrawberriesCounter::set_ShowOutOf(bool value)
{
    if (this->showOutOf != value)
    {
        this->showOutOf = value;
        this->UpdateStrings();
    }
}

float StrawberriesCounter::get_FullHeight()
{
    return System::Math::Max(ActiveFont::get_LineHeight(), (float)GFX::Gui->idx_get(u"collectables/strawberry")->get_Height());
}

Microsoft::Xna::Framework::Vector2 StrawberriesCounter::get_RenderPosition()
{
    return Calc::Round((((Monocle::Component::get_Entity() != nullptr) ? Monocle::Component::get_Entity()->Position : Microsoft::Xna::Framework::Vector2::get_Zero()) + this->Position));
}

StrawberriesCounter::StrawberriesCounter(bool centeredX, int32_t amount, int32_t outOf /* = 0*/, bool showOutOf /* = false*/)
    : Component(true, true), Golden(false), CenteredX(false), CanWiggle(true), Scale(1.f), Stroke(2.f), Rotation(0)
    , Color(Microsoft::Xna::Framework::Color::get_White())
    , OutOfColor(Microsoft::Xna::Framework::Color::get_LightGray()), OverworldSfx(false), amount(0), outOf(-1)
    , flashTimer(0), showOutOf(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->CenteredX = centeredX;
    this->amount = amount;
    this->outOf = outOf;
    this->showOutOf = showOutOf;
    this->UpdateStrings();
    this->wiggler = Wiggler::Create(0.5f, 3.f, static_cast<System::Action<float>>(nullptr), false, false);
    this->wiggler->StartZero = true;
    this->wiggler->UseRawDeltaTime = true;
    this->x = GFX::Gui->idx_get(u"x");
}

void StrawberriesCounter::UpdateStrings()
{
    this->sAmount = System::Convert::ToString(this->amount);
    if (this->outOf > -1)
    {
        this->sOutOf = System::String(u"/") + System::Convert::ToString(this->outOf);
        return;
    }
    this->sOutOf = u"";
}

void StrawberriesCounter::Wiggle()
{
    this->wiggler->Start();
    this->flashTimer = 0.5f;
}

void StrawberriesCounter::Update()
{
    Monocle::Component::Update();
    if (this->wiggler->Active)
    {
        this->wiggler->Update();
    }
    if (this->flashTimer > 0.f)
    {
        this->flashTimer -= Engine::get_RawDeltaTime();
    }
}

void StrawberriesCounter::Render()
{
    Microsoft::Xna::Framework::Vector2 value = this->get_RenderPosition();
    Microsoft::Xna::Framework::Vector2 vector = Calc::AngleToVector(this->Rotation, 1.f);
    Microsoft::Xna::Framework::Vector2 value2(-vector.Y, vector.X);
    System::String text = this->showOutOf ? this->sOutOf : u"";
    float num = ActiveFont::Measure(this->sAmount).X;
    float num2 = ActiveFont::Measure(text).X;
    float num3 = 62.f + (float)this->x->get_Width() + 2.f + num + num2;
    Microsoft::Xna::Framework::Color color = this->Color;
    if (this->flashTimer > 0.f && Monocle::Component::get_Scene() != nullptr && Monocle::Component::get_Scene()->BetweenRawInterval(0.05f))
    {
        color = StrawberriesCounter::FlashColor;
    }
    if (this->CenteredX)
    {
        value -= vector * (num3 / 2.f) * this->Scale;
    }
    System::String id = this->Golden ? System::String(u"collectables/goldberry") : System::String(u"collectables/strawberry");
    GFX::Gui->idx_get(id)->DrawCentered(value + vector * 60.f * 0.5f * this->Scale, Microsoft::Xna::Framework::Color::get_White(), this->Scale);
    this->x->DrawCentered(value + vector * (62.f + (float)this->x->get_Width() * 0.5f) * this->Scale + value2 * 2.f * this->Scale, color, this->Scale);
    ActiveFont::DrawOutline(this->sAmount, value + vector * (num3 - num2 - num * 0.5f) * this->Scale + value2 * (this->wiggler->get_Value() * 18.f) * this->Scale, Microsoft::Xna::Framework::Vector2(0.5f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One() * this->Scale, color, this->Stroke, Microsoft::Xna::Framework::Color::get_Black());
    if (text != u"")
    {
        ActiveFont::DrawOutline(text, value + vector * (num3 - num2 / 2.f) * this->Scale, Microsoft::Xna::Framework::Vector2(0.5f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One() * this->Scale, this->OutOfColor, this->Stroke, Microsoft::Xna::Framework::Color::get_Black());
    }
}

StrawberriesCounter::__StaticConstructor__::__StaticConstructor__()
{
    FlashColor = Calc::HexToColor(u"FF5E76");
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void StrawberriesCounter::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::StrawberriesCounter::Position", this->Position);
    result.Add("Celeste::StrawberriesCounter::Color", this->Color);
    result.Add("Celeste::StrawberriesCounter::OutOfColor", this->OutOfColor);
    result.Add("Celeste::StrawberriesCounter::wiggler", this->wiggler);
    result.Add("Celeste::StrawberriesCounter::x", this->x);
}
#endif

} // namespace Celeste
