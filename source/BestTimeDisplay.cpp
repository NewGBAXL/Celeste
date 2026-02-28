#include "BestTimeDisplay.h"

#include <system/scope_guard.h>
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
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3382174568u, ::Celeste::BestTimeDisplay, ThisTypeBaseTypesInfo);

Microsoft::Xna::Framework::Color BestTimeDisplay::IconColor;
Microsoft::Xna::Framework::Color BestTimeDisplay::FullClearColor;

BestTimeDisplay::__StaticConstructor__ BestTimeDisplay::s_constructor__;

System::TimeSpan BestTimeDisplay::get_Time()
{
    return this->time;
}

void BestTimeDisplay::set_Time(System::TimeSpan value)
{
    if (this->time != value)
    {
        this->time = value;
        this->UpdateString();
        this->wiggler->Start();
        this->flashTimer = 0.5f;
    }
}

Microsoft::Xna::Framework::Vector2 BestTimeDisplay::get_RenderPosition()
{
    return Calc::Round((Monocle::Component::get_Entity()->Position + this->Position));
}

bool BestTimeDisplay::get_WillRender()
{
    return this->time > System::TimeSpan::Zero;
}

BestTimeDisplay::BestTimeDisplay(BestTimeDisplay::Modes mode, System::TimeSpan time) : Component(true, true)
    , flashTimer(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->time = time;
    this->UpdateString();
    this->wiggler = Wiggler::Create(0.5f, 3.f, static_cast<System::Action<float>>(nullptr), false, false);
    this->wiggler->UseRawDeltaTime = true;
    switch (mode)
    {
        default: 
            this->icon = GFX::Game->idx_get(u"gui/bestTime");
            this->iconColor = BestTimeDisplay::IconColor;
            return;
        
        case Celeste::BestTimeDisplay::Modes::BestFullClear:
            this->icon = GFX::Game->idx_get(u"gui/bestFullClearTime");
            this->iconColor = BestTimeDisplay::FullClearColor;
            return;
        
        case Celeste::BestTimeDisplay::Modes::Current:
            this->icon.reset();
            return;
        
    }
}

void BestTimeDisplay::UpdateString()
{
    this->sTime = Calc::ShortGameplayFormat(this->time);
}

void BestTimeDisplay::Wiggle()
{
    this->wiggler->Start();
    this->flashTimer = 0.5f;
}

void BestTimeDisplay::Update()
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

void BestTimeDisplay::Render()
{
    if (this->get_WillRender())
    {
        Microsoft::Xna::Framework::Vector2 value = this->get_RenderPosition();
        value -= Microsoft::Xna::Framework::Vector2::get_UnitY() * this->wiggler->get_Value() * 3.f;
        Microsoft::Xna::Framework::Color color = Microsoft::Xna::Framework::Color::get_White();
        if (this->flashTimer > 0.f && Monocle::Component::get_Scene()->BetweenRawInterval(0.05f))
        {
            color = StrawberriesCounter::FlashColor;
        }
        if (this->icon != nullptr)
        {
            this->icon->DrawOutlineCentered(value + Microsoft::Xna::Framework::Vector2(-4.f, -3.f), this->iconColor);
        }
        ActiveFont::DrawOutline(this->sTime, value + Microsoft::Xna::Framework::Vector2(0.f, 4.f), Microsoft::Xna::Framework::Vector2(0.5f, 0.f), Microsoft::Xna::Framework::Vector2::get_One(), color, 2.f, Microsoft::Xna::Framework::Color::get_Black());
    }
}

BestTimeDisplay::__StaticConstructor__::__StaticConstructor__()
{
    IconColor = Microsoft::Xna::Framework::Color::Lerp(Calc::HexToColor(u"7CFF70"), Microsoft::Xna::Framework::Color::get_Black(), 0.25f);
    FullClearColor = Microsoft::Xna::Framework::Color::Lerp(Calc::HexToColor(u"FF3D57"), Microsoft::Xna::Framework::Color::get_Black(), 0.25f);
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void BestTimeDisplay::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::BestTimeDisplay::Position", this->Position);
    result.Add("Celeste::BestTimeDisplay::time", this->time);
    result.Add("Celeste::BestTimeDisplay::wiggler", this->wiggler);
    result.Add("Celeste::BestTimeDisplay::icon", this->icon);
    result.Add("Celeste::BestTimeDisplay::iconColor", this->iconColor);
}
#endif

} // namespace Celeste
